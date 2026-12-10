// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
namespace uking::action {

ksys::act::ai::ActionBase* action_helper_022325d0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ae4fcu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffe4fcu);
    detail::writeGuest<f32>(0x104ae4f0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ae4f8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ae4ecu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ae4f4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae51cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffe51cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ae4f9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ae50cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffe50cu);
    detail::writeGuest<f32>(0x104ae538u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae548u, 1.0f);
    detail::writeGuest<f32>(0x104ae570u, 0.0f);
    detail::writeGuest<f32>(0x104ae56cu, 1.0f);
    detail::writeGuest<f32>(0x104ae558u, 0.5f);
    detail::writeGuest<u32>(0x104ae4e8u, 0x0u);
    detail::writeGuest<f32>(0x104ae574u, 0.0f);
    detail::writeGuest<f32>(0x104ae578u, 0.5f);
    detail::writeGuest<f32>(0x104ae59cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffe59cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae54cu, 1.0f);
    detail::writeGuest<f32>(0x104ae544u, 1.0f);
    detail::writeGuest<f32>(0x104ae5acu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffe5acu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae580u, 1.0f);
    detail::writeGuest<f32>(0x104ae584u, 0.0f);
    detail::writeGuest<f32>(0x104ae550u, 1.0f);
    detail::writeGuest<f32>(0x104ae554u, 1.0f);
    detail::writeGuest<f32>(0x104ae53cu, 1.0f);
    detail::writeGuest<f32>(0x104ae540u, 1.0f);
    detail::writeGuest<f32>(0x104ae534u, 0.5f);
    detail::writeGuest<f32>(0x104ae588u, 1.0f);
    detail::writeGuest<f32>(0x104ae530u, 0.5f);
    detail::writeGuest<f32>(0x104ae568u, 1.0f);
    detail::writeGuest<f32>(0x104ae55cu, 1.0f);
    detail::writeGuest<f32>(0x104ae564u, 0.0f);
    detail::writeGuest<f32>(0x104ae57cu, 0.0f);
    detail::writeGuest<f32>(0x104ae560u, 0.0f);
    detail::writeGuest<f32>(0x104ae58cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffe58cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ae5bcu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffe5bcu);
    detail::writeGuest<f32>(0x104ae52cu, 0.5f);
    detail::writeGuest<f32>(0x104ae608u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae614u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae61cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffe61cu);
    detail::writeGuest<f32>(0x104ae5f8u, 0.5f);
    detail::writeGuest<f32>(0x104ae634u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae5ecu, 1.0f);
    detail::writeGuest<f32>(0x104ae5f0u, 0.0f);
    detail::writeGuest<f32>(0x104ae5f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ae630u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae62cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ae610u, 1.0f);
    detail::writeGuest<f32>(0x104ae60cu, 0.0f);
    detail::writeGuest<f32>(0x104ae618u, 0.5f);
    detail::writeGuest<f32>(0x104ae5d8u, 0.5f);
    detail::writeGuest<f32>(0x104ae5ccu, 1.0f);
    detail::writeGuest<f32>(0x104ae5d0u, 1.0f);
    detail::writeGuest<f32>(0x104ae5d4u, 0.0f);
    detail::writeGuest<f32>(0x104ae604u, 1.0f);
    detail::writeGuest<f32>(0x104ae600u, 1.0f);
    detail::writeGuest<f32>(0x104ae5fcu, 0.0f);
    detail::writeGuest<f32>(0x104ae5e8u, 1.0f);
    detail::writeGuest<f32>(0x104ae5dcu, 1.0f);
    detail::writeGuest<f32>(0x104ae5e4u, 1.0f);
    detail::writeGuest<f32>(0x104ae5e0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022325d0, &action_helper_022325d0);

ksys::act::ai::ActionBase* action_helper_02232898(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b50u);
    u32 val_2 = (0x10480000u + 0x7b50u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10060000u + 0xffffd19cu);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488778u, val_3);
    }
    if (!((param_u1 == 0x10488778u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x1005d0ecu);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02232898, &action_helper_02232898);

ksys::act::ai::ActionBase* action_helper_02232910(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b54u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10060000u + 0xffffd1ccu);
        detail::writeGuest<u32>(0x10487b54u, 0x1u);
        detail::writeGuest<u32>(0x10488774u, val_2);
    }
    if (!((param_u1 == 0x10488774u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487b50u);
        u32 val_4 = (0x10480000u + 0x7b50u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10060000u + 0xffffd19cu);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488778u, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x10488778u))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10060000u + 0xffffd0ecu);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02232910, &action_helper_02232910);

ksys::act::ai::ActionBase* action_helper_02239494() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b628fcu);
}
BOTW_EXPORT(0x02239494, &action_helper_02239494);

ksys::act::ai::ActionBase* action_helper_0223a5ec(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ae67cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffe67cu);
    detail::writeGuest<f32>(0x104ae670u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ae678u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ae66cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ae674u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae69cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffe69cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ae679u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ae68cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffe68cu);
    detail::writeGuest<f32>(0x104ae6b8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae6c8u, 1.0f);
    detail::writeGuest<f32>(0x104ae6f0u, 0.0f);
    detail::writeGuest<f32>(0x104ae6ecu, 1.0f);
    detail::writeGuest<f32>(0x104ae6d8u, 0.5f);
    detail::writeGuest<u32>(0x104ae668u, 0x0u);
    detail::writeGuest<f32>(0x104ae6f4u, 0.0f);
    detail::writeGuest<f32>(0x104ae6f8u, 0.5f);
    detail::writeGuest<f32>(0x104ae71cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffe71cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae6ccu, 1.0f);
    detail::writeGuest<f32>(0x104ae6c4u, 1.0f);
    detail::writeGuest<f32>(0x104ae72cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffe72cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae700u, 1.0f);
    detail::writeGuest<f32>(0x104ae704u, 0.0f);
    detail::writeGuest<f32>(0x104ae6d0u, 1.0f);
    detail::writeGuest<f32>(0x104ae6d4u, 1.0f);
    detail::writeGuest<f32>(0x104ae6bcu, 1.0f);
    detail::writeGuest<f32>(0x104ae6c0u, 1.0f);
    detail::writeGuest<f32>(0x104ae6b4u, 0.5f);
    detail::writeGuest<f32>(0x104ae708u, 1.0f);
    detail::writeGuest<f32>(0x104ae6b0u, 0.5f);
    detail::writeGuest<f32>(0x104ae6e8u, 1.0f);
    detail::writeGuest<f32>(0x104ae6dcu, 1.0f);
    detail::writeGuest<f32>(0x104ae6e4u, 0.0f);
    detail::writeGuest<f32>(0x104ae6fcu, 0.0f);
    detail::writeGuest<f32>(0x104ae6e0u, 0.0f);
    detail::writeGuest<f32>(0x104ae70cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffe70cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ae73cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffe73cu);
    detail::writeGuest<f32>(0x104ae6acu, 0.5f);
    detail::writeGuest<f32>(0x104ae788u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae794u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae79cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffe79cu);
    detail::writeGuest<f32>(0x104ae778u, 0.5f);
    detail::writeGuest<f32>(0x104ae7b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae76cu, 1.0f);
    detail::writeGuest<f32>(0x104ae770u, 0.0f);
    detail::writeGuest<f32>(0x104ae774u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ae7b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae7acu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ae790u, 1.0f);
    detail::writeGuest<f32>(0x104ae78cu, 0.0f);
    detail::writeGuest<f32>(0x104ae798u, 0.5f);
    detail::writeGuest<f32>(0x104ae758u, 0.5f);
    detail::writeGuest<f32>(0x104ae74cu, 1.0f);
    detail::writeGuest<f32>(0x104ae750u, 1.0f);
    detail::writeGuest<f32>(0x104ae754u, 0.0f);
    detail::writeGuest<f32>(0x104ae784u, 1.0f);
    detail::writeGuest<f32>(0x104ae780u, 1.0f);
    detail::writeGuest<f32>(0x104ae77cu, 0.0f);
    detail::writeGuest<f32>(0x104ae768u, 1.0f);
    detail::writeGuest<f32>(0x104ae75cu, 1.0f);
    detail::writeGuest<f32>(0x104ae764u, 1.0f);
    detail::writeGuest<f32>(0x104ae760u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0223a5ec, &action_helper_0223a5ec);

ksys::act::ai::ActionBase* action_helper_0223b220(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ae7ccu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffe7ccu);
    detail::writeGuest<f32>(0x104ae7c0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ae7c8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ae7bcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ae7c4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae7ecu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffe7ecu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ae7c9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ae7dcu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffe7dcu);
    detail::writeGuest<f32>(0x104ae808u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae818u, 1.0f);
    detail::writeGuest<f32>(0x104ae840u, 0.0f);
    detail::writeGuest<f32>(0x104ae83cu, 1.0f);
    detail::writeGuest<f32>(0x104ae828u, 0.5f);
    detail::writeGuest<u32>(0x104ae7b8u, 0x0u);
    detail::writeGuest<f32>(0x104ae844u, 0.0f);
    detail::writeGuest<f32>(0x104ae848u, 0.5f);
    detail::writeGuest<f32>(0x104ae86cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffe86cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae81cu, 1.0f);
    detail::writeGuest<f32>(0x104ae814u, 1.0f);
    detail::writeGuest<f32>(0x104ae87cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffe87cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae850u, 1.0f);
    detail::writeGuest<f32>(0x104ae854u, 0.0f);
    detail::writeGuest<f32>(0x104ae820u, 1.0f);
    detail::writeGuest<f32>(0x104ae824u, 1.0f);
    detail::writeGuest<f32>(0x104ae80cu, 1.0f);
    detail::writeGuest<f32>(0x104ae810u, 1.0f);
    detail::writeGuest<f32>(0x104ae804u, 0.5f);
    detail::writeGuest<f32>(0x104ae858u, 1.0f);
    detail::writeGuest<f32>(0x104ae800u, 0.5f);
    detail::writeGuest<f32>(0x104ae838u, 1.0f);
    detail::writeGuest<f32>(0x104ae82cu, 1.0f);
    detail::writeGuest<f32>(0x104ae834u, 0.0f);
    detail::writeGuest<f32>(0x104ae84cu, 0.0f);
    detail::writeGuest<f32>(0x104ae830u, 0.0f);
    detail::writeGuest<f32>(0x104ae85cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffe85cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ae88cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffe88cu);
    detail::writeGuest<f32>(0x104ae7fcu, 0.5f);
    detail::writeGuest<f32>(0x104ae8d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae8e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae8ecu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffe8ecu);
    detail::writeGuest<f32>(0x104ae8c8u, 0.5f);
    detail::writeGuest<f32>(0x104ae904u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae8bcu, 1.0f);
    detail::writeGuest<f32>(0x104ae8c0u, 0.0f);
    detail::writeGuest<f32>(0x104ae8c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104ae900u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104ae8fcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104ae8e0u, 1.0f);
    detail::writeGuest<f32>(0x104ae8dcu, 0.0f);
    detail::writeGuest<f32>(0x104ae8e8u, 0.5f);
    detail::writeGuest<f32>(0x104ae8a8u, 0.5f);
    detail::writeGuest<f32>(0x104ae89cu, 1.0f);
    detail::writeGuest<f32>(0x104ae8a0u, 1.0f);
    detail::writeGuest<f32>(0x104ae8a4u, 0.0f);
    detail::writeGuest<f32>(0x104ae8d4u, 1.0f);
    detail::writeGuest<f32>(0x104ae8d0u, 1.0f);
    detail::writeGuest<f32>(0x104ae8ccu, 0.0f);
    detail::writeGuest<f32>(0x104ae8b8u, 1.0f);
    detail::writeGuest<f32>(0x104ae8acu, 1.0f);
    detail::writeGuest<f32>(0x104ae8b4u, 1.0f);
    detail::writeGuest<f32>(0x104ae8b0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0223b220, &action_helper_0223b220);

ksys::act::ai::ActionBase* action_helper_0223c0f4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104ae91cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffe91cu);
    detail::writeGuest<f32>(0x104ae910u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104ae918u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104ae90cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104ae914u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae93cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffe93cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104ae919u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104ae92cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffe92cu);
    detail::writeGuest<f32>(0x104ae958u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104ae968u, 1.0f);
    detail::writeGuest<f32>(0x104ae990u, 0.0f);
    detail::writeGuest<f32>(0x104ae98cu, 1.0f);
    detail::writeGuest<f32>(0x104ae978u, 0.5f);
    detail::writeGuest<u32>(0x104ae908u, 0x0u);
    detail::writeGuest<f32>(0x104ae994u, 0.0f);
    detail::writeGuest<f32>(0x104ae998u, 0.5f);
    detail::writeGuest<f32>(0x104ae9bcu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffe9bcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae96cu, 1.0f);
    detail::writeGuest<f32>(0x104ae964u, 1.0f);
    detail::writeGuest<f32>(0x104ae9ccu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffe9ccu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104ae9a0u, 1.0f);
    detail::writeGuest<f32>(0x104ae9a4u, 0.0f);
    detail::writeGuest<f32>(0x104ae970u, 1.0f);
    detail::writeGuest<f32>(0x104ae974u, 1.0f);
    detail::writeGuest<f32>(0x104ae95cu, 1.0f);
    detail::writeGuest<f32>(0x104ae960u, 1.0f);
    detail::writeGuest<f32>(0x104ae954u, 0.5f);
    detail::writeGuest<f32>(0x104ae9a8u, 1.0f);
    detail::writeGuest<f32>(0x104ae950u, 0.5f);
    detail::writeGuest<f32>(0x104ae988u, 1.0f);
    detail::writeGuest<f32>(0x104ae97cu, 1.0f);
    detail::writeGuest<f32>(0x104ae984u, 0.0f);
    detail::writeGuest<f32>(0x104ae99cu, 0.0f);
    detail::writeGuest<f32>(0x104ae980u, 0.0f);
    detail::writeGuest<f32>(0x104ae9acu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffe9acu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104ae9dcu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffe9dcu);
    detail::writeGuest<f32>(0x104ae94cu, 0.5f);
    detail::writeGuest<f32>(0x104aea28u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aea34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aea3cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffea3cu);
    detail::writeGuest<f32>(0x104aea18u, 0.5f);
    detail::writeGuest<f32>(0x104aea54u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aea0cu, 1.0f);
    detail::writeGuest<f32>(0x104aea10u, 0.0f);
    detail::writeGuest<f32>(0x104aea14u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aea50u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aea4cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aea30u, 1.0f);
    detail::writeGuest<f32>(0x104aea2cu, 0.0f);
    detail::writeGuest<f32>(0x104aea38u, 0.5f);
    detail::writeGuest<f32>(0x104ae9f8u, 0.5f);
    detail::writeGuest<f32>(0x104ae9ecu, 1.0f);
    detail::writeGuest<f32>(0x104ae9f0u, 1.0f);
    detail::writeGuest<f32>(0x104ae9f4u, 0.0f);
    detail::writeGuest<f32>(0x104aea24u, 1.0f);
    detail::writeGuest<f32>(0x104aea20u, 1.0f);
    detail::writeGuest<f32>(0x104aea1cu, 0.0f);
    detail::writeGuest<f32>(0x104aea08u, 1.0f);
    detail::writeGuest<f32>(0x104ae9fcu, 1.0f);
    detail::writeGuest<f32>(0x104aea04u, 1.0f);
    detail::writeGuest<f32>(0x104aea00u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0223c0f4, &action_helper_0223c0f4);

ksys::act::ai::ActionBase* action_helper_0223cc0c(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x1c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!((static_cast<s32>(static_cast<u32>(flag_2)) == 0))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        return botw::abi::call<ksys::act::ai::ActionBase*>(0x0211165cu, param_p0);
    }
}
BOTW_EXPORT(0x0223cc0c, &action_helper_0223cc0c);

ksys::act::ai::ActionBase* action_helper_0223cc2c(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x1c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!((static_cast<s32>(static_cast<u32>(flag_2)) == 0))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        return botw::abi::call<ksys::act::ai::ActionBase*>(0x021118a8u, param_p0);
    }
}
BOTW_EXPORT(0x0223cc2c, &action_helper_0223cc2c);

ksys::act::ai::ActionBase* action_helper_0223fde0(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104aec2cu, 1.0f);
    u32 val_1 = (0x104b0000u + 0xffffec2cu);
    detail::writeGuest<f32>(0x104aeae4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x20, 1.0f);
    detail::writeGuest<u32>(0x104aeac4u, 0x0u);
    detail::writeGuest<f32>(0x104aeaf4u, 0.0f);
    detail::writeGuest<f32>(0x104aeac8u, 0.008726646f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x14, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1c, 0.0f);
    detail::writeGuest<f32>(0x104aeae0u, detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aeaccu, 2.7925267f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x18, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x38, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x44, -1.0f);
    detail::writeGuest<u8>(0x104aeaedu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104aeb00u, 0.0f);
    u32 val_2 = (0x104b0000u + 0xffffeb00u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aeb10u, 0.5f);
    u32 val_3 = (0x104b0000u + 0xffffeb10u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x10, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x40, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x24, -1.0f);
    detail::writeGuest<f32>(0x104aeaf8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x3c, 0.0f);
    detail::writeGuest<f32>(0x104aeafcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.5f);
    detail::writeGuest<u32>(0x104aeae8u, 0x8004efu);
    detail::writeGuest<f32>(0x104aeb20u, 0.5f);
    u32 val_4 = (0x104b0000u + 0xffffeb20u);
    detail::writeGuest<u8>(0x104aeaecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aeaf0u, 0.0f);
    detail::writeGuest<f32>(0x104aeb30u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffffeb30u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aeb40u, 1.0f);
    u32 val_6 = (0x104b0000u + 0xffffeb40u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aeb5cu, 1.0f);
    detail::writeGuest<f32>(0x104aeb8cu, 0.5f);
    detail::writeGuest<f32>(0x104aeb50u, 1.0f);
    detail::writeGuest<f32>(0x104aeb54u, 0.0f);
    detail::writeGuest<f32>(0x104aeba0u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffffeba0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aebd4u, 0.0f);
    detail::writeGuest<f32>(0x104aebd0u, 1.0f);
    detail::writeGuest<f32>(0x104aebd8u, 1.0f);
    detail::writeGuest<f32>(0x104aeb58u, 0.0f);
    detail::writeGuest<f32>(0x104aebdcu, 1.0f);
    detail::writeGuest<f32>(0x104aeb94u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aebbcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104aeb98u, 1.0f);
    detail::writeGuest<f32>(0x104aeb7cu, 1.0f);
    detail::writeGuest<f32>(0x104aebc8u, 0.0f);
    detail::writeGuest<f32>(0x104aeb88u, 0.0f);
    detail::writeGuest<f32>(0x104aeb90u, 0.0f);
    detail::writeGuest<f32>(0x104aebc4u, 1.0f);
    detail::writeGuest<f32>(0x104aebc0u, 1.0f);
    detail::writeGuest<f32>(0x104aebb8u, 0.0f);
    detail::writeGuest<f32>(0x104aeb6cu, 0.5f);
    detail::writeGuest<f32>(0x104aebccu, 0.5f);
    detail::writeGuest<f32>(0x104aeb84u, 1.0f);
    detail::writeGuest<f32>(0x104aeb60u, 1.0f);
    detail::writeGuest<f32>(0x104aeb64u, 0.0f);
    detail::writeGuest<f32>(0x104aec18u, 0.0f);
    detail::writeGuest<f32>(0x104aec14u, 0.0f);
    detail::writeGuest<f32>(0x104aec10u, 0.0f);
    detail::writeGuest<f32>(0x104aebb4u, 1.0f);
    detail::writeGuest<f32>(0x104aec20u, 3.4028235e+38f);
    u32 val_8 = (0x104b0000u + 0xffffec20u);
    detail::writeGuest<f32>(0x104aebb0u, 1.0f);
    detail::writeGuest<f32>(0x104aec0cu, 0.5f);
    detail::writeGuest<f32>(0x104aebfcu, 1.0f);
    detail::writeGuest<f32>(0x104aebecu, 0.5f);
    detail::writeGuest<u32>(0x104aead0u, 0x0u);
    detail::writeGuest<f32>(0x104aec7cu, 0.17453292f);
    detail::writeGuest<f32>(0x104aec74u, 0.17453292f);
    detail::writeGuest<f32>(0x104aec78u, 0.17453292f);
    detail::writeGuest<f32>(0x104aec8cu, 0.17453292f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104aead4u, 0x0u);
    detail::writeGuest<f32>(0x104aec1cu, 0.0f);
    detail::writeGuest<f32>(0x104aeb70u, 0.0f);
    detail::writeGuest<f32>(0x104aeb78u, 0.0f);
    detail::writeGuest<f32>(0x104aeb80u, 0.0f);
    detail::writeGuest<f32>(0x104aebf0u, 0.0f);
    detail::writeGuest<f32>(0x104aebf4u, 1.0f);
    detail::writeGuest<f32>(0x104aebe4u, 0.0f);
    detail::writeGuest<f32>(0x104aebe0u, 1.0f);
    detail::writeGuest<f32>(0x104aebe8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104aeadcu, 0x0u);
    detail::writeGuest<f32>(0x104aec84u, 0.34906584f);
    detail::writeGuest<f32>(0x104aec00u, 0.0f);
    detail::writeGuest<f32>(0x104aec88u, 0.34906584f);
    detail::writeGuest<f32>(0x104aeb68u, 0.0f);
    detail::writeGuest<f32>(0x104aec80u, 0.0f);
    detail::writeGuest<f32>(0x104aeb74u, 1.0f);
    detail::writeGuest<f32>(0x104aec90u, 0.0f);
    detail::writeGuest<f32>(0x104aec04u, 1.0f);
    detail::writeGuest<f32>(0x104aec08u, 1.0f);
    detail::writeGuest<f32>(0x104aebf8u, 1.0f);
    detail::writeGuest<u32>(0x104aead8u, 0x0u);
    detail::writeGuest<f32>(0x104aeb9cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104aeb80u);
}
BOTW_EXPORT(0x0223fde0, &action_helper_0223fde0);

ksys::act::ai::ActionBase* action_helper_022424e0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104aeca8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffeca8u);
    detail::writeGuest<f32>(0x104aec9cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aeca4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aec98u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aeca0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aecc8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffecc8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aeca5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aecb8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffecb8u);
    detail::writeGuest<f32>(0x104aece4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aecf4u, 1.0f);
    detail::writeGuest<f32>(0x104aed1cu, 0.0f);
    detail::writeGuest<f32>(0x104aed18u, 1.0f);
    detail::writeGuest<f32>(0x104aed04u, 0.5f);
    detail::writeGuest<u32>(0x104aec94u, 0x0u);
    detail::writeGuest<f32>(0x104aed20u, 0.0f);
    detail::writeGuest<f32>(0x104aed24u, 0.5f);
    detail::writeGuest<f32>(0x104aed48u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffed48u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aecf8u, 1.0f);
    detail::writeGuest<f32>(0x104aecf0u, 1.0f);
    detail::writeGuest<f32>(0x104aed58u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffed58u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aed2cu, 1.0f);
    detail::writeGuest<f32>(0x104aed30u, 0.0f);
    detail::writeGuest<f32>(0x104aecfcu, 1.0f);
    detail::writeGuest<f32>(0x104aed00u, 1.0f);
    detail::writeGuest<f32>(0x104aece8u, 1.0f);
    detail::writeGuest<f32>(0x104aececu, 1.0f);
    detail::writeGuest<f32>(0x104aece0u, 0.5f);
    detail::writeGuest<f32>(0x104aed34u, 1.0f);
    detail::writeGuest<f32>(0x104aecdcu, 0.5f);
    detail::writeGuest<f32>(0x104aed14u, 1.0f);
    detail::writeGuest<f32>(0x104aed08u, 1.0f);
    detail::writeGuest<f32>(0x104aed10u, 0.0f);
    detail::writeGuest<f32>(0x104aed28u, 0.0f);
    detail::writeGuest<f32>(0x104aed0cu, 0.0f);
    detail::writeGuest<f32>(0x104aed38u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffed38u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104aed68u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffed68u);
    detail::writeGuest<f32>(0x104aecd8u, 0.5f);
    detail::writeGuest<f32>(0x104aedb4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aedc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aedc8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffedc8u);
    detail::writeGuest<f32>(0x104aeda4u, 0.5f);
    detail::writeGuest<f32>(0x104aede0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aed98u, 1.0f);
    detail::writeGuest<f32>(0x104aed9cu, 0.0f);
    detail::writeGuest<f32>(0x104aeda0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104aeddcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aedd8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104aedbcu, 1.0f);
    detail::writeGuest<f32>(0x104aedb8u, 0.0f);
    detail::writeGuest<f32>(0x104aedc4u, 0.5f);
    detail::writeGuest<f32>(0x104aed84u, 0.5f);
    detail::writeGuest<f32>(0x104aed78u, 1.0f);
    detail::writeGuest<f32>(0x104aed7cu, 1.0f);
    detail::writeGuest<f32>(0x104aed80u, 0.0f);
    detail::writeGuest<f32>(0x104aedb0u, 1.0f);
    detail::writeGuest<f32>(0x104aedacu, 1.0f);
    detail::writeGuest<f32>(0x104aeda8u, 0.0f);
    detail::writeGuest<f32>(0x104aed94u, 1.0f);
    detail::writeGuest<f32>(0x104aed88u, 1.0f);
    detail::writeGuest<f32>(0x104aed90u, 1.0f);
    detail::writeGuest<f32>(0x104aed8cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022424e0, &action_helper_022424e0);

ksys::act::ai::ActionBase* action_helper_02243d08(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104aef3cu, 1.0f);
    u32 val_1 = (0x104b0000u + 0xffffef3cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x20, 1.0f);
    detail::writeGuest<f32>(0x104aedf4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104aede4u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x14, 0.0f);
    detail::writeGuest<f32>(0x104aede8u, 0.008726646f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1c, 0.0f);
    detail::writeGuest<f32>(0x104aedf0u, detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x18, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x38, 0.0f);
    detail::writeGuest<f32>(0x104aedecu, 2.7925267f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x44, -1.0f);
    detail::writeGuest<f32>(0x104aee04u, 0.0f);
    detail::writeGuest<u8>(0x104aedfdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_1), 0x10, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x40, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x24, -1.0f);
    detail::writeGuest<f32>(0x104aee10u, 0.0f);
    u32 val_2 = (0x104b0000u + 0xffffee10u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aee08u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x3c, 0.0f);
    detail::writeGuest<f32>(0x104aee20u, 0.5f);
    u32 val_3 = (0x104b0000u + 0xffffee20u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104aee0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.5f);
    detail::writeGuest<u32>(0x104aedf8u, 0x8004efu);
    detail::writeGuest<f32>(0x104aee30u, 0.5f);
    u32 val_4 = (0x104b0000u + 0xffffee30u);
    detail::writeGuest<u8>(0x104aedfcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aee6cu, 1.0f);
    detail::writeGuest<f32>(0x104aee40u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xffffee40u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aee00u, 0.0f);
    detail::writeGuest<f32>(0x104aee50u, 1.0f);
    u32 val_6 = (0x104b0000u + 0xffffee50u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104aee9cu, 0.5f);
    detail::writeGuest<f32>(0x104aee60u, 1.0f);
    detail::writeGuest<f32>(0x104aeee4u, 0.0f);
    detail::writeGuest<f32>(0x104aee8cu, 1.0f);
    detail::writeGuest<f32>(0x104aeee0u, 1.0f);
    detail::writeGuest<f32>(0x104aeeb0u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xffffeeb0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aeea4u, 0.0f);
    detail::writeGuest<f32>(0x104aee64u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104aee68u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aeea8u, 1.0f);
    detail::writeGuest<f32>(0x104aeed8u, 0.0f);
    detail::writeGuest<f32>(0x104aeeccu, 1.0f);
    detail::writeGuest<f32>(0x104aeed4u, 1.0f);
    detail::writeGuest<f32>(0x104aeed0u, 1.0f);
    detail::writeGuest<f32>(0x104aeedcu, 0.5f);
    detail::writeGuest<f32>(0x104aeefcu, 0.5f);
    detail::writeGuest<f32>(0x104aee7cu, 0.5f);
    detail::writeGuest<f32>(0x104aee70u, 1.0f);
    detail::writeGuest<f32>(0x104aef28u, 0.0f);
    detail::writeGuest<f32>(0x104aef24u, 0.0f);
    detail::writeGuest<f32>(0x104aef20u, 0.0f);
    detail::writeGuest<f32>(0x104aef2cu, 0.0f);
    detail::writeGuest<f32>(0x104aee98u, 0.0f);
    detail::writeGuest<f32>(0x104aee94u, 1.0f);
    detail::writeGuest<f32>(0x104aee90u, 0.0f);
    detail::writeGuest<f32>(0x104aee74u, 0.0f);
    detail::writeGuest<f32>(0x104aee78u, 0.0f);
    detail::writeGuest<f32>(0x104aeec8u, 0.0f);
    detail::writeGuest<f32>(0x104aeec4u, 1.0f);
    detail::writeGuest<f32>(0x104aeec0u, 1.0f);
    detail::writeGuest<f32>(0x104aeef8u, 1.0f);
    detail::writeGuest<f32>(0x104aeee8u, 1.0f);
    detail::writeGuest<f32>(0x104aeeecu, 1.0f);
    detail::writeGuest<f32>(0x104aeef4u, 0.0f);
    detail::writeGuest<f32>(0x104aeef0u, 1.0f);
    detail::writeGuest<f32>(0x104aef30u, 3.4028235e+38f);
    u32 val_8 = (0x104b0000u + 0xffffef30u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aee84u, 1.0f);
    detail::writeGuest<f32>(0x104aee80u, 0.0f);
    detail::writeGuest<f32>(0x104aee88u, 0.0f);
    detail::writeGuest<f32>(0x104aeea0u, 0.0f);
    detail::writeGuest<f32>(0x104aeeacu, 1.0f);
    detail::writeGuest<f32>(0x104aef1cu, 0.5f);
    detail::writeGuest<f32>(0x104aef10u, 0.0f);
    detail::writeGuest<f32>(0x104aef14u, 1.0f);
    detail::writeGuest<f32>(0x104aef18u, 1.0f);
    detail::writeGuest<f32>(0x104aef0cu, 1.0f);
    detail::writeGuest<f32>(0x104aef00u, 0.0f);
    detail::writeGuest<f32>(0x104aef08u, 1.0f);
    detail::writeGuest<f32>(0x104aef04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 3.4028235e+38f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104aee70u);
}
BOTW_EXPORT(0x02243d08, &action_helper_02243d08);

ksys::act::ai::ActionBase* action_helper_022447fc(void* param_p0, void* param_p1) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (static_cast<s32>(res_2) == 0) {
        f32 gfval_3 = detail::readGlobal<f32>(0x10549de8u);
        u32 val_4 = (0x10550000u + 0xffff9de8u);
        detail::writeField<f32>(param_p1, 0x0, gfval_3);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<f32>(param_p1, 0x4, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x8);
        detail::writeField<f32>(param_p1, 0x8, fval_6);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
    } else {
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<f32>(param_p1, 0x0, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<f32>(param_p1, 0x4, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_2), 0x48);
        detail::writeField<f32>(param_p1, 0x8, fval_9);
        u32 val_10 = detail::readField<u32>(param_p0, 0x20);
        u8 flag_11 = detail::readField<u8>(detail::globalPtr(val_10), 0x0);
        f32 fmv_12 = fval_9;
        if (!(!((static_cast<s32>(static_cast<u32>(flag_11)) == 0)))) {
            f32 fval_13 = detail::readField<f32>(param_p1, 0x8);
            f32 ps0_14 = detail::readField<f32>(param_p1, 0x0);
            f32 ps1_15 = detail::readField<f32>(param_p1, 0x4);
            f32 fval_16 = (-(fval_13));
            f32 ps0_17 = static_cast<f32>(static_cast<f64>(ps0_14) * static_cast<f64>(-1.0f));
            f32 ps1_18 = static_cast<f32>(static_cast<f64>(ps1_15) * static_cast<f64>(-1.0f));
            detail::writeField<f32>(param_p1, 0x8, fval_16);
            detail::writeField<f32>(param_p1, 0x0, ps0_17);
            detail::writeField<f32>(param_p1, 0x4, ps1_18);
            fmv_12 = fval_16;
        }
        f32 fval_19 = detail::readField<f32>(param_p1, 0x4);
        f32 fval_20 = detail::readField<f32>(param_p1, 0x0);
        f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_19) * static_cast<f64>(fval_19));
        f32 fval_22 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_20), static_cast<f64>(fval_20), static_cast<f64>(fval_21)));
        f32 fval_23 = static_cast<f32>(std::fma(static_cast<f64>(fmv_12), static_cast<f64>(fmv_12),
                                                static_cast<f64>(fval_22)));
        if (!((static_cast<f64>(fval_23) > static_cast<f64>(0.0f)))) {
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
        } else {
            f64 dval_24 = (1.0 / std::sqrt(static_cast<f64>(fval_23)));
            f32 fval_25 = static_cast<f32>(dval_24 * dval_24);
            f32 fval_26 = static_cast<f32>(dval_24 * static_cast<f64>(0.5f));
            f32 fval_27 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_25), static_cast<f64>(fval_23), -(static_cast<f64>(3.0f))));
            f32 fval_28 = static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(fval_26));
            f32 fval_29 = detail::readField<f32>(param_p1, 0x8);
            f32 ps0_30 = detail::readField<f32>(param_p1, 0x0);
            f32 ps1_31 = detail::readField<f32>(param_p1, 0x4);
            f32 fval_32 = static_cast<f32>(static_cast<f64>(fval_29) * static_cast<f64>(fval_28));
            f32 ps0_33 = static_cast<f32>(static_cast<f64>(ps0_30) * static_cast<f64>(fval_28));
            f32 ps1_34 = static_cast<f32>(static_cast<f64>(ps1_31) * static_cast<f64>(fval_28));
            detail::writeField<f32>(param_p1, 0x8, fval_32);
            detail::writeField<f32>(param_p1, 0x0, ps0_33);
            detail::writeField<f32>(param_p1, 0x4, ps1_34);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
        }
    }
}
BOTW_EXPORT(0x022447fc, &action_helper_022447fc);

ksys::act::ai::ActionBase* action_helper_02245824(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104aefa8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xffffefa8u);
    detail::writeGuest<f32>(0x104aef9cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104aefa4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104aef98u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104aefa0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104aefc8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xffffefc8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104aefa5u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104aefe4u, 0.5f);
    detail::writeGuest<f32>(0x104aefb8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xffffefb8u);
    detail::writeGuest<f32>(0x104aeff4u, 1.0f);
    detail::writeGuest<f32>(0x104af01cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104af004u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af018u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104aef84u, 0x0u);
    detail::writeGuest<f32>(0x104aeff8u, 1.0f);
    detail::writeGuest<f32>(0x104af038u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffff038u);
    detail::writeGuest<f32>(0x104af02cu, 1.0f);
    detail::writeGuest<f32>(0x104af030u, 0.0f);
    detail::writeGuest<f32>(0x104af034u, 1.0f);
    detail::writeGuest<f32>(0x104af020u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104af048u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffff048u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104aeffcu, 1.0f);
    detail::writeGuest<f32>(0x104af000u, 1.0f);
    detail::writeGuest<f32>(0x104af058u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff058u);
    detail::writeGuest<f32>(0x104aeff0u, 1.0f);
    detail::writeGuest<f32>(0x104af024u, 0.5f);
    detail::writeGuest<f32>(0x104aefe8u, 1.0f);
    detail::writeGuest<f32>(0x104aefecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af028u, 0.0f);
    detail::writeGuest<f32>(0x104aefe0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af014u, 1.0f);
    detail::writeGuest<f32>(0x104af068u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffff068u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aefdcu, 0.5f);
    detail::writeGuest<f32>(0x104af008u, 1.0f);
    detail::writeGuest<f32>(0x104af010u, 0.0f);
    detail::writeGuest<f32>(0x104af00cu, 0.0f);
    detail::writeGuest<f32>(0x104af084u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104af0b4u, 1.0f);
    detail::writeGuest<f32>(0x104aefd8u, 0.5f);
    detail::writeGuest<f32>(0x104af0a4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af0c8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffff0c8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104af094u, 1.0f);
    detail::writeGuest<f32>(0x104af0c0u, 1.0f);
    detail::writeGuest<u32>(0x104aef90u, 0x0u);
    detail::writeGuest<f32>(0x104af0e0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104aef8cu, 0x0u);
    detail::writeGuest<f32>(0x104af0dcu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104aef88u, 0x0u);
    detail::writeGuest<f32>(0x104af0b0u, 1.0f);
    detail::writeGuest<f32>(0x104af0bcu, 1.0f);
    detail::writeGuest<f32>(0x104af0c4u, 0.5f);
    detail::writeGuest<f32>(0x104af090u, 1.0f);
    detail::writeGuest<f32>(0x104af08cu, 0.0f);
    detail::writeGuest<f32>(0x104af098u, 1.0f);
    detail::writeGuest<f32>(0x104af09cu, 0.0f);
    detail::writeGuest<f32>(0x104af0a0u, 1.0f);
    detail::writeGuest<f32>(0x104af0acu, 1.0f);
    detail::writeGuest<f32>(0x104af0a8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104af078u, 1.0f);
    detail::writeGuest<f32>(0x104af07cu, 1.0f);
    detail::writeGuest<f32>(0x104af080u, 0.0f);
    detail::writeGuest<f32>(0x104af0d8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af0b8u, 0.0f);
    detail::writeGuest<u32>(0x104aef94u, 0x0u);
    detail::writeGuest<f32>(0x104af088u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02245824, &action_helper_02245824);

ksys::act::ai::ActionBase* action_helper_0224632c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104af0f8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffff0f8u);
    detail::writeGuest<f32>(0x104af0ecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104af0f4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104af0e8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104af0f0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af118u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffff118u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104af0f5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af108u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffff108u);
    detail::writeGuest<f32>(0x104af134u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af144u, 1.0f);
    detail::writeGuest<f32>(0x104af16cu, 0.0f);
    detail::writeGuest<f32>(0x104af168u, 1.0f);
    detail::writeGuest<f32>(0x104af154u, 0.5f);
    detail::writeGuest<u32>(0x104af0e4u, 0x0u);
    detail::writeGuest<f32>(0x104af170u, 0.0f);
    detail::writeGuest<f32>(0x104af174u, 0.5f);
    detail::writeGuest<f32>(0x104af198u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffff198u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af148u, 1.0f);
    detail::writeGuest<f32>(0x104af140u, 1.0f);
    detail::writeGuest<f32>(0x104af1a8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffff1a8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af17cu, 1.0f);
    detail::writeGuest<f32>(0x104af180u, 0.0f);
    detail::writeGuest<f32>(0x104af14cu, 1.0f);
    detail::writeGuest<f32>(0x104af150u, 1.0f);
    detail::writeGuest<f32>(0x104af138u, 1.0f);
    detail::writeGuest<f32>(0x104af13cu, 1.0f);
    detail::writeGuest<f32>(0x104af130u, 0.5f);
    detail::writeGuest<f32>(0x104af184u, 1.0f);
    detail::writeGuest<f32>(0x104af12cu, 0.5f);
    detail::writeGuest<f32>(0x104af164u, 1.0f);
    detail::writeGuest<f32>(0x104af158u, 1.0f);
    detail::writeGuest<f32>(0x104af160u, 0.0f);
    detail::writeGuest<f32>(0x104af178u, 0.0f);
    detail::writeGuest<f32>(0x104af15cu, 0.0f);
    detail::writeGuest<f32>(0x104af188u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff188u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104af1b8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffff1b8u);
    detail::writeGuest<f32>(0x104af128u, 0.5f);
    detail::writeGuest<f32>(0x104af204u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af210u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af218u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffff218u);
    detail::writeGuest<f32>(0x104af1f4u, 0.5f);
    detail::writeGuest<f32>(0x104af230u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af1e8u, 1.0f);
    detail::writeGuest<f32>(0x104af1ecu, 0.0f);
    detail::writeGuest<f32>(0x104af1f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104af22cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af228u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104af20cu, 1.0f);
    detail::writeGuest<f32>(0x104af208u, 0.0f);
    detail::writeGuest<f32>(0x104af214u, 0.5f);
    detail::writeGuest<f32>(0x104af1d4u, 0.5f);
    detail::writeGuest<f32>(0x104af1c8u, 1.0f);
    detail::writeGuest<f32>(0x104af1ccu, 1.0f);
    detail::writeGuest<f32>(0x104af1d0u, 0.0f);
    detail::writeGuest<f32>(0x104af200u, 1.0f);
    detail::writeGuest<f32>(0x104af1fcu, 1.0f);
    detail::writeGuest<f32>(0x104af1f8u, 0.0f);
    detail::writeGuest<f32>(0x104af1e4u, 1.0f);
    detail::writeGuest<f32>(0x104af1d8u, 1.0f);
    detail::writeGuest<f32>(0x104af1e0u, 1.0f);
    detail::writeGuest<f32>(0x104af1dcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0224632c, &action_helper_0224632c);

ksys::act::ai::ActionBase* action_helper_02246bd8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104af248u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffff248u);
    detail::writeGuest<f32>(0x104af23cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104af244u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104af238u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104af240u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af268u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffff268u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104af245u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af258u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffff258u);
    detail::writeGuest<f32>(0x104af284u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af294u, 1.0f);
    detail::writeGuest<f32>(0x104af2bcu, 0.0f);
    detail::writeGuest<f32>(0x104af2b8u, 1.0f);
    detail::writeGuest<f32>(0x104af2a4u, 0.5f);
    detail::writeGuest<u32>(0x104af234u, 0x0u);
    detail::writeGuest<f32>(0x104af2c0u, 0.0f);
    detail::writeGuest<f32>(0x104af2c4u, 0.5f);
    detail::writeGuest<f32>(0x104af2e8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffff2e8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af298u, 1.0f);
    detail::writeGuest<f32>(0x104af290u, 1.0f);
    detail::writeGuest<f32>(0x104af2f8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffff2f8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af2ccu, 1.0f);
    detail::writeGuest<f32>(0x104af2d0u, 0.0f);
    detail::writeGuest<f32>(0x104af29cu, 1.0f);
    detail::writeGuest<f32>(0x104af2a0u, 1.0f);
    detail::writeGuest<f32>(0x104af288u, 1.0f);
    detail::writeGuest<f32>(0x104af28cu, 1.0f);
    detail::writeGuest<f32>(0x104af280u, 0.5f);
    detail::writeGuest<f32>(0x104af2d4u, 1.0f);
    detail::writeGuest<f32>(0x104af27cu, 0.5f);
    detail::writeGuest<f32>(0x104af2b4u, 1.0f);
    detail::writeGuest<f32>(0x104af2a8u, 1.0f);
    detail::writeGuest<f32>(0x104af2b0u, 0.0f);
    detail::writeGuest<f32>(0x104af2c8u, 0.0f);
    detail::writeGuest<f32>(0x104af2acu, 0.0f);
    detail::writeGuest<f32>(0x104af2d8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff2d8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104af308u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffff308u);
    detail::writeGuest<f32>(0x104af278u, 0.5f);
    detail::writeGuest<f32>(0x104af354u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af360u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af368u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffff368u);
    detail::writeGuest<f32>(0x104af344u, 0.5f);
    detail::writeGuest<f32>(0x104af380u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af338u, 1.0f);
    detail::writeGuest<f32>(0x104af33cu, 0.0f);
    detail::writeGuest<f32>(0x104af340u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104af37cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af378u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104af35cu, 1.0f);
    detail::writeGuest<f32>(0x104af358u, 0.0f);
    detail::writeGuest<f32>(0x104af364u, 0.5f);
    detail::writeGuest<f32>(0x104af324u, 0.5f);
    detail::writeGuest<f32>(0x104af318u, 1.0f);
    detail::writeGuest<f32>(0x104af31cu, 1.0f);
    detail::writeGuest<f32>(0x104af320u, 0.0f);
    detail::writeGuest<f32>(0x104af350u, 1.0f);
    detail::writeGuest<f32>(0x104af34cu, 1.0f);
    detail::writeGuest<f32>(0x104af348u, 0.0f);
    detail::writeGuest<f32>(0x104af334u, 1.0f);
    detail::writeGuest<f32>(0x104af328u, 1.0f);
    detail::writeGuest<f32>(0x104af330u, 1.0f);
    detail::writeGuest<f32>(0x104af32cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02246bd8, &action_helper_02246bd8);

ksys::act::ai::ActionBase* action_helper_02247c6c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104af398u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffff398u);
    detail::writeGuest<f32>(0x104af38cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104af394u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104af388u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104af390u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af3b8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffff3b8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104af395u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af3a8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffff3a8u);
    detail::writeGuest<f32>(0x104af3d4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af3e4u, 1.0f);
    detail::writeGuest<f32>(0x104af40cu, 0.0f);
    detail::writeGuest<f32>(0x104af408u, 1.0f);
    detail::writeGuest<f32>(0x104af3f4u, 0.5f);
    detail::writeGuest<u32>(0x104af384u, 0x0u);
    detail::writeGuest<f32>(0x104af410u, 0.0f);
    detail::writeGuest<f32>(0x104af414u, 0.5f);
    detail::writeGuest<f32>(0x104af438u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffff438u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af3e8u, 1.0f);
    detail::writeGuest<f32>(0x104af3e0u, 1.0f);
    detail::writeGuest<f32>(0x104af448u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffff448u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af41cu, 1.0f);
    detail::writeGuest<f32>(0x104af420u, 0.0f);
    detail::writeGuest<f32>(0x104af3ecu, 1.0f);
    detail::writeGuest<f32>(0x104af3f0u, 1.0f);
    detail::writeGuest<f32>(0x104af3d8u, 1.0f);
    detail::writeGuest<f32>(0x104af3dcu, 1.0f);
    detail::writeGuest<f32>(0x104af3d0u, 0.5f);
    detail::writeGuest<f32>(0x104af424u, 1.0f);
    detail::writeGuest<f32>(0x104af3ccu, 0.5f);
    detail::writeGuest<f32>(0x104af404u, 1.0f);
    detail::writeGuest<f32>(0x104af3f8u, 1.0f);
    detail::writeGuest<f32>(0x104af400u, 0.0f);
    detail::writeGuest<f32>(0x104af418u, 0.0f);
    detail::writeGuest<f32>(0x104af3fcu, 0.0f);
    detail::writeGuest<f32>(0x104af428u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff428u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104af458u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffff458u);
    detail::writeGuest<f32>(0x104af3c8u, 0.5f);
    detail::writeGuest<f32>(0x104af4a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af4b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af4b8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffff4b8u);
    detail::writeGuest<f32>(0x104af494u, 0.5f);
    detail::writeGuest<f32>(0x104af4d0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af488u, 1.0f);
    detail::writeGuest<f32>(0x104af48cu, 0.0f);
    detail::writeGuest<f32>(0x104af490u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104af4ccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af4c8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104af4acu, 1.0f);
    detail::writeGuest<f32>(0x104af4a8u, 0.0f);
    detail::writeGuest<f32>(0x104af4b4u, 0.5f);
    detail::writeGuest<f32>(0x104af474u, 0.5f);
    detail::writeGuest<f32>(0x104af468u, 1.0f);
    detail::writeGuest<f32>(0x104af46cu, 1.0f);
    detail::writeGuest<f32>(0x104af470u, 0.0f);
    detail::writeGuest<f32>(0x104af4a0u, 1.0f);
    detail::writeGuest<f32>(0x104af49cu, 1.0f);
    detail::writeGuest<f32>(0x104af498u, 0.0f);
    detail::writeGuest<f32>(0x104af484u, 1.0f);
    detail::writeGuest<f32>(0x104af478u, 1.0f);
    detail::writeGuest<f32>(0x104af480u, 1.0f);
    detail::writeGuest<f32>(0x104af47cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02247c6c, &action_helper_02247c6c);

ksys::act::ai::ActionBase* action_helper_022494e0() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02247c4cu);
}
BOTW_EXPORT(0x022494e0, &action_helper_022494e0);

ksys::act::ai::ActionBase* action_helper_02249c30(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104af4fcu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffff4fcu);
    detail::writeGuest<f32>(0x104af4f0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104af4f8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104af4ecu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104af4f4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af51cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffff51cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104af4f9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af50cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffff50cu);
    detail::writeGuest<f32>(0x104af538u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af548u, 1.0f);
    detail::writeGuest<f32>(0x104af570u, 0.0f);
    detail::writeGuest<f32>(0x104af56cu, 1.0f);
    detail::writeGuest<f32>(0x104af558u, 0.5f);
    detail::writeGuest<u32>(0x104af4e8u, 0x0u);
    detail::writeGuest<f32>(0x104af574u, 0.0f);
    detail::writeGuest<f32>(0x104af578u, 0.5f);
    detail::writeGuest<f32>(0x104af59cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffff59cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af54cu, 1.0f);
    detail::writeGuest<f32>(0x104af544u, 1.0f);
    detail::writeGuest<f32>(0x104af5acu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffff5acu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af580u, 1.0f);
    detail::writeGuest<f32>(0x104af584u, 0.0f);
    detail::writeGuest<f32>(0x104af550u, 1.0f);
    detail::writeGuest<f32>(0x104af554u, 1.0f);
    detail::writeGuest<f32>(0x104af53cu, 1.0f);
    detail::writeGuest<f32>(0x104af540u, 1.0f);
    detail::writeGuest<f32>(0x104af534u, 0.5f);
    detail::writeGuest<f32>(0x104af588u, 1.0f);
    detail::writeGuest<f32>(0x104af530u, 0.5f);
    detail::writeGuest<f32>(0x104af568u, 1.0f);
    detail::writeGuest<f32>(0x104af55cu, 1.0f);
    detail::writeGuest<f32>(0x104af564u, 0.0f);
    detail::writeGuest<f32>(0x104af57cu, 0.0f);
    detail::writeGuest<f32>(0x104af560u, 0.0f);
    detail::writeGuest<f32>(0x104af58cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff58cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104af5bcu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffff5bcu);
    detail::writeGuest<f32>(0x104af52cu, 0.5f);
    detail::writeGuest<f32>(0x104af608u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af614u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af61cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffff61cu);
    detail::writeGuest<f32>(0x104af5f8u, 0.5f);
    detail::writeGuest<f32>(0x104af634u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af5ecu, 1.0f);
    detail::writeGuest<f32>(0x104af5f0u, 0.0f);
    detail::writeGuest<f32>(0x104af5f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104af630u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104af62cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104af610u, 1.0f);
    detail::writeGuest<f32>(0x104af60cu, 0.0f);
    detail::writeGuest<f32>(0x104af618u, 0.5f);
    detail::writeGuest<f32>(0x104af5d8u, 0.5f);
    detail::writeGuest<f32>(0x104af5ccu, 1.0f);
    detail::writeGuest<f32>(0x104af5d0u, 1.0f);
    detail::writeGuest<f32>(0x104af5d4u, 0.0f);
    detail::writeGuest<f32>(0x104af604u, 1.0f);
    detail::writeGuest<f32>(0x104af600u, 1.0f);
    detail::writeGuest<f32>(0x104af5fcu, 0.0f);
    detail::writeGuest<f32>(0x104af5e8u, 1.0f);
    detail::writeGuest<f32>(0x104af5dcu, 1.0f);
    detail::writeGuest<f32>(0x104af5e4u, 1.0f);
    detail::writeGuest<f32>(0x104af5e0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02249c30, &action_helper_02249c30);

ksys::act::ai::ActionBase* action_helper_0224ae74(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_p1;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = (0x10480000u + 0x67bcu);
    u32 val_3 = detail::readField<u32>(param_p0, 0x0);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_4 = (0x10060000u + 0xc48u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x104867b8u, val_4);
    }
    if (static_cast<s32>(val_3) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1057f3c4u);
    } else {
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0xe8);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0xc);
        u32 res_7 =
            botw::abi::call<u32>(val_6, val_3, 0x104867b8u, param_u2, param_u3, param_u4, val_2);
        if (static_cast<s32>(res_7) == 0) {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x1057f3c4u);
        } else {
            if (static_cast<s32>(val_3) == 0) {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1057f3c4u);
            } else {
                u32 val_8 = (val_3 + 0xbf0u);
                u32 res_9 =
                    botw::abi::call<u32>(0x031271f0u, val_8, detail::addOffset(param_p0, 0x24));
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_9);
            }
        }
    }
}
BOTW_EXPORT(0x0224ae74, &action_helper_0224ae74);

ksys::act::ai::ActionBase* action_helper_0224af34(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104af65cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffff65cu);
    detail::writeGuest<f32>(0x104af640u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104af658u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104af63cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104af644u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af67cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffff67cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104af659u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104af698u, 0.5f);
    detail::writeGuest<f32>(0x104af66cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffff66cu);
    detail::writeGuest<f32>(0x104af6a8u, 1.0f);
    detail::writeGuest<f32>(0x104af6d0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104af6b8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af6ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104af638u, 0x0u);
    detail::writeGuest<f32>(0x104af6acu, 1.0f);
    detail::writeGuest<f32>(0x104af6ecu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffff6ecu);
    detail::writeGuest<f32>(0x104af6e0u, 1.0f);
    detail::writeGuest<f32>(0x104af6e4u, 0.0f);
    detail::writeGuest<f32>(0x104af6e8u, 1.0f);
    detail::writeGuest<f32>(0x104af6d4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104af6fcu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffff6fcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104af6b0u, 1.0f);
    detail::writeGuest<f32>(0x104af6b4u, 1.0f);
    detail::writeGuest<f32>(0x104af70cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff70cu);
    detail::writeGuest<f32>(0x104af6a4u, 1.0f);
    detail::writeGuest<f32>(0x104af6d8u, 0.5f);
    detail::writeGuest<f32>(0x104af69cu, 1.0f);
    detail::writeGuest<f32>(0x104af6a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af6dcu, 0.0f);
    detail::writeGuest<f32>(0x104af694u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af6c8u, 1.0f);
    detail::writeGuest<f32>(0x104af71cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffff71cu);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af690u, 0.5f);
    detail::writeGuest<f32>(0x104af6bcu, 1.0f);
    detail::writeGuest<f32>(0x104af6c4u, 0.0f);
    detail::writeGuest<f32>(0x104af6c0u, 0.0f);
    detail::writeGuest<f32>(0x104af738u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104af768u, 1.0f);
    detail::writeGuest<f32>(0x104af68cu, 0.5f);
    detail::writeGuest<f32>(0x104af758u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af77cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffff77cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104af748u, 1.0f);
    detail::writeGuest<f32>(0x104af774u, 1.0f);
    detail::writeGuest<u32>(0x104af650u, 0x0u);
    detail::writeGuest<f32>(0x104af794u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104af64cu, 0x0u);
    detail::writeGuest<f32>(0x104af790u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104af648u, 0x0u);
    detail::writeGuest<f32>(0x104af764u, 1.0f);
    detail::writeGuest<f32>(0x104af770u, 1.0f);
    detail::writeGuest<f32>(0x104af778u, 0.5f);
    detail::writeGuest<f32>(0x104af744u, 1.0f);
    detail::writeGuest<f32>(0x104af740u, 0.0f);
    detail::writeGuest<f32>(0x104af74cu, 1.0f);
    detail::writeGuest<f32>(0x104af750u, 0.0f);
    detail::writeGuest<f32>(0x104af754u, 1.0f);
    detail::writeGuest<f32>(0x104af760u, 1.0f);
    detail::writeGuest<f32>(0x104af75cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104af72cu, 1.0f);
    detail::writeGuest<f32>(0x104af730u, 1.0f);
    detail::writeGuest<f32>(0x104af734u, 0.0f);
    detail::writeGuest<f32>(0x104af78cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af76cu, 0.0f);
    detail::writeGuest<u32>(0x104af654u, 0x0u);
    detail::writeGuest<f32>(0x104af73cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x0224af34, &action_helper_0224af34);

ksys::act::ai::ActionBase* action_helper_0224d498(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104af7e0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffff7e0u);
    detail::writeGuest<f32>(0x104af7d4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104af7dcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104af7d0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104af7d8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af800u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffff800u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104af7ddu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104af81cu, 0.5f);
    detail::writeGuest<f32>(0x104af7f0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffff7f0u);
    detail::writeGuest<f32>(0x104af82cu, 1.0f);
    detail::writeGuest<f32>(0x104af854u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104af83cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af850u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104af7bcu, 0x0u);
    detail::writeGuest<f32>(0x104af830u, 1.0f);
    detail::writeGuest<f32>(0x104af870u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffff870u);
    detail::writeGuest<f32>(0x104af864u, 1.0f);
    detail::writeGuest<f32>(0x104af868u, 0.0f);
    detail::writeGuest<f32>(0x104af86cu, 1.0f);
    detail::writeGuest<f32>(0x104af858u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104af880u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffff880u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104af834u, 1.0f);
    detail::writeGuest<f32>(0x104af838u, 1.0f);
    detail::writeGuest<f32>(0x104af890u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff890u);
    detail::writeGuest<f32>(0x104af828u, 1.0f);
    detail::writeGuest<f32>(0x104af85cu, 0.5f);
    detail::writeGuest<f32>(0x104af820u, 1.0f);
    detail::writeGuest<f32>(0x104af824u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af860u, 0.0f);
    detail::writeGuest<f32>(0x104af818u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af84cu, 1.0f);
    detail::writeGuest<f32>(0x104af8a0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffff8a0u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af814u, 0.5f);
    detail::writeGuest<f32>(0x104af840u, 1.0f);
    detail::writeGuest<f32>(0x104af848u, 0.0f);
    detail::writeGuest<f32>(0x104af844u, 0.0f);
    detail::writeGuest<f32>(0x104af8bcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104af8ecu, 1.0f);
    detail::writeGuest<f32>(0x104af810u, 0.5f);
    detail::writeGuest<f32>(0x104af8dcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af900u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffff900u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104af8ccu, 1.0f);
    detail::writeGuest<f32>(0x104af8f8u, 1.0f);
    detail::writeGuest<u32>(0x104af7c8u, 0x0u);
    detail::writeGuest<f32>(0x104af918u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104af7c4u, 0x0u);
    detail::writeGuest<f32>(0x104af914u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104af7c0u, 0x0u);
    detail::writeGuest<f32>(0x104af8e8u, 1.0f);
    detail::writeGuest<f32>(0x104af8f4u, 1.0f);
    detail::writeGuest<f32>(0x104af8fcu, 0.5f);
    detail::writeGuest<f32>(0x104af8c8u, 1.0f);
    detail::writeGuest<f32>(0x104af8c4u, 0.0f);
    detail::writeGuest<f32>(0x104af8d0u, 1.0f);
    detail::writeGuest<f32>(0x104af8d4u, 0.0f);
    detail::writeGuest<f32>(0x104af8d8u, 1.0f);
    detail::writeGuest<f32>(0x104af8e4u, 1.0f);
    detail::writeGuest<f32>(0x104af8e0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104af8b0u, 1.0f);
    detail::writeGuest<f32>(0x104af8b4u, 1.0f);
    detail::writeGuest<f32>(0x104af8b8u, 0.0f);
    detail::writeGuest<f32>(0x104af910u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af8f0u, 0.0f);
    detail::writeGuest<u32>(0x104af7ccu, 0x0u);
    detail::writeGuest<f32>(0x104af8c0u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x0224d498, &action_helper_0224d498);

ksys::act::ai::ActionBase* action_helper_0224eecc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104af960u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffff960u);
    detail::writeGuest<f32>(0x104af954u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104af95cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104af950u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104af958u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af980u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffff980u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104af95du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104af970u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffff970u);
    detail::writeGuest<f32>(0x104af99cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104af9acu, 1.0f);
    detail::writeGuest<f32>(0x104af9d4u, 0.0f);
    detail::writeGuest<f32>(0x104af9d0u, 1.0f);
    detail::writeGuest<f32>(0x104af9bcu, 0.5f);
    detail::writeGuest<u32>(0x104af94cu, 0x0u);
    detail::writeGuest<f32>(0x104af9d8u, 0.0f);
    detail::writeGuest<f32>(0x104af9dcu, 0.5f);
    detail::writeGuest<f32>(0x104afa00u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffffa00u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af9b0u, 1.0f);
    detail::writeGuest<f32>(0x104af9a8u, 1.0f);
    detail::writeGuest<f32>(0x104afa10u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffffa10u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104af9e4u, 1.0f);
    detail::writeGuest<f32>(0x104af9e8u, 0.0f);
    detail::writeGuest<f32>(0x104af9b4u, 1.0f);
    detail::writeGuest<f32>(0x104af9b8u, 1.0f);
    detail::writeGuest<f32>(0x104af9a0u, 1.0f);
    detail::writeGuest<f32>(0x104af9a4u, 1.0f);
    detail::writeGuest<f32>(0x104af998u, 0.5f);
    detail::writeGuest<f32>(0x104af9ecu, 1.0f);
    detail::writeGuest<f32>(0x104af994u, 0.5f);
    detail::writeGuest<f32>(0x104af9ccu, 1.0f);
    detail::writeGuest<f32>(0x104af9c0u, 1.0f);
    detail::writeGuest<f32>(0x104af9c8u, 0.0f);
    detail::writeGuest<f32>(0x104af9e0u, 0.0f);
    detail::writeGuest<f32>(0x104af9c4u, 0.0f);
    detail::writeGuest<f32>(0x104af9f0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffff9f0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104afa20u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffffa20u);
    detail::writeGuest<f32>(0x104af990u, 0.5f);
    detail::writeGuest<f32>(0x104afa6cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afa78u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afa80u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffffa80u);
    detail::writeGuest<f32>(0x104afa5cu, 0.5f);
    detail::writeGuest<f32>(0x104afa98u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afa50u, 1.0f);
    detail::writeGuest<f32>(0x104afa54u, 0.0f);
    detail::writeGuest<f32>(0x104afa58u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104afa94u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afa90u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104afa74u, 1.0f);
    detail::writeGuest<f32>(0x104afa70u, 0.0f);
    detail::writeGuest<f32>(0x104afa7cu, 0.5f);
    detail::writeGuest<f32>(0x104afa3cu, 0.5f);
    detail::writeGuest<f32>(0x104afa30u, 1.0f);
    detail::writeGuest<f32>(0x104afa34u, 1.0f);
    detail::writeGuest<f32>(0x104afa38u, 0.0f);
    detail::writeGuest<f32>(0x104afa68u, 1.0f);
    detail::writeGuest<f32>(0x104afa64u, 1.0f);
    detail::writeGuest<f32>(0x104afa60u, 0.0f);
    detail::writeGuest<f32>(0x104afa4cu, 1.0f);
    detail::writeGuest<f32>(0x104afa40u, 1.0f);
    detail::writeGuest<f32>(0x104afa48u, 1.0f);
    detail::writeGuest<f32>(0x104afa44u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0224eecc, &action_helper_0224eecc);

ksys::act::ai::ActionBase* action_helper_0224f668(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104afab0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffffab0u);
    detail::writeGuest<f32>(0x104afaa4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104afaacu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104afaa0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104afaa8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afad0u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffffad0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104afaadu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104afac0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffffac0u);
    detail::writeGuest<f32>(0x104afaecu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afafcu, 1.0f);
    detail::writeGuest<f32>(0x104afb24u, 0.0f);
    detail::writeGuest<f32>(0x104afb20u, 1.0f);
    detail::writeGuest<f32>(0x104afb0cu, 0.5f);
    detail::writeGuest<u32>(0x104afa9cu, 0x0u);
    detail::writeGuest<f32>(0x104afb28u, 0.0f);
    detail::writeGuest<f32>(0x104afb2cu, 0.5f);
    detail::writeGuest<f32>(0x104afb50u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffffb50u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afb00u, 1.0f);
    detail::writeGuest<f32>(0x104afaf8u, 1.0f);
    detail::writeGuest<f32>(0x104afb60u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffffb60u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afb34u, 1.0f);
    detail::writeGuest<f32>(0x104afb38u, 0.0f);
    detail::writeGuest<f32>(0x104afb04u, 1.0f);
    detail::writeGuest<f32>(0x104afb08u, 1.0f);
    detail::writeGuest<f32>(0x104afaf0u, 1.0f);
    detail::writeGuest<f32>(0x104afaf4u, 1.0f);
    detail::writeGuest<f32>(0x104afae8u, 0.5f);
    detail::writeGuest<f32>(0x104afb3cu, 1.0f);
    detail::writeGuest<f32>(0x104afae4u, 0.5f);
    detail::writeGuest<f32>(0x104afb1cu, 1.0f);
    detail::writeGuest<f32>(0x104afb10u, 1.0f);
    detail::writeGuest<f32>(0x104afb18u, 0.0f);
    detail::writeGuest<f32>(0x104afb30u, 0.0f);
    detail::writeGuest<f32>(0x104afb14u, 0.0f);
    detail::writeGuest<f32>(0x104afb40u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffffb40u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104afb70u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffffb70u);
    detail::writeGuest<f32>(0x104afae0u, 0.5f);
    detail::writeGuest<f32>(0x104afbbcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afbc8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afbd0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffffbd0u);
    detail::writeGuest<f32>(0x104afbacu, 0.5f);
    detail::writeGuest<f32>(0x104afbe8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afba0u, 1.0f);
    detail::writeGuest<f32>(0x104afba4u, 0.0f);
    detail::writeGuest<f32>(0x104afba8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104afbe4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afbe0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104afbc4u, 1.0f);
    detail::writeGuest<f32>(0x104afbc0u, 0.0f);
    detail::writeGuest<f32>(0x104afbccu, 0.5f);
    detail::writeGuest<f32>(0x104afb8cu, 0.5f);
    detail::writeGuest<f32>(0x104afb80u, 1.0f);
    detail::writeGuest<f32>(0x104afb84u, 1.0f);
    detail::writeGuest<f32>(0x104afb88u, 0.0f);
    detail::writeGuest<f32>(0x104afbb8u, 1.0f);
    detail::writeGuest<f32>(0x104afbb4u, 1.0f);
    detail::writeGuest<f32>(0x104afbb0u, 0.0f);
    detail::writeGuest<f32>(0x104afb9cu, 1.0f);
    detail::writeGuest<f32>(0x104afb90u, 1.0f);
    detail::writeGuest<f32>(0x104afb98u, 1.0f);
    detail::writeGuest<f32>(0x104afb94u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0224f668, &action_helper_0224f668);

ksys::act::ai::ActionBase* action_helper_0224fd4c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104afc00u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffffc00u);
    detail::writeGuest<f32>(0x104afbf4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104afbfcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104afbf0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104afbf8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afc20u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffffc20u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104afbfdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104afc10u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffffc10u);
    detail::writeGuest<f32>(0x104afc3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afc4cu, 1.0f);
    detail::writeGuest<f32>(0x104afc74u, 0.0f);
    detail::writeGuest<f32>(0x104afc70u, 1.0f);
    detail::writeGuest<f32>(0x104afc5cu, 0.5f);
    detail::writeGuest<u32>(0x104afbecu, 0x0u);
    detail::writeGuest<f32>(0x104afc78u, 0.0f);
    detail::writeGuest<f32>(0x104afc7cu, 0.5f);
    detail::writeGuest<f32>(0x104afca0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffffca0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afc50u, 1.0f);
    detail::writeGuest<f32>(0x104afc48u, 1.0f);
    detail::writeGuest<f32>(0x104afcb0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffffcb0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afc84u, 1.0f);
    detail::writeGuest<f32>(0x104afc88u, 0.0f);
    detail::writeGuest<f32>(0x104afc54u, 1.0f);
    detail::writeGuest<f32>(0x104afc58u, 1.0f);
    detail::writeGuest<f32>(0x104afc40u, 1.0f);
    detail::writeGuest<f32>(0x104afc44u, 1.0f);
    detail::writeGuest<f32>(0x104afc38u, 0.5f);
    detail::writeGuest<f32>(0x104afc8cu, 1.0f);
    detail::writeGuest<f32>(0x104afc34u, 0.5f);
    detail::writeGuest<f32>(0x104afc6cu, 1.0f);
    detail::writeGuest<f32>(0x104afc60u, 1.0f);
    detail::writeGuest<f32>(0x104afc68u, 0.0f);
    detail::writeGuest<f32>(0x104afc80u, 0.0f);
    detail::writeGuest<f32>(0x104afc64u, 0.0f);
    detail::writeGuest<f32>(0x104afc90u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffffc90u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104afcc0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffffcc0u);
    detail::writeGuest<f32>(0x104afc30u, 0.5f);
    detail::writeGuest<f32>(0x104afd0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afd18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afd20u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffffd20u);
    detail::writeGuest<f32>(0x104afcfcu, 0.5f);
    detail::writeGuest<f32>(0x104afd38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afcf0u, 1.0f);
    detail::writeGuest<f32>(0x104afcf4u, 0.0f);
    detail::writeGuest<f32>(0x104afcf8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104afd34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afd30u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104afd14u, 1.0f);
    detail::writeGuest<f32>(0x104afd10u, 0.0f);
    detail::writeGuest<f32>(0x104afd1cu, 0.5f);
    detail::writeGuest<f32>(0x104afcdcu, 0.5f);
    detail::writeGuest<f32>(0x104afcd0u, 1.0f);
    detail::writeGuest<f32>(0x104afcd4u, 1.0f);
    detail::writeGuest<f32>(0x104afcd8u, 0.0f);
    detail::writeGuest<f32>(0x104afd08u, 1.0f);
    detail::writeGuest<f32>(0x104afd04u, 1.0f);
    detail::writeGuest<f32>(0x104afd00u, 0.0f);
    detail::writeGuest<f32>(0x104afcecu, 1.0f);
    detail::writeGuest<f32>(0x104afce0u, 1.0f);
    detail::writeGuest<f32>(0x104afce8u, 1.0f);
    detail::writeGuest<f32>(0x104afce4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0224fd4c, &action_helper_0224fd4c);

ksys::act::ai::ActionBase* action_helper_022511f4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104afd50u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffffd50u);
    detail::writeGuest<f32>(0x104afd44u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104afd4cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104afd40u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104afd48u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afd70u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffffd70u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104afd4du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104afd60u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffffd60u);
    detail::writeGuest<f32>(0x104afd8cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afd9cu, 1.0f);
    detail::writeGuest<f32>(0x104afdc4u, 0.0f);
    detail::writeGuest<f32>(0x104afdc0u, 1.0f);
    detail::writeGuest<f32>(0x104afdacu, 0.5f);
    detail::writeGuest<u32>(0x104afd3cu, 0x0u);
    detail::writeGuest<f32>(0x104afdc8u, 0.0f);
    detail::writeGuest<f32>(0x104afdccu, 0.5f);
    detail::writeGuest<f32>(0x104afdf0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xfffffdf0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afda0u, 1.0f);
    detail::writeGuest<f32>(0x104afd98u, 1.0f);
    detail::writeGuest<f32>(0x104afe00u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xfffffe00u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afdd4u, 1.0f);
    detail::writeGuest<f32>(0x104afdd8u, 0.0f);
    detail::writeGuest<f32>(0x104afda4u, 1.0f);
    detail::writeGuest<f32>(0x104afda8u, 1.0f);
    detail::writeGuest<f32>(0x104afd90u, 1.0f);
    detail::writeGuest<f32>(0x104afd94u, 1.0f);
    detail::writeGuest<f32>(0x104afd88u, 0.5f);
    detail::writeGuest<f32>(0x104afddcu, 1.0f);
    detail::writeGuest<f32>(0x104afd84u, 0.5f);
    detail::writeGuest<f32>(0x104afdbcu, 1.0f);
    detail::writeGuest<f32>(0x104afdb0u, 1.0f);
    detail::writeGuest<f32>(0x104afdb8u, 0.0f);
    detail::writeGuest<f32>(0x104afdd0u, 0.0f);
    detail::writeGuest<f32>(0x104afdb4u, 0.0f);
    detail::writeGuest<f32>(0x104afde0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xfffffde0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104afe10u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xfffffe10u);
    detail::writeGuest<f32>(0x104afd80u, 0.5f);
    detail::writeGuest<f32>(0x104afe5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afe68u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afe70u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xfffffe70u);
    detail::writeGuest<f32>(0x104afe4cu, 0.5f);
    detail::writeGuest<f32>(0x104afe88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afe40u, 1.0f);
    detail::writeGuest<f32>(0x104afe44u, 0.0f);
    detail::writeGuest<f32>(0x104afe48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104afe84u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104afe80u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104afe64u, 1.0f);
    detail::writeGuest<f32>(0x104afe60u, 0.0f);
    detail::writeGuest<f32>(0x104afe6cu, 0.5f);
    detail::writeGuest<f32>(0x104afe2cu, 0.5f);
    detail::writeGuest<f32>(0x104afe20u, 1.0f);
    detail::writeGuest<f32>(0x104afe24u, 1.0f);
    detail::writeGuest<f32>(0x104afe28u, 0.0f);
    detail::writeGuest<f32>(0x104afe58u, 1.0f);
    detail::writeGuest<f32>(0x104afe54u, 1.0f);
    detail::writeGuest<f32>(0x104afe50u, 0.0f);
    detail::writeGuest<f32>(0x104afe3cu, 1.0f);
    detail::writeGuest<f32>(0x104afe30u, 1.0f);
    detail::writeGuest<f32>(0x104afe38u, 1.0f);
    detail::writeGuest<f32>(0x104afe34u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022511f4, &action_helper_022511f4);

ksys::act::ai::ActionBase* action_helper_02251e44(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104afea0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0xfffffea0u);
    detail::writeGuest<f32>(0x104afe94u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104afe9cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104afe90u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104afe98u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afec0u, 0.5f);
    u32 val_2 = (0x104b0000u + 0xfffffec0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104afe9du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104afeb0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xfffffeb0u);
    detail::writeGuest<f32>(0x104afedcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104afeecu, 1.0f);
    detail::writeGuest<f32>(0x104aff14u, 0.0f);
    detail::writeGuest<f32>(0x104aff10u, 1.0f);
    detail::writeGuest<f32>(0x104afefcu, 0.5f);
    detail::writeGuest<u32>(0x104afe8cu, 0x0u);
    detail::writeGuest<f32>(0x104aff18u, 0.0f);
    detail::writeGuest<f32>(0x104aff1cu, 0.5f);
    detail::writeGuest<f32>(0x104aff40u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xffffff40u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104afef0u, 1.0f);
    detail::writeGuest<f32>(0x104afee8u, 1.0f);
    detail::writeGuest<f32>(0x104aff50u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xffffff50u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104aff24u, 1.0f);
    detail::writeGuest<f32>(0x104aff28u, 0.0f);
    detail::writeGuest<f32>(0x104afef4u, 1.0f);
    detail::writeGuest<f32>(0x104afef8u, 1.0f);
    detail::writeGuest<f32>(0x104afee0u, 1.0f);
    detail::writeGuest<f32>(0x104afee4u, 1.0f);
    detail::writeGuest<f32>(0x104afed8u, 0.5f);
    detail::writeGuest<f32>(0x104aff2cu, 1.0f);
    detail::writeGuest<f32>(0x104afed4u, 0.5f);
    detail::writeGuest<f32>(0x104aff0cu, 1.0f);
    detail::writeGuest<f32>(0x104aff00u, 1.0f);
    detail::writeGuest<f32>(0x104aff08u, 0.0f);
    detail::writeGuest<f32>(0x104aff20u, 0.0f);
    detail::writeGuest<f32>(0x104aff04u, 0.0f);
    detail::writeGuest<f32>(0x104aff30u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xffffff30u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104aff60u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xffffff60u);
    detail::writeGuest<f32>(0x104afed0u, 0.5f);
    detail::writeGuest<f32>(0x104affacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104affb8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104affc0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xffffffc0u);
    detail::writeGuest<f32>(0x104aff9cu, 0.5f);
    detail::writeGuest<f32>(0x104affd8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104aff90u, 1.0f);
    detail::writeGuest<f32>(0x104aff94u, 0.0f);
    detail::writeGuest<f32>(0x104aff98u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104affd4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104affd0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104affb4u, 1.0f);
    detail::writeGuest<f32>(0x104affb0u, 0.0f);
    detail::writeGuest<f32>(0x104affbcu, 0.5f);
    detail::writeGuest<f32>(0x104aff7cu, 0.5f);
    detail::writeGuest<f32>(0x104aff70u, 1.0f);
    detail::writeGuest<f32>(0x104aff74u, 1.0f);
    detail::writeGuest<f32>(0x104aff78u, 0.0f);
    detail::writeGuest<f32>(0x104affa8u, 1.0f);
    detail::writeGuest<f32>(0x104affa4u, 1.0f);
    detail::writeGuest<f32>(0x104affa0u, 0.0f);
    detail::writeGuest<f32>(0x104aff8cu, 1.0f);
    detail::writeGuest<f32>(0x104aff80u, 1.0f);
    detail::writeGuest<f32>(0x104aff88u, 1.0f);
    detail::writeGuest<f32>(0x104aff84u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02251e44, &action_helper_02251e44);

ksys::act::ai::ActionBase* action_helper_02252d20(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b0020u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x20u);
    detail::writeGuest<f32>(0x104b0014u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b001cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b0010u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b0018u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b0040u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x40u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b001du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b0030u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x30u);
    detail::writeGuest<f32>(0x104b005cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b006cu, 1.0f);
    detail::writeGuest<f32>(0x104b0094u, 0.0f);
    detail::writeGuest<f32>(0x104b0090u, 1.0f);
    detail::writeGuest<f32>(0x104b007cu, 0.5f);
    detail::writeGuest<u32>(0x104b000cu, 0x0u);
    detail::writeGuest<f32>(0x104b0098u, 0.0f);
    detail::writeGuest<f32>(0x104b009cu, 0.5f);
    detail::writeGuest<f32>(0x104b00c0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xc0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0070u, 1.0f);
    detail::writeGuest<f32>(0x104b0068u, 1.0f);
    detail::writeGuest<f32>(0x104b00d0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0xd0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b00a4u, 1.0f);
    detail::writeGuest<f32>(0x104b00a8u, 0.0f);
    detail::writeGuest<f32>(0x104b0074u, 1.0f);
    detail::writeGuest<f32>(0x104b0078u, 1.0f);
    detail::writeGuest<f32>(0x104b0060u, 1.0f);
    detail::writeGuest<f32>(0x104b0064u, 1.0f);
    detail::writeGuest<f32>(0x104b0058u, 0.5f);
    detail::writeGuest<f32>(0x104b00acu, 1.0f);
    detail::writeGuest<f32>(0x104b0054u, 0.5f);
    detail::writeGuest<f32>(0x104b008cu, 1.0f);
    detail::writeGuest<f32>(0x104b0080u, 1.0f);
    detail::writeGuest<f32>(0x104b0088u, 0.0f);
    detail::writeGuest<f32>(0x104b00a0u, 0.0f);
    detail::writeGuest<f32>(0x104b0084u, 0.0f);
    detail::writeGuest<f32>(0x104b00b0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xb0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b00e0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0xe0u);
    detail::writeGuest<f32>(0x104b0050u, 0.5f);
    detail::writeGuest<f32>(0x104b012cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0138u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b0140u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x140u);
    detail::writeGuest<f32>(0x104b011cu, 0.5f);
    detail::writeGuest<f32>(0x104b0158u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0110u, 1.0f);
    detail::writeGuest<f32>(0x104b0114u, 0.0f);
    detail::writeGuest<f32>(0x104b0118u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b0154u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0150u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b0134u, 1.0f);
    detail::writeGuest<f32>(0x104b0130u, 0.0f);
    detail::writeGuest<f32>(0x104b013cu, 0.5f);
    detail::writeGuest<f32>(0x104b00fcu, 0.5f);
    detail::writeGuest<f32>(0x104b00f0u, 1.0f);
    detail::writeGuest<f32>(0x104b00f4u, 1.0f);
    detail::writeGuest<f32>(0x104b00f8u, 0.0f);
    detail::writeGuest<f32>(0x104b0128u, 1.0f);
    detail::writeGuest<f32>(0x104b0124u, 1.0f);
    detail::writeGuest<f32>(0x104b0120u, 0.0f);
    detail::writeGuest<f32>(0x104b010cu, 1.0f);
    detail::writeGuest<f32>(0x104b0100u, 1.0f);
    detail::writeGuest<f32>(0x104b0108u, 1.0f);
    detail::writeGuest<f32>(0x104b0104u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02252d20, &action_helper_02252d20);

ksys::act::ai::ActionBase* action_helper_02253d20(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b02acu, 0x0u);
    detail::writeGuest<f32>(0x104b02e4u, 0.5f);
    detail::writeGuest<f32>(0x104b02ecu, 0.5f);
    u32 val_1 = (0x104b0000u + 0x2ecu);
    detail::writeGuest<f32>(0x104b02e0u, 0.5f);
    detail::writeGuest<f32>(0x104b02b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0320u, 0.0f);
    detail::writeGuest<f32>(0x104b031cu, 1.0f);
    detail::writeGuest<f32>(0x104b0324u, 0.0f);
    detail::writeGuest<f32>(0x104b02d8u, 0.5f);
    detail::writeGuest<f32>(0x104b02dcu, 0.5f);
    detail::writeGuest<f32>(0x104b02e8u, 1.0f);
    detail::writeGuest<f32>(0x104b02d4u, 0.0f);
    detail::writeGuest<f32>(0x104b02ccu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b02c4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b02d0u, 0.0f);
    detail::writeGuest<f32>(0x104b0318u, 0.5f);
    detail::writeGuest<f32>(0x104b02b0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b02bcu, 0.0f);
    detail::writeGuest<f32>(0x104b0314u, 1.0f);
    detail::writeGuest<f32>(0x104b0310u, 1.0f);
    detail::writeGuest<f32>(0x104b02c0u, 0.0f);
    detail::writeGuest<f32>(0x104b0308u, 1.0f);
    detail::writeGuest<f32>(0x104b032cu, 1.0f);
    u32 val_2 = (0x104b0000u + 0x32cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b02c8u, 1.0f);
    detail::writeGuest<u32>(0x104b02b8u, 0x8004efu);
    detail::writeGuest<f32>(0x104b02fcu, 1.0f);
    detail::writeGuest<f32>(0x104b033cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x33cu);
    detail::writeGuest<f32>(0x104b030cu, 1.0f);
    detail::writeGuest<f32>(0x104b0304u, 1.0f);
    detail::writeGuest<f32>(0x104b0300u, 1.0f);
    detail::writeGuest<f32>(0x104b0328u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b03b0u, 0.0f);
    detail::writeGuest<f32>(0x104b03acu, 1.0f);
    detail::writeGuest<f32>(0x104b0368u, 1.0f);
    detail::writeGuest<f32>(0x104b0364u, 1.0f);
    detail::writeGuest<f32>(0x104b0360u, 0.0f);
    detail::writeGuest<f32>(0x104b0398u, 0.5f);
    detail::writeGuest<f32>(0x104b035cu, 0.0f);
    detail::writeGuest<f32>(0x104b0378u, 0.5f);
    detail::writeGuest<f32>(0x104b034cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x34cu);
    detail::writeGuest<f32>(0x104b039cu, 1.0f);
    u32 val_5 = (0x104b0000u + 0x39cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b036cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b038cu, 1.0f);
    detail::writeGuest<f32>(0x104b0390u, 1.0f);
    detail::writeGuest<f32>(0x104b0394u, 0.0f);
    detail::writeGuest<f32>(0x104b03bcu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3bcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b0370u, 0.0f);
    detail::writeGuest<f32>(0x104b0374u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b03b4u, 1.0f);
    detail::writeGuest<f32>(0x104b03dcu, 0.0f);
    u32 val_7 = (0x104b0000u + 0x3dcu);
    detail::writeGuest<f32>(0x104b03f4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b03f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b03ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0388u, 1.0f);
    detail::writeGuest<f32>(0x104b0380u, 1.0f);
    detail::writeGuest<f32>(0x104b0384u, 0.0f);
    detail::writeGuest<f32>(0x104b037cu, 1.0f);
    detail::writeGuest<f32>(0x104b03ccu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x3ccu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b03b8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02253d20, &action_helper_02253d20);

ksys::act::ai::ActionBase* action_helper_02256264(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b50u);
    u32 val_2 = (0x10480000u + 0x7b50u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10060000u + 0x2d20u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10488778u, val_3);
    }
    if (!((param_u1 == 0x10488778u))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10062cb0u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02256264, &action_helper_02256264);

ksys::act::ai::ActionBase* action_helper_022562dc(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487b54u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10060000u + 0x2d50u);
        detail::writeGuest<u32>(0x10487b54u, 0x1u);
        detail::writeGuest<u32>(0x10488774u, val_2);
    }
    if (!((param_u1 == 0x10488774u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487b50u);
        u32 val_4 = (0x10480000u + 0x7b50u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10060000u + 0x2d20u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10488778u, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x10488778u))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10060000u + 0x2cb0u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022562dc, &action_helper_022562dc);

ksys::act::ai::ActionBase* action_helper_02256868(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x022560f0u, param_p0);
    if (static_cast<s32>(res_1) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        u32 val_2 = detail::readField<u32>(param_p0, 0x0);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x1fc);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x20c);
        f32 fval_5 = static_cast<f32>(static_cast<f64>(fval_4) * static_cast<f64>(fval_4));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x21c);
        f32 fval_7 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3), static_cast<f64>(fval_5)));
        f32 fval_8 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6), static_cast<f64>(fval_7)));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
        if (!(!((static_cast<f64>(fval_8) > static_cast<f64>(0.0f))))) {
            f64 dval_9 = (1.0 / std::sqrt(static_cast<f64>(fval_8)));
            f32 fval_10 = static_cast<f32>(dval_9 * dval_9);
            f32 fval_11 = static_cast<f32>(dval_9 * static_cast<f64>(0.5f));
            f32 fval_12 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_10), static_cast<f64>(fval_8), -(static_cast<f64>(3.0f))));
            f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_12) * static_cast<f64>(fval_11));
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_14) * static_cast<f64>(fval_13));
            f32 ps0_18 = static_cast<f32>(static_cast<f64>(ps0_15) * static_cast<f64>(fval_13));
            f32 ps1_19 = static_cast<f32>(static_cast<f64>(ps1_16) * static_cast<f64>(fval_13));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_17);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_18);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_19);
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x30),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u, 0x10549de8u);
        f32 fval_21 = detail::readField<f32>(param_p0, 0x24);
        u32 val_22 = detail::readField<u32>(param_p0, 0x0);
        if (!((static_cast<f64>(fval_21) > static_cast<f64>(0.0f)))) {
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(param_p0, 0xf4, fval_23);
            f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_22), 0x210);
            if (static_cast<f64>(fval_24) < static_cast<f64>(0.0f)) {
                f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(param_p0, 0xfc, fval_25);
                f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(param_p0, 0x100, fval_26);
                detail::writeField<f32>(param_p0, 0xf8, fval_27);
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            } else {
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_30 = (-(fval_28));
                f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_32 = (-(fval_29));
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_30);
                u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_32);
                u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                f32 fval_35 = (-(fval_31));
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_33);
                f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_34);
                f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_35);
                u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                detail::writeField<f32>(param_p0, 0xfc, fval_36);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_38);
                f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                detail::writeField<f32>(param_p0, 0xf8, fval_37);
                detail::writeField<f32>(param_p0, 0x100, fval_39);
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            }
        } else {
            f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_41 = static_cast<f32>(static_cast<f64>(fval_40) / static_cast<f64>(fval_21));
            detail::writeField<f32>(param_p0, 0xf4, fval_41);
            f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_22), 0x210);
            if (!((static_cast<f64>(fval_42) < static_cast<f64>(0.0f)))) {
                f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_45 = (-(fval_43));
                f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_47 = (-(fval_44));
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_45);
                u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_47);
                u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                f32 fval_50 = (-(fval_46));
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_48);
                f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_49);
                f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_50);
                u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                detail::writeField<f32>(param_p0, 0xfc, fval_51);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_53);
                f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                detail::writeField<f32>(param_p0, 0xf8, fval_52);
                detail::writeField<f32>(param_p0, 0x100, fval_54);
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            } else {
                f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(param_p0, 0xfc, fval_55);
                f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(param_p0, 0x100, fval_56);
                detail::writeField<f32>(param_p0, 0xf8, fval_57);
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            }
        }
    }
}
BOTW_EXPORT(0x02256868, &action_helper_02256868);

ksys::act::ai::ActionBase* action_helper_022573c0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x022573c0, &action_helper_022573c0);

ksys::act::ai::ActionBase* action_helper_0225820c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b049cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x49cu);
    detail::writeGuest<f32>(0x104b0490u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b0498u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b048cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b0494u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b04bcu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4bcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b0499u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b04acu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4acu);
    detail::writeGuest<f32>(0x104b04d8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b04e8u, 1.0f);
    detail::writeGuest<f32>(0x104b0510u, 0.0f);
    detail::writeGuest<f32>(0x104b050cu, 1.0f);
    detail::writeGuest<f32>(0x104b04f8u, 0.5f);
    detail::writeGuest<u32>(0x104b0488u, 0x0u);
    detail::writeGuest<f32>(0x104b0514u, 0.0f);
    detail::writeGuest<f32>(0x104b0518u, 0.5f);
    detail::writeGuest<f32>(0x104b053cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x53cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b04ecu, 1.0f);
    detail::writeGuest<f32>(0x104b04e4u, 1.0f);
    detail::writeGuest<f32>(0x104b054cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x54cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0520u, 1.0f);
    detail::writeGuest<f32>(0x104b0524u, 0.0f);
    detail::writeGuest<f32>(0x104b04f0u, 1.0f);
    detail::writeGuest<f32>(0x104b04f4u, 1.0f);
    detail::writeGuest<f32>(0x104b04dcu, 1.0f);
    detail::writeGuest<f32>(0x104b04e0u, 1.0f);
    detail::writeGuest<f32>(0x104b04d4u, 0.5f);
    detail::writeGuest<f32>(0x104b0528u, 1.0f);
    detail::writeGuest<f32>(0x104b04d0u, 0.5f);
    detail::writeGuest<f32>(0x104b0508u, 1.0f);
    detail::writeGuest<f32>(0x104b04fcu, 1.0f);
    detail::writeGuest<f32>(0x104b0504u, 0.0f);
    detail::writeGuest<f32>(0x104b051cu, 0.0f);
    detail::writeGuest<f32>(0x104b0500u, 0.0f);
    detail::writeGuest<f32>(0x104b052cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x52cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b055cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x55cu);
    detail::writeGuest<f32>(0x104b04ccu, 0.5f);
    detail::writeGuest<f32>(0x104b05a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b05b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b05bcu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x5bcu);
    detail::writeGuest<f32>(0x104b0598u, 0.5f);
    detail::writeGuest<f32>(0x104b05d4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b058cu, 1.0f);
    detail::writeGuest<f32>(0x104b0590u, 0.0f);
    detail::writeGuest<f32>(0x104b0594u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b05d0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b05ccu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b05b0u, 1.0f);
    detail::writeGuest<f32>(0x104b05acu, 0.0f);
    detail::writeGuest<f32>(0x104b05b8u, 0.5f);
    detail::writeGuest<f32>(0x104b0578u, 0.5f);
    detail::writeGuest<f32>(0x104b056cu, 1.0f);
    detail::writeGuest<f32>(0x104b0570u, 1.0f);
    detail::writeGuest<f32>(0x104b0574u, 0.0f);
    detail::writeGuest<f32>(0x104b05a4u, 1.0f);
    detail::writeGuest<f32>(0x104b05a0u, 1.0f);
    detail::writeGuest<f32>(0x104b059cu, 0.0f);
    detail::writeGuest<f32>(0x104b0588u, 1.0f);
    detail::writeGuest<f32>(0x104b057cu, 1.0f);
    detail::writeGuest<f32>(0x104b0584u, 1.0f);
    detail::writeGuest<f32>(0x104b0580u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0225820c, &action_helper_0225820c);

ksys::act::ai::ActionBase* action_helper_022588dc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b05ecu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x5ecu);
    detail::writeGuest<f32>(0x104b05e0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b05e8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b05dcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b05e4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b060cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x60cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b05e9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b05fcu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x5fcu);
    detail::writeGuest<f32>(0x104b0628u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b0638u, 1.0f);
    detail::writeGuest<f32>(0x104b0660u, 0.0f);
    detail::writeGuest<f32>(0x104b065cu, 1.0f);
    detail::writeGuest<f32>(0x104b0648u, 0.5f);
    detail::writeGuest<u32>(0x104b05d8u, 0x0u);
    detail::writeGuest<f32>(0x104b0664u, 0.0f);
    detail::writeGuest<f32>(0x104b0668u, 0.5f);
    detail::writeGuest<f32>(0x104b068cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x68cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b063cu, 1.0f);
    detail::writeGuest<f32>(0x104b0634u, 1.0f);
    detail::writeGuest<f32>(0x104b069cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x69cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0670u, 1.0f);
    detail::writeGuest<f32>(0x104b0674u, 0.0f);
    detail::writeGuest<f32>(0x104b0640u, 1.0f);
    detail::writeGuest<f32>(0x104b0644u, 1.0f);
    detail::writeGuest<f32>(0x104b062cu, 1.0f);
    detail::writeGuest<f32>(0x104b0630u, 1.0f);
    detail::writeGuest<f32>(0x104b0624u, 0.5f);
    detail::writeGuest<f32>(0x104b0678u, 1.0f);
    detail::writeGuest<f32>(0x104b0620u, 0.5f);
    detail::writeGuest<f32>(0x104b0658u, 1.0f);
    detail::writeGuest<f32>(0x104b064cu, 1.0f);
    detail::writeGuest<f32>(0x104b0654u, 0.0f);
    detail::writeGuest<f32>(0x104b066cu, 0.0f);
    detail::writeGuest<f32>(0x104b0650u, 0.0f);
    detail::writeGuest<f32>(0x104b067cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x67cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b06acu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x6acu);
    detail::writeGuest<f32>(0x104b061cu, 0.5f);
    detail::writeGuest<f32>(0x104b06f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0704u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b070cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x70cu);
    detail::writeGuest<f32>(0x104b06e8u, 0.5f);
    detail::writeGuest<f32>(0x104b0724u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b06dcu, 1.0f);
    detail::writeGuest<f32>(0x104b06e0u, 0.0f);
    detail::writeGuest<f32>(0x104b06e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b0720u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b071cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b0700u, 1.0f);
    detail::writeGuest<f32>(0x104b06fcu, 0.0f);
    detail::writeGuest<f32>(0x104b0708u, 0.5f);
    detail::writeGuest<f32>(0x104b06c8u, 0.5f);
    detail::writeGuest<f32>(0x104b06bcu, 1.0f);
    detail::writeGuest<f32>(0x104b06c0u, 1.0f);
    detail::writeGuest<f32>(0x104b06c4u, 0.0f);
    detail::writeGuest<f32>(0x104b06f4u, 1.0f);
    detail::writeGuest<f32>(0x104b06f0u, 1.0f);
    detail::writeGuest<f32>(0x104b06ecu, 0.0f);
    detail::writeGuest<f32>(0x104b06d8u, 1.0f);
    detail::writeGuest<f32>(0x104b06ccu, 1.0f);
    detail::writeGuest<f32>(0x104b06d4u, 1.0f);
    detail::writeGuest<f32>(0x104b06d0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022588dc, &action_helper_022588dc);

ksys::act::ai::ActionBase* action_helper_0225964c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104890d8u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x104890d8u, 0x1u);
        detail::writeGuest<u32>(0x104890dcu, 0x10063ca4u);
    }
    if (!((param_u1 == 0x104890dcu))) {
        u32 gval_2 = detail::readGlobal<u32>(0x104878a8u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            u32 val_3 = (0x10060000u + 0x3c94u);
            detail::writeGuest<u32>(0x104878a8u, 0x1u);
            detail::writeGuest<u32>(0x104878a4u, val_3);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x104878a4u))) {
            u32 gval_5 = detail::readGlobal<u32>(0x104877a8u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x104877a8u, 0x1u);
                detail::writeGuest<u32>(0x104877a4u, 0x10063c84u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x104877a4u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x104877a0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    detail::writeGuest<u32>(0x104877a0u, 0x1u);
                    detail::writeGuest<u32>(0x1048779cu, 0x10063c74u);
                }
                u32 mval_8 = 0u;
                if (!((param_u1 == 0x1048779cu))) {
                    u32 gval_9 = detail::readGlobal<u32>(0x10485ed4u);
                    u32 val_10 = (0x10480000u + 0x5ed4u);
                    if (!(!((static_cast<s32>(gval_9) == 0)))) {
                        u32 val_11 = (0x10060000u + 0x3c64u);
                        detail::writeField<u32>(detail::globalPtr(val_10), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d3cu, val_11);
                    }
                    u32 mval_12 = 0u;
                    if (!((param_u1 == 0x10486d3cu))) {
                        u32 gval_13 = detail::readGlobal<u32>(0x10485ed0u);
                        u32 val_14 = (0x10480000u + 0x5ed0u);
                        if (!(!((static_cast<s32>(gval_13) == 0)))) {
                            detail::writeField<u32>(detail::globalPtr(val_14), 0x0, 0x1u);
                            detail::writeGuest<u32>(0x10486d38u, 0x10063c54u);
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
BOTW_EXPORT(0x0225964c, &action_helper_0225964c);

ksys::act::ai::ActionBase* action_helper_0225a248(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b08a0u, 1.0f);
    u32 val_1 = (0x104b0000u + 0x8a0u);
    detail::writeGuest<f32>(0x104b0748u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x20, 1.0f);
    detail::writeGuest<u32>(0x104b0738u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b073cu, 0.008726646f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x14, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b0744u, detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(val_1), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x18, 0.0f);
    detail::writeGuest<f32>(0x104b0768u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x38, 0.0f);
    detail::writeGuest<f32>(0x104b0740u, 2.7925267f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x44, -1.0f);
    detail::writeGuest<u8>(0x104b0761u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_1), 0x10, 1.0f);
    detail::writeGuest<f32>(0x104b0774u, 0.0f);
    u32 val_2 = (0x104b0000u + 0x774u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x40, 0.0f);
    detail::writeGuest<f32>(0x104b076cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x24, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x3c, 0.0f);
    detail::writeGuest<f32>(0x104b0784u, 0.5f);
    u32 val_3 = (0x104b0000u + 0x784u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b0770u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.5f);
    detail::writeGuest<u32>(0x104b074cu, 0x8004efu);
    detail::writeGuest<f32>(0x104b0794u, 0.5f);
    u32 val_4 = (0x104b0000u + 0x794u);
    detail::writeGuest<u8>(0x104b0760u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b07a4u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x7a4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b07b4u, 1.0f);
    u32 val_6 = (0x104b0000u + 0x7b4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b07f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0800u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b07e0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b0814u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x814u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0808u, 0.0f);
    detail::writeGuest<f32>(0x104b080cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b0848u, 0.0f);
    detail::writeGuest<f32>(0x104b0844u, 1.0f);
    detail::writeGuest<f32>(0x104b07fcu, 0.0f);
    detail::writeGuest<f32>(0x104b0804u, 0.0f);
    detail::writeGuest<f32>(0x104b07d0u, 1.0f);
    detail::writeGuest<f32>(0x104b084cu, 1.0f);
    detail::writeGuest<f32>(0x104b0850u, 1.0f);
    detail::writeGuest<f32>(0x104b0830u, 1.0f);
    detail::writeGuest<f32>(0x104b07c4u, 1.0f);
    detail::writeGuest<f32>(0x104b07c8u, 0.0f);
    detail::writeGuest<f32>(0x104b07ccu, 0.0f);
    detail::writeGuest<f32>(0x104b0894u, 3.4028235e+38f);
    u32 val_8 = (0x104b0000u + 0x894u);
    detail::writeGuest<f32>(0x104b0764u, 0.0f);
    detail::writeGuest<f32>(0x104b083cu, 0.0f);
    detail::writeGuest<f32>(0x104b0838u, 1.0f);
    detail::writeGuest<f32>(0x104b0834u, 1.0f);
    detail::writeGuest<f32>(0x104b07d4u, 1.0f);
    detail::writeGuest<f32>(0x104b0840u, 0.5f);
    detail::writeGuest<f32>(0x104b0870u, 1.0f);
    detail::writeGuest<f32>(0x104b07f8u, 1.0f);
    detail::writeGuest<f32>(0x104b07f4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b088cu, 0.0f);
    detail::writeGuest<f32>(0x104b0860u, 0.5f);
    detail::writeGuest<f32>(0x104b0880u, 0.5f);
    detail::writeGuest<f32>(0x104b07d8u, 0.0f);
    detail::writeGuest<f32>(0x104b0874u, 0.0f);
    detail::writeGuest<f32>(0x104b082cu, 0.0f);
    detail::writeGuest<f32>(0x104b0828u, 1.0f);
    detail::writeGuest<f32>(0x104b0888u, 0.0f);
    detail::writeGuest<f32>(0x104b0884u, 0.0f);
    detail::writeGuest<f32>(0x104b0890u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0824u, 1.0f);
    detail::writeGuest<f32>(0x104b07e8u, 1.0f);
    detail::writeGuest<u32>(0x104b0750u, 0x0u);
    detail::writeGuest<f32>(0x104b0858u, 0.0f);
    detail::writeGuest<f32>(0x104b0878u, 1.0f);
    detail::writeGuest<f32>(0x104b086cu, 1.0f);
    detail::writeGuest<u32>(0x104b0754u, 0x0u);
    detail::writeGuest<f32>(0x104b085cu, 1.0f);
    detail::writeGuest<f32>(0x104b07dcu, 0.0f);
    detail::writeGuest<f32>(0x104b07ecu, 0.0f);
    detail::writeGuest<u32>(0x104b0758u, 0x0u);
    detail::writeGuest<f32>(0x104b0854u, 1.0f);
    detail::writeGuest<f32>(0x104b087cu, 1.0f);
    detail::writeGuest<f32>(0x104b0868u, 1.0f);
    detail::writeGuest<u32>(0x104b075cu, 0x0u);
    detail::writeGuest<f32>(0x104b07e4u, 0.0f);
    detail::writeGuest<f32>(0x104b0864u, 0.0f);
    detail::writeGuest<f32>(0x104b0810u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104b07e4u);
}
BOTW_EXPORT(0x0225a248, &action_helper_0225a248);

ksys::act::ai::ActionBase* action_helper_0225c4ac(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b0a50u, 1.0f);
    u32 val_1 = (0x104b0000u + 0xa50u);
    detail::writeGuest<f32>(0x104b0908u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x20, 1.0f);
    detail::writeGuest<u32>(0x104b08e8u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b08ecu, 0.008726646f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x14, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b0904u, detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(val_1), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x18, 0.0f);
    detail::writeGuest<f32>(0x104b0918u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x38, 0.0f);
    detail::writeGuest<f32>(0x104b08f0u, 2.7925267f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x44, -1.0f);
    detail::writeGuest<u8>(0x104b0911u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_1), 0x10, 1.0f);
    detail::writeGuest<f32>(0x104b0924u, 0.0f);
    u32 val_2 = (0x104b0000u + 0x924u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x40, 0.0f);
    detail::writeGuest<f32>(0x104b091cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x24, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x3c, 0.0f);
    detail::writeGuest<f32>(0x104b0934u, 0.5f);
    u32 val_3 = (0x104b0000u + 0x934u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b0920u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.5f);
    detail::writeGuest<u32>(0x104b090cu, 0x8004efu);
    detail::writeGuest<f32>(0x104b0944u, 0.5f);
    u32 val_4 = (0x104b0000u + 0x944u);
    detail::writeGuest<u8>(0x104b0910u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b0954u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x954u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b0964u, 1.0f);
    u32 val_6 = (0x104b0000u + 0x964u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b09a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b09b0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b0990u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b09c4u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x9c4u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b09b8u, 0.0f);
    detail::writeGuest<f32>(0x104b09bcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b09f8u, 0.0f);
    detail::writeGuest<f32>(0x104b09f4u, 1.0f);
    detail::writeGuest<f32>(0x104b09acu, 0.0f);
    detail::writeGuest<f32>(0x104b09b4u, 0.0f);
    detail::writeGuest<f32>(0x104b0980u, 1.0f);
    detail::writeGuest<f32>(0x104b09fcu, 1.0f);
    detail::writeGuest<f32>(0x104b0a00u, 1.0f);
    detail::writeGuest<f32>(0x104b09e0u, 1.0f);
    detail::writeGuest<f32>(0x104b0974u, 1.0f);
    detail::writeGuest<f32>(0x104b0978u, 0.0f);
    detail::writeGuest<f32>(0x104b097cu, 0.0f);
    detail::writeGuest<f32>(0x104b0a44u, 3.4028235e+38f);
    u32 val_8 = (0x104b0000u + 0xa44u);
    detail::writeGuest<f32>(0x104b0914u, 0.0f);
    detail::writeGuest<f32>(0x104b09ecu, 0.0f);
    detail::writeGuest<f32>(0x104b09e8u, 1.0f);
    detail::writeGuest<f32>(0x104b09e4u, 1.0f);
    detail::writeGuest<f32>(0x104b0984u, 1.0f);
    detail::writeGuest<f32>(0x104b09f0u, 0.5f);
    detail::writeGuest<f32>(0x104b0a20u, 1.0f);
    detail::writeGuest<f32>(0x104b09a8u, 1.0f);
    detail::writeGuest<f32>(0x104b09a4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0a3cu, 0.0f);
    detail::writeGuest<f32>(0x104b0a10u, 0.5f);
    detail::writeGuest<f32>(0x104b0a30u, 0.5f);
    detail::writeGuest<f32>(0x104b0988u, 0.0f);
    detail::writeGuest<f32>(0x104b0a24u, 0.0f);
    detail::writeGuest<f32>(0x104b09dcu, 0.0f);
    detail::writeGuest<f32>(0x104b09d8u, 1.0f);
    detail::writeGuest<f32>(0x104b0a38u, 0.0f);
    detail::writeGuest<f32>(0x104b0a34u, 0.0f);
    detail::writeGuest<f32>(0x104b0a40u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b09d4u, 1.0f);
    detail::writeGuest<f32>(0x104b0998u, 1.0f);
    detail::writeGuest<u32>(0x104b08f4u, 0x0u);
    detail::writeGuest<f32>(0x104b0a08u, 0.0f);
    detail::writeGuest<f32>(0x104b0a28u, 1.0f);
    detail::writeGuest<f32>(0x104b0a1cu, 1.0f);
    detail::writeGuest<u32>(0x104b08f8u, 0x0u);
    detail::writeGuest<f32>(0x104b0a0cu, 1.0f);
    detail::writeGuest<f32>(0x104b098cu, 0.0f);
    detail::writeGuest<f32>(0x104b099cu, 0.0f);
    detail::writeGuest<u32>(0x104b08fcu, 0x0u);
    detail::writeGuest<f32>(0x104b0a04u, 1.0f);
    detail::writeGuest<f32>(0x104b0a2cu, 1.0f);
    detail::writeGuest<f32>(0x104b0a18u, 1.0f);
    detail::writeGuest<u32>(0x104b0900u, 0x0u);
    detail::writeGuest<f32>(0x104b0994u, 0.0f);
    detail::writeGuest<f32>(0x104b0a14u, 0.0f);
    detail::writeGuest<f32>(0x104b09c0u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104b0994u);
}
BOTW_EXPORT(0x0225c4ac, &action_helper_0225c4ac);

ksys::act::ai::ActionBase* action_helper_0225e210() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x023067f8u);
}
BOTW_EXPORT(0x0225e210, &action_helper_0225e210);

ksys::act::ai::ActionBase* action_helper_0225e214() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02306c54u);
}
BOTW_EXPORT(0x0225e214, &action_helper_0225e214);

ksys::act::ai::ActionBase* action_helper_0225e218() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02306cb8u);
}
BOTW_EXPORT(0x0225e218, &action_helper_0225e218);

ksys::act::ai::ActionBase* action_helper_0225e310(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10489130u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10060000u + 0x4ad8u);
        detail::writeGuest<u32>(0x10489130u, 0x1u);
        detail::writeGuest<u32>(0x10489134u, val_2);
    }
    if (!((param_u1 == 0x10489134u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10489128u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x10489128u, 0x1u);
            detail::writeGuest<u32>(0x1048912cu, 0x10064ac8u);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x1048912cu))) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487130u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x10487130u, 0x1u);
                detail::writeGuest<u32>(0x10487158u, 0x10064ab8u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10487158u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10060000u + 0x4aa8u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x10064a98u);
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
BOTW_EXPORT(0x0225e310, &action_helper_0225e310);

ksys::act::ai::ActionBase* action_helper_02260e60(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b0b28u, 0x0u);
    detail::writeGuest<f32>(0x104b0b60u, 0.5f);
    detail::writeGuest<f32>(0x104b0b68u, 0.5f);
    u32 val_1 = (0x104b0000u + 0xb68u);
    detail::writeGuest<f32>(0x104b0b5cu, 0.5f);
    detail::writeGuest<f32>(0x104b0b30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0b9cu, 0.0f);
    detail::writeGuest<f32>(0x104b0b98u, 1.0f);
    detail::writeGuest<f32>(0x104b0ba0u, 0.0f);
    detail::writeGuest<f32>(0x104b0b54u, 0.5f);
    detail::writeGuest<f32>(0x104b0b58u, 0.5f);
    detail::writeGuest<f32>(0x104b0b64u, 1.0f);
    detail::writeGuest<f32>(0x104b0b50u, 0.0f);
    detail::writeGuest<f32>(0x104b0b48u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0b40u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b0b4cu, 0.0f);
    detail::writeGuest<f32>(0x104b0b94u, 0.5f);
    detail::writeGuest<f32>(0x104b0b2cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b0b38u, 0.0f);
    detail::writeGuest<f32>(0x104b0b90u, 1.0f);
    detail::writeGuest<f32>(0x104b0b8cu, 1.0f);
    detail::writeGuest<f32>(0x104b0b3cu, 0.0f);
    detail::writeGuest<f32>(0x104b0b84u, 1.0f);
    detail::writeGuest<f32>(0x104b0ba8u, 1.0f);
    u32 val_2 = (0x104b0000u + 0xba8u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b0b44u, 1.0f);
    detail::writeGuest<u32>(0x104b0b34u, 0x8004efu);
    detail::writeGuest<f32>(0x104b0b78u, 1.0f);
    detail::writeGuest<f32>(0x104b0bb8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0xbb8u);
    detail::writeGuest<f32>(0x104b0b88u, 1.0f);
    detail::writeGuest<f32>(0x104b0b80u, 1.0f);
    detail::writeGuest<f32>(0x104b0b7cu, 1.0f);
    detail::writeGuest<f32>(0x104b0ba4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b0c2cu, 0.0f);
    detail::writeGuest<f32>(0x104b0c28u, 1.0f);
    detail::writeGuest<f32>(0x104b0be4u, 1.0f);
    detail::writeGuest<f32>(0x104b0be0u, 1.0f);
    detail::writeGuest<f32>(0x104b0bdcu, 0.0f);
    detail::writeGuest<f32>(0x104b0c14u, 0.5f);
    detail::writeGuest<f32>(0x104b0bd8u, 0.0f);
    detail::writeGuest<f32>(0x104b0bf4u, 0.5f);
    detail::writeGuest<f32>(0x104b0bc8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0xbc8u);
    detail::writeGuest<f32>(0x104b0c18u, 1.0f);
    u32 val_5 = (0x104b0000u + 0xc18u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0be8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b0c08u, 1.0f);
    detail::writeGuest<f32>(0x104b0c0cu, 1.0f);
    detail::writeGuest<f32>(0x104b0c10u, 0.0f);
    detail::writeGuest<f32>(0x104b0c38u, 0.0f);
    u32 val_6 = (0x104b0000u + 0xc38u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b0becu, 0.0f);
    detail::writeGuest<f32>(0x104b0bf0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b0c30u, 1.0f);
    detail::writeGuest<f32>(0x104b0c58u, 0.0f);
    u32 val_7 = (0x104b0000u + 0xc58u);
    detail::writeGuest<f32>(0x104b0c70u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0c6cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0c68u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0c04u, 1.0f);
    detail::writeGuest<f32>(0x104b0bfcu, 1.0f);
    detail::writeGuest<f32>(0x104b0c00u, 0.0f);
    detail::writeGuest<f32>(0x104b0bf8u, 1.0f);
    detail::writeGuest<f32>(0x104b0c48u, 0.0f);
    u32 val_8 = (0x104b0000u + 0xc48u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b0c34u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02260e60, &action_helper_02260e60);

ksys::act::ai::ActionBase* action_helper_02263718(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b0decu, 0.0f);
    u32 val_1 = (0x104b0000u + 0xdecu);
    detail::writeGuest<f32>(0x104b0de0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b0de8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b0ddcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b0de4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b0e0cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0xe0cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b0de9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b0dfcu, 0.0f);
    u32 val_3 = (0x104b0000u + 0xdfcu);
    detail::writeGuest<f32>(0x104b0e28u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b0e38u, 1.0f);
    detail::writeGuest<f32>(0x104b0e60u, 0.0f);
    detail::writeGuest<f32>(0x104b0e5cu, 1.0f);
    detail::writeGuest<f32>(0x104b0e48u, 0.5f);
    detail::writeGuest<u32>(0x104b0dd8u, 0x0u);
    detail::writeGuest<f32>(0x104b0e64u, 0.0f);
    detail::writeGuest<f32>(0x104b0e68u, 0.5f);
    detail::writeGuest<f32>(0x104b0e8cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0xe8cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0e3cu, 1.0f);
    detail::writeGuest<f32>(0x104b0e34u, 1.0f);
    detail::writeGuest<f32>(0x104b0e9cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0xe9cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0e70u, 1.0f);
    detail::writeGuest<f32>(0x104b0e74u, 0.0f);
    detail::writeGuest<f32>(0x104b0e40u, 1.0f);
    detail::writeGuest<f32>(0x104b0e44u, 1.0f);
    detail::writeGuest<f32>(0x104b0e2cu, 1.0f);
    detail::writeGuest<f32>(0x104b0e30u, 1.0f);
    detail::writeGuest<f32>(0x104b0e24u, 0.5f);
    detail::writeGuest<f32>(0x104b0e78u, 1.0f);
    detail::writeGuest<f32>(0x104b0e20u, 0.5f);
    detail::writeGuest<f32>(0x104b0e58u, 1.0f);
    detail::writeGuest<f32>(0x104b0e4cu, 1.0f);
    detail::writeGuest<f32>(0x104b0e54u, 0.0f);
    detail::writeGuest<f32>(0x104b0e6cu, 0.0f);
    detail::writeGuest<f32>(0x104b0e50u, 0.0f);
    detail::writeGuest<f32>(0x104b0e7cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0xe7cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b0eacu, 1.0f);
    u32 val_7 = (0x104b0000u + 0xeacu);
    detail::writeGuest<f32>(0x104b0e1cu, 0.5f);
    detail::writeGuest<f32>(0x104b0ef8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b0f04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b0f0cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0xf0cu);
    detail::writeGuest<f32>(0x104b0ee8u, 0.5f);
    detail::writeGuest<f32>(0x104b0f24u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0edcu, 1.0f);
    detail::writeGuest<f32>(0x104b0ee0u, 0.0f);
    detail::writeGuest<f32>(0x104b0ee4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b0f20u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b0f1cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b0f00u, 1.0f);
    detail::writeGuest<f32>(0x104b0efcu, 0.0f);
    detail::writeGuest<f32>(0x104b0f08u, 0.5f);
    detail::writeGuest<f32>(0x104b0ec8u, 0.5f);
    detail::writeGuest<f32>(0x104b0ebcu, 1.0f);
    detail::writeGuest<f32>(0x104b0ec0u, 1.0f);
    detail::writeGuest<f32>(0x104b0ec4u, 0.0f);
    detail::writeGuest<f32>(0x104b0ef4u, 1.0f);
    detail::writeGuest<f32>(0x104b0ef0u, 1.0f);
    detail::writeGuest<f32>(0x104b0eecu, 0.0f);
    detail::writeGuest<f32>(0x104b0ed8u, 1.0f);
    detail::writeGuest<f32>(0x104b0eccu, 1.0f);
    detail::writeGuest<f32>(0x104b0ed4u, 1.0f);
    detail::writeGuest<f32>(0x104b0ed0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02263718, &action_helper_02263718);

ksys::act::ai::ActionBase* action_helper_0226667c(void* param_p0, void* param_p1, void* param_p2) {
    f32 fval_1 = detail::readField<f32>(param_p2, 0x4);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x4);
    u32 val_3 = detail::readField<u32>(param_p0, 0x10);
    f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_1) - static_cast<f64>(fval_2));
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    if (static_cast<f64>(fval_5) > static_cast<f64>(fval_4)) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x0226667c, &action_helper_0226667c);

ksys::act::ai::ActionBase* action_helper_02266cc4(void* param_p0) {
    botw::abi::call<void>(0x023fe95cu, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_2), 0x104);
    u32 res_4 = detail::vcallAt<u32>(param_p0, 0xc, 0x104);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
}
BOTW_EXPORT(0x02266cc4, &action_helper_02266cc4);

ksys::act::ai::ActionBase* action_helper_02266eac() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x023fec98u);
}
BOTW_EXPORT(0x02266eac, &action_helper_02266eac);

ksys::act::ai::ActionBase* action_helper_022696d8(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x022696d8, &action_helper_022696d8);

ksys::act::ai::ActionBase* action_helper_0226a038(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x0226a038, &action_helper_0226a038);

ksys::act::ai::ActionBase* action_helper_0226c354(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b13f0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x13f0u);
    detail::writeGuest<f32>(0x104b13e4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b13ecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b13e0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b13e8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1410u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x1410u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b13edu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b1400u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x1400u);
    detail::writeGuest<f32>(0x104b142cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b143cu, 1.0f);
    detail::writeGuest<f32>(0x104b1464u, 0.0f);
    detail::writeGuest<f32>(0x104b1460u, 1.0f);
    detail::writeGuest<f32>(0x104b144cu, 0.5f);
    detail::writeGuest<u32>(0x104b13dcu, 0x0u);
    detail::writeGuest<f32>(0x104b1468u, 0.0f);
    detail::writeGuest<f32>(0x104b146cu, 0.5f);
    detail::writeGuest<f32>(0x104b1490u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x1490u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1440u, 1.0f);
    detail::writeGuest<f32>(0x104b1438u, 1.0f);
    detail::writeGuest<f32>(0x104b14a0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x14a0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1474u, 1.0f);
    detail::writeGuest<f32>(0x104b1478u, 0.0f);
    detail::writeGuest<f32>(0x104b1444u, 1.0f);
    detail::writeGuest<f32>(0x104b1448u, 1.0f);
    detail::writeGuest<f32>(0x104b1430u, 1.0f);
    detail::writeGuest<f32>(0x104b1434u, 1.0f);
    detail::writeGuest<f32>(0x104b1428u, 0.5f);
    detail::writeGuest<f32>(0x104b147cu, 1.0f);
    detail::writeGuest<f32>(0x104b1424u, 0.5f);
    detail::writeGuest<f32>(0x104b145cu, 1.0f);
    detail::writeGuest<f32>(0x104b1450u, 1.0f);
    detail::writeGuest<f32>(0x104b1458u, 0.0f);
    detail::writeGuest<f32>(0x104b1470u, 0.0f);
    detail::writeGuest<f32>(0x104b1454u, 0.0f);
    detail::writeGuest<f32>(0x104b1480u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x1480u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b14b0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x14b0u);
    detail::writeGuest<f32>(0x104b1420u, 0.5f);
    detail::writeGuest<f32>(0x104b14fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1508u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1510u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x1510u);
    detail::writeGuest<f32>(0x104b14ecu, 0.5f);
    detail::writeGuest<f32>(0x104b1528u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b14e0u, 1.0f);
    detail::writeGuest<f32>(0x104b14e4u, 0.0f);
    detail::writeGuest<f32>(0x104b14e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b1524u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1520u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b1504u, 1.0f);
    detail::writeGuest<f32>(0x104b1500u, 0.0f);
    detail::writeGuest<f32>(0x104b150cu, 0.5f);
    detail::writeGuest<f32>(0x104b14ccu, 0.5f);
    detail::writeGuest<f32>(0x104b14c0u, 1.0f);
    detail::writeGuest<f32>(0x104b14c4u, 1.0f);
    detail::writeGuest<f32>(0x104b14c8u, 0.0f);
    detail::writeGuest<f32>(0x104b14f8u, 1.0f);
    detail::writeGuest<f32>(0x104b14f4u, 1.0f);
    detail::writeGuest<f32>(0x104b14f0u, 0.0f);
    detail::writeGuest<f32>(0x104b14dcu, 1.0f);
    detail::writeGuest<f32>(0x104b14d0u, 1.0f);
    detail::writeGuest<f32>(0x104b14d8u, 1.0f);
    detail::writeGuest<f32>(0x104b14d4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0226c354, &action_helper_0226c354);

ksys::act::ai::ActionBase* action_helper_0226c73c(u32 param_u0, u32 param_u1, u32 param_u2,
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
        detail::writeGuest<u32>(0x10488034u, 0x10067978u);
    }
    if (!((param_u1 == 0x10488034u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048634cu);
        u32 val_4 = (0x10480000u + 0x634cu);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10060000u + 0x7920u);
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
BOTW_EXPORT(0x0226c73c, &action_helper_0226c73c);

ksys::act::ai::ActionBase* action_helper_0227014c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b1718u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x1718u);
    detail::writeGuest<f32>(0x104b170cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b1714u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b1708u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b1710u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1738u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x1738u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b1715u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b1728u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x1728u);
    detail::writeGuest<f32>(0x104b1754u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1764u, 1.0f);
    detail::writeGuest<f32>(0x104b178cu, 0.0f);
    detail::writeGuest<f32>(0x104b1788u, 1.0f);
    detail::writeGuest<f32>(0x104b1774u, 0.5f);
    detail::writeGuest<u32>(0x104b1704u, 0x0u);
    detail::writeGuest<f32>(0x104b1790u, 0.0f);
    detail::writeGuest<f32>(0x104b1794u, 0.5f);
    detail::writeGuest<f32>(0x104b17b8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x17b8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1768u, 1.0f);
    detail::writeGuest<f32>(0x104b1760u, 1.0f);
    detail::writeGuest<f32>(0x104b17c8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x17c8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b179cu, 1.0f);
    detail::writeGuest<f32>(0x104b17a0u, 0.0f);
    detail::writeGuest<f32>(0x104b176cu, 1.0f);
    detail::writeGuest<f32>(0x104b1770u, 1.0f);
    detail::writeGuest<f32>(0x104b1758u, 1.0f);
    detail::writeGuest<f32>(0x104b175cu, 1.0f);
    detail::writeGuest<f32>(0x104b1750u, 0.5f);
    detail::writeGuest<f32>(0x104b17a4u, 1.0f);
    detail::writeGuest<f32>(0x104b174cu, 0.5f);
    detail::writeGuest<f32>(0x104b1784u, 1.0f);
    detail::writeGuest<f32>(0x104b1778u, 1.0f);
    detail::writeGuest<f32>(0x104b1780u, 0.0f);
    detail::writeGuest<f32>(0x104b1798u, 0.0f);
    detail::writeGuest<f32>(0x104b177cu, 0.0f);
    detail::writeGuest<f32>(0x104b17a8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x17a8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b17d8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x17d8u);
    detail::writeGuest<f32>(0x104b1748u, 0.5f);
    detail::writeGuest<f32>(0x104b1824u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1830u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1838u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x1838u);
    detail::writeGuest<f32>(0x104b1814u, 0.5f);
    detail::writeGuest<f32>(0x104b1850u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1808u, 1.0f);
    detail::writeGuest<f32>(0x104b180cu, 0.0f);
    detail::writeGuest<f32>(0x104b1810u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b184cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1848u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b182cu, 1.0f);
    detail::writeGuest<f32>(0x104b1828u, 0.0f);
    detail::writeGuest<f32>(0x104b1834u, 0.5f);
    detail::writeGuest<f32>(0x104b17f4u, 0.5f);
    detail::writeGuest<f32>(0x104b17e8u, 1.0f);
    detail::writeGuest<f32>(0x104b17ecu, 1.0f);
    detail::writeGuest<f32>(0x104b17f0u, 0.0f);
    detail::writeGuest<f32>(0x104b1820u, 1.0f);
    detail::writeGuest<f32>(0x104b181cu, 1.0f);
    detail::writeGuest<f32>(0x104b1818u, 0.0f);
    detail::writeGuest<f32>(0x104b1804u, 1.0f);
    detail::writeGuest<f32>(0x104b17f8u, 1.0f);
    detail::writeGuest<f32>(0x104b1800u, 1.0f);
    detail::writeGuest<f32>(0x104b17fcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0227014c, &action_helper_0227014c);

ksys::act::ai::ActionBase* action_helper_02270d7c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b1878u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x1878u);
    detail::writeGuest<f32>(0x104b186cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b1874u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b1868u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b1870u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1898u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x1898u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b1875u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b1888u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x1888u);
    detail::writeGuest<f32>(0x104b18b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b18c4u, 1.0f);
    detail::writeGuest<f32>(0x104b18ecu, 0.0f);
    detail::writeGuest<f32>(0x104b18e8u, 1.0f);
    detail::writeGuest<f32>(0x104b18d4u, 0.5f);
    detail::writeGuest<u32>(0x104b1864u, 0x0u);
    detail::writeGuest<f32>(0x104b18f0u, 0.0f);
    detail::writeGuest<f32>(0x104b18f4u, 0.5f);
    detail::writeGuest<f32>(0x104b1918u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x1918u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b18c8u, 1.0f);
    detail::writeGuest<f32>(0x104b18c0u, 1.0f);
    detail::writeGuest<f32>(0x104b1928u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x1928u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b18fcu, 1.0f);
    detail::writeGuest<f32>(0x104b1900u, 0.0f);
    detail::writeGuest<f32>(0x104b18ccu, 1.0f);
    detail::writeGuest<f32>(0x104b18d0u, 1.0f);
    detail::writeGuest<f32>(0x104b18b8u, 1.0f);
    detail::writeGuest<f32>(0x104b18bcu, 1.0f);
    detail::writeGuest<f32>(0x104b18b0u, 0.5f);
    detail::writeGuest<f32>(0x104b1904u, 1.0f);
    detail::writeGuest<f32>(0x104b18acu, 0.5f);
    detail::writeGuest<f32>(0x104b18e4u, 1.0f);
    detail::writeGuest<f32>(0x104b18d8u, 1.0f);
    detail::writeGuest<f32>(0x104b18e0u, 0.0f);
    detail::writeGuest<f32>(0x104b18f8u, 0.0f);
    detail::writeGuest<f32>(0x104b18dcu, 0.0f);
    detail::writeGuest<f32>(0x104b1908u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x1908u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b1938u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x1938u);
    detail::writeGuest<f32>(0x104b18a8u, 0.5f);
    detail::writeGuest<f32>(0x104b1984u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1990u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1998u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x1998u);
    detail::writeGuest<f32>(0x104b1974u, 0.5f);
    detail::writeGuest<f32>(0x104b19b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1968u, 1.0f);
    detail::writeGuest<f32>(0x104b196cu, 0.0f);
    detail::writeGuest<f32>(0x104b1970u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b19acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b19a8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b198cu, 1.0f);
    detail::writeGuest<f32>(0x104b1988u, 0.0f);
    detail::writeGuest<f32>(0x104b1994u, 0.5f);
    detail::writeGuest<f32>(0x104b1954u, 0.5f);
    detail::writeGuest<f32>(0x104b1948u, 1.0f);
    detail::writeGuest<f32>(0x104b194cu, 1.0f);
    detail::writeGuest<f32>(0x104b1950u, 0.0f);
    detail::writeGuest<f32>(0x104b1980u, 1.0f);
    detail::writeGuest<f32>(0x104b197cu, 1.0f);
    detail::writeGuest<f32>(0x104b1978u, 0.0f);
    detail::writeGuest<f32>(0x104b1964u, 1.0f);
    detail::writeGuest<f32>(0x104b1958u, 1.0f);
    detail::writeGuest<f32>(0x104b1960u, 1.0f);
    detail::writeGuest<f32>(0x104b195cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02270d7c, &action_helper_02270d7c);

ksys::act::ai::ActionBase* action_helper_02271e6c(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x02271e6c, &action_helper_02271e6c);

ksys::act::ai::ActionBase* action_helper_02272670(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b19f8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x19f8u);
    detail::writeGuest<f32>(0x104b19ecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b19f4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b19e8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b19f0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1a18u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x1a18u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b19f5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b1a08u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x1a08u);
    detail::writeGuest<f32>(0x104b1a34u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1a44u, 1.0f);
    detail::writeGuest<f32>(0x104b1a6cu, 0.0f);
    detail::writeGuest<f32>(0x104b1a68u, 1.0f);
    detail::writeGuest<f32>(0x104b1a54u, 0.5f);
    detail::writeGuest<u32>(0x104b19e4u, 0x0u);
    detail::writeGuest<f32>(0x104b1a70u, 0.0f);
    detail::writeGuest<f32>(0x104b1a74u, 0.5f);
    detail::writeGuest<f32>(0x104b1a98u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x1a98u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1a48u, 1.0f);
    detail::writeGuest<f32>(0x104b1a40u, 1.0f);
    detail::writeGuest<f32>(0x104b1aa8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x1aa8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1a7cu, 1.0f);
    detail::writeGuest<f32>(0x104b1a80u, 0.0f);
    detail::writeGuest<f32>(0x104b1a4cu, 1.0f);
    detail::writeGuest<f32>(0x104b1a50u, 1.0f);
    detail::writeGuest<f32>(0x104b1a38u, 1.0f);
    detail::writeGuest<f32>(0x104b1a3cu, 1.0f);
    detail::writeGuest<f32>(0x104b1a30u, 0.5f);
    detail::writeGuest<f32>(0x104b1a84u, 1.0f);
    detail::writeGuest<f32>(0x104b1a2cu, 0.5f);
    detail::writeGuest<f32>(0x104b1a64u, 1.0f);
    detail::writeGuest<f32>(0x104b1a58u, 1.0f);
    detail::writeGuest<f32>(0x104b1a60u, 0.0f);
    detail::writeGuest<f32>(0x104b1a78u, 0.0f);
    detail::writeGuest<f32>(0x104b1a5cu, 0.0f);
    detail::writeGuest<f32>(0x104b1a88u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x1a88u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b1ab8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x1ab8u);
    detail::writeGuest<f32>(0x104b1a28u, 0.5f);
    detail::writeGuest<f32>(0x104b1b04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1b10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1b18u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x1b18u);
    detail::writeGuest<f32>(0x104b1af4u, 0.5f);
    detail::writeGuest<f32>(0x104b1b30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1ae8u, 1.0f);
    detail::writeGuest<f32>(0x104b1aecu, 0.0f);
    detail::writeGuest<f32>(0x104b1af0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b1b2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1b28u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b1b0cu, 1.0f);
    detail::writeGuest<f32>(0x104b1b08u, 0.0f);
    detail::writeGuest<f32>(0x104b1b14u, 0.5f);
    detail::writeGuest<f32>(0x104b1ad4u, 0.5f);
    detail::writeGuest<f32>(0x104b1ac8u, 1.0f);
    detail::writeGuest<f32>(0x104b1accu, 1.0f);
    detail::writeGuest<f32>(0x104b1ad0u, 0.0f);
    detail::writeGuest<f32>(0x104b1b00u, 1.0f);
    detail::writeGuest<f32>(0x104b1afcu, 1.0f);
    detail::writeGuest<f32>(0x104b1af8u, 0.0f);
    detail::writeGuest<f32>(0x104b1ae4u, 1.0f);
    detail::writeGuest<f32>(0x104b1ad8u, 1.0f);
    detail::writeGuest<f32>(0x104b1ae0u, 1.0f);
    detail::writeGuest<f32>(0x104b1adcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02272670, &action_helper_02272670);

ksys::act::ai::ActionBase* action_helper_022733a4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b1b48u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x1b48u);
    detail::writeGuest<f32>(0x104b1b3cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b1b44u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b1b38u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b1b40u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1b68u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x1b68u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b1b45u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b1b58u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x1b58u);
    detail::writeGuest<f32>(0x104b1b84u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1b94u, 1.0f);
    detail::writeGuest<f32>(0x104b1bbcu, 0.0f);
    detail::writeGuest<f32>(0x104b1bb8u, 1.0f);
    detail::writeGuest<f32>(0x104b1ba4u, 0.5f);
    detail::writeGuest<u32>(0x104b1b34u, 0x0u);
    detail::writeGuest<f32>(0x104b1bc0u, 0.0f);
    detail::writeGuest<f32>(0x104b1bc4u, 0.5f);
    detail::writeGuest<f32>(0x104b1be8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x1be8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1b98u, 1.0f);
    detail::writeGuest<f32>(0x104b1b90u, 1.0f);
    detail::writeGuest<f32>(0x104b1bf8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x1bf8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1bccu, 1.0f);
    detail::writeGuest<f32>(0x104b1bd0u, 0.0f);
    detail::writeGuest<f32>(0x104b1b9cu, 1.0f);
    detail::writeGuest<f32>(0x104b1ba0u, 1.0f);
    detail::writeGuest<f32>(0x104b1b88u, 1.0f);
    detail::writeGuest<f32>(0x104b1b8cu, 1.0f);
    detail::writeGuest<f32>(0x104b1b80u, 0.5f);
    detail::writeGuest<f32>(0x104b1bd4u, 1.0f);
    detail::writeGuest<f32>(0x104b1b7cu, 0.5f);
    detail::writeGuest<f32>(0x104b1bb4u, 1.0f);
    detail::writeGuest<f32>(0x104b1ba8u, 1.0f);
    detail::writeGuest<f32>(0x104b1bb0u, 0.0f);
    detail::writeGuest<f32>(0x104b1bc8u, 0.0f);
    detail::writeGuest<f32>(0x104b1bacu, 0.0f);
    detail::writeGuest<f32>(0x104b1bd8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x1bd8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b1c08u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x1c08u);
    detail::writeGuest<f32>(0x104b1b78u, 0.5f);
    detail::writeGuest<f32>(0x104b1c54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1c60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1c68u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x1c68u);
    detail::writeGuest<f32>(0x104b1c44u, 0.5f);
    detail::writeGuest<f32>(0x104b1c80u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1c38u, 1.0f);
    detail::writeGuest<f32>(0x104b1c3cu, 0.0f);
    detail::writeGuest<f32>(0x104b1c40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b1c7cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1c78u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b1c5cu, 1.0f);
    detail::writeGuest<f32>(0x104b1c58u, 0.0f);
    detail::writeGuest<f32>(0x104b1c64u, 0.5f);
    detail::writeGuest<f32>(0x104b1c24u, 0.5f);
    detail::writeGuest<f32>(0x104b1c18u, 1.0f);
    detail::writeGuest<f32>(0x104b1c1cu, 1.0f);
    detail::writeGuest<f32>(0x104b1c20u, 0.0f);
    detail::writeGuest<f32>(0x104b1c50u, 1.0f);
    detail::writeGuest<f32>(0x104b1c4cu, 1.0f);
    detail::writeGuest<f32>(0x104b1c48u, 0.0f);
    detail::writeGuest<f32>(0x104b1c34u, 1.0f);
    detail::writeGuest<f32>(0x104b1c28u, 1.0f);
    detail::writeGuest<f32>(0x104b1c30u, 1.0f);
    detail::writeGuest<f32>(0x104b1c2cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022733a4, &action_helper_022733a4);

ksys::act::ai::ActionBase* action_helper_02273fc0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x24);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    if (!((static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_2)))) {
        if (!((static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)))) {
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        }
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02309c14u, param_p0);
}
BOTW_EXPORT(0x02273fc0, &action_helper_02273fc0);

ksys::act::ai::ActionBase* action_helper_0227519c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b1cccu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x1cccu);
    detail::writeGuest<f32>(0x104b1cc0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b1cc8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b1cbcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b1cc4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1cecu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x1cecu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b1cc9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b1cdcu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x1cdcu);
    detail::writeGuest<f32>(0x104b1d08u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1d18u, 1.0f);
    detail::writeGuest<f32>(0x104b1d40u, 0.0f);
    detail::writeGuest<f32>(0x104b1d3cu, 1.0f);
    detail::writeGuest<f32>(0x104b1d28u, 0.5f);
    detail::writeGuest<u32>(0x104b1cb8u, 0x0u);
    detail::writeGuest<f32>(0x104b1d44u, 0.0f);
    detail::writeGuest<f32>(0x104b1d48u, 0.5f);
    detail::writeGuest<f32>(0x104b1d6cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x1d6cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1d1cu, 1.0f);
    detail::writeGuest<f32>(0x104b1d14u, 1.0f);
    detail::writeGuest<f32>(0x104b1d7cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x1d7cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1d50u, 1.0f);
    detail::writeGuest<f32>(0x104b1d54u, 0.0f);
    detail::writeGuest<f32>(0x104b1d20u, 1.0f);
    detail::writeGuest<f32>(0x104b1d24u, 1.0f);
    detail::writeGuest<f32>(0x104b1d0cu, 1.0f);
    detail::writeGuest<f32>(0x104b1d10u, 1.0f);
    detail::writeGuest<f32>(0x104b1d04u, 0.5f);
    detail::writeGuest<f32>(0x104b1d58u, 1.0f);
    detail::writeGuest<f32>(0x104b1d00u, 0.5f);
    detail::writeGuest<f32>(0x104b1d38u, 1.0f);
    detail::writeGuest<f32>(0x104b1d2cu, 1.0f);
    detail::writeGuest<f32>(0x104b1d34u, 0.0f);
    detail::writeGuest<f32>(0x104b1d4cu, 0.0f);
    detail::writeGuest<f32>(0x104b1d30u, 0.0f);
    detail::writeGuest<f32>(0x104b1d5cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x1d5cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b1d8cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x1d8cu);
    detail::writeGuest<f32>(0x104b1cfcu, 0.5f);
    detail::writeGuest<f32>(0x104b1dd8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1de4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b1decu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x1decu);
    detail::writeGuest<f32>(0x104b1dc8u, 0.5f);
    detail::writeGuest<f32>(0x104b1e04u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1dbcu, 1.0f);
    detail::writeGuest<f32>(0x104b1dc0u, 0.0f);
    detail::writeGuest<f32>(0x104b1dc4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b1e00u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1dfcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b1de0u, 1.0f);
    detail::writeGuest<f32>(0x104b1ddcu, 0.0f);
    detail::writeGuest<f32>(0x104b1de8u, 0.5f);
    detail::writeGuest<f32>(0x104b1da8u, 0.5f);
    detail::writeGuest<f32>(0x104b1d9cu, 1.0f);
    detail::writeGuest<f32>(0x104b1da0u, 1.0f);
    detail::writeGuest<f32>(0x104b1da4u, 0.0f);
    detail::writeGuest<f32>(0x104b1dd4u, 1.0f);
    detail::writeGuest<f32>(0x104b1dd0u, 1.0f);
    detail::writeGuest<f32>(0x104b1dccu, 0.0f);
    detail::writeGuest<f32>(0x104b1db8u, 1.0f);
    detail::writeGuest<f32>(0x104b1dacu, 1.0f);
    detail::writeGuest<f32>(0x104b1db4u, 1.0f);
    detail::writeGuest<f32>(0x104b1db0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0227519c, &action_helper_0227519c);

ksys::act::ai::ActionBase* action_helper_02275e3c(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02275d68u, val_1);
}
BOTW_EXPORT(0x02275e3c, &action_helper_02275e3c);

ksys::act::ai::ActionBase* action_helper_02276908(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b1e0cu, 0x0u);
    detail::writeGuest<u32>(0x104b1e18u, 0x8004efu);
    detail::writeGuest<f32>(0x104b1e24u, 0.0f);
    detail::writeGuest<u8>(0x104b1e1du, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b1e10u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b1e54u, 0.5f);
    detail::writeGuest<f32>(0x104b1e14u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1e3cu, 0.5f);
    detail::writeGuest<f32>(0x104b1e50u, 0.5f);
    detail::writeGuest<f32>(0x104b1e48u, 0.5f);
    detail::writeGuest<f32>(0x104b1e44u, 0.5f);
    detail::writeGuest<f32>(0x104b1e40u, 0.5f);
    detail::writeGuest<f32>(0x104b1e4cu, 1.0f);
    detail::writeGuest<u8>(0x104b1e1cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b1e38u, 0.0f);
    detail::writeGuest<f32>(0x104b1e30u, 0.0f);
    detail::writeGuest<f32>(0x104b1e34u, 0.0f);
    detail::writeGuest<f32>(0x104b1e58u, 0.5f);
    detail::writeGuest<f32>(0x104b1e5cu, 0.5f);
    detail::writeGuest<f32>(0x104b1ec0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x1ec0u);
    detail::writeGuest<f32>(0x104b1e20u, 0.0f);
    detail::writeGuest<f32>(0x104b1e70u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x1e70u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b1eb0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x1eb0u);
    detail::writeGuest<f32>(0x104b1e98u, 0.0f);
    detail::writeGuest<f32>(0x104b1e94u, 0.0f);
    detail::writeGuest<f32>(0x104b1ea4u, 1.0f);
    detail::writeGuest<f32>(0x104b1ea8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1e90u, 1.0f);
    detail::writeGuest<f32>(0x104b1e9cu, 0.5f);
    detail::writeGuest<f32>(0x104b1eacu, 1.0f);
    detail::writeGuest<f32>(0x104b1e64u, 1.0f);
    detail::writeGuest<f32>(0x104b1e88u, 0.0f);
    detail::writeGuest<f32>(0x104b1e80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1ed0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x1ed0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1ee0u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x1ee0u);
    detail::writeGuest<f32>(0x104b1e84u, 0.0f);
    detail::writeGuest<f32>(0x104b1e8cu, 1.0f);
    detail::writeGuest<f32>(0x104b1e60u, 1.0f);
    detail::writeGuest<f32>(0x104b1e68u, 1.0f);
    detail::writeGuest<f32>(0x104b1e6cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b1e2cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b1f1cu, 0.5f);
    detail::writeGuest<f32>(0x104b1ea0u, 0.0f);
    detail::writeGuest<f32>(0x104b1e28u, 0.0f);
    detail::writeGuest<f32>(0x104b1f44u, 0.0f);
    detail::writeGuest<f32>(0x104b1efcu, 0.5f);
    detail::writeGuest<f32>(0x104b1f2cu, 1.0f);
    detail::writeGuest<f32>(0x104b1ef8u, 0.0f);
    detail::writeGuest<f32>(0x104b1ef4u, 1.0f);
    detail::writeGuest<f32>(0x104b1ef0u, 1.0f);
    detail::writeGuest<f32>(0x104b1f40u, 0.0f);
    detail::writeGuest<f32>(0x104b1f48u, 0.0f);
    detail::writeGuest<f32>(0x104b1f50u, 3.4028235e+38f);
    u32 val_6 = (0x104b0000u + 0x1f50u);
    detail::writeGuest<f32>(0x104b1f38u, 1.0f);
    detail::writeGuest<f32>(0x104b1f18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1f14u, 0.0f);
    detail::writeGuest<f32>(0x104b1f10u, 1.0f);
    detail::writeGuest<f32>(0x104b1f0cu, 1.0f);
    detail::writeGuest<f32>(0x104b1f00u, 1.0f);
    detail::writeGuest<f32>(0x104b1f04u, 0.0f);
    detail::writeGuest<f32>(0x104b1f08u, 1.0f);
    detail::writeGuest<f32>(0x104b1f20u, 0.0f);
    detail::writeGuest<f32>(0x104b1f34u, 1.0f);
    detail::writeGuest<f32>(0x104b1f30u, 0.0f);
    detail::writeGuest<f32>(0x104b1f3cu, 0.5f);
    detail::writeGuest<f32>(0x104b1f24u, 1.0f);
    detail::writeGuest<f32>(0x104b1f28u, 1.0f);
    detail::writeGuest<f32>(0x104b1f4cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02276908, &action_helper_02276908);

ksys::act::ai::ActionBase* action_helper_022773e4(u32 param_u0) {
    u32 val_1 = (param_u0 - 0x10u);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02276fc4u, val_1);
}
BOTW_EXPORT(0x022773e4, &action_helper_022773e4);

ksys::act::ai::ActionBase* action_helper_0227798c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b1f5cu, 0x0u);
    detail::writeGuest<u32>(0x104b1f68u, 0x8004efu);
    detail::writeGuest<f32>(0x104b1f74u, 0.0f);
    detail::writeGuest<u8>(0x104b1f6du, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b1f60u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b1fa4u, 0.5f);
    detail::writeGuest<f32>(0x104b1f64u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b1f8cu, 0.5f);
    detail::writeGuest<f32>(0x104b1fa0u, 0.5f);
    detail::writeGuest<f32>(0x104b1f98u, 0.5f);
    detail::writeGuest<f32>(0x104b1f94u, 0.5f);
    detail::writeGuest<f32>(0x104b1f90u, 0.5f);
    detail::writeGuest<f32>(0x104b1f9cu, 1.0f);
    detail::writeGuest<u8>(0x104b1f6cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b1f88u, 0.0f);
    detail::writeGuest<f32>(0x104b1f80u, 0.0f);
    detail::writeGuest<f32>(0x104b1f84u, 0.0f);
    detail::writeGuest<f32>(0x104b1fa8u, 0.5f);
    detail::writeGuest<f32>(0x104b1facu, 0.5f);
    detail::writeGuest<f32>(0x104b2010u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x2010u);
    detail::writeGuest<f32>(0x104b1f70u, 0.0f);
    detail::writeGuest<f32>(0x104b1fc0u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x1fc0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b2000u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x2000u);
    detail::writeGuest<f32>(0x104b1fe8u, 0.0f);
    detail::writeGuest<f32>(0x104b1fe4u, 0.0f);
    detail::writeGuest<f32>(0x104b1ff4u, 1.0f);
    detail::writeGuest<f32>(0x104b1ff8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b1fe0u, 1.0f);
    detail::writeGuest<f32>(0x104b1fecu, 0.5f);
    detail::writeGuest<f32>(0x104b1ffcu, 1.0f);
    detail::writeGuest<f32>(0x104b1fb4u, 1.0f);
    detail::writeGuest<f32>(0x104b1fd8u, 0.0f);
    detail::writeGuest<f32>(0x104b1fd0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2020u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x2020u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2030u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x2030u);
    detail::writeGuest<f32>(0x104b1fd4u, 0.0f);
    detail::writeGuest<f32>(0x104b1fdcu, 1.0f);
    detail::writeGuest<f32>(0x104b1fb0u, 1.0f);
    detail::writeGuest<f32>(0x104b1fb8u, 1.0f);
    detail::writeGuest<f32>(0x104b1fbcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b1f7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b206cu, 0.5f);
    detail::writeGuest<f32>(0x104b1ff0u, 0.0f);
    detail::writeGuest<f32>(0x104b1f78u, 0.0f);
    detail::writeGuest<f32>(0x104b2094u, 0.0f);
    detail::writeGuest<f32>(0x104b204cu, 0.5f);
    detail::writeGuest<f32>(0x104b207cu, 1.0f);
    detail::writeGuest<f32>(0x104b2048u, 0.0f);
    detail::writeGuest<f32>(0x104b2044u, 1.0f);
    detail::writeGuest<f32>(0x104b2040u, 1.0f);
    detail::writeGuest<f32>(0x104b2090u, 0.0f);
    detail::writeGuest<f32>(0x104b2098u, 0.0f);
    detail::writeGuest<f32>(0x104b20a0u, 3.4028235e+38f);
    u32 val_6 = (0x104b0000u + 0x20a0u);
    detail::writeGuest<f32>(0x104b2088u, 1.0f);
    detail::writeGuest<f32>(0x104b2068u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2064u, 0.0f);
    detail::writeGuest<f32>(0x104b2060u, 1.0f);
    detail::writeGuest<f32>(0x104b205cu, 1.0f);
    detail::writeGuest<f32>(0x104b2050u, 1.0f);
    detail::writeGuest<f32>(0x104b2054u, 0.0f);
    detail::writeGuest<f32>(0x104b2058u, 1.0f);
    detail::writeGuest<f32>(0x104b2070u, 0.0f);
    detail::writeGuest<f32>(0x104b2084u, 1.0f);
    detail::writeGuest<f32>(0x104b2080u, 0.0f);
    detail::writeGuest<f32>(0x104b208cu, 0.5f);
    detail::writeGuest<f32>(0x104b2074u, 1.0f);
    detail::writeGuest<f32>(0x104b2078u, 1.0f);
    detail::writeGuest<f32>(0x104b209cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0227798c, &action_helper_0227798c);

ksys::act::ai::ActionBase* action_helper_0227803c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b20c0u, 0x0u);
    detail::writeGuest<u32>(0x104b20ccu, 0x8004efu);
    detail::writeGuest<f32>(0x104b20d8u, 0.0f);
    detail::writeGuest<u8>(0x104b20d1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b20c4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b2108u, 0.5f);
    detail::writeGuest<f32>(0x104b20c8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b20f0u, 0.5f);
    detail::writeGuest<f32>(0x104b2104u, 0.5f);
    detail::writeGuest<f32>(0x104b20fcu, 0.5f);
    detail::writeGuest<f32>(0x104b20f8u, 0.5f);
    detail::writeGuest<f32>(0x104b20f4u, 0.5f);
    detail::writeGuest<f32>(0x104b2100u, 1.0f);
    detail::writeGuest<u8>(0x104b20d0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b20ecu, 0.0f);
    detail::writeGuest<f32>(0x104b20e4u, 0.0f);
    detail::writeGuest<f32>(0x104b20e8u, 0.0f);
    detail::writeGuest<f32>(0x104b210cu, 0.5f);
    detail::writeGuest<f32>(0x104b2110u, 0.5f);
    detail::writeGuest<f32>(0x104b2174u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x2174u);
    detail::writeGuest<f32>(0x104b20d4u, 0.0f);
    detail::writeGuest<f32>(0x104b2124u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x2124u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b2164u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x2164u);
    detail::writeGuest<f32>(0x104b214cu, 0.0f);
    detail::writeGuest<f32>(0x104b2148u, 0.0f);
    detail::writeGuest<f32>(0x104b2158u, 1.0f);
    detail::writeGuest<f32>(0x104b215cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2144u, 1.0f);
    detail::writeGuest<f32>(0x104b2150u, 0.5f);
    detail::writeGuest<f32>(0x104b2160u, 1.0f);
    detail::writeGuest<f32>(0x104b2118u, 1.0f);
    detail::writeGuest<f32>(0x104b213cu, 0.0f);
    detail::writeGuest<f32>(0x104b2134u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2184u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x2184u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2194u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x2194u);
    detail::writeGuest<f32>(0x104b2138u, 0.0f);
    detail::writeGuest<f32>(0x104b2140u, 1.0f);
    detail::writeGuest<f32>(0x104b2114u, 1.0f);
    detail::writeGuest<f32>(0x104b211cu, 1.0f);
    detail::writeGuest<f32>(0x104b2120u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b20e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b21d0u, 0.5f);
    detail::writeGuest<f32>(0x104b2154u, 0.0f);
    detail::writeGuest<f32>(0x104b20dcu, 0.0f);
    detail::writeGuest<f32>(0x104b21f8u, 0.0f);
    detail::writeGuest<f32>(0x104b21b0u, 0.5f);
    detail::writeGuest<f32>(0x104b21e0u, 1.0f);
    detail::writeGuest<f32>(0x104b21acu, 0.0f);
    detail::writeGuest<f32>(0x104b21a8u, 1.0f);
    detail::writeGuest<f32>(0x104b21a4u, 1.0f);
    detail::writeGuest<f32>(0x104b21f4u, 0.0f);
    detail::writeGuest<f32>(0x104b21fcu, 0.0f);
    detail::writeGuest<f32>(0x104b2204u, 3.4028235e+38f);
    u32 val_6 = (0x104b0000u + 0x2204u);
    detail::writeGuest<f32>(0x104b21ecu, 1.0f);
    detail::writeGuest<f32>(0x104b21ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b21c8u, 0.0f);
    detail::writeGuest<f32>(0x104b21c4u, 1.0f);
    detail::writeGuest<f32>(0x104b21c0u, 1.0f);
    detail::writeGuest<f32>(0x104b21b4u, 1.0f);
    detail::writeGuest<f32>(0x104b21b8u, 0.0f);
    detail::writeGuest<f32>(0x104b21bcu, 1.0f);
    detail::writeGuest<f32>(0x104b21d4u, 0.0f);
    detail::writeGuest<f32>(0x104b21e8u, 1.0f);
    detail::writeGuest<f32>(0x104b21e4u, 0.0f);
    detail::writeGuest<f32>(0x104b21f0u, 0.5f);
    detail::writeGuest<f32>(0x104b21d8u, 1.0f);
    detail::writeGuest<f32>(0x104b21dcu, 1.0f);
    detail::writeGuest<f32>(0x104b2200u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0227803c, &action_helper_0227803c);

ksys::act::ai::ActionBase* action_helper_02278408(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    u32 val_4 = detail::readField<u32>(param_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_3);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x204);
    f32 ps0_7 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 ps1_8 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_6);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_4), 0x214);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_9);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_4), 0x224);
    f32 ps0_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_14 = static_cast<f32>(static_cast<f64>(fval_10) - static_cast<f64>(fval_11));
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_11);
    f32 ps0_15 = static_cast<f32>(static_cast<f64>(ps0_7) - static_cast<f64>(ps0_12));
    f32 ps1_16 = static_cast<f32>(static_cast<f64>(ps1_8) - static_cast<f64>(ps1_13));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, ps0_15);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, ps1_16);
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_17);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_14);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_18);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_19) * static_cast<f64>(fval_19));
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_22);
    f32 fval_23 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20), static_cast<f64>(fval_21)));
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_25 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_24), static_cast<f64>(fval_23)));
    f32 fmv_26 = fval_19;
    f32 fmv_27 = fval_20;
    f32 fmv_28 = fval_24;
    f32 fmv_29 = fval_25;
    if (!(!((static_cast<f64>(fval_25) > static_cast<f64>(0.0f))))) {
        f64 dval_30 = (1.0 / std::sqrt(static_cast<f64>(fval_25)));
        f32 fval_31 = static_cast<f32>(dval_30 * dval_30);
        f32 fval_32 = static_cast<f32>(dval_30 * static_cast<f64>(0.5f));
        f32 fval_33 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_31), static_cast<f64>(fval_25), -(static_cast<f64>(3.0f))));
        f32 fval_34 = static_cast<f32>(static_cast<f64>(fval_33) * static_cast<f64>(fval_32));
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_36 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_37 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_38 = static_cast<f32>(static_cast<f64>(fval_35) * static_cast<f64>(fval_34));
        f32 ps0_39 = static_cast<f32>(static_cast<f64>(ps0_36) * static_cast<f64>(fval_34));
        f32 ps1_40 = static_cast<f32>(static_cast<f64>(ps1_37) * static_cast<f64>(fval_34));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_39);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_40);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_42 = static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(fval_34));
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_38);
        fmv_26 = fval_43;
        fmv_27 = fval_41;
        fmv_28 = fval_38;
        fmv_29 = fval_42;
    }
    detail::writeField<f32>(param_p1, 0x4, fmv_26);
    f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(param_p1, 0x14, fval_44);
    detail::writeField<f32>(param_p1, 0x8, fmv_28);
    f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(param_p1, 0x10, fval_45);
    detail::writeField<f32>(param_p1, 0xc, fval_46);
    detail::writeField<f32>(param_p1, 0x0, fmv_27);
    u32 val_47 = detail::readField<u32>(param_p0, 0x14);
    f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_47), 0x0);
    f32 fval_49 = static_cast<f32>(static_cast<f64>(fmv_29) - static_cast<f64>(fval_48));
    f64 dval_50 =
        (static_cast<f64>(fval_49) >= 0.0 ? static_cast<f64>(fval_48) : static_cast<f64>(fmv_29));
    detail::writeField<f32>(param_p1, 0x18, static_cast<f32>(dval_50));
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02278408, &action_helper_02278408);

ksys::act::ai::ActionBase* action_helper_022789b8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b2210u, 0x0u);
    detail::writeGuest<u32>(0x104b221cu, 0x8004efu);
    detail::writeGuest<f32>(0x104b2228u, 0.0f);
    detail::writeGuest<u8>(0x104b2221u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b2214u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b2258u, 0.5f);
    detail::writeGuest<f32>(0x104b2218u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2240u, 0.5f);
    detail::writeGuest<f32>(0x104b2254u, 0.5f);
    detail::writeGuest<f32>(0x104b224cu, 0.5f);
    detail::writeGuest<f32>(0x104b2248u, 0.5f);
    detail::writeGuest<f32>(0x104b2244u, 0.5f);
    detail::writeGuest<f32>(0x104b2250u, 1.0f);
    detail::writeGuest<u8>(0x104b2220u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b223cu, 0.0f);
    detail::writeGuest<f32>(0x104b2234u, 0.0f);
    detail::writeGuest<f32>(0x104b2238u, 0.0f);
    detail::writeGuest<f32>(0x104b225cu, 0.5f);
    detail::writeGuest<f32>(0x104b2260u, 0.5f);
    detail::writeGuest<f32>(0x104b22c4u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x22c4u);
    detail::writeGuest<f32>(0x104b2224u, 0.0f);
    detail::writeGuest<f32>(0x104b2274u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x2274u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b22b4u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x22b4u);
    detail::writeGuest<f32>(0x104b229cu, 0.0f);
    detail::writeGuest<f32>(0x104b2298u, 0.0f);
    detail::writeGuest<f32>(0x104b22a8u, 1.0f);
    detail::writeGuest<f32>(0x104b22acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2294u, 1.0f);
    detail::writeGuest<f32>(0x104b22a0u, 0.5f);
    detail::writeGuest<f32>(0x104b22b0u, 1.0f);
    detail::writeGuest<f32>(0x104b2268u, 1.0f);
    detail::writeGuest<f32>(0x104b228cu, 0.0f);
    detail::writeGuest<f32>(0x104b2284u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b22d4u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x22d4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b22e4u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x22e4u);
    detail::writeGuest<f32>(0x104b2288u, 0.0f);
    detail::writeGuest<f32>(0x104b2290u, 1.0f);
    detail::writeGuest<f32>(0x104b2264u, 1.0f);
    detail::writeGuest<f32>(0x104b226cu, 1.0f);
    detail::writeGuest<f32>(0x104b2270u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b2230u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b2320u, 0.5f);
    detail::writeGuest<f32>(0x104b22a4u, 0.0f);
    detail::writeGuest<f32>(0x104b222cu, 0.0f);
    detail::writeGuest<f32>(0x104b2348u, 0.0f);
    detail::writeGuest<f32>(0x104b2300u, 0.5f);
    detail::writeGuest<f32>(0x104b2330u, 1.0f);
    detail::writeGuest<f32>(0x104b22fcu, 0.0f);
    detail::writeGuest<f32>(0x104b22f8u, 1.0f);
    detail::writeGuest<f32>(0x104b22f4u, 1.0f);
    detail::writeGuest<f32>(0x104b2344u, 0.0f);
    detail::writeGuest<f32>(0x104b234cu, 0.0f);
    detail::writeGuest<f32>(0x104b2354u, 3.4028235e+38f);
    u32 val_6 = (0x104b0000u + 0x2354u);
    detail::writeGuest<f32>(0x104b233cu, 1.0f);
    detail::writeGuest<f32>(0x104b231cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2318u, 0.0f);
    detail::writeGuest<f32>(0x104b2314u, 1.0f);
    detail::writeGuest<f32>(0x104b2310u, 1.0f);
    detail::writeGuest<f32>(0x104b2304u, 1.0f);
    detail::writeGuest<f32>(0x104b2308u, 0.0f);
    detail::writeGuest<f32>(0x104b230cu, 1.0f);
    detail::writeGuest<f32>(0x104b2324u, 0.0f);
    detail::writeGuest<f32>(0x104b2338u, 1.0f);
    detail::writeGuest<f32>(0x104b2334u, 0.0f);
    detail::writeGuest<f32>(0x104b2340u, 0.5f);
    detail::writeGuest<f32>(0x104b2328u, 1.0f);
    detail::writeGuest<f32>(0x104b232cu, 1.0f);
    detail::writeGuest<f32>(0x104b2350u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022789b8, &action_helper_022789b8);

ksys::act::ai::ActionBase* action_helper_02279944(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x02279944, &action_helper_02279944);

ksys::act::ai::ActionBase* action_helper_0227cbe4(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x0227cbe4, &action_helper_0227cbe4);

ksys::act::ai::ActionBase* action_helper_0227e6ac(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b25ecu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x25ecu);
    detail::writeGuest<f32>(0x104b25e0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b25e8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b25dcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b25e4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b260cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x260cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b25e9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b25fcu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x25fcu);
    detail::writeGuest<f32>(0x104b2628u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b2638u, 1.0f);
    detail::writeGuest<f32>(0x104b2660u, 0.0f);
    detail::writeGuest<f32>(0x104b265cu, 1.0f);
    detail::writeGuest<f32>(0x104b2648u, 0.5f);
    detail::writeGuest<u32>(0x104b25d8u, 0x0u);
    detail::writeGuest<f32>(0x104b2664u, 0.0f);
    detail::writeGuest<f32>(0x104b2668u, 0.5f);
    detail::writeGuest<f32>(0x104b268cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x268cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b263cu, 1.0f);
    detail::writeGuest<f32>(0x104b2634u, 1.0f);
    detail::writeGuest<f32>(0x104b269cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x269cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2670u, 1.0f);
    detail::writeGuest<f32>(0x104b2674u, 0.0f);
    detail::writeGuest<f32>(0x104b2640u, 1.0f);
    detail::writeGuest<f32>(0x104b2644u, 1.0f);
    detail::writeGuest<f32>(0x104b262cu, 1.0f);
    detail::writeGuest<f32>(0x104b2630u, 1.0f);
    detail::writeGuest<f32>(0x104b2624u, 0.5f);
    detail::writeGuest<f32>(0x104b2678u, 1.0f);
    detail::writeGuest<f32>(0x104b2620u, 0.5f);
    detail::writeGuest<f32>(0x104b2658u, 1.0f);
    detail::writeGuest<f32>(0x104b264cu, 1.0f);
    detail::writeGuest<f32>(0x104b2654u, 0.0f);
    detail::writeGuest<f32>(0x104b266cu, 0.0f);
    detail::writeGuest<f32>(0x104b2650u, 0.0f);
    detail::writeGuest<f32>(0x104b267cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x267cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b26acu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x26acu);
    detail::writeGuest<f32>(0x104b261cu, 0.5f);
    detail::writeGuest<f32>(0x104b26f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2704u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b270cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x270cu);
    detail::writeGuest<f32>(0x104b26e8u, 0.5f);
    detail::writeGuest<f32>(0x104b2724u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b26dcu, 1.0f);
    detail::writeGuest<f32>(0x104b26e0u, 0.0f);
    detail::writeGuest<f32>(0x104b26e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b2720u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b271cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b2700u, 1.0f);
    detail::writeGuest<f32>(0x104b26fcu, 0.0f);
    detail::writeGuest<f32>(0x104b2708u, 0.5f);
    detail::writeGuest<f32>(0x104b26c8u, 0.5f);
    detail::writeGuest<f32>(0x104b26bcu, 1.0f);
    detail::writeGuest<f32>(0x104b26c0u, 1.0f);
    detail::writeGuest<f32>(0x104b26c4u, 0.0f);
    detail::writeGuest<f32>(0x104b26f4u, 1.0f);
    detail::writeGuest<f32>(0x104b26f0u, 1.0f);
    detail::writeGuest<f32>(0x104b26ecu, 0.0f);
    detail::writeGuest<f32>(0x104b26d8u, 1.0f);
    detail::writeGuest<f32>(0x104b26ccu, 1.0f);
    detail::writeGuest<f32>(0x104b26d4u, 1.0f);
    detail::writeGuest<f32>(0x104b26d0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0227e6ac, &action_helper_0227e6ac);

ksys::act::ai::ActionBase* action_helper_0227e968(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x104865c0u);
    u32 val_2 = (0x10480000u + 0x65c0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x1048706cu, 0x1006b898u);
    }
    if (!((param_u1 == 0x1048706cu))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485e98u);
        u32 val_4 = (0x10480000u + 0x5e98u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10070000u + 0xffffb828u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x1048652cu, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x1048652cu);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0227e968, &action_helper_0227e968);

ksys::act::ai::ActionBase* action_helper_02280168(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b273cu, 0x0u);
    detail::writeGuest<f32>(0x104b2774u, 0.5f);
    detail::writeGuest<f32>(0x104b277cu, 0.5f);
    u32 val_1 = (0x104b0000u + 0x277cu);
    detail::writeGuest<f32>(0x104b2770u, 0.5f);
    detail::writeGuest<f32>(0x104b2744u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b27b0u, 0.0f);
    detail::writeGuest<f32>(0x104b27acu, 1.0f);
    detail::writeGuest<f32>(0x104b27b4u, 0.0f);
    detail::writeGuest<f32>(0x104b2768u, 0.5f);
    detail::writeGuest<f32>(0x104b276cu, 0.5f);
    detail::writeGuest<f32>(0x104b2778u, 1.0f);
    detail::writeGuest<f32>(0x104b2764u, 0.0f);
    detail::writeGuest<f32>(0x104b275cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2754u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b2760u, 0.0f);
    detail::writeGuest<f32>(0x104b27a8u, 0.5f);
    detail::writeGuest<f32>(0x104b2740u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b274cu, 0.0f);
    detail::writeGuest<f32>(0x104b27a4u, 1.0f);
    detail::writeGuest<f32>(0x104b27a0u, 1.0f);
    detail::writeGuest<f32>(0x104b2750u, 0.0f);
    detail::writeGuest<f32>(0x104b2798u, 1.0f);
    detail::writeGuest<f32>(0x104b27bcu, 1.0f);
    u32 val_2 = (0x104b0000u + 0x27bcu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b2758u, 1.0f);
    detail::writeGuest<u32>(0x104b2748u, 0x8004efu);
    detail::writeGuest<f32>(0x104b278cu, 1.0f);
    detail::writeGuest<f32>(0x104b27ccu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x27ccu);
    detail::writeGuest<f32>(0x104b279cu, 1.0f);
    detail::writeGuest<f32>(0x104b2794u, 1.0f);
    detail::writeGuest<f32>(0x104b2790u, 1.0f);
    detail::writeGuest<f32>(0x104b27b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b2840u, 0.0f);
    detail::writeGuest<f32>(0x104b283cu, 1.0f);
    detail::writeGuest<f32>(0x104b27f8u, 1.0f);
    detail::writeGuest<f32>(0x104b27f4u, 1.0f);
    detail::writeGuest<f32>(0x104b27f0u, 0.0f);
    detail::writeGuest<f32>(0x104b2828u, 0.5f);
    detail::writeGuest<f32>(0x104b27ecu, 0.0f);
    detail::writeGuest<f32>(0x104b2808u, 0.5f);
    detail::writeGuest<f32>(0x104b27dcu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x27dcu);
    detail::writeGuest<f32>(0x104b282cu, 1.0f);
    u32 val_5 = (0x104b0000u + 0x282cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b27fcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b281cu, 1.0f);
    detail::writeGuest<f32>(0x104b2820u, 1.0f);
    detail::writeGuest<f32>(0x104b2824u, 0.0f);
    detail::writeGuest<f32>(0x104b284cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x284cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b2800u, 0.0f);
    detail::writeGuest<f32>(0x104b2804u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b2844u, 1.0f);
    detail::writeGuest<f32>(0x104b286cu, 0.0f);
    u32 val_7 = (0x104b0000u + 0x286cu);
    detail::writeGuest<f32>(0x104b2884u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2880u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b287cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2818u, 1.0f);
    detail::writeGuest<f32>(0x104b2810u, 1.0f);
    detail::writeGuest<f32>(0x104b2814u, 0.0f);
    detail::writeGuest<f32>(0x104b280cu, 1.0f);
    detail::writeGuest<f32>(0x104b285cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x285cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b2848u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02280168, &action_helper_02280168);

ksys::act::ai::ActionBase* action_helper_022847b4(u32 param_u0) {
    u32 val_1 = (param_u0 - 0xcu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x022846dcu, val_1);
}
BOTW_EXPORT(0x022847b4, &action_helper_022847b4);

ksys::act::ai::ActionBase* action_helper_022855c0(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10489438u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10070000u + 0xffffc83cu);
        detail::writeGuest<u32>(0x10489438u, 0x1u);
        detail::writeGuest<u32>(0x1048943cu, val_2);
    }
    if (!((param_u1 == 0x1048943cu))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487140u);
        u32 val_4 = (0x10480000u + 0x7140u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10489444u, 0x1006c81cu);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10489444u))) {
            u32 gval_6 = detail::readGlobal<u32>(0x1048713cu);
            u32 val_7 = (0x10480000u + 0x713cu);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10489440u, 0x1006c77cu);
            }
            u32 val_8 = (param_u1 ^ 0x10489440u);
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
BOTW_EXPORT(0x022855c0, &action_helper_022855c0);

ksys::act::ai::ActionBase* action_helper_02292ca8(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  void* param_p6) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(param_p0, 0x1dc);
    u32 res_2 = botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1dc), 1.0f);
    f64 dval_3 = detail::floatToFctiwzDouble(static_cast<f64>(fval_1));
    f32 fval_4 = detail::readField<f32>(param_p0, 0x1dc);
    detail::writeGuest<u32>(detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x8)),
                            static_cast<u32>(detail::floatToS32(dval_3)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    f64 dval_6 = detail::floatToFctiwzDouble(static_cast<f64>(fval_4));
    u32 val_7 = static_cast<u32>((static_cast<s64>(static_cast<s32>(0x88888889u)) *
                                  static_cast<s64>(static_cast<s32>(val_5))) >>
                                 32);
    detail::writeGuest<u32>(detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x8)),
                            static_cast<u32>(detail::floatToS32(dval_6)));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_9 = static_cast<u32>((static_cast<s64>(static_cast<s32>(0x88888889u)) *
                                  static_cast<s64>(static_cast<s32>(val_8))) >>
                                 32);
    u32 val_10 = (val_5 + val_7);
    u32 val_11 = static_cast<u32>(static_cast<s32>(val_5) >> 31);
    u32 val_12 = static_cast<u32>(static_cast<s32>(val_10) >> 4);
    u32 val_13 = (val_8 + val_9);
    u32 val_14 = static_cast<u32>(static_cast<s32>(val_8) >> 31);
    u32 val_15 = static_cast<u32>(static_cast<s32>(val_13) >> 4);
    u32 val_16 = (val_12 - val_11);
    u32 val_17 = (val_15 - val_14);
    u32 mval_18 = res_2;
    if (!((val_16 == val_17))) {
        u32 gval_22 = detail::readGlobal<u32>(0x1046d780u);
        u32 mval_23 = res_2;
        if (!((static_cast<s32>(gval_22) == 0))) {
            u32 val_27 = detail::readField<u32>(param_p1, 0x0);
            u32 val_28 = (val_27 + 0x100u);
            u32 res_29 = botw::abi::call<u32>(0x0331df04u, val_28);
            u32 res_30 = botw::abi::call<u32>(0x03319868u, gval_22, 0x1u, res_29);
            mval_23 = res_30;
        }
        mval_18 = mval_23;
    }
    u32 val_31 = detail::readField<u32>(param_p1, 0x28);
    if (!((static_cast<s32>(val_31) == 0))) {
        u32 val_32 = detail::readField<u32>(param_p1, 0x28);
        if (static_cast<s32>(val_32) == 0) {
            u32 res_33 =
                botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e0), 1.0f);
            u32 val_34 = detail::readField<u32>(param_p1, 0x0);
            u32 val_35 = detail::readField<u32>(detail::globalPtr(val_34), 0x0);
            u32 val_36 = ((val_35 >> 2u) & 0x1u);
            if (static_cast<s32>(val_36) == 0) {
                u32 res_37 =
                    botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e4), 1.0f);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_37);
            } else {
                detail::writeField<f32>(param_p0, 0x1e4, 0.0f);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_33);
            }
        } else {
            u32 val_38 = detail::readField<u32>(param_p1, 0x2c);
            if (!((static_cast<s32>(val_38) == 0))) {
                u32 res_39 =
                    botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e0), 1.0f);
                u32 val_40 = detail::readField<u32>(param_p1, 0x0);
                u32 val_41 = detail::readField<u32>(detail::globalPtr(val_40), 0x0);
                u32 val_42 = ((val_41 >> 2u) & 0x1u);
                if (static_cast<s32>(val_42) == 0) {
                    u32 res_43 =
                        botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e4), 1.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_43);
                } else {
                    detail::writeField<f32>(param_p0, 0x1e4, 0.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_39);
                }
            } else {
                detail::writeField<f32>(param_p0, 0x1e0, 0.0f);
                u32 val_44 = detail::readField<u32>(param_p1, 0x0);
                u32 val_45 = detail::readField<u32>(detail::globalPtr(val_44), 0x0);
                u32 val_46 = ((val_45 >> 2u) & 0x1u);
                if (!((static_cast<s32>(val_46) == 0))) {
                    detail::writeField<f32>(param_p0, 0x1e4, 0.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_18);
                } else {
                    u32 res_47 =
                        botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e4), 1.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_47);
                }
            }
        }
    } else {
        u32 val_48 = detail::readField<u32>(param_p1, 0x2c);
        if (!((static_cast<s32>(val_48) == 0))) {
            detail::writeField<f32>(param_p0, 0x1e0, 0.0f);
            u32 val_49 = detail::readField<u32>(param_p1, 0x0);
            u32 val_50 = detail::readField<u32>(detail::globalPtr(val_49), 0x0);
            u32 val_51 = ((val_50 >> 2u) & 0x1u);
            if (!((static_cast<s32>(val_51) == 0))) {
                detail::writeField<f32>(param_p0, 0x1e4, 0.0f);
                return detail::globalPtr<ksys::act::ai::ActionBase>(mval_18);
            } else {
                u32 res_52 =
                    botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e4), 1.0f);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_52);
            }
        } else {
            u32 val_53 = detail::readField<u32>(param_p1, 0x28);
            if (static_cast<s32>(val_53) == 0) {
                u32 res_54 =
                    botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e0), 1.0f);
                u32 val_55 = detail::readField<u32>(param_p1, 0x0);
                u32 val_56 = detail::readField<u32>(detail::globalPtr(val_55), 0x0);
                u32 val_57 = ((val_56 >> 2u) & 0x1u);
                if (static_cast<s32>(val_57) == 0) {
                    u32 res_58 =
                        botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e4), 1.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_58);
                } else {
                    detail::writeField<f32>(param_p0, 0x1e4, 0.0f);
                    return detail::globalPtr<ksys::act::ai::ActionBase>(res_54);
                }
            } else {
                u32 val_59 = detail::readField<u32>(param_p1, 0x2c);
                if (!((static_cast<s32>(val_59) == 0))) {
                    u32 res_60 =
                        botw::abi::call<u32>(0x0379241cu, detail::addOffset(param_p0, 0x1e0), 1.0f);
                    u32 val_61 = detail::readField<u32>(param_p1, 0x0);
                    u32 val_62 = detail::readField<u32>(detail::globalPtr(val_61), 0x0);
                    u32 val_63 = ((val_62 >> 2u) & 0x1u);
                    if (static_cast<s32>(val_63) == 0) {
                        u32 res_64 = botw::abi::call<u32>(0x0379241cu,
                                                          detail::addOffset(param_p0, 0x1e4), 1.0f);
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_64);
                    } else {
                        detail::writeField<f32>(param_p0, 0x1e4, 0.0f);
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_60);
                    }
                } else {
                    detail::writeField<f32>(param_p0, 0x1e0, 0.0f);
                    u32 val_65 = detail::readField<u32>(param_p1, 0x0);
                    u32 val_66 = detail::readField<u32>(detail::globalPtr(val_65), 0x0);
                    u32 val_67 = ((val_66 >> 2u) & 0x1u);
                    if (!((static_cast<s32>(val_67) == 0))) {
                        detail::writeField<f32>(param_p0, 0x1e4, 0.0f);
                        return detail::globalPtr<ksys::act::ai::ActionBase>(mval_18);
                    } else {
                        u32 res_68 = botw::abi::call<u32>(0x0379241cu,
                                                          detail::addOffset(param_p0, 0x1e4), 1.0f);
                        return detail::globalPtr<ksys::act::ai::ActionBase>(res_68);
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02292ca8, &action_helper_02292ca8);

ksys::act::ai::ActionBase* action_helper_02294a00(void* param_p0, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x4);
    if (!((param_u1 < val_1))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_2);
    }
    u32 val_3 = (param_u1 << 2u);
    u32 val_4 = (val_2 + val_3);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x02294a00, &action_helper_02294a00);

ksys::act::ai::ActionBase* action_helper_02294a1c(u32 param_u0, u32 param_u1) {
    if (!((static_cast<s32>(param_u0) > static_cast<s32>(param_u1)))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u1);
}
BOTW_EXPORT(0x02294a1c, &action_helper_02294a1c);

ksys::act::ai::ActionBase* action_helper_022951e8(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x022951e8, &action_helper_022951e8);

ksys::act::ai::ActionBase* action_helper_022954b8(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x2cu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b38a18u, val_1);
}
BOTW_EXPORT(0x022954b8, &action_helper_022954b8);

ksys::act::ai::ActionBase* action_helper_02296e40(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x2cu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b38a18u, val_1);
}
BOTW_EXPORT(0x02296e40, &action_helper_02296e40);

ksys::act::ai::ActionBase* action_helper_02297298(void* param_p0, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0294e3b8u, val_1);
    if (static_cast<s32>(res_2) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        botw::abi::call<void>(0x030bb668u, detail::addOffset(param_p0, 0x64));
        botw::abi::call<void>(0x0378dc60u,
                              detail::addOffset(detail::addOffset(param_p0, 0x64), 0x3c), res_2);
        detail::writeField<f32>(param_p0, 0xac, 0.0f);
        botw::abi::call<void>(0x030bb69cu, detail::addOffset(param_p0, 0x64));
        u32 res_6 = botw::abi::call<u32>(0x02b38a18u, detail::addOffset(param_p0, 0x54), param_u1);
        if (static_cast<s32>(res_6) == 0) {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        } else {
            u32 res_7 = botw::abi::call<u32>(0x0229ae9cu, param_p0);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_7);
        }
    }
}
BOTW_EXPORT(0x02297298, &action_helper_02297298);

ksys::act::ai::ActionBase* action_helper_0229783c(void* param_p0, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0294e3b8u, val_1);
    if (static_cast<s32>(res_2) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        u32 val_3 = detail::readField<u32>(param_p0, 0x54);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x030bb668u, detail::addOffset(param_p0, 0x68));
        botw::abi::call<void>(0x0378dc60u,
                              detail::addOffset(detail::addOffset(param_p0, 0x68), 0x3c), res_2);
        detail::writeField<f32>(param_p0, 0xb0, fval_4);
        botw::abi::call<void>(0x030bb69cu, detail::addOffset(param_p0, 0x68));
        u32 res_8 = botw::abi::call<u32>(0x02b38a18u, detail::addOffset(param_p0, 0x58), param_u1);
        if (static_cast<s32>(res_8) == 0) {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        } else {
            u32 res_9 = botw::abi::call<u32>(0x0229ae9cu, param_p0);
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_9);
        }
    }
}
BOTW_EXPORT(0x0229783c, &action_helper_0229783c);

ksys::act::ai::ActionBase* action_helper_02297ccc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0294c410u, val_1);
    if (static_cast<s32>(res_2) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        u32 val_3 = detail::readField<u32>(param_p0, 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_3), 0x104);
        u32 res_5 = detail::vcallAt<u32>(param_p0, 0xc, 0x104, res_2);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_5);
    }
}
BOTW_EXPORT(0x02297ccc, &action_helper_02297ccc);

ksys::act::ai::ActionBase* action_helper_0229a3c8(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104894f0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10070000u + 0xffffea50u);
        detail::writeGuest<u32>(0x104894f0u, 0x1u);
        detail::writeGuest<u32>(0x104894f4u, val_2);
    }
    if (!((param_u1 == 0x104894f4u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x104894e8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x104894e8u, 0x1u);
            detail::writeGuest<u32>(0x104894ecu, 0x1006ea40u);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x104894ecu))) {
            u32 gval_5 = detail::readGlobal<u32>(0x104894e0u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x104894e0u, 0x1u);
                detail::writeGuest<u32>(0x104894e4u, 0x1006ea30u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x104894e4u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10070000u + 0xffffea20u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x1006ea10u);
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
BOTW_EXPORT(0x0229a3c8, &action_helper_0229a3c8);

ksys::act::ai::ActionBase* action_helper_0229ae48(void* param_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02297e04u, param_p0);
    u32 val_2 = (0x10260000u + 0x3910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1006ef14u);
    u32 res_3 = botw::abi::call<u32>(0x030e9b44u, param_p0, detail::addOffset(param_p0, 0x2c),
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x0229ae48, &action_helper_0229ae48);

ksys::act::ai::ActionBase* action_helper_0229afb8(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10489528u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10489528u, 0x1u);
        detail::writeGuest<u32>(0x1048952cu, 0x1006eeecu);
    }
    if (!((param_u1 == 0x1048952cu))) {
        u32 gval_2 = detail::readGlobal<u32>(0x104894f8u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x104894f8u, 0x1u);
            detail::writeGuest<u32>(0x104894fcu, 0x1006ee94u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x104894fcu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x104894f0u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeGuest<u32>(0x104894f0u, 0x1u);
                detail::writeGuest<u32>(0x104894f4u, 0x1006ee84u);
            }
            u32 mval_5 = 0u;
            if (!((param_u1 == 0x104894f4u))) {
                u32 gval_6 = detail::readGlobal<u32>(0x104894e8u);
                if (!(!((static_cast<s32>(gval_6) == 0)))) {
                    detail::writeGuest<u32>(0x104894e8u, 0x1u);
                    detail::writeGuest<u32>(0x104894ecu, 0x1006ee74u);
                }
                u32 mval_7 = 0u;
                if (!((param_u1 == 0x104894ecu))) {
                    u32 gval_8 = detail::readGlobal<u32>(0x104894e0u);
                    if (!(!((static_cast<s32>(gval_8) == 0)))) {
                        detail::writeGuest<u32>(0x104894e0u, 0x1u);
                        detail::writeGuest<u32>(0x104894e4u, 0x1006ee64u);
                    }
                    u32 mval_9 = 0u;
                    if (!((param_u1 == 0x104894e4u))) {
                        u32 gval_10 = detail::readGlobal<u32>(0x10485ed4u);
                        u32 val_11 = (0x10480000u + 0x5ed4u);
                        if (!(!((static_cast<s32>(gval_10) == 0)))) {
                            u32 val_12 = (0x10070000u + 0xffffee54u);
                            detail::writeField<u32>(detail::globalPtr(val_11), 0x0, 0x1u);
                            detail::writeGuest<u32>(0x10486d3cu, val_12);
                        }
                        u32 mval_13 = 0u;
                        if (!((param_u1 == 0x10486d3cu))) {
                            u32 gval_14 = detail::readGlobal<u32>(0x10485ed0u);
                            u32 val_15 = (0x10480000u + 0x5ed0u);
                            if (!(!((static_cast<s32>(gval_14) == 0)))) {
                                detail::writeField<u32>(detail::globalPtr(val_15), 0x0, 0x1u);
                                detail::writeGuest<u32>(0x10486d38u, 0x1006ee44u);
                            }
                            u32 val_16 = (param_u1 ^ 0x10486d38u);
                            u32 val_17 = detail::countLeadingZeros(val_16);
                            u32 val_18 = ((val_17 >> 5u) & 0xffu);
                            mval_13 = val_18;
                        } else {
                            mval_13 = 0x1u;
                        }
                        mval_9 = mval_13;
                    } else {
                        mval_9 = 0x1u;
                    }
                    u32 val_19 = (mval_9 & 0xffu);
                    mval_7 = val_19;
                } else {
                    mval_7 = 0x1u;
                }
                mval_5 = mval_7;
            } else {
                mval_5 = 0x1u;
            }
            u32 val_20 = (mval_5 & 0xffu);
            mval_3 = val_20;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_21 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_21);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x0229afb8, &action_helper_0229afb8);

ksys::act::ai::ActionBase* action_helper_0229bbb4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b2a34u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x2a34u);
    detail::writeGuest<f32>(0x104b2a28u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b2a30u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b2a24u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b2a2cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b2a54u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x2a54u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b2a31u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b2a44u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x2a44u);
    detail::writeGuest<f32>(0x104b2a70u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b2a80u, 1.0f);
    detail::writeGuest<f32>(0x104b2aa8u, 0.0f);
    detail::writeGuest<f32>(0x104b2aa4u, 1.0f);
    detail::writeGuest<f32>(0x104b2a90u, 0.5f);
    detail::writeGuest<u32>(0x104b2a20u, 0x0u);
    detail::writeGuest<f32>(0x104b2aacu, 0.0f);
    detail::writeGuest<f32>(0x104b2ab0u, 0.5f);
    detail::writeGuest<f32>(0x104b2ad4u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x2ad4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2a84u, 1.0f);
    detail::writeGuest<f32>(0x104b2a7cu, 1.0f);
    detail::writeGuest<f32>(0x104b2ae4u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x2ae4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2ab8u, 1.0f);
    detail::writeGuest<f32>(0x104b2abcu, 0.0f);
    detail::writeGuest<f32>(0x104b2a88u, 1.0f);
    detail::writeGuest<f32>(0x104b2a8cu, 1.0f);
    detail::writeGuest<f32>(0x104b2a74u, 1.0f);
    detail::writeGuest<f32>(0x104b2a78u, 1.0f);
    detail::writeGuest<f32>(0x104b2a6cu, 0.5f);
    detail::writeGuest<f32>(0x104b2ac0u, 1.0f);
    detail::writeGuest<f32>(0x104b2a68u, 0.5f);
    detail::writeGuest<f32>(0x104b2aa0u, 1.0f);
    detail::writeGuest<f32>(0x104b2a94u, 1.0f);
    detail::writeGuest<f32>(0x104b2a9cu, 0.0f);
    detail::writeGuest<f32>(0x104b2ab4u, 0.0f);
    detail::writeGuest<f32>(0x104b2a98u, 0.0f);
    detail::writeGuest<f32>(0x104b2ac4u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x2ac4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b2af4u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x2af4u);
    detail::writeGuest<f32>(0x104b2a64u, 0.5f);
    detail::writeGuest<f32>(0x104b2b40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2b4cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b2b54u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x2b54u);
    detail::writeGuest<f32>(0x104b2b30u, 0.5f);
    detail::writeGuest<f32>(0x104b2b6cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2b24u, 1.0f);
    detail::writeGuest<f32>(0x104b2b28u, 0.0f);
    detail::writeGuest<f32>(0x104b2b2cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b2b68u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2b64u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b2b48u, 1.0f);
    detail::writeGuest<f32>(0x104b2b44u, 0.0f);
    detail::writeGuest<f32>(0x104b2b50u, 0.5f);
    detail::writeGuest<f32>(0x104b2b10u, 0.5f);
    detail::writeGuest<f32>(0x104b2b04u, 1.0f);
    detail::writeGuest<f32>(0x104b2b08u, 1.0f);
    detail::writeGuest<f32>(0x104b2b0cu, 0.0f);
    detail::writeGuest<f32>(0x104b2b3cu, 1.0f);
    detail::writeGuest<f32>(0x104b2b38u, 1.0f);
    detail::writeGuest<f32>(0x104b2b34u, 0.0f);
    detail::writeGuest<f32>(0x104b2b20u, 1.0f);
    detail::writeGuest<f32>(0x104b2b14u, 1.0f);
    detail::writeGuest<f32>(0x104b2b1cu, 1.0f);
    detail::writeGuest<f32>(0x104b2b18u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0229bbb4, &action_helper_0229bbb4);

ksys::act::ai::ActionBase* action_helper_0229c288(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x2cu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b38a18u, val_1);
}
BOTW_EXPORT(0x0229c288, &action_helper_0229c288);

ksys::act::ai::ActionBase* action_helper_0229c6d0(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(param_p0, 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_5);
    f32 ps0_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    f32 ps1_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x4);
    f32 ps0_8 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_9 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 ps0_10 = static_cast<f32>(static_cast<f64>(ps0_6) - static_cast<f64>(ps0_8));
    f32 ps1_11 = static_cast<f32>(static_cast<f64>(ps1_7) - static_cast<f64>(ps1_9));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, ps0_10);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, ps1_11);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_4), 0x8);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    f32 fval_14 = static_cast<f32>(static_cast<f64>(fval_12) - static_cast<f64>(fval_5));
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_13);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_14);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_15);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_18 = static_cast<f32>(static_cast<f64>(fval_16) * static_cast<f64>(fval_16));
    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_19);
    f32 fval_20 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_17), static_cast<f64>(fval_18)));
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_22 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21), static_cast<f64>(fval_20)));
    if (!(!((static_cast<f64>(fval_22) > static_cast<f64>(0.0f))))) {
        f64 dval_25 = (1.0 / std::sqrt(static_cast<f64>(fval_22)));
        f32 fval_26 = static_cast<f32>(dval_25 * dval_25);
        f32 fval_27 = static_cast<f32>(dval_25 * static_cast<f64>(0.5f));
        f32 fval_28 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_26), static_cast<f64>(fval_22), -(static_cast<f64>(3.0f))));
        f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_28) * static_cast<f64>(fval_27));
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_32 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_33 = static_cast<f32>(static_cast<f64>(fval_30) * static_cast<f64>(fval_29));
        f32 ps0_34 = static_cast<f32>(static_cast<f64>(ps0_31) * static_cast<f64>(fval_29));
        f32 ps1_35 = static_cast<f32>(static_cast<f64>(ps1_32) * static_cast<f64>(fval_29));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_33);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_34);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_35);
    }
    botw::abi::call<void>(0x030bb668u, detail::addOffset(param_p0, 0x3c));
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(param_p0, 0x78, val_37);
    u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(param_p0, 0x7c, val_38);
    u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(param_p0, 0x80, val_39);
    botw::abi::call<void>(0x030bb69cu, detail::addOffset(param_p0, 0x3c));
    u32 res_41 = botw::abi::call<u32>(0x02b38a18u, detail::addOffset(param_p0, 0x2c), param_u1);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_41);
}
BOTW_EXPORT(0x0229c6d0, &action_helper_0229c6d0);

ksys::act::ai::ActionBase* action_helper_022a01c4(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x0223174cu, param_p0);
    u8 flag_2 = detail::readField<u8>(param_p0, 0xb);
    u32 val_3 = (static_cast<u32>(flag_2) | 0x4u);
    detail::writeField<u8>(param_p0, 0xb, static_cast<u8>(val_3));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x022a01c4, &action_helper_022a01c4);

ksys::act::ai::ActionBase* action_helper_022a041c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487928u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10487928u, 0x1u);
        detail::writeGuest<u32>(0x10487924u, 0x10070198u);
    }
    if (!((param_u1 == 0x10487924u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487920u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487920u, 0x1u);
            detail::writeGuest<u32>(0x1048791cu, 0x10070188u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x1048791cu))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x10070178u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10070000u + 0x168u);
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
BOTW_EXPORT(0x022a041c, &action_helper_022a041c);

ksys::act::ai::ActionBase* action_helper_022a0be0(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x4cu);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02b7f3dcu, val_1);
}
BOTW_EXPORT(0x022a0be0, &action_helper_022a0be0);

ksys::act::ai::ActionBase* action_helper_022a10a4(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x022a10a4, &action_helper_022a10a4);

ksys::act::ai::ActionBase* action_helper_022a1364(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = detail::guestAddrOf(param_p0);
    if (!((static_cast<s32>(param_u1) == 0))) {
        u32 val_2 = detail::readField<u32>(param_p0, 0x0);
        u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x437);
        u32 mval_4 = 0u;
        if (static_cast<s32>(static_cast<u32>(flag_3)) == 0) {
            u32 res_5 = botw::abi::call<u32>(0x0344a464u, param_u1);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, res_5);
            u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, res_5);
            u32 mval_7 = res_5;
            if (!((static_cast<s32>(val_6) == 0))) {
                u32 res_8 = botw::abi::call<u32>(0x0344a464u, param_u1);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, res_8);
                u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, res_8);
                u32 mval_10 = res_8;
                if (!((static_cast<s32>(val_9) == 1))) {
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1u);
                    u32 res_11 = botw::abi::call<u32>(0x0344a898u, param_u1,
                                                      detail::addOffset(stack_buf.ptr(), 0x14));
                    mval_10 = res_11;
                }
                mval_7 = mval_10;
            }
            mval_4 = mval_7;
        } else {
            (void)detail::readField<u8>(detail::globalPtr(val_2), 0x437);
            u32 val_15 = detail::readField<u32>(param_p0, 0x10);
            u32 mval_16 = 0u;
            if (!((static_cast<s32>(static_cast<u32>(flag_3)) == 0))) {
                f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_2), 0x474);
                f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
                f32 fval_19 =
                    static_cast<f32>(static_cast<f64>(fval_17) - static_cast<f64>(fval_18));
                f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
                u32 mval_21 = 0u;
                if (!((static_cast<f64>(fval_19) > static_cast<f64>(fval_20)))) {
                    u32 res_22 = botw::abi::call<u32>(0x0344a464u, param_u1);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, res_22);
                    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, res_22);
                    u32 mval_24 = res_22;
                    if (!((static_cast<s32>(val_23) == 0))) {
                        u32 res_25 = botw::abi::call<u32>(0x0344a464u, param_u1);
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, res_25);
                        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                        detail::writeField<u32>(stack_buf.ptr(), 0x20, res_25);
                        u32 mval_27 = res_25;
                        if (!((static_cast<s32>(val_26) == 1))) {
                            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1u);
                            u32 res_28 = botw::abi::call<u32>(
                                0x0344a898u, param_u1, detail::addOffset(stack_buf.ptr(), 0x14));
                            mval_27 = res_28;
                        }
                        mval_24 = mval_27;
                    }
                    mval_21 = mval_24;
                } else {
                    u32 res_29 = botw::abi::call<u32>(0x0344a464u, param_u1);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, res_29);
                    u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, res_29);
                    u32 mval_31 = res_29;
                    if (!((static_cast<s32>(val_30) == 3))) {
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3u);
                        u32 res_32 = botw::abi::call<u32>(0x0344a898u, param_u1,
                                                          detail::addOffset(stack_buf.ptr(), 0x14));
                        mval_31 = res_32;
                    }
                    mval_21 = mval_31;
                }
                mval_16 = mval_21;
            } else {
                f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
                u32 mval_34 = 0u;
                if (!((static_cast<f64>(0.0f) > static_cast<f64>(fval_33)))) {
                    u32 res_35 = botw::abi::call<u32>(0x0344a464u, param_u1);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, res_35);
                    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, res_35);
                    u32 mval_37 = res_35;
                    if (!((static_cast<s32>(val_36) == 0))) {
                        u32 res_38 = botw::abi::call<u32>(0x0344a464u, param_u1);
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, res_38);
                        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                        detail::writeField<u32>(stack_buf.ptr(), 0x20, res_38);
                        u32 mval_40 = res_38;
                        if (!((static_cast<s32>(val_39) == 1))) {
                            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1u);
                            u32 res_41 = botw::abi::call<u32>(
                                0x0344a898u, param_u1, detail::addOffset(stack_buf.ptr(), 0x14));
                            mval_40 = res_41;
                        }
                        mval_37 = mval_40;
                    }
                    mval_34 = mval_37;
                } else {
                    u32 res_42 = botw::abi::call<u32>(0x0344a464u, param_u1);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, res_42);
                    u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, res_42);
                    u32 mval_44 = res_42;
                    if (!((static_cast<s32>(val_43) == 3))) {
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3u);
                        u32 res_45 = botw::abi::call<u32>(0x0344a898u, param_u1,
                                                          detail::addOffset(stack_buf.ptr(), 0x14));
                        mval_44 = res_45;
                    }
                    mval_34 = mval_44;
                }
                mval_16 = mval_34;
            }
            mval_4 = mval_16;
        }
        mval_1 = mval_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x022a1364, &action_helper_022a1364);

ksys::act::ai::ActionBase* action_helper_022a2018(void* param_p0) {
    botw::abi::call<void>(0x02344994u, param_p0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x2c);
    (void)detail::readField<u32>(detail::globalPtr(val_2), 0x5c);
    u32 res_4 = detail::vcallWithThis<u32>(param_p0, 0x2c, 0x5c, detail::addOffset(param_p0, 0x24));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
}
BOTW_EXPORT(0x022a2018, &action_helper_022a2018);

ksys::act::ai::ActionBase* action_helper_022a2134(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10489610u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10489610u, 0x1u);
        detail::writeGuest<u32>(0x10489614u, 0x10070b1cu);
    }
    if (!((param_u1 == 0x10489614u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x104877bcu);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x104877bcu, 0x1u);
            detail::writeGuest<u32>(0x104877c0u, 0x10070b0cu);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x104877c0u))) {
            u32 gval_4 = detail::readGlobal<u32>(0x1048739cu);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeGuest<u32>(0x1048739cu, 0x1u);
                detail::writeGuest<u32>(0x104873a0u, 0x10070afcu);
            }
            u32 mval_5 = 0u;
            if (!((param_u1 == 0x104873a0u))) {
                u32 gval_6 = detail::readGlobal<u32>(0x10487388u);
                if (!(!((static_cast<s32>(gval_6) == 0)))) {
                    detail::writeGuest<u32>(0x10487388u, 0x1u);
                    detail::writeGuest<u32>(0x10487384u, 0x10070aecu);
                }
                u32 mval_7 = 0u;
                if (!((param_u1 == 0x10487384u))) {
                    u32 gval_8 = detail::readGlobal<u32>(0x10487130u);
                    if (!(!((static_cast<s32>(gval_8) == 0)))) {
                        detail::writeGuest<u32>(0x10487130u, 0x1u);
                        detail::writeGuest<u32>(0x10487158u, 0x10070adcu);
                    }
                    u32 mval_9 = 0u;
                    if (!((param_u1 == 0x10487158u))) {
                        u32 gval_10 = detail::readGlobal<u32>(0x10485ed4u);
                        u32 val_11 = (0x10480000u + 0x5ed4u);
                        if (!(!((static_cast<s32>(gval_10) == 0)))) {
                            u32 val_12 = (0x10070000u + 0xaccu);
                            detail::writeField<u32>(detail::globalPtr(val_11), 0x0, 0x1u);
                            detail::writeGuest<u32>(0x10486d3cu, val_12);
                        }
                        u32 mval_13 = 0u;
                        if (!((param_u1 == 0x10486d3cu))) {
                            u32 gval_14 = detail::readGlobal<u32>(0x10485ed0u);
                            u32 val_15 = (0x10480000u + 0x5ed0u);
                            if (!(!((static_cast<s32>(gval_14) == 0)))) {
                                detail::writeField<u32>(detail::globalPtr(val_15), 0x0, 0x1u);
                                detail::writeGuest<u32>(0x10486d38u, 0x10070abcu);
                            }
                            u32 val_16 = (param_u1 ^ 0x10486d38u);
                            u32 val_17 = detail::countLeadingZeros(val_16);
                            u32 val_18 = ((val_17 >> 5u) & 0xffu);
                            mval_13 = val_18;
                        } else {
                            mval_13 = 0x1u;
                        }
                        mval_9 = mval_13;
                    } else {
                        mval_9 = 0x1u;
                    }
                    u32 val_19 = (mval_9 & 0xffu);
                    mval_7 = val_19;
                } else {
                    mval_7 = 0x1u;
                }
                mval_5 = mval_7;
            } else {
                mval_5 = 0x1u;
            }
            u32 val_20 = (mval_5 & 0xffu);
            mval_3 = val_20;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_21 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_21);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022a2134, &action_helper_022a2134);

ksys::act::ai::ActionBase* action_helper_022a68d0() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02344914u);
}
BOTW_EXPORT(0x022a68d0, &action_helper_022a68d0);

ksys::act::ai::ActionBase* action_helper_022a695c() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02344990u);
}
BOTW_EXPORT(0x022a695c, &action_helper_022a695c);

ksys::act::ai::ActionBase* action_helper_022a836c(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b2eb4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2ec4u, 0.0f);
    detail::writeGuest<f32>(0x104b2eb0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b2ec0u, 0.0f);
    detail::writeGuest<f32>(0x104b2ee4u, 0.5f);
    detail::writeGuest<u32>(0x104b2eb8u, 0x8004efu);
    detail::writeGuest<f32>(0x104b2eccu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x2eccu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2ee0u, 0.5f);
    detail::writeGuest<f32>(0x104b2f0cu, 1.0f);
    u32 val_2 = (0x104b0000u + 0x2f0cu);
    detail::writeGuest<f32>(0x104b2ee8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b2f1cu, 1.0f);
    u32 val_3 = (0x104b0000u + 0x2f1cu);
    detail::writeGuest<f32>(0x104b2f08u, 1.0f);
    detail::writeGuest<u32>(0x104b2eacu, 0x0u);
    detail::writeGuest<f32>(0x104b2ef8u, 0.5f);
    detail::writeGuest<f32>(0x104b2eecu, 0.5f);
    detail::writeGuest<f32>(0x104b2ef4u, 0.5f);
    detail::writeGuest<f32>(0x104b2ef0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b2edcu, 0.5f);
    detail::writeGuest<f32>(0x104b2f2cu, 1.0f);
    u32 val_4 = (0x104b0000u + 0x2f2cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b2ebcu, 0.0f);
    detail::writeGuest<f32>(0x104b2ec8u, 1.0f);
    detail::writeGuest<f32>(0x104b2f3cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x2f3cu);
    detail::writeGuest<f32>(0x104b2f04u, 1.0f);
    detail::writeGuest<f32>(0x104b2f00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b2f68u, 1.0f);
    detail::writeGuest<f32>(0x104b2efcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b2fa4u, 1.0f);
    detail::writeGuest<f32>(0x104b2fa0u, 0.0f);
    detail::writeGuest<f32>(0x104b2f78u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b2fc8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b2f58u, 0.5f);
    detail::writeGuest<f32>(0x104b2f4cu, 0.0f);
    detail::writeGuest<f32>(0x104b2f50u, 1.0f);
    detail::writeGuest<f32>(0x104b2f88u, 1.0f);
    detail::writeGuest<f32>(0x104b2f54u, 0.0f);
    detail::writeGuest<f32>(0x104b2f5cu, 0.0f);
    detail::writeGuest<f32>(0x104b2fdcu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x2fdcu);
    detail::writeGuest<f32>(0x104b2ff4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2f60u, 0.0f);
    detail::writeGuest<f32>(0x104b2f9cu, 1.0f);
    detail::writeGuest<f32>(0x104b2fc4u, 1.0f);
    detail::writeGuest<f32>(0x104b2ff0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2fd4u, 1.0f);
    detail::writeGuest<f32>(0x104b2f98u, 0.5f);
    detail::writeGuest<f32>(0x104b2fa8u, 1.0f);
    detail::writeGuest<f32>(0x104b2f94u, 0.0f);
    detail::writeGuest<f32>(0x104b2f90u, 1.0f);
    detail::writeGuest<f32>(0x104b2f8cu, 1.0f);
    detail::writeGuest<f32>(0x104b2fecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b2f7cu, 1.0f);
    detail::writeGuest<f32>(0x104b2f84u, 0.0f);
    detail::writeGuest<f32>(0x104b2f80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b2fc0u, 1.0f);
    detail::writeGuest<f32>(0x104b2fbcu, 0.0f);
    detail::writeGuest<f32>(0x104b2fd0u, 1.0f);
    detail::writeGuest<f32>(0x104b2fccu, 0.0f);
    detail::writeGuest<f32>(0x104b2fd8u, 0.5f);
    detail::writeGuest<f32>(0x104b2facu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x2facu);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b2f70u, 0.0f);
    detail::writeGuest<f32>(0x104b2f74u, 1.0f);
    detail::writeGuest<f32>(0x104b2f6cu, 0.0f);
    detail::writeGuest<f32>(0x104b2f64u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104b2f5cu);
}
BOTW_EXPORT(0x022a836c, &action_helper_022a836c);

ksys::act::ai::ActionBase* action_helper_022a8a40(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b2ff8u, 0x0u);
    detail::writeGuest<f32>(0x104b3030u, 0.5f);
    detail::writeGuest<f32>(0x104b3038u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x3038u);
    detail::writeGuest<f32>(0x104b302cu, 0.5f);
    detail::writeGuest<f32>(0x104b3000u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b306cu, 0.0f);
    detail::writeGuest<f32>(0x104b3068u, 1.0f);
    detail::writeGuest<f32>(0x104b3070u, 0.0f);
    detail::writeGuest<f32>(0x104b3024u, 0.5f);
    detail::writeGuest<f32>(0x104b3028u, 0.5f);
    detail::writeGuest<f32>(0x104b3034u, 1.0f);
    detail::writeGuest<f32>(0x104b3020u, 0.0f);
    detail::writeGuest<f32>(0x104b3018u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3010u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b301cu, 0.0f);
    detail::writeGuest<f32>(0x104b3064u, 0.5f);
    detail::writeGuest<f32>(0x104b2ffcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b3008u, 0.0f);
    detail::writeGuest<f32>(0x104b3060u, 1.0f);
    detail::writeGuest<f32>(0x104b305cu, 1.0f);
    detail::writeGuest<f32>(0x104b300cu, 0.0f);
    detail::writeGuest<f32>(0x104b3054u, 1.0f);
    detail::writeGuest<f32>(0x104b3078u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x3078u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b3014u, 1.0f);
    detail::writeGuest<u32>(0x104b3004u, 0x8004efu);
    detail::writeGuest<f32>(0x104b3048u, 1.0f);
    detail::writeGuest<f32>(0x104b3088u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x3088u);
    detail::writeGuest<f32>(0x104b3058u, 1.0f);
    detail::writeGuest<f32>(0x104b3050u, 1.0f);
    detail::writeGuest<f32>(0x104b304cu, 1.0f);
    detail::writeGuest<f32>(0x104b3074u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b30fcu, 0.0f);
    detail::writeGuest<f32>(0x104b30f8u, 1.0f);
    detail::writeGuest<f32>(0x104b30b4u, 1.0f);
    detail::writeGuest<f32>(0x104b30b0u, 1.0f);
    detail::writeGuest<f32>(0x104b30acu, 0.0f);
    detail::writeGuest<f32>(0x104b30e4u, 0.5f);
    detail::writeGuest<f32>(0x104b30a8u, 0.0f);
    detail::writeGuest<f32>(0x104b30c4u, 0.5f);
    detail::writeGuest<f32>(0x104b3098u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x3098u);
    detail::writeGuest<f32>(0x104b30e8u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x30e8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b30b8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b30d8u, 1.0f);
    detail::writeGuest<f32>(0x104b30dcu, 1.0f);
    detail::writeGuest<f32>(0x104b30e0u, 0.0f);
    detail::writeGuest<f32>(0x104b3108u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3108u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b30bcu, 0.0f);
    detail::writeGuest<f32>(0x104b30c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b3100u, 1.0f);
    detail::writeGuest<f32>(0x104b3128u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x3128u);
    detail::writeGuest<f32>(0x104b3140u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b313cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3138u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b30d4u, 1.0f);
    detail::writeGuest<f32>(0x104b30ccu, 1.0f);
    detail::writeGuest<f32>(0x104b30d0u, 0.0f);
    detail::writeGuest<f32>(0x104b30c8u, 1.0f);
    detail::writeGuest<f32>(0x104b3118u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x3118u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b3104u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022a8a40, &action_helper_022a8a40);

ksys::act::ai::ActionBase* action_helper_022a92ec(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b3144u, 0x0u);
    detail::writeGuest<f32>(0x104b317cu, 0.5f);
    detail::writeGuest<f32>(0x104b3184u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x3184u);
    detail::writeGuest<f32>(0x104b3178u, 0.5f);
    detail::writeGuest<f32>(0x104b314cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b31b8u, 0.0f);
    detail::writeGuest<f32>(0x104b31b4u, 1.0f);
    detail::writeGuest<f32>(0x104b31bcu, 0.0f);
    detail::writeGuest<f32>(0x104b3170u, 0.5f);
    detail::writeGuest<f32>(0x104b3174u, 0.5f);
    detail::writeGuest<f32>(0x104b3180u, 1.0f);
    detail::writeGuest<f32>(0x104b316cu, 0.0f);
    detail::writeGuest<f32>(0x104b3164u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b315cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b3168u, 0.0f);
    detail::writeGuest<f32>(0x104b31b0u, 0.5f);
    detail::writeGuest<f32>(0x104b3148u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b3154u, 0.0f);
    detail::writeGuest<f32>(0x104b31acu, 1.0f);
    detail::writeGuest<f32>(0x104b31a8u, 1.0f);
    detail::writeGuest<f32>(0x104b3158u, 0.0f);
    detail::writeGuest<f32>(0x104b31a0u, 1.0f);
    detail::writeGuest<f32>(0x104b31c4u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x31c4u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b3160u, 1.0f);
    detail::writeGuest<u32>(0x104b3150u, 0x8004efu);
    detail::writeGuest<f32>(0x104b3194u, 1.0f);
    detail::writeGuest<f32>(0x104b31d4u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x31d4u);
    detail::writeGuest<f32>(0x104b31a4u, 1.0f);
    detail::writeGuest<f32>(0x104b319cu, 1.0f);
    detail::writeGuest<f32>(0x104b3198u, 1.0f);
    detail::writeGuest<f32>(0x104b31c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b3248u, 0.0f);
    detail::writeGuest<f32>(0x104b3244u, 1.0f);
    detail::writeGuest<f32>(0x104b3200u, 1.0f);
    detail::writeGuest<f32>(0x104b31fcu, 1.0f);
    detail::writeGuest<f32>(0x104b31f8u, 0.0f);
    detail::writeGuest<f32>(0x104b3230u, 0.5f);
    detail::writeGuest<f32>(0x104b31f4u, 0.0f);
    detail::writeGuest<f32>(0x104b3210u, 0.5f);
    detail::writeGuest<f32>(0x104b31e4u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x31e4u);
    detail::writeGuest<f32>(0x104b3234u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x3234u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3204u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b3224u, 1.0f);
    detail::writeGuest<f32>(0x104b3228u, 1.0f);
    detail::writeGuest<f32>(0x104b322cu, 0.0f);
    detail::writeGuest<f32>(0x104b3254u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3254u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b3208u, 0.0f);
    detail::writeGuest<f32>(0x104b320cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b324cu, 1.0f);
    detail::writeGuest<f32>(0x104b3274u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x3274u);
    detail::writeGuest<f32>(0x104b328cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3288u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3284u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3220u, 1.0f);
    detail::writeGuest<f32>(0x104b3218u, 1.0f);
    detail::writeGuest<f32>(0x104b321cu, 0.0f);
    detail::writeGuest<f32>(0x104b3214u, 1.0f);
    detail::writeGuest<f32>(0x104b3264u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x3264u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b3250u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022a92ec, &action_helper_022a92ec);

ksys::act::ai::ActionBase* action_helper_022a9d9c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b32a4u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x32a4u);
    detail::writeGuest<f32>(0x104b3298u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b32a0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b3294u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b329cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b32c4u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x32c4u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b32a1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b32b4u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x32b4u);
    detail::writeGuest<f32>(0x104b32e0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b32f0u, 1.0f);
    detail::writeGuest<f32>(0x104b3318u, 0.0f);
    detail::writeGuest<f32>(0x104b3314u, 1.0f);
    detail::writeGuest<f32>(0x104b3300u, 0.5f);
    detail::writeGuest<u32>(0x104b3290u, 0x0u);
    detail::writeGuest<f32>(0x104b331cu, 0.0f);
    detail::writeGuest<f32>(0x104b3320u, 0.5f);
    detail::writeGuest<f32>(0x104b3344u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x3344u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b32f4u, 1.0f);
    detail::writeGuest<f32>(0x104b32ecu, 1.0f);
    detail::writeGuest<f32>(0x104b3354u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x3354u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3328u, 1.0f);
    detail::writeGuest<f32>(0x104b332cu, 0.0f);
    detail::writeGuest<f32>(0x104b32f8u, 1.0f);
    detail::writeGuest<f32>(0x104b32fcu, 1.0f);
    detail::writeGuest<f32>(0x104b32e4u, 1.0f);
    detail::writeGuest<f32>(0x104b32e8u, 1.0f);
    detail::writeGuest<f32>(0x104b32dcu, 0.5f);
    detail::writeGuest<f32>(0x104b3330u, 1.0f);
    detail::writeGuest<f32>(0x104b32d8u, 0.5f);
    detail::writeGuest<f32>(0x104b3310u, 1.0f);
    detail::writeGuest<f32>(0x104b3304u, 1.0f);
    detail::writeGuest<f32>(0x104b330cu, 0.0f);
    detail::writeGuest<f32>(0x104b3324u, 0.0f);
    detail::writeGuest<f32>(0x104b3308u, 0.0f);
    detail::writeGuest<f32>(0x104b3334u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3334u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b3364u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x3364u);
    detail::writeGuest<f32>(0x104b32d4u, 0.5f);
    detail::writeGuest<f32>(0x104b33b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b33bcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b33c4u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x33c4u);
    detail::writeGuest<f32>(0x104b33a0u, 0.5f);
    detail::writeGuest<f32>(0x104b33dcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3394u, 1.0f);
    detail::writeGuest<f32>(0x104b3398u, 0.0f);
    detail::writeGuest<f32>(0x104b339cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b33d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b33d4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b33b8u, 1.0f);
    detail::writeGuest<f32>(0x104b33b4u, 0.0f);
    detail::writeGuest<f32>(0x104b33c0u, 0.5f);
    detail::writeGuest<f32>(0x104b3380u, 0.5f);
    detail::writeGuest<f32>(0x104b3374u, 1.0f);
    detail::writeGuest<f32>(0x104b3378u, 1.0f);
    detail::writeGuest<f32>(0x104b337cu, 0.0f);
    detail::writeGuest<f32>(0x104b33acu, 1.0f);
    detail::writeGuest<f32>(0x104b33a8u, 1.0f);
    detail::writeGuest<f32>(0x104b33a4u, 0.0f);
    detail::writeGuest<f32>(0x104b3390u, 1.0f);
    detail::writeGuest<f32>(0x104b3384u, 1.0f);
    detail::writeGuest<f32>(0x104b338cu, 1.0f);
    detail::writeGuest<f32>(0x104b3388u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022a9d9c, &action_helper_022a9d9c);

ksys::act::ai::ActionBase* action_helper_022aa9e4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b33f4u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x33f4u);
    detail::writeGuest<f32>(0x104b33e8u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b33f0u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b33e4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b33ecu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3414u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x3414u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b33f1u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b3404u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x3404u);
    detail::writeGuest<f32>(0x104b3430u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3440u, 1.0f);
    detail::writeGuest<f32>(0x104b3468u, 0.0f);
    detail::writeGuest<f32>(0x104b3464u, 1.0f);
    detail::writeGuest<f32>(0x104b3450u, 0.5f);
    detail::writeGuest<u32>(0x104b33e0u, 0x0u);
    detail::writeGuest<f32>(0x104b346cu, 0.0f);
    detail::writeGuest<f32>(0x104b3470u, 0.5f);
    detail::writeGuest<f32>(0x104b3494u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x3494u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3444u, 1.0f);
    detail::writeGuest<f32>(0x104b343cu, 1.0f);
    detail::writeGuest<f32>(0x104b34a4u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x34a4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3478u, 1.0f);
    detail::writeGuest<f32>(0x104b347cu, 0.0f);
    detail::writeGuest<f32>(0x104b3448u, 1.0f);
    detail::writeGuest<f32>(0x104b344cu, 1.0f);
    detail::writeGuest<f32>(0x104b3434u, 1.0f);
    detail::writeGuest<f32>(0x104b3438u, 1.0f);
    detail::writeGuest<f32>(0x104b342cu, 0.5f);
    detail::writeGuest<f32>(0x104b3480u, 1.0f);
    detail::writeGuest<f32>(0x104b3428u, 0.5f);
    detail::writeGuest<f32>(0x104b3460u, 1.0f);
    detail::writeGuest<f32>(0x104b3454u, 1.0f);
    detail::writeGuest<f32>(0x104b345cu, 0.0f);
    detail::writeGuest<f32>(0x104b3474u, 0.0f);
    detail::writeGuest<f32>(0x104b3458u, 0.0f);
    detail::writeGuest<f32>(0x104b3484u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3484u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b34b4u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x34b4u);
    detail::writeGuest<f32>(0x104b3424u, 0.5f);
    detail::writeGuest<f32>(0x104b3500u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b350cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3514u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x3514u);
    detail::writeGuest<f32>(0x104b34f0u, 0.5f);
    detail::writeGuest<f32>(0x104b352cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b34e4u, 1.0f);
    detail::writeGuest<f32>(0x104b34e8u, 0.0f);
    detail::writeGuest<f32>(0x104b34ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b3528u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3524u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b3508u, 1.0f);
    detail::writeGuest<f32>(0x104b3504u, 0.0f);
    detail::writeGuest<f32>(0x104b3510u, 0.5f);
    detail::writeGuest<f32>(0x104b34d0u, 0.5f);
    detail::writeGuest<f32>(0x104b34c4u, 1.0f);
    detail::writeGuest<f32>(0x104b34c8u, 1.0f);
    detail::writeGuest<f32>(0x104b34ccu, 0.0f);
    detail::writeGuest<f32>(0x104b34fcu, 1.0f);
    detail::writeGuest<f32>(0x104b34f8u, 1.0f);
    detail::writeGuest<f32>(0x104b34f4u, 0.0f);
    detail::writeGuest<f32>(0x104b34e0u, 1.0f);
    detail::writeGuest<f32>(0x104b34d4u, 1.0f);
    detail::writeGuest<f32>(0x104b34dcu, 1.0f);
    detail::writeGuest<f32>(0x104b34d8u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022aa9e4, &action_helper_022aa9e4);

ksys::act::ai::ActionBase* action_helper_022ab1f8(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b3530u, 0x0u);
    detail::writeGuest<f32>(0x104b3568u, 0.5f);
    detail::writeGuest<f32>(0x104b3570u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x3570u);
    detail::writeGuest<f32>(0x104b3564u, 0.5f);
    detail::writeGuest<f32>(0x104b3538u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b35a4u, 0.0f);
    detail::writeGuest<f32>(0x104b35a0u, 1.0f);
    detail::writeGuest<f32>(0x104b35a8u, 0.0f);
    detail::writeGuest<f32>(0x104b355cu, 0.5f);
    detail::writeGuest<f32>(0x104b3560u, 0.5f);
    detail::writeGuest<f32>(0x104b356cu, 1.0f);
    detail::writeGuest<f32>(0x104b3558u, 0.0f);
    detail::writeGuest<f32>(0x104b3550u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3548u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b3554u, 0.0f);
    detail::writeGuest<f32>(0x104b359cu, 0.5f);
    detail::writeGuest<f32>(0x104b3534u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b3540u, 0.0f);
    detail::writeGuest<f32>(0x104b3598u, 1.0f);
    detail::writeGuest<f32>(0x104b3594u, 1.0f);
    detail::writeGuest<f32>(0x104b3544u, 0.0f);
    detail::writeGuest<f32>(0x104b358cu, 1.0f);
    detail::writeGuest<f32>(0x104b35b0u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x35b0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b354cu, 1.0f);
    detail::writeGuest<u32>(0x104b353cu, 0x8004efu);
    detail::writeGuest<f32>(0x104b3580u, 1.0f);
    detail::writeGuest<f32>(0x104b35c0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x35c0u);
    detail::writeGuest<f32>(0x104b3590u, 1.0f);
    detail::writeGuest<f32>(0x104b3588u, 1.0f);
    detail::writeGuest<f32>(0x104b3584u, 1.0f);
    detail::writeGuest<f32>(0x104b35acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b3634u, 0.0f);
    detail::writeGuest<f32>(0x104b3630u, 1.0f);
    detail::writeGuest<f32>(0x104b35ecu, 1.0f);
    detail::writeGuest<f32>(0x104b35e8u, 1.0f);
    detail::writeGuest<f32>(0x104b35e4u, 0.0f);
    detail::writeGuest<f32>(0x104b361cu, 0.5f);
    detail::writeGuest<f32>(0x104b35e0u, 0.0f);
    detail::writeGuest<f32>(0x104b35fcu, 0.5f);
    detail::writeGuest<f32>(0x104b35d0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x35d0u);
    detail::writeGuest<f32>(0x104b3620u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x3620u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b35f0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b3610u, 1.0f);
    detail::writeGuest<f32>(0x104b3614u, 1.0f);
    detail::writeGuest<f32>(0x104b3618u, 0.0f);
    detail::writeGuest<f32>(0x104b3640u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3640u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b35f4u, 0.0f);
    detail::writeGuest<f32>(0x104b35f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b3638u, 1.0f);
    detail::writeGuest<f32>(0x104b3660u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x3660u);
    detail::writeGuest<f32>(0x104b3678u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3674u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3670u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b360cu, 1.0f);
    detail::writeGuest<f32>(0x104b3604u, 1.0f);
    detail::writeGuest<f32>(0x104b3608u, 0.0f);
    detail::writeGuest<f32>(0x104b3600u, 1.0f);
    detail::writeGuest<f32>(0x104b3650u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x3650u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b363cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022ab1f8, &action_helper_022ab1f8);

ksys::act::ai::ActionBase* action_helper_022ae534(void* param_p0, void* param_p1, u32 param_u2,
                                                  void* param_p3, void* param_p4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u5;
    (void)param_p6;
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_3);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x90, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_6);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x8c, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x94, val_7);
    u32 res_8 = botw::abi::call<u32>(0x02b62a40u, param_p0, param_p1, param_u2, param_p3, param_p4,
                                     val_4, val_5, param_p7);
    f32 ps0_9 = detail::readField<f32>(detail::globalPtr(res_8), 0x0);
    f32 ps1_10 = detail::readField<f32>(detail::globalPtr(res_8), 0x4);
    f32 ps0_11 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
    f32 ps1_12 = detail::readField<f32>(stack_buf.ptr(), 0x90);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x94);
    f32 ps0_14 = static_cast<f32>(static_cast<f64>(ps0_9) - static_cast<f64>(ps0_11));
    f32 ps1_15 = static_cast<f32>(static_cast<f64>(ps1_10) - static_cast<f64>(ps1_12));
    detail::writeField<f32>(stack_buf.ptr(), 0x50, ps0_14);
    detail::writeField<f32>(stack_buf.ptr(), 0x54, ps1_15);
    f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_8), 0x8);
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x50);
    f32 fval_19 = static_cast<f32>(static_cast<f64>(fval_16) - static_cast<f64>(fval_13));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_17);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_18);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_22 = static_cast<f32>(static_cast<f64>(fval_20) * static_cast<f64>(fval_20));
    detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_19);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x58);
    f32 fval_24 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21), static_cast<f64>(fval_22)));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_23);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_26 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_25), static_cast<f64>(fval_24)));
    if (!(!((static_cast<f64>(fval_26) > static_cast<f64>(0.0f))))) {
        f64 dval_29 = (1.0 / std::sqrt(static_cast<f64>(fval_26)));
        f32 fval_30 = static_cast<f32>(dval_29 * dval_29);
        f32 fval_31 = static_cast<f32>(dval_29 * static_cast<f64>(0.5f));
        f32 fval_32 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_30), static_cast<f64>(fval_26), -(static_cast<f64>(3.0f))));
        f32 fval_33 = static_cast<f32>(static_cast<f64>(fval_32) * static_cast<f64>(fval_31));
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_35 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_36 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_37 = static_cast<f32>(static_cast<f64>(fval_34) * static_cast<f64>(fval_33));
        f32 ps0_38 = static_cast<f32>(static_cast<f64>(ps0_35) * static_cast<f64>(fval_33));
        f32 ps1_39 = static_cast<f32>(static_cast<f64>(ps1_36) * static_cast<f64>(fval_33));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_37);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_38);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_39);
    }
    u32 res_40 = botw::abi::call<u32>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8),
                                      0x10549de8u, detail::addOffset(stack_buf.ptr(), 0x98));
    detail::writeField<f32>(param_p1, 0x4, 0.0f);
    detail::writeField<f32>(param_p1, 0x8, 0.0f);
    f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(param_p1, 0x0, 0.0f);
    u32 val_42 = detail::readField<u32>(param_p0, 0x94);
    f32 fval_43 = (-(fval_41));
    u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0xa0);
    f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x88, val_44);
    f32 fval_46 = (-(fval_45));
    u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x98);
    f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x80, val_47);
    u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x9c);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_46);
    u32 val_50 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    f32 fval_51 = (-(fval_48));
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_43);
    u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x84, val_49);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_51);
    u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_52);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_50);
    f32 ps0_54 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    f32 ps1_55 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_53);
    f32 fval_56 = detail::readField<f32>(detail::globalPtr(val_42), 0x8);
    f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
    f32 ps0_58 = static_cast<f32>(static_cast<f64>(ps0_54) * static_cast<f64>(fval_56));
    f32 ps1_59 = static_cast<f32>(static_cast<f64>(ps1_55) * static_cast<f64>(fval_56));
    f32 ps0_60 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_61 = detail::readField<f32>(param_p1, 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x5c, ps0_58);
    detail::writeField<f32>(stack_buf.ptr(), 0x60, ps1_59);
    u32 val_62 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
    f32 fval_63 = static_cast<f32>(static_cast<f64>(fval_57) * static_cast<f64>(fval_56));
    u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0x60);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_62);
    detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_63);
    u32 val_65 = detail::readField<u32>(stack_buf.ptr(), 0x64);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_64);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_65);
    f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 ps0_67 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_68 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_69 = static_cast<f32>(static_cast<f64>(0.0f) + static_cast<f64>(fval_66));
    detail::writeField<f32>(param_p1, 0x8, fval_69);
    f32 ps0_70 = static_cast<f32>(static_cast<f64>(ps0_60) + static_cast<f64>(ps0_67));
    f32 ps1_71 = static_cast<f32>(static_cast<f64>(ps1_61) + static_cast<f64>(ps1_68));
    detail::writeField<f32>(param_p1, 0x0, ps0_70);
    detail::writeField<f32>(param_p1, 0x4, ps1_71);
    u32 val_72 = detail::readField<u32>(param_p0, 0x94);
    f32 gfval_73 = detail::readGlobal<f32>(0x10549df0u);
    f32 fval_74 = detail::readField<f32>(detail::globalPtr(val_72), 0x4);
    f32 ps0_75 = detail::readGlobal<f32>(0x10549de8u);
    f32 ps1_76 = detail::readGlobal<f32>(0x10549decu);
    f32 fval_77 = static_cast<f32>(static_cast<f64>(gfval_73) * static_cast<f64>(fval_74));
    f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x84);
    f32 ps0_79 = static_cast<f32>(static_cast<f64>(ps0_75) * static_cast<f64>(fval_74));
    f32 ps1_80 = static_cast<f32>(static_cast<f64>(ps1_76) * static_cast<f64>(fval_74));
    detail::writeField<f32>(stack_buf.ptr(), 0x68, ps0_79);
    detail::writeField<f32>(stack_buf.ptr(), 0x6c, ps1_80);
    u32 val_81 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
    detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_77);
    u32 val_82 = detail::readField<u32>(stack_buf.ptr(), 0x70);
    u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x68);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_82);
    f32 fval_84 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_81);
    f32 fval_85 = static_cast<f32>(static_cast<f64>(fval_69) + static_cast<f64>(fval_84));
    f32 fval_86 = detail::readField<f32>(stack_buf.ptr(), 0x80);
    f32 fval_87 = (-(fval_78));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_83);
    f32 ps0_88 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_89 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(param_p1, 0x8, fval_85);
    f32 ps0_90 = static_cast<f32>(static_cast<f64>(ps0_70) + static_cast<f64>(ps0_88));
    f32 ps1_91 = static_cast<f32>(static_cast<f64>(ps1_71) + static_cast<f64>(ps1_89));
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_87);
    u32 val_92 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    detail::writeField<f32>(param_p1, 0x0, ps0_90);
    detail::writeField<f32>(param_p1, 0x4, ps1_91);
    f32 fval_93 = detail::readField<f32>(stack_buf.ptr(), 0x88);
    f32 fval_94 = (-(fval_86));
    u32 val_95 = detail::readField<u32>(param_p0, 0x94);
    f32 fval_96 = (-(fval_93));
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_92);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_96);
    u32 val_97 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_94);
    u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_97);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_98);
    f32 fval_99 = detail::readField<f32>(detail::globalPtr(val_95), 0x0);
    f32 ps0_100 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    f32 ps1_101 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    f32 fval_102 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
    f32 ps0_103 = static_cast<f32>(static_cast<f64>(ps0_100) * static_cast<f64>(fval_99));
    f32 ps1_104 = static_cast<f32>(static_cast<f64>(ps1_101) * static_cast<f64>(fval_99));
    detail::writeField<f32>(stack_buf.ptr(), 0x74, ps0_103);
    detail::writeField<f32>(stack_buf.ptr(), 0x78, ps1_104);
    u32 val_105 = detail::readField<u32>(stack_buf.ptr(), 0x74);
    f32 fval_106 = static_cast<f32>(static_cast<f64>(fval_102) * static_cast<f64>(fval_99));
    u32 val_107 = detail::readField<u32>(stack_buf.ptr(), 0x78);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_105);
    detail::writeField<f32>(stack_buf.ptr(), 0x7c, fval_106);
    u32 val_108 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_107);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_108);
    f32 fval_109 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_110 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_111 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_112 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_113 = static_cast<f32>(static_cast<f64>(fval_110) + static_cast<f64>(fval_109));
    f32 ps0_114 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_115 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 ps0_116 = static_cast<f32>(static_cast<f64>(ps0_111) + static_cast<f64>(ps0_114));
    f32 ps1_117 = static_cast<f32>(static_cast<f64>(ps1_112) + static_cast<f64>(ps1_115));
    detail::writeField<f32>(param_p1, 0x0, ps0_116);
    detail::writeField<f32>(param_p1, 0x4, ps1_117);
    detail::writeField<f32>(param_p1, 0x8, fval_113);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_40);
}
BOTW_EXPORT(0x022ae534, &action_helper_022ae534);

ksys::act::ai::ActionBase* action_helper_022b5128(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x1048658cu);
    u32 val_2 = (0x10480000u + 0x658cu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x104896f4u, 0x10072d48u);
    }
    if (!((param_u1 == 0x104896f4u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048657cu);
        u32 val_4 = (0x10480000u + 0x657cu);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10070000u + 0x2c20u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x104896f0u, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x104896f0u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022b5128, &action_helper_022b5128);

ksys::act::ai::ActionBase* action_helper_022b75ec(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<u32>(0x104b38a0u, 0x0u);
    detail::writeGuest<f32>(0x104b38e0u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x38e0u);
    detail::writeGuest<f32>(0x104b38d8u, 0.5f);
    detail::writeGuest<f32>(0x104b38d4u, 0.5f);
    detail::writeGuest<f32>(0x104b3914u, 0.0f);
    detail::writeGuest<f32>(0x104b38ccu, 0.5f);
    detail::writeGuest<f32>(0x104b3910u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b38c8u, 0.0f);
    detail::writeGuest<f32>(0x104b38c0u, 0.0f);
    detail::writeGuest<f32>(0x104b38c4u, 0.0f);
    detail::writeGuest<f32>(0x104b38d0u, 0.5f);
    detail::writeGuest<f32>(0x104b38dcu, 1.0f);
    detail::writeGuest<f32>(0x104b38a4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b3920u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x3920u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b38b8u, 0.0f);
    detail::writeGuest<f32>(0x104b38b0u, 0.0f);
    detail::writeGuest<f32>(0x104b390cu, 0.5f);
    detail::writeGuest<f32>(0x104b3918u, 0.0f);
    detail::writeGuest<f32>(0x104b38b4u, 0.0f);
    detail::writeGuest<f32>(0x104b38bcu, 1.0f);
    detail::writeGuest<f32>(0x104b38a8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3908u, 1.0f);
    detail::writeGuest<f32>(0x104b3904u, 1.0f);
    detail::writeGuest<f32>(0x104b38fcu, 1.0f);
    detail::writeGuest<u32>(0x104b38acu, 0x8004efu);
    detail::writeGuest<f32>(0x104b3900u, 1.0f);
    detail::writeGuest<f32>(0x104b38f0u, 1.0f);
    detail::writeGuest<f32>(0x104b38f8u, 1.0f);
    detail::writeGuest<f32>(0x104b38f4u, 1.0f);
    detail::writeGuest<f32>(0x104b391cu, 1.0f);
    detail::writeGuest<f32>(0x104b397cu, 1.0f);
    detail::writeGuest<f32>(0x104b39a4u, 0.0f);
    detail::writeGuest<f32>(0x104b3930u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x3930u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b3940u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x3940u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b39a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b395cu, 1.0f);
    detail::writeGuest<f32>(0x104b3958u, 1.0f);
    detail::writeGuest<f32>(0x104b3954u, 0.0f);
    detail::writeGuest<f32>(0x104b39a8u, 1.0f);
    detail::writeGuest<f32>(0x104b3950u, 0.0f);
    detail::writeGuest<f32>(0x104b39acu, 0.5f);
    detail::writeGuest<f32>(0x104b3990u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x3990u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b39c0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x39c0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b396cu, 0.5f);
    detail::writeGuest<f32>(0x104b3960u, 0.0f);
    detail::writeGuest<f32>(0x104b398cu, 0.5f);
    detail::writeGuest<f32>(0x104b39d0u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x39d0u);
    detail::writeGuest<f32>(0x104b39b0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x39b0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3974u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b3978u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3970u, 1.0f);
    detail::writeGuest<u32>(0x104b3884u, 0x10263910u);
    detail::writeGuest<u32>(0x104b3894u, 0x10263910u);
    detail::writeGuest<u32>(0x104b3880u, 0x100736d8u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    detail::writeGuest<u32>(0x104b3890u, 0x10073710u);
    detail::writeGuest<f32>(0x104b3980u, 1.0f);
    detail::writeGuest<u32>(0x104b389cu, 0x10263910u);
    detail::writeGuest<f32>(0x104b3988u, 0.0f);
    detail::writeGuest<u32>(0x104b3898u, 0x1007372cu);
    detail::writeGuest<f32>(0x104b39e0u, 3.4028235e+38f);
    u32 val_9 = (0x104b0000u + 0x39e0u);
    detail::writeGuest<f32>(0x104b3964u, 0.0f);
    detail::writeGuest<u32>(0x104b388cu, 0x10263910u);
    detail::writeGuest<u32>(0x104b3888u, 0x100736f4u);
    detail::writeGuest<f32>(0x104b3984u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x8, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_9), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3968u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104b3980u);
}
BOTW_EXPORT(0x022b75ec, &action_helper_022b75ec);

ksys::act::ai::ActionBase* action_helper_022b78c8(void* param_p0, u32 param_u1) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(param_p0, 0x4);
    if (!((param_u1 < val_1))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_2);
    }
    u32 val_3 = (param_u1 << 2u);
    u32 val_4 = (val_2 + val_3);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x022b78c8, &action_helper_022b78c8);

ksys::act::ai::ActionBase* action_helper_022b889c(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x022b8724u, param_p0);
    detail::writeField<u8>(param_p0, 0x40, static_cast<u8>(0x0u));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x022b889c, &action_helper_022b889c);

ksys::act::ai::ActionBase* action_helper_022b8cbc(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x022b8b2cu, param_p0);
    detail::writeField<u8>(param_p0, 0x40, static_cast<u8>(0x2u));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x022b8cbc, &action_helper_022b8cbc);

ksys::act::ai::ActionBase* action_helper_022b8e80(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x022b8cf0u, param_p0);
    detail::writeField<u8>(param_p0, 0x40, static_cast<u8>(0x1u));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
}
BOTW_EXPORT(0x022b8e80, &action_helper_022b8e80);

ksys::act::ai::ActionBase* action_helper_022bb608(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x2c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(static_cast<u32>(flag_2)) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x2u);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x102u);
}
BOTW_EXPORT(0x022bb608, &action_helper_022bb608);

ksys::act::ai::ActionBase* action_helper_022bc840(void* param_p0, void* param_p1, u32 param_u2,
                                                  void* param_p3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u2;
    (void)param_p3;
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0xa0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p1, 0x20);
    u32 val_2 = detail::readField<u32>(param_p1, 0x0);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 mval_4 = 0u;
    if (static_cast<s32>(static_cast<u32>(flag_3)) == 0) {
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
        u32 val_6 = detail::readField<u32>(param_p1, 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_5);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_7);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_9);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_8);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_12);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_6), 0x4);
        f32 ps0_14 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 ps1_15 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_13);
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_6), 0x8);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_16);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_19 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_20 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_18) - static_cast<f64>(fval_17));
        f32 ps0_22 = static_cast<f32>(static_cast<f64>(ps0_19) - static_cast<f64>(ps0_14));
        f32 ps1_23 = static_cast<f32>(static_cast<f64>(ps1_20) - static_cast<f64>(ps1_15));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_22);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_23);
        f32 fval_24 = static_cast<f32>(static_cast<f64>(fval_21) * static_cast<f64>(fval_21));
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        f32 fval_26 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_25), static_cast<f64>(fval_25), static_cast<f64>(fval_24)));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_21);
        f32 fmv_27 = fval_26;
        if (!(!((static_cast<f64>(fval_26) > static_cast<f64>(0.0f))))) {
            f64 dval_30 = (1.0 / std::sqrt(static_cast<f64>(fval_26)));
            f32 fval_31 = static_cast<f32>(dval_30 * dval_30);
            f32 fval_32 = static_cast<f32>(dval_30 * static_cast<f64>(0.5f));
            f32 fval_33 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_31), static_cast<f64>(fval_26), -(static_cast<f64>(3.0f))));
            f32 fval_34 = static_cast<f32>(static_cast<f64>(fval_33) * static_cast<f64>(fval_32));
            f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_36 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_37 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_38 = static_cast<f32>(static_cast<f64>(fval_35) * static_cast<f64>(fval_34));
            f32 ps0_39 = static_cast<f32>(static_cast<f64>(ps0_36) * static_cast<f64>(fval_34));
            f32 ps1_40 = static_cast<f32>(static_cast<f64>(ps1_37) * static_cast<f64>(fval_34));
            f32 fval_41 = static_cast<f32>(static_cast<f64>(fval_38) * static_cast<f64>(fval_38));
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_39);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_40);
            f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_43 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_42), static_cast<f64>(fval_42), static_cast<f64>(fval_41)));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_38);
            fmv_27 = fval_43;
        }
        if (static_cast<f64>(fmv_27) > static_cast<f64>(0.0f)) {
            f64 dval_48 = (1.0 / std::sqrt(static_cast<f64>(fmv_27)));
            f32 fval_49 = static_cast<f32>(dval_48 * dval_48);
            f32 fval_50 = static_cast<f32>(dval_48 * static_cast<f64>(0.5f));
            f32 fval_51 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_49), static_cast<f64>(fmv_27), -(static_cast<f64>(3.0f))));
            f32 fval_52 = static_cast<f32>(static_cast<f64>(fval_51) * static_cast<f64>(fval_50));
            f32 fval_53 = static_cast<f32>(static_cast<f64>(fval_52) * static_cast<f64>(fmv_27));
            if (!((static_cast<f64>(fval_53) > static_cast<f64>(0.0f)))) {
                f32 fval_58 = detail::readField<f32>(detail::globalPtr(val_2), 0x200);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_58);
                f32 fval_59 = detail::readField<f32>(detail::globalPtr(val_2), 0x210);
                f32 fval_60 =
                    static_cast<f32>(static_cast<f64>(fval_59) * static_cast<f64>(fval_59));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_59);
                f32 fval_61 = detail::readField<f32>(detail::globalPtr(val_2), 0x220);
                f32 fval_62 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_58), static_cast<f64>(fval_58),
                                              static_cast<f64>(fval_60)));
                f32 fval_63 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_61), static_cast<f64>(fval_61),
                                              static_cast<f64>(fval_62)));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_61);
                if (!(!((static_cast<f64>(fval_63) > static_cast<f64>(0.0f))))) {
                    f64 dval_66 = (1.0 / std::sqrt(static_cast<f64>(fval_63)));
                    f32 fval_67 = static_cast<f32>(dval_66 * dval_66);
                    f32 fval_68 = static_cast<f32>(dval_66 * static_cast<f64>(0.5f));
                    f32 fval_69 = static_cast<f32>(-std::fma(static_cast<f64>(fval_67),
                                                             static_cast<f64>(fval_63),
                                                             -(static_cast<f64>(3.0f))));
                    f32 fval_70 =
                        static_cast<f32>(static_cast<f64>(fval_69) * static_cast<f64>(fval_68));
                    f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 ps0_72 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_73 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_74 =
                        static_cast<f32>(static_cast<f64>(fval_71) * static_cast<f64>(fval_70));
                    f32 ps0_75 =
                        static_cast<f32>(static_cast<f64>(ps0_72) * static_cast<f64>(fval_70));
                    f32 ps1_76 =
                        static_cast<f32>(static_cast<f64>(ps1_73) * static_cast<f64>(fval_70));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_74);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_75);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_76);
                }
            }
        } else {
            f32 fval_77 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fmv_27));
            if (!((static_cast<f64>(fval_77) > static_cast<f64>(0.0f)))) {
                f32 fval_82 = detail::readField<f32>(detail::globalPtr(val_2), 0x200);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_82);
                f32 fval_83 = detail::readField<f32>(detail::globalPtr(val_2), 0x210);
                f32 fval_84 =
                    static_cast<f32>(static_cast<f64>(fval_83) * static_cast<f64>(fval_83));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_83);
                f32 fval_85 = detail::readField<f32>(detail::globalPtr(val_2), 0x220);
                f32 fval_86 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_82), static_cast<f64>(fval_82),
                                              static_cast<f64>(fval_84)));
                f32 fval_87 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_85), static_cast<f64>(fval_85),
                                              static_cast<f64>(fval_86)));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_85);
                if (!(!((static_cast<f64>(fval_87) > static_cast<f64>(0.0f))))) {
                    f64 dval_90 = (1.0 / std::sqrt(static_cast<f64>(fval_87)));
                    f32 fval_91 = static_cast<f32>(dval_90 * dval_90);
                    f32 fval_92 = static_cast<f32>(dval_90 * static_cast<f64>(0.5f));
                    f32 fval_93 = static_cast<f32>(-std::fma(static_cast<f64>(fval_91),
                                                             static_cast<f64>(fval_87),
                                                             -(static_cast<f64>(3.0f))));
                    f32 fval_94 =
                        static_cast<f32>(static_cast<f64>(fval_93) * static_cast<f64>(fval_92));
                    f32 fval_95 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 ps0_96 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 ps1_97 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_98 =
                        static_cast<f32>(static_cast<f64>(fval_95) * static_cast<f64>(fval_94));
                    f32 ps0_99 =
                        static_cast<f32>(static_cast<f64>(ps0_96) * static_cast<f64>(fval_94));
                    f32 ps1_100 =
                        static_cast<f32>(static_cast<f64>(ps1_97) * static_cast<f64>(fval_94));
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_98);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_99);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_100);
                }
            } else {
            }
        }
        botw::abi::call<void>(0x037d02b4u, detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u, 0x10549dd0u);
        u32 val_102 = detail::readField<u32>(param_p1, 0x2c);
        u32 val_103 = detail::readField<u32>(detail::globalPtr(val_102), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_103);
        u32 val_104 = detail::readField<u32>(detail::globalPtr(val_102), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_104);
        f32 fval_105 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_106 = detail::readField<u32>(detail::globalPtr(val_102), 0x8);
        f32 fval_107 = static_cast<f32>(static_cast<f64>(fval_105) * static_cast<f64>(fval_105));
        f32 fval_108 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_106);
        f32 fval_109 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_108), static_cast<f64>(fval_108), static_cast<f64>(fval_107)));
        f32 fval_110 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_111 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_110), static_cast<f64>(fval_110), static_cast<f64>(fval_109)));
        if (!(!((static_cast<f64>(fval_111) > static_cast<f64>(0.0f))))) {
            f64 dval_112 = (1.0 / std::sqrt(static_cast<f64>(fval_111)));
            f32 fval_113 = static_cast<f32>(dval_112 * dval_112);
            f32 fval_114 = static_cast<f32>(dval_112 * static_cast<f64>(0.5f));
            f32 fval_115 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_113), static_cast<f64>(fval_111), -(static_cast<f64>(3.0f))));
            f32 fval_116 =
                static_cast<f32>(static_cast<f64>(fval_115) * static_cast<f64>(fval_114));
            f32 fval_117 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 ps0_118 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 ps1_119 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_120 =
                static_cast<f32>(static_cast<f64>(fval_117) * static_cast<f64>(fval_116));
            f32 ps0_121 = static_cast<f32>(static_cast<f64>(ps0_118) * static_cast<f64>(fval_116));
            f32 ps1_122 = static_cast<f32>(static_cast<f64>(ps1_119) * static_cast<f64>(fval_116));
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_120);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_121);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_122);
        }
        u32 res_123 = botw::abi::call<u32>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x38),
                                           detail::addOffset(stack_buf.ptr(), 0x14),
                                           detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_124 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        u32 val_125 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u32 val_126 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(param_p0, 0x0, val_125);
        detail::writeField<u32>(param_p0, 0x8, val_126);
        detail::writeField<u32>(param_p0, 0x4, val_124);
        mval_4 = res_123;
    } else {
        u32 val_127 = detail::readField<u32>(param_p1, 0x2c);
        u32 val_128 = detail::readField<u32>(detail::globalPtr(val_127), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_128);
        u32 val_129 = detail::readField<u32>(detail::globalPtr(val_127), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_129);
        f32 fval_130 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_131 = detail::readField<u32>(detail::globalPtr(val_127), 0x8);
        f32 fval_132 = static_cast<f32>(static_cast<f64>(fval_130) * static_cast<f64>(fval_130));
        f32 fval_133 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_131);
        f32 fval_134 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_133), static_cast<f64>(fval_133), static_cast<f64>(fval_132)));
        f32 fval_135 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_136 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_135), static_cast<f64>(fval_135), static_cast<f64>(fval_134)));
        if (!(!((static_cast<f64>(fval_136) > static_cast<f64>(0.0f))))) {
            f64 dval_139 = (1.0 / std::sqrt(static_cast<f64>(fval_136)));
            f32 fval_140 = static_cast<f32>(dval_139 * dval_139);
            f32 fval_141 = static_cast<f32>(dval_139 * static_cast<f64>(0.5f));
            f32 fval_142 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_140), static_cast<f64>(fval_136), -(static_cast<f64>(3.0f))));
            f32 fval_143 =
                static_cast<f32>(static_cast<f64>(fval_142) * static_cast<f64>(fval_141));
            f32 fval_144 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 ps0_145 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 ps1_146 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_147 =
                static_cast<f32>(static_cast<f64>(fval_144) * static_cast<f64>(fval_143));
            f32 ps0_148 = static_cast<f32>(static_cast<f64>(ps0_145) * static_cast<f64>(fval_143));
            f32 ps1_149 = static_cast<f32>(static_cast<f64>(ps1_146) * static_cast<f64>(fval_143));
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_147);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_148);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_149);
        }
        u32 val_150 = (val_2 + 0x1f8u);
        u32 res_151 =
            botw::abi::call<u32>(0x03c6fe08u, val_150, detail::addOffset(stack_buf.ptr(), 0x14),
                                 detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_152 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u32 val_153 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(param_p0, 0x0, val_152);
        u32 val_154 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(param_p0, 0x4, val_153);
        detail::writeField<u32>(param_p0, 0x8, val_154);
        mval_4 = res_151;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_4);
}
BOTW_EXPORT(0x022bc840, &action_helper_022bc840);

ksys::act::ai::ActionBase* action_helper_022bde4c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x104877e0u);
    u32 val_2 = (0x10480000u + 0x77e0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10070000u + 0x3f7cu);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x104877dcu, val_3);
    }
    if (!((param_u1 == 0x104877dcu))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10073ec4u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022bde4c, &action_helper_022bde4c);

ksys::act::ai::ActionBase* action_helper_022bdec4(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104877e8u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10070000u + 0x3facu);
        detail::writeGuest<u32>(0x104877e8u, 0x1u);
        detail::writeGuest<u32>(0x104877e4u, val_2);
    }
    if (!((param_u1 == 0x104877e4u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x104877e0u);
        u32 val_4 = (0x10480000u + 0x77e0u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10070000u + 0x3f7cu);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x104877dcu, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x104877dcu))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10070000u + 0x3ec4u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022bdec4, &action_helper_022bdec4);

ksys::act::ai::ActionBase* action_helper_022c0418(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x70);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = (static_cast<u32>(flag_3) ^ static_cast<u32>(gflag_2));
    u32 val_5 = (val_4 + 0xffffffffu);
    u32 val_6 =
        (~(val_5) + val_4 + static_cast<u32>(((static_cast<u64>(val_4) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_6);
}
BOTW_EXPORT(0x022c0418, &action_helper_022c0418);

ksys::act::ai::ActionBase* action_helper_022c0458(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x80);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = (static_cast<u32>(flag_3) ^ static_cast<u32>(gflag_2));
    u32 val_5 = (val_4 + 0xffffffffu);
    u32 val_6 =
        (~(val_5) + val_4 + static_cast<u32>(((static_cast<u64>(val_4) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_6);
}
BOTW_EXPORT(0x022c0458, &action_helper_022c0458);

ksys::act::ai::ActionBase* action_helper_022c0660(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x11c);
    u32 res_3 = detail::vcallAt<u32>(param_p0, 0xc, 0x11c, param_u1, param_u2, param_u3, param_u4,
                                     param_u5, param_p6, param_p7);
    if (!((static_cast<s32>(res_3) == 0))) {
        u32 val_4 = detail::readField<u32>(param_p0, 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_4), 0x104);
        detail::vcallAt<void>(param_p0, 0xc, 0x104);
    }
    u32 val_7 = detail::readField<u32>(param_p0, 0x0);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x270);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x268);
    f32 fval_10 = static_cast<f32>(static_cast<f64>(fval_8) * static_cast<f64>(fval_8));
    f32 fval_11 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9), static_cast<f64>(fval_10)));
    f32 fmv_12 = 0.0f;
    if (!(!((static_cast<f64>(fval_11) > static_cast<f64>(0.0f))))) {
        f64 dval_13 = (1.0 / std::sqrt(static_cast<f64>(fval_11)));
        f32 fval_14 = static_cast<f32>(dval_13 * dval_13);
        f32 fval_15 = static_cast<f32>(dval_13 * static_cast<f64>(0.5f));
        f32 fval_16 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_14), static_cast<f64>(fval_11), -(static_cast<f64>(3.0f))));
        f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_16) * static_cast<f64>(fval_15));
        fmv_12 = fval_17;
    }
    f32 fval_18 = static_cast<f32>(static_cast<f64>(fmv_12) * static_cast<f64>(fval_11));
    u32 val_19 = detail::readField<u32>(param_p0, 0x0);
    detail::writeField<f32>(param_p0, 0x30, fval_18);
    detail::writeField<f32>(param_p0, 0x2c, fval_18);
    u32 res_20 = botw::abi::call<u32>(0x02b7f998u, detail::addOffset(param_p0, 0x38), val_19);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_20);
}
BOTW_EXPORT(0x022c0660, &action_helper_022c0660);

ksys::act::ai::ActionBase* action_helper_022c0b48(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x114);
    detail::vcallAt<void>(param_p0, 0xc, 0x114);
    u32 val_4 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_4), 0x15c);
    u32 res_6 = detail::vcallAt<u32>(param_p0, 0xc, 0x15c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_6);
}
BOTW_EXPORT(0x022c0b48, &action_helper_022c0b48);

ksys::act::ai::ActionBase* action_helper_022c1920(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048775cu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10070000u + 0x4740u);
        detail::writeGuest<u32>(0x1048775cu, 0x1u);
        detail::writeGuest<u32>(0x10487758u, val_2);
    }
    if (!((param_u1 == 0x10487758u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x10074730u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x10074720u);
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
BOTW_EXPORT(0x022c1920, &action_helper_022c1920);

ksys::act::ai::ActionBase* action_helper_022c5518(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10487528u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10070000u + 0x54ccu);
        detail::writeGuest<u32>(0x10487528u, 0x1u);
        detail::writeGuest<u32>(0x1048752cu, val_2);
    }
    if (!((param_u1 == 0x1048752cu))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10487520u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x10487520u, 0x1u);
            detail::writeGuest<u32>(0x10487524u, 0x100754bcu);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x10487524u))) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487130u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x10487130u, 0x1u);
                detail::writeGuest<u32>(0x10487158u, 0x100754acu);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10487158u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10070000u + 0x549cu);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x1007548cu);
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
BOTW_EXPORT(0x022c5518, &action_helper_022c5518);

ksys::act::ai::ActionBase* action_helper_022c57a4() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x023b9b40u);
}
BOTW_EXPORT(0x022c57a4, &action_helper_022c57a4);

ksys::act::ai::ActionBase* action_helper_022c5878() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x023ba028u);
}
BOTW_EXPORT(0x022c5878, &action_helper_022c5878);

ksys::act::ai::ActionBase* action_helper_022c5968() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022c5968, &action_helper_022c5968);

ksys::act::ai::ActionBase* action_helper_022c5970(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048982cu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x1048982cu, 0x1u);
        detail::writeGuest<u32>(0x10489830u, 0x10075648u);
    }
    if (!((param_u1 == 0x10489830u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10489824u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10489824u, 0x1u);
            detail::writeGuest<u32>(0x10489828u, 0x10075638u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10489828u))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x10075628u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10070000u + 0x5618u);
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
BOTW_EXPORT(0x022c5970, &action_helper_022c5970);

ksys::act::ai::ActionBase* action_helper_022c881c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b3cccu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b3cc8u, 0x0u);
    detail::writeGuest<f32>(0x104b3d0cu, 0.5f);
    u32 val_1 = (0x104b0000u + 0x3d0cu);
    detail::writeGuest<u32>(0x104b3cd4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3cdcu, 0.0f);
    u32 val_2 = (0x104b0000u + 0x3cdcu);
    detail::writeGuest<f32>(0x104b3cd0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b3d28u, 1.0f);
    detail::writeGuest<f32>(0x104b3d1cu, 1.0f);
    detail::writeGuest<f32>(0x104b3d44u, 0.0f);
    detail::writeGuest<f32>(0x104b3d40u, 0.0f);
    detail::writeGuest<f32>(0x104b3cf4u, 0.0f);
    detail::writeGuest<f32>(0x104b3d34u, 1.0f);
    detail::writeGuest<f32>(0x104b3d3cu, 1.0f);
    detail::writeGuest<f32>(0x104b3d30u, 1.0f);
    detail::writeGuest<f32>(0x104b3cf0u, 0.0f);
    detail::writeGuest<f32>(0x104b3d2cu, 1.0f);
    detail::writeGuest<u8>(0x104b3cd9u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b3d24u, 1.0f);
    detail::writeGuest<f32>(0x104b3d20u, 1.0f);
    detail::writeGuest<f32>(0x104b3cecu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x104b3cd8u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3d08u, 1.0f);
    detail::writeGuest<f32>(0x104b3d04u, 0.5f);
    detail::writeGuest<f32>(0x104b3d00u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b3d4cu, 1.0f);
    u32 val_3 = (0x104b0000u + 0x3d4cu);
    detail::writeGuest<f32>(0x104b3cfcu, 0.5f);
    detail::writeGuest<f32>(0x104b3d38u, 0.5f);
    detail::writeGuest<f32>(0x104b3cf8u, 0.5f);
    detail::writeGuest<f32>(0x104b3d88u, 1.0f);
    detail::writeGuest<f32>(0x104b3d5cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x3d5cu);
    detail::writeGuest<f32>(0x104b3da8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b3dbcu, 1.0f);
    u32 val_5 = (0x104b0000u + 0x3dbcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b3d48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3d78u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b3d6cu, 0.0f);
    detail::writeGuest<f32>(0x104b3de4u, 1.0f);
    detail::writeGuest<f32>(0x104b3de0u, 1.0f);
    detail::writeGuest<f32>(0x104b3ddcu, 0.0f);
    detail::writeGuest<f32>(0x104b3decu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3decu);
    detail::writeGuest<f32>(0x104b3da4u, 0.0f);
    detail::writeGuest<f32>(0x104b3d70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b3d74u, 0.0f);
    detail::writeGuest<f32>(0x104b3d98u, 0.5f);
    detail::writeGuest<f32>(0x104b3da0u, 1.0f);
    detail::writeGuest<f32>(0x104b3e04u, 0.0f);
    detail::writeGuest<f32>(0x104b3d9cu, 1.0f);
    detail::writeGuest<f32>(0x104b3d7cu, 0.0f);
    detail::writeGuest<f32>(0x104b3d80u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3db4u, 0.0f);
    detail::writeGuest<f32>(0x104b3db0u, 1.0f);
    detail::writeGuest<f32>(0x104b3dacu, 1.0f);
    detail::writeGuest<f32>(0x104b3db8u, 0.5f);
    detail::writeGuest<f32>(0x104b3d84u, 1.0f);
    detail::writeGuest<f32>(0x104b3e00u, 0.0f);
    detail::writeGuest<f32>(0x104b3dfcu, 0.0f);
    detail::writeGuest<f32>(0x104b3d8cu, 0.0f);
    detail::writeGuest<f32>(0x104b3d94u, 1.0f);
    detail::writeGuest<f32>(0x104b3e08u, 0.0f);
    detail::writeGuest<f32>(0x104b3dd8u, 0.5f);
    detail::writeGuest<f32>(0x104b3e0cu, 3.4028235e+38f);
    u32 val_7 = (0x104b0000u + 0x3e0cu);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3d90u, 0.0f);
    detail::writeGuest<f32>(0x104b3dd4u, 1.0f);
    detail::writeGuest<f32>(0x104b3dd0u, 0.0f);
    detail::writeGuest<f32>(0x104b3dccu, 1.0f);
    detail::writeGuest<f32>(0x104b3de8u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022c881c, &action_helper_022c881c);

ksys::act::ai::ActionBase* action_helper_022c8cbc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b3e2cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x3e2cu);
    detail::writeGuest<f32>(0x104b3e20u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b3e28u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b3e1cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b3e24u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3e4cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x3e4cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b3e29u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b3e3cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x3e3cu);
    detail::writeGuest<f32>(0x104b3e68u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3e78u, 1.0f);
    detail::writeGuest<f32>(0x104b3ea0u, 0.0f);
    detail::writeGuest<f32>(0x104b3e9cu, 1.0f);
    detail::writeGuest<f32>(0x104b3e88u, 0.5f);
    detail::writeGuest<u32>(0x104b3e18u, 0x0u);
    detail::writeGuest<f32>(0x104b3ea4u, 0.0f);
    detail::writeGuest<f32>(0x104b3ea8u, 0.5f);
    detail::writeGuest<f32>(0x104b3eccu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x3eccu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3e7cu, 1.0f);
    detail::writeGuest<f32>(0x104b3e74u, 1.0f);
    detail::writeGuest<f32>(0x104b3edcu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x3edcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3eb0u, 1.0f);
    detail::writeGuest<f32>(0x104b3eb4u, 0.0f);
    detail::writeGuest<f32>(0x104b3e80u, 1.0f);
    detail::writeGuest<f32>(0x104b3e84u, 1.0f);
    detail::writeGuest<f32>(0x104b3e6cu, 1.0f);
    detail::writeGuest<f32>(0x104b3e70u, 1.0f);
    detail::writeGuest<f32>(0x104b3e64u, 0.5f);
    detail::writeGuest<f32>(0x104b3eb8u, 1.0f);
    detail::writeGuest<f32>(0x104b3e60u, 0.5f);
    detail::writeGuest<f32>(0x104b3e98u, 1.0f);
    detail::writeGuest<f32>(0x104b3e8cu, 1.0f);
    detail::writeGuest<f32>(0x104b3e94u, 0.0f);
    detail::writeGuest<f32>(0x104b3eacu, 0.0f);
    detail::writeGuest<f32>(0x104b3e90u, 0.0f);
    detail::writeGuest<f32>(0x104b3ebcu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x3ebcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b3eecu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x3eecu);
    detail::writeGuest<f32>(0x104b3e5cu, 0.5f);
    detail::writeGuest<f32>(0x104b3f38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3f44u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3f4cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x3f4cu);
    detail::writeGuest<f32>(0x104b3f28u, 0.5f);
    detail::writeGuest<f32>(0x104b3f64u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3f1cu, 1.0f);
    detail::writeGuest<f32>(0x104b3f20u, 0.0f);
    detail::writeGuest<f32>(0x104b3f24u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b3f60u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b3f5cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b3f40u, 1.0f);
    detail::writeGuest<f32>(0x104b3f3cu, 0.0f);
    detail::writeGuest<f32>(0x104b3f48u, 0.5f);
    detail::writeGuest<f32>(0x104b3f08u, 0.5f);
    detail::writeGuest<f32>(0x104b3efcu, 1.0f);
    detail::writeGuest<f32>(0x104b3f00u, 1.0f);
    detail::writeGuest<f32>(0x104b3f04u, 0.0f);
    detail::writeGuest<f32>(0x104b3f34u, 1.0f);
    detail::writeGuest<f32>(0x104b3f30u, 1.0f);
    detail::writeGuest<f32>(0x104b3f2cu, 0.0f);
    detail::writeGuest<f32>(0x104b3f18u, 1.0f);
    detail::writeGuest<f32>(0x104b3f0cu, 1.0f);
    detail::writeGuest<f32>(0x104b3f14u, 1.0f);
    detail::writeGuest<f32>(0x104b3f10u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022c8cbc, &action_helper_022c8cbc);

ksys::act::ai::ActionBase* action_helper_022c96b0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b3f8cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x3f8cu);
    detail::writeGuest<f32>(0x104b3f80u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b3f88u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b3f7cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b3f84u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3facu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x3facu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b3f89u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b3f9cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x3f9cu);
    detail::writeGuest<f32>(0x104b3fc8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b3fd8u, 1.0f);
    detail::writeGuest<f32>(0x104b4000u, 0.0f);
    detail::writeGuest<f32>(0x104b3ffcu, 1.0f);
    detail::writeGuest<f32>(0x104b3fe8u, 0.5f);
    detail::writeGuest<u32>(0x104b3f78u, 0x0u);
    detail::writeGuest<f32>(0x104b4004u, 0.0f);
    detail::writeGuest<f32>(0x104b4008u, 0.5f);
    detail::writeGuest<f32>(0x104b402cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x402cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b3fdcu, 1.0f);
    detail::writeGuest<f32>(0x104b3fd4u, 1.0f);
    detail::writeGuest<f32>(0x104b403cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x403cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4010u, 1.0f);
    detail::writeGuest<f32>(0x104b4014u, 0.0f);
    detail::writeGuest<f32>(0x104b3fe0u, 1.0f);
    detail::writeGuest<f32>(0x104b3fe4u, 1.0f);
    detail::writeGuest<f32>(0x104b3fccu, 1.0f);
    detail::writeGuest<f32>(0x104b3fd0u, 1.0f);
    detail::writeGuest<f32>(0x104b3fc4u, 0.5f);
    detail::writeGuest<f32>(0x104b4018u, 1.0f);
    detail::writeGuest<f32>(0x104b3fc0u, 0.5f);
    detail::writeGuest<f32>(0x104b3ff8u, 1.0f);
    detail::writeGuest<f32>(0x104b3fecu, 1.0f);
    detail::writeGuest<f32>(0x104b3ff4u, 0.0f);
    detail::writeGuest<f32>(0x104b400cu, 0.0f);
    detail::writeGuest<f32>(0x104b3ff0u, 0.0f);
    detail::writeGuest<f32>(0x104b401cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x401cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b404cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x404cu);
    detail::writeGuest<f32>(0x104b3fbcu, 0.5f);
    detail::writeGuest<f32>(0x104b4098u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b40a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b40acu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x40acu);
    detail::writeGuest<f32>(0x104b4088u, 0.5f);
    detail::writeGuest<f32>(0x104b40c4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b407cu, 1.0f);
    detail::writeGuest<f32>(0x104b4080u, 0.0f);
    detail::writeGuest<f32>(0x104b4084u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b40c0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b40bcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b40a0u, 1.0f);
    detail::writeGuest<f32>(0x104b409cu, 0.0f);
    detail::writeGuest<f32>(0x104b40a8u, 0.5f);
    detail::writeGuest<f32>(0x104b4068u, 0.5f);
    detail::writeGuest<f32>(0x104b405cu, 1.0f);
    detail::writeGuest<f32>(0x104b4060u, 1.0f);
    detail::writeGuest<f32>(0x104b4064u, 0.0f);
    detail::writeGuest<f32>(0x104b4094u, 1.0f);
    detail::writeGuest<f32>(0x104b4090u, 1.0f);
    detail::writeGuest<f32>(0x104b408cu, 0.0f);
    detail::writeGuest<f32>(0x104b4078u, 1.0f);
    detail::writeGuest<f32>(0x104b406cu, 1.0f);
    detail::writeGuest<f32>(0x104b4074u, 1.0f);
    detail::writeGuest<f32>(0x104b4070u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022c96b0, &action_helper_022c96b0);

ksys::act::ai::ActionBase* action_helper_022ca4d8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b422cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x422cu);
    detail::writeGuest<f32>(0x104b4220u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b4228u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b421cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b4224u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b424cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x424cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b4229u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b423cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x423cu);
    detail::writeGuest<f32>(0x104b4268u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4278u, 1.0f);
    detail::writeGuest<f32>(0x104b42a0u, 0.0f);
    detail::writeGuest<f32>(0x104b429cu, 1.0f);
    detail::writeGuest<f32>(0x104b4288u, 0.5f);
    detail::writeGuest<u32>(0x104b4218u, 0x0u);
    detail::writeGuest<f32>(0x104b42a4u, 0.0f);
    detail::writeGuest<f32>(0x104b42a8u, 0.5f);
    detail::writeGuest<f32>(0x104b42ccu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x42ccu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b427cu, 1.0f);
    detail::writeGuest<f32>(0x104b4274u, 1.0f);
    detail::writeGuest<f32>(0x104b42dcu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x42dcu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b42b0u, 1.0f);
    detail::writeGuest<f32>(0x104b42b4u, 0.0f);
    detail::writeGuest<f32>(0x104b4280u, 1.0f);
    detail::writeGuest<f32>(0x104b4284u, 1.0f);
    detail::writeGuest<f32>(0x104b426cu, 1.0f);
    detail::writeGuest<f32>(0x104b4270u, 1.0f);
    detail::writeGuest<f32>(0x104b4264u, 0.5f);
    detail::writeGuest<f32>(0x104b42b8u, 1.0f);
    detail::writeGuest<f32>(0x104b4260u, 0.5f);
    detail::writeGuest<f32>(0x104b4298u, 1.0f);
    detail::writeGuest<f32>(0x104b428cu, 1.0f);
    detail::writeGuest<f32>(0x104b4294u, 0.0f);
    detail::writeGuest<f32>(0x104b42acu, 0.0f);
    detail::writeGuest<f32>(0x104b4290u, 0.0f);
    detail::writeGuest<f32>(0x104b42bcu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x42bcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b42ecu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x42ecu);
    detail::writeGuest<f32>(0x104b425cu, 0.5f);
    detail::writeGuest<f32>(0x104b4338u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4344u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b434cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x434cu);
    detail::writeGuest<f32>(0x104b4328u, 0.5f);
    detail::writeGuest<f32>(0x104b4364u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b431cu, 1.0f);
    detail::writeGuest<f32>(0x104b4320u, 0.0f);
    detail::writeGuest<f32>(0x104b4324u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4360u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b435cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b4340u, 1.0f);
    detail::writeGuest<f32>(0x104b433cu, 0.0f);
    detail::writeGuest<f32>(0x104b4348u, 0.5f);
    detail::writeGuest<f32>(0x104b4308u, 0.5f);
    detail::writeGuest<f32>(0x104b42fcu, 1.0f);
    detail::writeGuest<f32>(0x104b4300u, 1.0f);
    detail::writeGuest<f32>(0x104b4304u, 0.0f);
    detail::writeGuest<f32>(0x104b4334u, 1.0f);
    detail::writeGuest<f32>(0x104b4330u, 1.0f);
    detail::writeGuest<f32>(0x104b432cu, 0.0f);
    detail::writeGuest<f32>(0x104b4318u, 1.0f);
    detail::writeGuest<f32>(0x104b430cu, 1.0f);
    detail::writeGuest<f32>(0x104b4314u, 1.0f);
    detail::writeGuest<f32>(0x104b4310u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022ca4d8, &action_helper_022ca4d8);

ksys::act::ai::ActionBase* action_helper_022cb124(void* param_p0, void* param_p1, void* param_p2,
                                                  u32 param_u3, void* param_p4) {
    (void)param_u3;
    (void)param_p4;
    botw::GuestLocal<detail::LocalStorage<0xd8u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(param_p1, 0x204);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x224);
    u32 gval_3 = detail::readGlobal<u32>(0x10549de8u);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, gval_3);
    f32 fval_4 = detail::readField<f32>(param_p1, 0x214);
    u32 gval_5 = detail::readGlobal<u32>(0x10549decu);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, gval_5);
    u32 gval_6 = detail::readGlobal<u32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_1);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, gval_6);
    f32 fres_7 = botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x20),
                                      detail::addOffset(param_p0, 0x1c));
    f32 fres_8 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(param_p2, 0x40));
    if (!((static_cast<f64>(fres_7) < static_cast<f64>(0.1f)))) {
        f32 ps0_25 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 ps1_26 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        f32 ps0_28 = static_cast<f32>(static_cast<f64>(ps0_25) * static_cast<f64>(fres_8));
        f32 ps1_29 = static_cast<f32>(static_cast<f64>(ps1_26) * static_cast<f64>(fres_8));
        detail::writeField<f32>(stack_buf.ptr(), 0x68, ps0_28);
        detail::writeField<f32>(stack_buf.ptr(), 0x6c, ps1_29);
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x68);
        f32 fval_31 = static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(fres_8));
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, val_30);
        detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_31);
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x90, val_32);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, val_33);
        botw::abi::call<void>(0x0344a2fcu, param_p2);
    } else {
        f32 ps0_35 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 ps1_36 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        f32 ps0_38 = static_cast<f32>(static_cast<f64>(ps0_35) * static_cast<f64>(fres_8));
        f32 ps1_39 = static_cast<f32>(static_cast<f64>(ps1_36) * static_cast<f64>(fres_8));
        detail::writeField<f32>(stack_buf.ptr(), 0x5c, ps0_38);
        detail::writeField<f32>(stack_buf.ptr(), 0x60, ps1_39);
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
        f32 fval_41 = static_cast<f32>(static_cast<f64>(fval_37) * static_cast<f64>(fres_8));
        u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x60);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, val_40);
        detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_41);
        u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x64);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, val_42);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, val_43);
        botw::abi::call<void>(0x0344a2fcu, param_p2);
    }
    f32 fval_45 = detail::readField<f32>(param_p1, 0x20c);
    f32 fval_46 = detail::readField<f32>(param_p1, 0x21c);
    f32 fval_47 = static_cast<f32>(static_cast<f64>(fval_45) * static_cast<f64>(fval_45));
    f32 fval_48 = detail::readField<f32>(param_p1, 0x1fc);
    f32 fval_49 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_48), static_cast<f64>(fval_48), static_cast<f64>(fval_47)));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_48);
    f32 fval_50 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_46), static_cast<f64>(fval_46), static_cast<f64>(fval_49)));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_45);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_46);
    if (!(!((static_cast<f64>(fval_50) > static_cast<f64>(0.0f))))) {
        f64 dval_54 = (1.0 / std::sqrt(static_cast<f64>(fval_50)));
        f32 fval_55 = static_cast<f32>(dval_54 * dval_54);
        f32 fval_56 = static_cast<f32>(dval_54 * static_cast<f64>(0.5f));
        f32 fval_57 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_55), static_cast<f64>(fval_50), -(static_cast<f64>(3.0f))));
        f32 fval_58 = static_cast<f32>(static_cast<f64>(fval_57) * static_cast<f64>(fval_56));
        f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_60 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_61 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_62 = static_cast<f32>(static_cast<f64>(fval_59) * static_cast<f64>(fval_58));
        f32 ps0_63 = static_cast<f32>(static_cast<f64>(ps0_60) * static_cast<f64>(fval_58));
        f32 ps1_64 = static_cast<f32>(static_cast<f64>(ps1_61) * static_cast<f64>(fval_58));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_62);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_63);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_64);
    }
    f32 gfval_65 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_66 = detail::readGlobal<f32>(0x10549decu);
    f32 fval_67 = (-(gfval_65));
    f32 gfval_68 = detail::readGlobal<f32>(0x10549df0u);
    f32 fval_69 = (-(gfval_66));
    detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_67);
    u32 val_70 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    f32 fval_71 = (-(gfval_68));
    detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_69);
    u32 val_72 = detail::readField<u32>(stack_buf.ptr(), 0x48);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_70);
    detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_71);
    u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_72);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_73);
    f32 fres_74 =
        botw::abi::call<f32>(0x0344a2d0u, param_p2, detail::addOffset(stack_buf.ptr(), 0x50));
    f32 fval_75 = detail::readField<f32>(param_p1, 0x210);
    f32 fval_76 = detail::readField<f32>(param_p1, 0x200);
    f32 fval_77 = static_cast<f32>(static_cast<f64>(fval_75) * static_cast<f64>(fval_75));
    f32 fval_78 = detail::readField<f32>(param_p1, 0x220);
    f32 fval_79 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_76), static_cast<f64>(fval_76), static_cast<f64>(fval_77)));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_76);
    f32 fval_80 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_78), static_cast<f64>(fval_78), static_cast<f64>(fval_79)));
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_78);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_75);
    if (!(!((static_cast<f64>(fval_80) > static_cast<f64>(0.0f))))) {
        f64 dval_83 = (1.0 / std::sqrt(static_cast<f64>(fval_80)));
        f32 fval_84 = static_cast<f32>(dval_83 * dval_83);
        f32 fval_85 = static_cast<f32>(dval_83 * static_cast<f64>(0.5f));
        f32 fval_86 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_84), static_cast<f64>(fval_80), -(static_cast<f64>(3.0f))));
        f32 fval_87 = static_cast<f32>(static_cast<f64>(fval_86) * static_cast<f64>(fval_85));
        f32 fval_88 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 ps0_89 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 ps1_90 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_91 = static_cast<f32>(static_cast<f64>(fval_88) * static_cast<f64>(fval_87));
        f32 ps0_92 = static_cast<f32>(static_cast<f64>(ps0_89) * static_cast<f64>(fval_87));
        f32 ps1_93 = static_cast<f32>(static_cast<f64>(ps1_90) * static_cast<f64>(fval_87));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_91);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_92);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_93);
    }
    botw::abi::call<void>(0x02b63230u, param_p2, 0x10549ddcu, fres_74);
    f32 fval_95 = detail::readField<f32>(param_p1, 0x208);
    f32 fval_96 = detail::readField<f32>(param_p1, 0x1f8);
    f32 fval_97 = static_cast<f32>(static_cast<f64>(fval_95) * static_cast<f64>(fval_95));
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_95);
    f32 fval_98 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_96), static_cast<f64>(fval_96), static_cast<f64>(fval_97)));
    f32 fval_99 = detail::readField<f32>(param_p1, 0x218);
    f32 fval_100 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_99), static_cast<f64>(fval_99), static_cast<f64>(fval_98)));
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_99);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_96);
    if (!(!((static_cast<f64>(fval_100) > static_cast<f64>(0.0f))))) {
        f64 dval_101 = (1.0 / std::sqrt(static_cast<f64>(fval_100)));
        f32 fval_102 = static_cast<f32>(dval_101 * dval_101);
        f32 fval_103 = static_cast<f32>(dval_101 * static_cast<f64>(0.5f));
        f32 fval_104 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_102), static_cast<f64>(fval_100), -(static_cast<f64>(3.0f))));
        f32 fval_105 = static_cast<f32>(static_cast<f64>(fval_104) * static_cast<f64>(fval_103));
        f32 fval_106 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_107 = static_cast<f32>(static_cast<f64>(fval_106) * static_cast<f64>(fval_105));
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_107);
    }
    u32 val_108 = detail::readField<u32>(param_p0, 0x10);
    f32 fval_109 = detail::readField<f32>(detail::globalPtr(val_108), 0x0);
    botw::abi::call<void>(0x02b7fe28u, detail::addOffset(param_p0, 0x40),
                          detail::addOffset(param_p0, 0x34), detail::addOffset(param_p0, 0x28),
                          0x1u, fval_109, 6.2831855f, 0.0f);
    u32 res_111 = botw::abi::call<u32>(0x02b81480u, detail::addOffset(param_p0, 0x40), param_p2);
    f32 ps0_112 = detail::readField<f32>(param_p0, 0x1c);
    f32 ps1_113 = detail::readField<f32>(param_p0, 0x20);
    f32 ps0_114 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps1_115 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    f32 fval_116 = detail::readField<f32>(param_p0, 0x24);
    f32 fval_117 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 ps0_118 = static_cast<f32>(static_cast<f64>(ps0_112) - static_cast<f64>(ps0_114));
    f32 ps1_119 = static_cast<f32>(static_cast<f64>(ps1_113) - static_cast<f64>(ps1_115));
    f32 ps0_120 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 ps1_121 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    f32 fval_122 = static_cast<f32>(static_cast<f64>(fval_116) - static_cast<f64>(fval_117));
    detail::writeField<f32>(stack_buf.ptr(), 0x74, ps0_118);
    detail::writeField<f32>(stack_buf.ptr(), 0x78, ps1_119);
    u32 val_123 = detail::readField<u32>(stack_buf.ptr(), 0x74);
    u32 val_124 = detail::readField<u32>(stack_buf.ptr(), 0x78);
    detail::writeField<f32>(stack_buf.ptr(), 0x7c, fval_122);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_123);
    u32 val_125 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_124);
    f32 ps0_126 = detail::readField<f32>(stack_buf.ptr(), 0x50);
    f32 ps1_127 = detail::readField<f32>(stack_buf.ptr(), 0x54);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_125);
    f32 ps0_128 = static_cast<f32>(static_cast<f64>(ps0_126) * static_cast<f64>(ps0_120));
    f32 ps1_129 = static_cast<f32>(static_cast<f64>(ps1_127) * static_cast<f64>(ps1_121));
    f32 fval_130 = detail::readField<f32>(stack_buf.ptr(), 0x58);
    f32 ps0_131 = static_cast<f32>(static_cast<f64>(ps0_128) + static_cast<f64>(ps1_129));
    f32 fval_133 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    f32 fval_134 = static_cast<f32>(std::fma(static_cast<f64>(fval_130), static_cast<f64>(fval_133),
                                             static_cast<f64>(ps0_131)));
    u32 mval_135 = res_111;
    if (!(!((static_cast<f64>(fval_134) < static_cast<f64>(0.0f))))) {
        detail::setFailed(static_cast<ksys::act::ai::ActionBase*>(param_p0));
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_135);
}
BOTW_EXPORT(0x022cb124, &action_helper_022cb124);

ksys::act::ai::ActionBase* action_helper_022cc720(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x58u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x022cc720, &action_helper_022cc720);

ksys::act::ai::ActionBase* action_helper_022ccc44() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02421c94u);
}
BOTW_EXPORT(0x022ccc44, &action_helper_022ccc44);

ksys::act::ai::ActionBase* action_helper_022ccc48() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02421c94u);
}
BOTW_EXPORT(0x022ccc48, &action_helper_022ccc48);

ksys::act::ai::ActionBase* action_helper_022ce430(void* param_p0) {
    botw::abi::call<void>(0x0211bd70u, param_p0);
    u32 res_2 = botw::abi::call<u32>(0x037924b4u, detail::addOffset(param_p0, 0xd4));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
}
BOTW_EXPORT(0x022ce430, &action_helper_022ce430);

ksys::act::ai::ActionBase* action_helper_022ce46c() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0236cc70u);
}
BOTW_EXPORT(0x022ce46c, &action_helper_022ce46c);

ksys::act::ai::ActionBase* action_helper_022ce4e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce4e8, &action_helper_022ce4e8);

ksys::act::ai::ActionBase* action_helper_022ce4f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce4f0, &action_helper_022ce4f0);

ksys::act::ai::ActionBase* action_helper_022ce4f8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022ce4f8, &action_helper_022ce4f8);

ksys::act::ai::ActionBase* action_helper_022ce500() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce500, &action_helper_022ce500);

ksys::act::ai::ActionBase* action_helper_022ce508() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce508, &action_helper_022ce508);

ksys::act::ai::ActionBase* action_helper_022ce510() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022ce510, &action_helper_022ce510);

ksys::act::ai::ActionBase* action_helper_022ce51c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce51c, &action_helper_022ce51c);

ksys::act::ai::ActionBase* action_helper_022ce524() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce524, &action_helper_022ce524);

ksys::act::ai::ActionBase* action_helper_022ce52c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022ce52c, &action_helper_022ce52c);

ksys::act::ai::ActionBase* action_helper_022ce534() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce534, &action_helper_022ce534);

ksys::act::ai::ActionBase* action_helper_022ce554() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022ce554, &action_helper_022ce554);

ksys::act::ai::ActionBase* action_helper_022ce55c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022ce55c, &action_helper_022ce55c);

ksys::act::ai::ActionBase* action_helper_022ce584(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104898bcu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10070000u + 0x6ee0u);
        detail::writeGuest<u32>(0x104898bcu, 0x1u);
        detail::writeGuest<u32>(0x104898c0u, val_2);
    }
    if (!((param_u1 == 0x104898c0u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048710cu);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x1048710cu, 0x1u);
            detail::writeGuest<u32>(0x10487110u, 0x10076ed0u);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x10487110u))) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487104u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x10487104u, 0x1u);
                detail::writeGuest<u32>(0x10487108u, 0x10076ec0u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10487108u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10070000u + 0x6eb0u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x10076ea0u);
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
BOTW_EXPORT(0x022ce584, &action_helper_022ce584);

ksys::act::ai::ActionBase* action_helper_022cf6c0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b4400u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x4400u);
    detail::writeGuest<f32>(0x104b43f4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b43fcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b43f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b43f8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4420u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4420u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b43fdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4410u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4410u);
    detail::writeGuest<f32>(0x104b443cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b444cu, 1.0f);
    detail::writeGuest<f32>(0x104b4474u, 0.0f);
    detail::writeGuest<f32>(0x104b4470u, 1.0f);
    detail::writeGuest<f32>(0x104b445cu, 0.5f);
    detail::writeGuest<u32>(0x104b43ecu, 0x0u);
    detail::writeGuest<f32>(0x104b4478u, 0.0f);
    detail::writeGuest<f32>(0x104b447cu, 0.5f);
    detail::writeGuest<f32>(0x104b44a0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x44a0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4450u, 1.0f);
    detail::writeGuest<f32>(0x104b4448u, 1.0f);
    detail::writeGuest<f32>(0x104b44b0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x44b0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4484u, 1.0f);
    detail::writeGuest<f32>(0x104b4488u, 0.0f);
    detail::writeGuest<f32>(0x104b4454u, 1.0f);
    detail::writeGuest<f32>(0x104b4458u, 1.0f);
    detail::writeGuest<f32>(0x104b4440u, 1.0f);
    detail::writeGuest<f32>(0x104b4444u, 1.0f);
    detail::writeGuest<f32>(0x104b4438u, 0.5f);
    detail::writeGuest<f32>(0x104b448cu, 1.0f);
    detail::writeGuest<f32>(0x104b4434u, 0.5f);
    detail::writeGuest<f32>(0x104b446cu, 1.0f);
    detail::writeGuest<f32>(0x104b4460u, 1.0f);
    detail::writeGuest<f32>(0x104b4468u, 0.0f);
    detail::writeGuest<f32>(0x104b4480u, 0.0f);
    detail::writeGuest<f32>(0x104b4464u, 0.0f);
    detail::writeGuest<f32>(0x104b4490u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x4490u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b44c0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x44c0u);
    detail::writeGuest<f32>(0x104b4430u, 0.5f);
    detail::writeGuest<f32>(0x104b450cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4518u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4520u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x4520u);
    detail::writeGuest<f32>(0x104b44fcu, 0.5f);
    detail::writeGuest<f32>(0x104b4538u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b44f0u, 1.0f);
    detail::writeGuest<f32>(0x104b44f4u, 0.0f);
    detail::writeGuest<f32>(0x104b44f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4534u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4530u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b4514u, 1.0f);
    detail::writeGuest<f32>(0x104b4510u, 0.0f);
    detail::writeGuest<f32>(0x104b451cu, 0.5f);
    detail::writeGuest<f32>(0x104b44dcu, 0.5f);
    detail::writeGuest<f32>(0x104b44d0u, 1.0f);
    detail::writeGuest<f32>(0x104b44d4u, 1.0f);
    detail::writeGuest<f32>(0x104b44d8u, 0.0f);
    detail::writeGuest<f32>(0x104b4508u, 1.0f);
    detail::writeGuest<f32>(0x104b4504u, 1.0f);
    detail::writeGuest<f32>(0x104b4500u, 0.0f);
    detail::writeGuest<f32>(0x104b44ecu, 1.0f);
    detail::writeGuest<f32>(0x104b44e0u, 1.0f);
    detail::writeGuest<f32>(0x104b44e8u, 1.0f);
    detail::writeGuest<f32>(0x104b44e4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022cf6c0, &action_helper_022cf6c0);

ksys::act::ai::ActionBase* action_helper_022d09b4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b4550u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x4550u);
    detail::writeGuest<f32>(0x104b4544u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b454cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b4540u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b4548u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4570u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4570u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b454du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4560u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4560u);
    detail::writeGuest<f32>(0x104b458cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b459cu, 1.0f);
    detail::writeGuest<f32>(0x104b45c4u, 0.0f);
    detail::writeGuest<f32>(0x104b45c0u, 1.0f);
    detail::writeGuest<f32>(0x104b45acu, 0.5f);
    detail::writeGuest<u32>(0x104b453cu, 0x0u);
    detail::writeGuest<f32>(0x104b45c8u, 0.0f);
    detail::writeGuest<f32>(0x104b45ccu, 0.5f);
    detail::writeGuest<f32>(0x104b45f0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x45f0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b45a0u, 1.0f);
    detail::writeGuest<f32>(0x104b4598u, 1.0f);
    detail::writeGuest<f32>(0x104b4600u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x4600u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b45d4u, 1.0f);
    detail::writeGuest<f32>(0x104b45d8u, 0.0f);
    detail::writeGuest<f32>(0x104b45a4u, 1.0f);
    detail::writeGuest<f32>(0x104b45a8u, 1.0f);
    detail::writeGuest<f32>(0x104b4590u, 1.0f);
    detail::writeGuest<f32>(0x104b4594u, 1.0f);
    detail::writeGuest<f32>(0x104b4588u, 0.5f);
    detail::writeGuest<f32>(0x104b45dcu, 1.0f);
    detail::writeGuest<f32>(0x104b4584u, 0.5f);
    detail::writeGuest<f32>(0x104b45bcu, 1.0f);
    detail::writeGuest<f32>(0x104b45b0u, 1.0f);
    detail::writeGuest<f32>(0x104b45b8u, 0.0f);
    detail::writeGuest<f32>(0x104b45d0u, 0.0f);
    detail::writeGuest<f32>(0x104b45b4u, 0.0f);
    detail::writeGuest<f32>(0x104b45e0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x45e0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b4610u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x4610u);
    detail::writeGuest<f32>(0x104b4580u, 0.5f);
    detail::writeGuest<f32>(0x104b465cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4668u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4670u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x4670u);
    detail::writeGuest<f32>(0x104b464cu, 0.5f);
    detail::writeGuest<f32>(0x104b4688u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4640u, 1.0f);
    detail::writeGuest<f32>(0x104b4644u, 0.0f);
    detail::writeGuest<f32>(0x104b4648u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4684u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4680u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b4664u, 1.0f);
    detail::writeGuest<f32>(0x104b4660u, 0.0f);
    detail::writeGuest<f32>(0x104b466cu, 0.5f);
    detail::writeGuest<f32>(0x104b462cu, 0.5f);
    detail::writeGuest<f32>(0x104b4620u, 1.0f);
    detail::writeGuest<f32>(0x104b4624u, 1.0f);
    detail::writeGuest<f32>(0x104b4628u, 0.0f);
    detail::writeGuest<f32>(0x104b4658u, 1.0f);
    detail::writeGuest<f32>(0x104b4654u, 1.0f);
    detail::writeGuest<f32>(0x104b4650u, 0.0f);
    detail::writeGuest<f32>(0x104b463cu, 1.0f);
    detail::writeGuest<f32>(0x104b4630u, 1.0f);
    detail::writeGuest<f32>(0x104b4638u, 1.0f);
    detail::writeGuest<f32>(0x104b4634u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022d09b4, &action_helper_022d09b4);

ksys::act::ai::ActionBase* action_helper_022d2a3c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b46c8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x46c8u);
    detail::writeGuest<f32>(0x104b46bcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b46c4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b46b8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b46c0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b46e8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x46e8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b46c5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b46d8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x46d8u);
    detail::writeGuest<f32>(0x104b4704u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4714u, 1.0f);
    detail::writeGuest<f32>(0x104b473cu, 0.0f);
    detail::writeGuest<f32>(0x104b4738u, 1.0f);
    detail::writeGuest<f32>(0x104b4724u, 0.5f);
    detail::writeGuest<u32>(0x104b46b4u, 0x0u);
    detail::writeGuest<f32>(0x104b4740u, 0.0f);
    detail::writeGuest<f32>(0x104b4744u, 0.5f);
    detail::writeGuest<f32>(0x104b4768u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x4768u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4718u, 1.0f);
    detail::writeGuest<f32>(0x104b4710u, 1.0f);
    detail::writeGuest<f32>(0x104b4778u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x4778u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b474cu, 1.0f);
    detail::writeGuest<f32>(0x104b4750u, 0.0f);
    detail::writeGuest<f32>(0x104b471cu, 1.0f);
    detail::writeGuest<f32>(0x104b4720u, 1.0f);
    detail::writeGuest<f32>(0x104b4708u, 1.0f);
    detail::writeGuest<f32>(0x104b470cu, 1.0f);
    detail::writeGuest<f32>(0x104b4700u, 0.5f);
    detail::writeGuest<f32>(0x104b4754u, 1.0f);
    detail::writeGuest<f32>(0x104b46fcu, 0.5f);
    detail::writeGuest<f32>(0x104b4734u, 1.0f);
    detail::writeGuest<f32>(0x104b4728u, 1.0f);
    detail::writeGuest<f32>(0x104b4730u, 0.0f);
    detail::writeGuest<f32>(0x104b4748u, 0.0f);
    detail::writeGuest<f32>(0x104b472cu, 0.0f);
    detail::writeGuest<f32>(0x104b4758u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x4758u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b4788u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x4788u);
    detail::writeGuest<f32>(0x104b46f8u, 0.5f);
    detail::writeGuest<f32>(0x104b47d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b47e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b47e8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x47e8u);
    detail::writeGuest<f32>(0x104b47c4u, 0.5f);
    detail::writeGuest<f32>(0x104b4800u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b47b8u, 1.0f);
    detail::writeGuest<f32>(0x104b47bcu, 0.0f);
    detail::writeGuest<f32>(0x104b47c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b47fcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b47f8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b47dcu, 1.0f);
    detail::writeGuest<f32>(0x104b47d8u, 0.0f);
    detail::writeGuest<f32>(0x104b47e4u, 0.5f);
    detail::writeGuest<f32>(0x104b47a4u, 0.5f);
    detail::writeGuest<f32>(0x104b4798u, 1.0f);
    detail::writeGuest<f32>(0x104b479cu, 1.0f);
    detail::writeGuest<f32>(0x104b47a0u, 0.0f);
    detail::writeGuest<f32>(0x104b47d0u, 1.0f);
    detail::writeGuest<f32>(0x104b47ccu, 1.0f);
    detail::writeGuest<f32>(0x104b47c8u, 0.0f);
    detail::writeGuest<f32>(0x104b47b4u, 1.0f);
    detail::writeGuest<f32>(0x104b47a8u, 1.0f);
    detail::writeGuest<f32>(0x104b47b0u, 1.0f);
    detail::writeGuest<f32>(0x104b47acu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022d2a3c, &action_helper_022d2a3c);

ksys::act::ai::ActionBase* action_helper_022d8040(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b4828u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x4828u);
    detail::writeGuest<f32>(0x104b481cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b4824u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b4818u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b4820u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4848u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4848u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b4825u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b4864u, 0.5f);
    detail::writeGuest<f32>(0x104b4838u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4838u);
    detail::writeGuest<f32>(0x104b4874u, 1.0f);
    detail::writeGuest<f32>(0x104b489cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b4884u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4898u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104b4804u, 0x0u);
    detail::writeGuest<f32>(0x104b4878u, 1.0f);
    detail::writeGuest<f32>(0x104b48b8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x48b8u);
    detail::writeGuest<f32>(0x104b48acu, 1.0f);
    detail::writeGuest<f32>(0x104b48b0u, 0.0f);
    detail::writeGuest<f32>(0x104b48b4u, 1.0f);
    detail::writeGuest<f32>(0x104b48a0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b48c8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x48c8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b487cu, 1.0f);
    detail::writeGuest<f32>(0x104b4880u, 1.0f);
    detail::writeGuest<f32>(0x104b48d8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x48d8u);
    detail::writeGuest<f32>(0x104b4870u, 1.0f);
    detail::writeGuest<f32>(0x104b48a4u, 0.5f);
    detail::writeGuest<f32>(0x104b4868u, 1.0f);
    detail::writeGuest<f32>(0x104b486cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b48a8u, 0.0f);
    detail::writeGuest<f32>(0x104b4860u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4894u, 1.0f);
    detail::writeGuest<f32>(0x104b48e8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x48e8u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b485cu, 0.5f);
    detail::writeGuest<f32>(0x104b4888u, 1.0f);
    detail::writeGuest<f32>(0x104b4890u, 0.0f);
    detail::writeGuest<f32>(0x104b488cu, 0.0f);
    detail::writeGuest<f32>(0x104b4904u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b4934u, 1.0f);
    detail::writeGuest<f32>(0x104b4858u, 0.5f);
    detail::writeGuest<f32>(0x104b4924u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4948u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x4948u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4914u, 1.0f);
    detail::writeGuest<f32>(0x104b4940u, 1.0f);
    detail::writeGuest<u32>(0x104b4810u, 0x0u);
    detail::writeGuest<f32>(0x104b4960u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104b480cu, 0x0u);
    detail::writeGuest<f32>(0x104b495cu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104b4808u, 0x0u);
    detail::writeGuest<f32>(0x104b4930u, 1.0f);
    detail::writeGuest<f32>(0x104b493cu, 1.0f);
    detail::writeGuest<f32>(0x104b4944u, 0.5f);
    detail::writeGuest<f32>(0x104b4910u, 1.0f);
    detail::writeGuest<f32>(0x104b490cu, 0.0f);
    detail::writeGuest<f32>(0x104b4918u, 1.0f);
    detail::writeGuest<f32>(0x104b491cu, 0.0f);
    detail::writeGuest<f32>(0x104b4920u, 1.0f);
    detail::writeGuest<f32>(0x104b492cu, 1.0f);
    detail::writeGuest<f32>(0x104b4928u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b48f8u, 1.0f);
    detail::writeGuest<f32>(0x104b48fcu, 1.0f);
    detail::writeGuest<f32>(0x104b4900u, 0.0f);
    detail::writeGuest<f32>(0x104b4958u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4938u, 0.0f);
    detail::writeGuest<u32>(0x104b4814u, 0x0u);
    detail::writeGuest<f32>(0x104b4908u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x022d8040, &action_helper_022d8040);

ksys::act::ai::ActionBase* action_helper_022d9a58(u32 param_u0, u32 param_u1, u32 param_u2) {
    (void)param_u0;
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x024770c0u, param_u1, param_u2);
}
BOTW_EXPORT(0x022d9a58, &action_helper_022d9a58);

ksys::act::ai::ActionBase* action_helper_022d9a64(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b4978u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x4978u);
    detail::writeGuest<f32>(0x104b496cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b4974u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b4968u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b4970u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4998u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4998u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b4975u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4988u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4988u);
    detail::writeGuest<f32>(0x104b49b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b49c4u, 1.0f);
    detail::writeGuest<f32>(0x104b49ecu, 0.0f);
    detail::writeGuest<f32>(0x104b49e8u, 1.0f);
    detail::writeGuest<f32>(0x104b49d4u, 0.5f);
    detail::writeGuest<u32>(0x104b4964u, 0x0u);
    detail::writeGuest<f32>(0x104b49f0u, 0.0f);
    detail::writeGuest<f32>(0x104b49f4u, 0.5f);
    detail::writeGuest<f32>(0x104b4a18u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x4a18u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b49c8u, 1.0f);
    detail::writeGuest<f32>(0x104b49c0u, 1.0f);
    detail::writeGuest<f32>(0x104b4a28u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x4a28u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b49fcu, 1.0f);
    detail::writeGuest<f32>(0x104b4a00u, 0.0f);
    detail::writeGuest<f32>(0x104b49ccu, 1.0f);
    detail::writeGuest<f32>(0x104b49d0u, 1.0f);
    detail::writeGuest<f32>(0x104b49b8u, 1.0f);
    detail::writeGuest<f32>(0x104b49bcu, 1.0f);
    detail::writeGuest<f32>(0x104b49b0u, 0.5f);
    detail::writeGuest<f32>(0x104b4a04u, 1.0f);
    detail::writeGuest<f32>(0x104b49acu, 0.5f);
    detail::writeGuest<f32>(0x104b49e4u, 1.0f);
    detail::writeGuest<f32>(0x104b49d8u, 1.0f);
    detail::writeGuest<f32>(0x104b49e0u, 0.0f);
    detail::writeGuest<f32>(0x104b49f8u, 0.0f);
    detail::writeGuest<f32>(0x104b49dcu, 0.0f);
    detail::writeGuest<f32>(0x104b4a08u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x4a08u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b4a38u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x4a38u);
    detail::writeGuest<f32>(0x104b49a8u, 0.5f);
    detail::writeGuest<f32>(0x104b4a84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4a90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4a98u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x4a98u);
    detail::writeGuest<f32>(0x104b4a74u, 0.5f);
    detail::writeGuest<f32>(0x104b4ab0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4a68u, 1.0f);
    detail::writeGuest<f32>(0x104b4a6cu, 0.0f);
    detail::writeGuest<f32>(0x104b4a70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4aacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4aa8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b4a8cu, 1.0f);
    detail::writeGuest<f32>(0x104b4a88u, 0.0f);
    detail::writeGuest<f32>(0x104b4a94u, 0.5f);
    detail::writeGuest<f32>(0x104b4a54u, 0.5f);
    detail::writeGuest<f32>(0x104b4a48u, 1.0f);
    detail::writeGuest<f32>(0x104b4a4cu, 1.0f);
    detail::writeGuest<f32>(0x104b4a50u, 0.0f);
    detail::writeGuest<f32>(0x104b4a80u, 1.0f);
    detail::writeGuest<f32>(0x104b4a7cu, 1.0f);
    detail::writeGuest<f32>(0x104b4a78u, 0.0f);
    detail::writeGuest<f32>(0x104b4a64u, 1.0f);
    detail::writeGuest<f32>(0x104b4a58u, 1.0f);
    detail::writeGuest<f32>(0x104b4a60u, 1.0f);
    detail::writeGuest<f32>(0x104b4a5cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022d9a64, &action_helper_022d9a64);

ksys::act::ai::ActionBase* action_helper_022dadc8(u32 param_u0, u32 param_u1, u32 param_u2) {
    (void)param_u0;
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x024770c0u, param_u1, param_u2);
}
BOTW_EXPORT(0x022dadc8, &action_helper_022dadc8);

ksys::act::ai::ActionBase* action_helper_022dadd4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b4ac8u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x4ac8u);
    detail::writeGuest<f32>(0x104b4abcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b4ac4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b4ab8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b4ac0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4ae8u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4ae8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b4ac5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4ad8u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4ad8u);
    detail::writeGuest<f32>(0x104b4b04u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4b14u, 1.0f);
    detail::writeGuest<f32>(0x104b4b3cu, 0.0f);
    detail::writeGuest<f32>(0x104b4b38u, 1.0f);
    detail::writeGuest<f32>(0x104b4b24u, 0.5f);
    detail::writeGuest<u32>(0x104b4ab4u, 0x0u);
    detail::writeGuest<f32>(0x104b4b40u, 0.0f);
    detail::writeGuest<f32>(0x104b4b44u, 0.5f);
    detail::writeGuest<f32>(0x104b4b68u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x4b68u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4b18u, 1.0f);
    detail::writeGuest<f32>(0x104b4b10u, 1.0f);
    detail::writeGuest<f32>(0x104b4b78u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x4b78u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4b4cu, 1.0f);
    detail::writeGuest<f32>(0x104b4b50u, 0.0f);
    detail::writeGuest<f32>(0x104b4b1cu, 1.0f);
    detail::writeGuest<f32>(0x104b4b20u, 1.0f);
    detail::writeGuest<f32>(0x104b4b08u, 1.0f);
    detail::writeGuest<f32>(0x104b4b0cu, 1.0f);
    detail::writeGuest<f32>(0x104b4b00u, 0.5f);
    detail::writeGuest<f32>(0x104b4b54u, 1.0f);
    detail::writeGuest<f32>(0x104b4afcu, 0.5f);
    detail::writeGuest<f32>(0x104b4b34u, 1.0f);
    detail::writeGuest<f32>(0x104b4b28u, 1.0f);
    detail::writeGuest<f32>(0x104b4b30u, 0.0f);
    detail::writeGuest<f32>(0x104b4b48u, 0.0f);
    detail::writeGuest<f32>(0x104b4b2cu, 0.0f);
    detail::writeGuest<f32>(0x104b4b58u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x4b58u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b4b88u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x4b88u);
    detail::writeGuest<f32>(0x104b4af8u, 0.5f);
    detail::writeGuest<f32>(0x104b4bd4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4be0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4be8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x4be8u);
    detail::writeGuest<f32>(0x104b4bc4u, 0.5f);
    detail::writeGuest<f32>(0x104b4c00u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4bb8u, 1.0f);
    detail::writeGuest<f32>(0x104b4bbcu, 0.0f);
    detail::writeGuest<f32>(0x104b4bc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4bfcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4bf8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b4bdcu, 1.0f);
    detail::writeGuest<f32>(0x104b4bd8u, 0.0f);
    detail::writeGuest<f32>(0x104b4be4u, 0.5f);
    detail::writeGuest<f32>(0x104b4ba4u, 0.5f);
    detail::writeGuest<f32>(0x104b4b98u, 1.0f);
    detail::writeGuest<f32>(0x104b4b9cu, 1.0f);
    detail::writeGuest<f32>(0x104b4ba0u, 0.0f);
    detail::writeGuest<f32>(0x104b4bd0u, 1.0f);
    detail::writeGuest<f32>(0x104b4bccu, 1.0f);
    detail::writeGuest<f32>(0x104b4bc8u, 0.0f);
    detail::writeGuest<f32>(0x104b4bb4u, 1.0f);
    detail::writeGuest<f32>(0x104b4ba8u, 1.0f);
    detail::writeGuest<f32>(0x104b4bb0u, 1.0f);
    detail::writeGuest<f32>(0x104b4bacu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022dadd4, &action_helper_022dadd4);

ksys::act::ai::ActionBase* action_helper_022dcecc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b4c18u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x4c18u);
    detail::writeGuest<f32>(0x104b4c0cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b4c14u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b4c08u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b4c10u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4c38u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4c38u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b4c15u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4c28u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4c28u);
    detail::writeGuest<f32>(0x104b4c54u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4c64u, 1.0f);
    detail::writeGuest<f32>(0x104b4c8cu, 0.0f);
    detail::writeGuest<f32>(0x104b4c88u, 1.0f);
    detail::writeGuest<f32>(0x104b4c74u, 0.5f);
    detail::writeGuest<u32>(0x104b4c04u, 0x0u);
    detail::writeGuest<f32>(0x104b4c90u, 0.0f);
    detail::writeGuest<f32>(0x104b4c94u, 0.5f);
    detail::writeGuest<f32>(0x104b4cb8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x4cb8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4c68u, 1.0f);
    detail::writeGuest<f32>(0x104b4c60u, 1.0f);
    detail::writeGuest<f32>(0x104b4cc8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x4cc8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4c9cu, 1.0f);
    detail::writeGuest<f32>(0x104b4ca0u, 0.0f);
    detail::writeGuest<f32>(0x104b4c6cu, 1.0f);
    detail::writeGuest<f32>(0x104b4c70u, 1.0f);
    detail::writeGuest<f32>(0x104b4c58u, 1.0f);
    detail::writeGuest<f32>(0x104b4c5cu, 1.0f);
    detail::writeGuest<f32>(0x104b4c50u, 0.5f);
    detail::writeGuest<f32>(0x104b4ca4u, 1.0f);
    detail::writeGuest<f32>(0x104b4c4cu, 0.5f);
    detail::writeGuest<f32>(0x104b4c84u, 1.0f);
    detail::writeGuest<f32>(0x104b4c78u, 1.0f);
    detail::writeGuest<f32>(0x104b4c80u, 0.0f);
    detail::writeGuest<f32>(0x104b4c98u, 0.0f);
    detail::writeGuest<f32>(0x104b4c7cu, 0.0f);
    detail::writeGuest<f32>(0x104b4ca8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x4ca8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b4cd8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x4cd8u);
    detail::writeGuest<f32>(0x104b4c48u, 0.5f);
    detail::writeGuest<f32>(0x104b4d24u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4d30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4d38u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x4d38u);
    detail::writeGuest<f32>(0x104b4d14u, 0.5f);
    detail::writeGuest<f32>(0x104b4d50u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4d08u, 1.0f);
    detail::writeGuest<f32>(0x104b4d0cu, 0.0f);
    detail::writeGuest<f32>(0x104b4d10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4d4cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4d48u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b4d2cu, 1.0f);
    detail::writeGuest<f32>(0x104b4d28u, 0.0f);
    detail::writeGuest<f32>(0x104b4d34u, 0.5f);
    detail::writeGuest<f32>(0x104b4cf4u, 0.5f);
    detail::writeGuest<f32>(0x104b4ce8u, 1.0f);
    detail::writeGuest<f32>(0x104b4cecu, 1.0f);
    detail::writeGuest<f32>(0x104b4cf0u, 0.0f);
    detail::writeGuest<f32>(0x104b4d20u, 1.0f);
    detail::writeGuest<f32>(0x104b4d1cu, 1.0f);
    detail::writeGuest<f32>(0x104b4d18u, 0.0f);
    detail::writeGuest<f32>(0x104b4d04u, 1.0f);
    detail::writeGuest<f32>(0x104b4cf8u, 1.0f);
    detail::writeGuest<f32>(0x104b4d00u, 1.0f);
    detail::writeGuest<f32>(0x104b4cfcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022dcecc, &action_helper_022dcecc);

ksys::act::ai::ActionBase* action_helper_022ddbe4(u32 param_u0) {
    u8 flag_1 = detail::readField<u8>(detail::globalPtr(param_u0), 0xa8);
    if (!((static_cast<s32>(static_cast<u32>(flag_1)) == 0))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(param_u0), 0x28);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(static_cast<u32>(flag_3));
}
BOTW_EXPORT(0x022ddbe4, &action_helper_022ddbe4);

ksys::act::ai::ActionBase* action_helper_022ddc28(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b4d68u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x4d68u);
    detail::writeGuest<f32>(0x104b4d5cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b4d64u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b4d58u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b4d60u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4d88u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x4d88u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b4d65u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4d78u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x4d78u);
    detail::writeGuest<f32>(0x104b4da4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4db4u, 1.0f);
    detail::writeGuest<f32>(0x104b4ddcu, 0.0f);
    detail::writeGuest<f32>(0x104b4dd8u, 1.0f);
    detail::writeGuest<f32>(0x104b4dc4u, 0.5f);
    detail::writeGuest<u32>(0x104b4d54u, 0x0u);
    detail::writeGuest<f32>(0x104b4de0u, 0.0f);
    detail::writeGuest<f32>(0x104b4de4u, 0.5f);
    detail::writeGuest<f32>(0x104b4e08u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x4e08u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4db8u, 1.0f);
    detail::writeGuest<f32>(0x104b4db0u, 1.0f);
    detail::writeGuest<f32>(0x104b4e18u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x4e18u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4decu, 1.0f);
    detail::writeGuest<f32>(0x104b4df0u, 0.0f);
    detail::writeGuest<f32>(0x104b4dbcu, 1.0f);
    detail::writeGuest<f32>(0x104b4dc0u, 1.0f);
    detail::writeGuest<f32>(0x104b4da8u, 1.0f);
    detail::writeGuest<f32>(0x104b4dacu, 1.0f);
    detail::writeGuest<f32>(0x104b4da0u, 0.5f);
    detail::writeGuest<f32>(0x104b4df4u, 1.0f);
    detail::writeGuest<f32>(0x104b4d9cu, 0.5f);
    detail::writeGuest<f32>(0x104b4dd4u, 1.0f);
    detail::writeGuest<f32>(0x104b4dc8u, 1.0f);
    detail::writeGuest<f32>(0x104b4dd0u, 0.0f);
    detail::writeGuest<f32>(0x104b4de8u, 0.0f);
    detail::writeGuest<f32>(0x104b4dccu, 0.0f);
    detail::writeGuest<f32>(0x104b4df8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x4df8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b4e28u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x4e28u);
    detail::writeGuest<f32>(0x104b4d98u, 0.5f);
    detail::writeGuest<f32>(0x104b4e74u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4e80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b4e88u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x4e88u);
    detail::writeGuest<f32>(0x104b4e64u, 0.5f);
    detail::writeGuest<f32>(0x104b4ea0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4e58u, 1.0f);
    detail::writeGuest<f32>(0x104b4e5cu, 0.0f);
    detail::writeGuest<f32>(0x104b4e60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b4e9cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4e98u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b4e7cu, 1.0f);
    detail::writeGuest<f32>(0x104b4e78u, 0.0f);
    detail::writeGuest<f32>(0x104b4e84u, 0.5f);
    detail::writeGuest<f32>(0x104b4e44u, 0.5f);
    detail::writeGuest<f32>(0x104b4e38u, 1.0f);
    detail::writeGuest<f32>(0x104b4e3cu, 1.0f);
    detail::writeGuest<f32>(0x104b4e40u, 0.0f);
    detail::writeGuest<f32>(0x104b4e70u, 1.0f);
    detail::writeGuest<f32>(0x104b4e6cu, 1.0f);
    detail::writeGuest<f32>(0x104b4e68u, 0.0f);
    detail::writeGuest<f32>(0x104b4e54u, 1.0f);
    detail::writeGuest<f32>(0x104b4e48u, 1.0f);
    detail::writeGuest<f32>(0x104b4e50u, 1.0f);
    detail::writeGuest<f32>(0x104b4e4cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022ddc28, &action_helper_022ddc28);

ksys::act::ai::ActionBase* action_helper_022dedd0(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b5024u, 1.0f);
    u32 val_1 = (0x104b0000u + 0x5024u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x20, 1.0f);
    detail::writeGuest<f32>(0x104b4edcu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104b4eccu, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x14, 0.0f);
    detail::writeGuest<f32>(0x104b4ed0u, 0.008726646f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x1c, 0.0f);
    detail::writeGuest<f32>(0x104b4ed8u, detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x2c, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x18, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x30, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x28, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x38, 0.0f);
    detail::writeGuest<f32>(0x104b4ed4u, 2.7925267f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x44, -1.0f);
    detail::writeGuest<f32>(0x104b4eecu, 0.0f);
    detail::writeGuest<u8>(0x104b4ee5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_1), 0x10, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x34, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x40, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x24, -1.0f);
    detail::writeGuest<f32>(0x104b4ef8u, 0.0f);
    u32 val_2 = (0x104b0000u + 0x4ef8u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4ef0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x3c, 0.0f);
    detail::writeGuest<f32>(0x104b4f08u, 0.5f);
    u32 val_3 = (0x104b0000u + 0x4f08u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b4ef4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.5f);
    detail::writeGuest<u32>(0x104b4ee0u, 0x8004efu);
    detail::writeGuest<f32>(0x104b4f18u, 0.5f);
    u32 val_4 = (0x104b0000u + 0x4f18u);
    detail::writeGuest<u8>(0x104b4ee4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b4f54u, 1.0f);
    detail::writeGuest<f32>(0x104b4f28u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x4f28u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b4ee8u, 0.0f);
    detail::writeGuest<f32>(0x104b4f38u, 1.0f);
    u32 val_6 = (0x104b0000u + 0x4f38u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b4f84u, 0.5f);
    detail::writeGuest<f32>(0x104b4f48u, 1.0f);
    detail::writeGuest<f32>(0x104b4fccu, 0.0f);
    detail::writeGuest<f32>(0x104b4f74u, 1.0f);
    detail::writeGuest<f32>(0x104b4fc8u, 1.0f);
    detail::writeGuest<f32>(0x104b4f98u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x4f98u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b4f8cu, 0.0f);
    detail::writeGuest<f32>(0x104b4f4cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b4f50u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b4f90u, 1.0f);
    detail::writeGuest<f32>(0x104b4fc0u, 0.0f);
    detail::writeGuest<f32>(0x104b4fb4u, 1.0f);
    detail::writeGuest<f32>(0x104b4fbcu, 1.0f);
    detail::writeGuest<f32>(0x104b4fb8u, 1.0f);
    detail::writeGuest<f32>(0x104b4fc4u, 0.5f);
    detail::writeGuest<f32>(0x104b4fe4u, 0.5f);
    detail::writeGuest<f32>(0x104b4f64u, 0.5f);
    detail::writeGuest<f32>(0x104b4f58u, 1.0f);
    detail::writeGuest<f32>(0x104b5010u, 0.0f);
    detail::writeGuest<f32>(0x104b500cu, 0.0f);
    detail::writeGuest<f32>(0x104b5008u, 0.0f);
    detail::writeGuest<f32>(0x104b5014u, 0.0f);
    detail::writeGuest<f32>(0x104b4f80u, 0.0f);
    detail::writeGuest<f32>(0x104b4f7cu, 1.0f);
    detail::writeGuest<f32>(0x104b4f78u, 0.0f);
    detail::writeGuest<f32>(0x104b4f5cu, 0.0f);
    detail::writeGuest<f32>(0x104b4f60u, 0.0f);
    detail::writeGuest<f32>(0x104b4fb0u, 0.0f);
    detail::writeGuest<f32>(0x104b4facu, 1.0f);
    detail::writeGuest<f32>(0x104b4fa8u, 1.0f);
    detail::writeGuest<f32>(0x104b4fe0u, 1.0f);
    detail::writeGuest<f32>(0x104b4fd0u, 1.0f);
    detail::writeGuest<f32>(0x104b4fd4u, 1.0f);
    detail::writeGuest<f32>(0x104b4fdcu, 0.0f);
    detail::writeGuest<f32>(0x104b4fd8u, 1.0f);
    detail::writeGuest<f32>(0x104b5018u, 3.4028235e+38f);
    u32 val_8 = (0x104b0000u + 0x5018u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b4f6cu, 1.0f);
    detail::writeGuest<f32>(0x104b4f68u, 0.0f);
    detail::writeGuest<f32>(0x104b4f70u, 0.0f);
    detail::writeGuest<f32>(0x104b4f88u, 0.0f);
    detail::writeGuest<f32>(0x104b4f94u, 1.0f);
    detail::writeGuest<f32>(0x104b5004u, 0.5f);
    detail::writeGuest<f32>(0x104b4ff8u, 0.0f);
    detail::writeGuest<f32>(0x104b4ffcu, 1.0f);
    detail::writeGuest<f32>(0x104b5000u, 1.0f);
    detail::writeGuest<f32>(0x104b4ff4u, 1.0f);
    detail::writeGuest<f32>(0x104b4fe8u, 0.0f);
    detail::writeGuest<f32>(0x104b4ff0u, 1.0f);
    detail::writeGuest<f32>(0x104b4fecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 3.4028235e+38f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104b4f58u);
}
BOTW_EXPORT(0x022dedd0, &action_helper_022dedd0);

ksys::act::ai::ActionBase* action_helper_022e192c(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_p4;
    (void)param_p7;
    u32 val_1 = detail::readField<u32>(param_p0, 0x50);
    detail::writeField<u32>(param_p0, 0xb4, 0x0u);
    u32 mval_2 = 0u;
    if (static_cast<s32>(val_1) == 0) {
        mval_2 = 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        u32 mval_4 = 0u;
        if (!((static_cast<s32>(val_3) == 0))) {
            u32 gval_5 = detail::readGlobal<u32>(0x104877e8u);
            u32 val_6 = (0x10480000u + 0x77e8u);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                u32 val_7 = (0x10080000u + 0xffff92e8u);
                detail::writeField<u32>(detail::globalPtr(val_6), 0x0, 0x1u);
                detail::writeGuest<u32>(0x104877e4u, val_7);
            }
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
            (void)detail::readField<u32>(detail::globalPtr(val_8), 0xc);
            u32 res_10 =
                detail::vcallWithThis<u32>(detail::globalPtr(val_3), 0x0, 0xc, val_3, 0x104877e4u,
                                           param_u2, param_u3, val_8, param_p5, param_u6, gval_5);
            u32 mval_11 = val_3;
            if (!(!((static_cast<s32>(res_10) == 0)))) {
                mval_11 = 0x0u;
            }
            u32 mval_12 = 0u;
            if (!((static_cast<s32>(mval_11) == 0))) {
                u32 val_13 = detail::readField<u32>(detail::globalPtr(mval_11), 0xac);
                u32 val_14 = (val_13 + 0x1u);
                detail::writeField<u32>(detail::globalPtr(mval_11), 0xac, val_14);
                detail::writeField<u32>(param_p0, 0xb4, val_1);
                mval_12 = 0x1u;
            } else {
                mval_12 = 0x0u;
            }
            mval_4 = mval_12;
        } else {
            u32 res_15 = botw::abi::call<u32>(0x0308e5a0u, 0xb0u, param_p1);
            u32 mval_16 = 0u;
            if (static_cast<s32>(res_15) == 0) {
                mval_16 = 0x0u;
            } else {
                if (!((static_cast<s32>(res_15) == 0))) {
                    u32 val_17 = (res_15 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(res_15), 0x0, 0x10079298u);
                    if (!((static_cast<s32>(val_17) == 0))) {
                        botw::abi::call<void>(0x0420cbd8u, val_17, 0xau, 0xcu, 0x22e3330u);
                        detail::writeField<u8>(detail::globalPtr(val_17), 0x8c,
                                               static_cast<u8>(0x0u));
                        detail::writeField<f32>(detail::globalPtr(val_17), 0x88, 10.0f);
                        detail::writeField<f32>(detail::globalPtr(val_17), 0x84, 1.0f);
                        detail::writeField<f32>(detail::globalPtr(val_17), 0x78, 10.0f);
                        detail::writeField<u32>(detail::globalPtr(val_17), 0x7c, 0x0u);
                        u32 val_19 = (val_17 + 0x90u);
                        detail::writeField<f32>(detail::globalPtr(val_17), 0x80, 0.0f);
                        if (!((static_cast<s32>(val_19) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(val_19), 0x4, 3.4028235e+38f);
                            detail::writeField<f32>(detail::globalPtr(val_19), 0xc,
                                                    -3.4028235e+38f);
                            detail::writeField<f32>(detail::globalPtr(val_19), 0x0, 3.4028235e+38f);
                            detail::writeField<f32>(detail::globalPtr(val_19), 0x10,
                                                    -3.4028235e+38f);
                            detail::writeField<f32>(detail::globalPtr(val_19), 0x8, 3.4028235e+38f);
                            detail::writeField<f32>(detail::globalPtr(val_19), 0x14,
                                                    -3.4028235e+38f);
                        } else {
                            u32 res_20 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                            if (!((static_cast<s32>(res_20) == 0))) {
                                detail::writeField<f32>(detail::globalPtr(res_20), 0x4,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(res_20), 0xc,
                                                        -3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(res_20), 0x0,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(res_20), 0x10,
                                                        -3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(res_20), 0x8,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(res_20), 0x14,
                                                        -3.4028235e+38f);
                            }
                        }
                    } else {
                        u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0xa8u);
                        if (!((static_cast<s32>(res_21) == 0))) {
                            botw::abi::call<void>(0x0420cbd8u, res_21, 0xau, 0xcu, 0x22e3330u);
                            detail::writeField<u8>(detail::globalPtr(res_21), 0x8c,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<f32>(detail::globalPtr(res_21), 0x88, 10.0f);
                            detail::writeField<f32>(detail::globalPtr(res_21), 0x84, 1.0f);
                            detail::writeField<f32>(detail::globalPtr(res_21), 0x78, 10.0f);
                            detail::writeField<u32>(detail::globalPtr(res_21), 0x7c, 0x0u);
                            u32 val_23 = (res_21 + 0x90u);
                            detail::writeField<f32>(detail::globalPtr(res_21), 0x80, 0.0f);
                            if (!((static_cast<s32>(val_23) == 0))) {
                                detail::writeField<f32>(detail::globalPtr(val_23), 0x4,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_23), 0xc,
                                                        -3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_23), 0x0,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_23), 0x10,
                                                        -3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_23), 0x8,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_23), 0x14,
                                                        -3.4028235e+38f);
                            } else {
                                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                                if (!((static_cast<s32>(res_24) == 0))) {
                                    detail::writeField<f32>(detail::globalPtr(res_24), 0x4,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_24), 0xc,
                                                            -3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_24), 0x0,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_24), 0x10,
                                                            -3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_24), 0x8,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_24), 0x14,
                                                            -3.4028235e+38f);
                                }
                            }
                        }
                    }
                } else {
                    u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0xacu);
                    if (!((static_cast<s32>(res_25) == 0))) {
                        u32 val_26 = (res_25 + 0x4u);
                        detail::writeField<u32>(detail::globalPtr(res_25), 0x0, 0x10079298u);
                        if (!((static_cast<s32>(val_26) == 0))) {
                            botw::abi::call<void>(0x0420cbd8u, val_26, 0xau, 0xcu, 0x22e3330u);
                            detail::writeField<u8>(detail::globalPtr(val_26), 0x8c,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<f32>(detail::globalPtr(val_26), 0x88, 10.0f);
                            detail::writeField<f32>(detail::globalPtr(val_26), 0x84, 1.0f);
                            detail::writeField<f32>(detail::globalPtr(val_26), 0x78, 10.0f);
                            detail::writeField<u32>(detail::globalPtr(val_26), 0x7c, 0x0u);
                            u32 val_28 = (val_26 + 0x90u);
                            detail::writeField<f32>(detail::globalPtr(val_26), 0x80, 0.0f);
                            if (!((static_cast<s32>(val_28) == 0))) {
                                detail::writeField<f32>(detail::globalPtr(val_28), 0x4,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_28), 0xc,
                                                        -3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_28), 0x0,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_28), 0x10,
                                                        -3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_28), 0x8,
                                                        3.4028235e+38f);
                                detail::writeField<f32>(detail::globalPtr(val_28), 0x14,
                                                        -3.4028235e+38f);
                            } else {
                                u32 res_29 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                                if (!((static_cast<s32>(res_29) == 0))) {
                                    detail::writeField<f32>(detail::globalPtr(res_29), 0x4,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_29), 0xc,
                                                            -3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_29), 0x0,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_29), 0x10,
                                                            -3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_29), 0x8,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(res_29), 0x14,
                                                            -3.4028235e+38f);
                                }
                            }
                        } else {
                            u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0xa8u);
                            if (!((static_cast<s32>(res_30) == 0))) {
                                botw::abi::call<void>(0x0420cbd8u, res_30, 0xau, 0xcu, 0x22e3330u);
                                detail::writeField<u8>(detail::globalPtr(res_30), 0x8c,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<f32>(detail::globalPtr(res_30), 0x88, 10.0f);
                                detail::writeField<f32>(detail::globalPtr(res_30), 0x84, 1.0f);
                                detail::writeField<f32>(detail::globalPtr(res_30), 0x78, 10.0f);
                                detail::writeField<u32>(detail::globalPtr(res_30), 0x7c, 0x0u);
                                u32 val_32 = (res_30 + 0x90u);
                                detail::writeField<f32>(detail::globalPtr(res_30), 0x80, 0.0f);
                                if (!((static_cast<s32>(val_32) == 0))) {
                                    detail::writeField<f32>(detail::globalPtr(val_32), 0x4,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(val_32), 0xc,
                                                            -3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(val_32), 0x0,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(val_32), 0x10,
                                                            -3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(val_32), 0x8,
                                                            3.4028235e+38f);
                                    detail::writeField<f32>(detail::globalPtr(val_32), 0x14,
                                                            -3.4028235e+38f);
                                } else {
                                    u32 res_33 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                                    if (!((static_cast<s32>(res_33) == 0))) {
                                        detail::writeField<f32>(detail::globalPtr(res_33), 0x4,
                                                                3.4028235e+38f);
                                        detail::writeField<f32>(detail::globalPtr(res_33), 0xc,
                                                                -3.4028235e+38f);
                                        detail::writeField<f32>(detail::globalPtr(res_33), 0x0,
                                                                3.4028235e+38f);
                                        detail::writeField<f32>(detail::globalPtr(res_33), 0x10,
                                                                -3.4028235e+38f);
                                        detail::writeField<f32>(detail::globalPtr(res_33), 0x8,
                                                                3.4028235e+38f);
                                        detail::writeField<f32>(detail::globalPtr(res_33), 0x14,
                                                                -3.4028235e+38f);
                                    }
                                }
                            }
                        }
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_15), 0xac, 0x1u);
                detail::writeField<u32>(detail::globalPtr(res_15), 0x0, 0x100792c8u);
                detail::writeField<u32>(detail::globalPtr(val_1), 0x0, res_15);
                detail::writeField<u32>(param_p0, 0xb4, val_1);
                mval_16 = 0x1u;
            }
            mval_4 = mval_16;
        }
        mval_2 = mval_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x022e192c, &action_helper_022e192c);

ksys::act::ai::ActionBase* action_helper_022e3094(void* param_p0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_1 = detail::readField<u32>(param_p0, 0x4c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(param_p1, 0x0, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(param_p1, 0x4, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(param_p1, 0x8, val_4);
    u32 val_5 = detail::readField<u32>(param_p0, 0x24);
    f32 fval_6 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    f32 fval_8 = static_cast<f32>(static_cast<f64>(fval_6) + static_cast<f64>(fval_7));
    detail::writeField<f32>(param_p1, 0x4, fval_8);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x022e3094, &action_helper_022e3094);

ksys::act::ai::ActionBase* action_helper_022e35d0(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x104877e0u);
    u32 val_2 = (0x10480000u + 0x77e0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10080000u + 0xffff92b8u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x104877dcu, val_3);
    }
    if (!((param_u1 == 0x104877dcu))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x10079268u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022e35d0, &action_helper_022e35d0);

ksys::act::ai::ActionBase* action_helper_022e3648(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104877e8u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10080000u + 0xffff92e8u);
        detail::writeGuest<u32>(0x104877e8u, 0x1u);
        detail::writeGuest<u32>(0x104877e4u, val_2);
    }
    if (!((param_u1 == 0x104877e4u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x104877e0u);
        u32 val_4 = (0x10480000u + 0x77e0u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10080000u + 0xffff92b8u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x104877dcu, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x104877dcu))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10080000u + 0xffff9268u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022e3648, &action_helper_022e3648);

ksys::act::ai::ActionBase* action_helper_022e3a20(void* param_p0, void* param_p1) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    (void)detail::readField<f32>(param_p1, 0x4);
    (void)detail::readField<f32>(param_p0, 0x5c);
    if (static_cast<f64>(fval_2) < static_cast<f64>(0.0f)) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    } else {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
}
BOTW_EXPORT(0x022e3a20, &action_helper_022e3a20);

ksys::act::ai::ActionBase* action_helper_022e3a54(void* param_p0, void* param_p1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (static_cast<s32>(res_2) == 0) {
        u32 gval_3 = detail::readGlobal<u32>(0x10549de8u);
        detail::writeField<u32>(param_p1, 0x0, gval_3);
        u32 gval_4 = detail::readGlobal<u32>(0x10549decu);
        detail::writeField<u32>(param_p1, 0x4, gval_4);
        u32 gval_5 = detail::readGlobal<u32>(0x10549df0u);
        detail::writeField<u32>(param_p1, 0x8, gval_5);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
    } else {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_11 = (-(fval_9));
        f32 fval_12 = (-(fval_10));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_11);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        f32 fval_15 = (-(fval_13));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_12);
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_15);
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_16);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_14);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_20 = static_cast<f32>(static_cast<f64>(fval_18) * static_cast<f64>(fval_18));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_19);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_17);
        f32 fval_21 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_19), static_cast<f64>(fval_19), static_cast<f64>(fval_20)));
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_18);
        f32 fval_23 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_22), static_cast<f64>(fval_22), static_cast<f64>(fval_21)));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_22);
        f32 fmv_24 = fval_23;
        if (!(!((static_cast<f64>(fval_23) > static_cast<f64>(0.0f))))) {
            f64 dval_25 = (1.0 / std::sqrt(static_cast<f64>(fval_23)));
            f32 fval_26 = static_cast<f32>(dval_25 * dval_25);
            f32 fval_27 = static_cast<f32>(dval_25 * static_cast<f64>(0.5f));
            f32 fval_28 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_26), static_cast<f64>(fval_23), -(static_cast<f64>(3.0f))));
            f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_28) * static_cast<f64>(fval_27));
            f32 ps0_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_31 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_33 = static_cast<f32>(static_cast<f64>(ps0_30) * static_cast<f64>(fval_29));
            f32 ps1_34 = static_cast<f32>(static_cast<f64>(ps1_31) * static_cast<f64>(fval_29));
            f32 fval_35 = static_cast<f32>(static_cast<f64>(fval_32) * static_cast<f64>(fval_29));
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_33);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_34);
            f32 fval_36 = static_cast<f32>(static_cast<f64>(fval_23) * static_cast<f64>(fval_29));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_35);
            fmv_24 = fval_36;
        }
        if (!(!((static_cast<f64>(fmv_24) < static_cast<f64>(1.1920929e-07f))))) {
            f32 gfval_37 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_38 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_37);
            f32 gfval_39 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_38);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_39);
        }
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(param_p1, 0x0, val_40);
        u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(param_p1, 0x4, val_41);
        detail::writeField<u32>(param_p1, 0x8, val_42);
        u32 val_43 = detail::readField<u32>(param_p0, 0x10);
        f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_43), 0x0);
        if (static_cast<f64>(fval_44) < static_cast<f64>(0.0f)) {
            f32 fval_45 = detail::readField<f32>(param_p1, 0x0);
            f32 fval_46 = detail::readField<f32>(param_p1, 0x4);
            f32 fval_47 = (-(fval_45));
            f32 fval_48 = (-(fval_46));
            detail::writeField<f32>(param_p1, 0x0, fval_47);
            detail::writeField<f32>(param_p1, 0x4, fval_48);
            f32 fval_49 = detail::readField<f32>(param_p1, 0x8);
            f32 fval_50 = static_cast<f32>(static_cast<f64>(fval_48) * static_cast<f64>(fval_48));
            f32 fval_51 = detail::readField<f32>(param_p1, 0x0);
            f32 fval_52 = (-(fval_49));
            f32 fval_53 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_51), static_cast<f64>(fval_51), static_cast<f64>(fval_50)));
            f32 fval_54 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_52), static_cast<f64>(fval_52), static_cast<f64>(fval_53)));
            detail::writeField<f32>(param_p1, 0x8, fval_52);
            if (!((static_cast<f64>(fval_54) > static_cast<f64>(0.0f)))) {
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
            } else {
                f64 dval_55 = (1.0 / std::sqrt(static_cast<f64>(fval_54)));
                f32 fval_56 = static_cast<f32>(dval_55 * dval_55);
                f32 fval_57 = static_cast<f32>(dval_55 * static_cast<f64>(0.5f));
                f32 fval_58 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_56), static_cast<f64>(fval_54),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_59 =
                    static_cast<f32>(static_cast<f64>(fval_58) * static_cast<f64>(fval_57));
                f32 fval_60 = detail::readField<f32>(param_p1, 0x8);
                f32 ps0_61 = detail::readField<f32>(param_p1, 0x0);
                f32 ps1_62 = detail::readField<f32>(param_p1, 0x4);
                f32 fval_63 =
                    static_cast<f32>(static_cast<f64>(fval_60) * static_cast<f64>(fval_59));
                f32 ps0_64 = static_cast<f32>(static_cast<f64>(ps0_61) * static_cast<f64>(fval_59));
                f32 ps1_65 = static_cast<f32>(static_cast<f64>(ps1_62) * static_cast<f64>(fval_59));
                detail::writeField<f32>(param_p1, 0x8, fval_63);
                detail::writeField<f32>(param_p1, 0x0, ps0_64);
                detail::writeField<f32>(param_p1, 0x4, ps1_65);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
            }
        } else {
            f32 fval_66 = detail::readField<f32>(param_p1, 0x4);
            f32 fval_67 = static_cast<f32>(static_cast<f64>(fval_66) * static_cast<f64>(fval_66));
            f32 fval_68 = detail::readField<f32>(param_p1, 0x0);
            f32 fval_69 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_68), static_cast<f64>(fval_68), static_cast<f64>(fval_67)));
            f32 fval_70 = detail::readField<f32>(param_p1, 0x8);
            f32 fval_71 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_70), static_cast<f64>(fval_70), static_cast<f64>(fval_69)));
            if (!((static_cast<f64>(fval_71) > static_cast<f64>(0.0f)))) {
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
            } else {
                f64 dval_72 = (1.0 / std::sqrt(static_cast<f64>(fval_71)));
                f32 fval_73 = static_cast<f32>(dval_72 * dval_72);
                f32 fval_74 = static_cast<f32>(dval_72 * static_cast<f64>(0.5f));
                f32 fval_75 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_73), static_cast<f64>(fval_71),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_76 =
                    static_cast<f32>(static_cast<f64>(fval_75) * static_cast<f64>(fval_74));
                f32 fval_77 = detail::readField<f32>(param_p1, 0x8);
                f32 ps0_78 = detail::readField<f32>(param_p1, 0x0);
                f32 ps1_79 = detail::readField<f32>(param_p1, 0x4);
                f32 fval_80 =
                    static_cast<f32>(static_cast<f64>(fval_77) * static_cast<f64>(fval_76));
                f32 ps0_81 = static_cast<f32>(static_cast<f64>(ps0_78) * static_cast<f64>(fval_76));
                f32 ps1_82 = static_cast<f32>(static_cast<f64>(ps1_79) * static_cast<f64>(fval_76));
                detail::writeField<f32>(param_p1, 0x8, fval_80);
                detail::writeField<f32>(param_p1, 0x0, ps0_81);
                detail::writeField<f32>(param_p1, 0x4, ps1_82);
                return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
            }
        }
    }
}
BOTW_EXPORT(0x022e3a54, &action_helper_022e3a54);

ksys::act::ai::ActionBase* action_helper_022e4908() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022e4908, &action_helper_022e4908);

ksys::act::ai::ActionBase* action_helper_022e4910(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(param_p0, 0xb);
    u32 val_2 = detail::readField<u32>(param_p0, 0x0);
    u32 val_3 = (static_cast<u32>(flag_1) | 0x4u);
    detail::writeField<u8>(param_p0, 0xb, static_cast<u8>(val_3));
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_2);
    u32 mval_5 = res_4;
    if (!((static_cast<s32>(res_4) == 0))) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_7 = detail::readField<u32>(param_p0, 0x0);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x260);
        detail::writeField<f32>(param_p0, 0x30, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x26c);
        detail::writeField<f32>(param_p0, 0x34, fval_9);
        botw::abi::call<void>(0x02b816e8u, detail::addOffset(param_p0, 0x38), val_7);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x204);
        u32 val_12 = detail::readField<u32>(param_p0, 0x28);
        detail::writeField<f32>(param_p0, 0x5c, fval_11);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_7), 0x214);
        detail::writeField<f32>(param_p0, 0x60, fval_13);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_7), 0x224);
        detail::writeField<f32>(param_p0, 0x6c, 8.0f);
        detail::writeField<f32>(param_p0, 0x64, fval_14);
        detail::writeField<f32>(param_p0, 0x70, -1.0f);
        detail::writeField<f32>(param_p0, 0x68, 8.0f);
        detail::writeField<f32>(param_p0, 0x74, fval_13);
        (void)detail::readField<u32>(detail::globalPtr(val_12), 0x1c);
        detail::vcallWithThis<void>(param_p0, 0x28, 0x1c, detail::addOffset(param_p0, 0x24));
        u32 val_17 = detail::readField<u32>(param_p0, 0x24);
        u32 res_18 = botw::abi::call<u32>(0x037946f0u, param_p0, val_17, 0x1u, 0x0u, 0x0u, -1.0f);
        mval_5 = res_18;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_5);
}
BOTW_EXPORT(0x022e4910, &action_helper_022e4910);

ksys::act::ai::ActionBase* action_helper_022e53d8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e53d8, &action_helper_022e53d8);

ksys::act::ai::ActionBase* action_helper_022e53e0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e53e0, &action_helper_022e53e0);

ksys::act::ai::ActionBase* action_helper_022e53e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022e53e8, &action_helper_022e53e8);

ksys::act::ai::ActionBase* action_helper_022e53f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e53f0, &action_helper_022e53f0);

ksys::act::ai::ActionBase* action_helper_022e53f8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e53f8, &action_helper_022e53f8);

ksys::act::ai::ActionBase* action_helper_022e5400() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022e5400, &action_helper_022e5400);

ksys::act::ai::ActionBase* action_helper_022e540c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e540c, &action_helper_022e540c);

ksys::act::ai::ActionBase* action_helper_022e5414() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e5414, &action_helper_022e5414);

ksys::act::ai::ActionBase* action_helper_022e541c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022e541c, &action_helper_022e541c);

ksys::act::ai::ActionBase* action_helper_022e5424() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e5424, &action_helper_022e5424);

ksys::act::ai::ActionBase* action_helper_022e5444() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e5444, &action_helper_022e5444);

ksys::act::ai::ActionBase* action_helper_022e55dc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022e55dc, &action_helper_022e55dc);

ksys::act::ai::ActionBase* action_helper_022e55e4(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048994cu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10080000u + 0xffff9874u);
        detail::writeGuest<u32>(0x1048994cu, 0x1u);
        detail::writeGuest<u32>(0x10489950u, val_2);
    }
    if (!((param_u1 == 0x10489950u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ed4u);
        u32 val_4 = (0x10480000u + 0x5ed4u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486d3cu, 0x10079864u);
        }
        u32 mval_5 = 0u;
        if (!((param_u1 == 0x10486d3cu))) {
            u32 gval_6 = detail::readGlobal<u32>(0x10485ed0u);
            u32 val_7 = (0x10480000u + 0x5ed0u);
            if (!(!((static_cast<s32>(gval_6) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d38u, 0x10079854u);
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
BOTW_EXPORT(0x022e55e4, &action_helper_022e55e4);

ksys::act::ai::ActionBase* action_helper_022e56b4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x022e56b4, &action_helper_022e56b4);

ksys::act::ai::ActionBase* action_helper_022e5824(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x022e5824, &action_helper_022e5824);

ksys::act::ai::ActionBase* action_helper_022e5888() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022e5888, &action_helper_022e5888);

ksys::act::ai::ActionBase* action_helper_022e5ea0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x2000u);
}
BOTW_EXPORT(0x022e5ea0, &action_helper_022e5ea0);

ksys::act::ai::ActionBase* action_helper_022e6214(void* param_p0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    u32 val_1 = detail::readField<u32>(param_p0, 0x24);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(param_p1, 0x0, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(param_p1, 0x4, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(param_p1, 0x8, val_4);
    u32 val_5 = detail::readField<u32>(param_p0, 0x1c);
    f32 fval_6 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    f32 fval_8 = static_cast<f32>(static_cast<f64>(fval_6) + static_cast<f64>(fval_7));
    detail::writeField<f32>(param_p1, 0x4, fval_8);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x022e6214, &action_helper_022e6214);

ksys::act::ai::ActionBase* action_helper_022e6390(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x448);
    if (static_cast<s32>(val_2) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_2);
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x032a264cu, val_2);
}
BOTW_EXPORT(0x022e6390, &action_helper_022e6390);

ksys::act::ai::ActionBase* action_helper_022e7130() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x2000u);
}
BOTW_EXPORT(0x022e7130, &action_helper_022e7130);

ksys::act::ai::ActionBase* action_helper_022e7274(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b5278u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5288u, 0.0f);
    detail::writeGuest<f32>(0x104b5274u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b5284u, 0.0f);
    detail::writeGuest<f32>(0x104b52a8u, 0.5f);
    detail::writeGuest<u32>(0x104b527cu, 0x8004efu);
    detail::writeGuest<f32>(0x104b5290u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x5290u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b52a4u, 0.5f);
    detail::writeGuest<f32>(0x104b52d0u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x52d0u);
    detail::writeGuest<f32>(0x104b52acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b52e0u, 1.0f);
    u32 val_3 = (0x104b0000u + 0x52e0u);
    detail::writeGuest<f32>(0x104b52ccu, 1.0f);
    detail::writeGuest<u32>(0x104b5270u, 0x0u);
    detail::writeGuest<f32>(0x104b52bcu, 0.5f);
    detail::writeGuest<f32>(0x104b52b0u, 0.5f);
    detail::writeGuest<f32>(0x104b52b8u, 0.5f);
    detail::writeGuest<f32>(0x104b52b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b52a0u, 0.5f);
    detail::writeGuest<f32>(0x104b52f0u, 1.0f);
    u32 val_4 = (0x104b0000u + 0x52f0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5280u, 0.0f);
    detail::writeGuest<f32>(0x104b528cu, 1.0f);
    detail::writeGuest<f32>(0x104b5300u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x5300u);
    detail::writeGuest<f32>(0x104b52c8u, 1.0f);
    detail::writeGuest<f32>(0x104b52c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b532cu, 1.0f);
    detail::writeGuest<f32>(0x104b52c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5368u, 1.0f);
    detail::writeGuest<f32>(0x104b5364u, 0.0f);
    detail::writeGuest<f32>(0x104b533cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b538cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b531cu, 0.5f);
    detail::writeGuest<f32>(0x104b5310u, 0.0f);
    detail::writeGuest<f32>(0x104b5314u, 1.0f);
    detail::writeGuest<f32>(0x104b534cu, 1.0f);
    detail::writeGuest<f32>(0x104b5318u, 0.0f);
    detail::writeGuest<f32>(0x104b5320u, 0.0f);
    detail::writeGuest<f32>(0x104b53a0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x53a0u);
    detail::writeGuest<f32>(0x104b53b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5324u, 0.0f);
    detail::writeGuest<f32>(0x104b5360u, 1.0f);
    detail::writeGuest<f32>(0x104b5388u, 1.0f);
    detail::writeGuest<f32>(0x104b53b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5398u, 1.0f);
    detail::writeGuest<f32>(0x104b535cu, 0.5f);
    detail::writeGuest<f32>(0x104b536cu, 1.0f);
    detail::writeGuest<f32>(0x104b5358u, 0.0f);
    detail::writeGuest<f32>(0x104b5354u, 1.0f);
    detail::writeGuest<f32>(0x104b5350u, 1.0f);
    detail::writeGuest<f32>(0x104b53b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5340u, 1.0f);
    detail::writeGuest<f32>(0x104b5348u, 0.0f);
    detail::writeGuest<f32>(0x104b5344u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b5384u, 1.0f);
    detail::writeGuest<f32>(0x104b5380u, 0.0f);
    detail::writeGuest<f32>(0x104b5394u, 1.0f);
    detail::writeGuest<f32>(0x104b5390u, 0.0f);
    detail::writeGuest<f32>(0x104b539cu, 0.5f);
    detail::writeGuest<f32>(0x104b5370u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x5370u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5334u, 0.0f);
    detail::writeGuest<f32>(0x104b5338u, 1.0f);
    detail::writeGuest<f32>(0x104b5330u, 0.0f);
    detail::writeGuest<f32>(0x104b5328u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x104b5320u);
}
BOTW_EXPORT(0x022e7274, &action_helper_022e7274);

ksys::act::ai::ActionBase* action_helper_022e7ac8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b53d0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x53d0u);
    detail::writeGuest<f32>(0x104b53c4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b53ccu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b53c0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b53c8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b53f0u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x53f0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b53cdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b53e0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x53e0u);
    detail::writeGuest<f32>(0x104b540cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b541cu, 1.0f);
    detail::writeGuest<f32>(0x104b5444u, 0.0f);
    detail::writeGuest<f32>(0x104b5440u, 1.0f);
    detail::writeGuest<f32>(0x104b542cu, 0.5f);
    detail::writeGuest<u32>(0x104b53bcu, 0x0u);
    detail::writeGuest<f32>(0x104b5448u, 0.0f);
    detail::writeGuest<f32>(0x104b544cu, 0.5f);
    detail::writeGuest<f32>(0x104b5470u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x5470u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5420u, 1.0f);
    detail::writeGuest<f32>(0x104b5418u, 1.0f);
    detail::writeGuest<f32>(0x104b5480u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x5480u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5454u, 1.0f);
    detail::writeGuest<f32>(0x104b5458u, 0.0f);
    detail::writeGuest<f32>(0x104b5424u, 1.0f);
    detail::writeGuest<f32>(0x104b5428u, 1.0f);
    detail::writeGuest<f32>(0x104b5410u, 1.0f);
    detail::writeGuest<f32>(0x104b5414u, 1.0f);
    detail::writeGuest<f32>(0x104b5408u, 0.5f);
    detail::writeGuest<f32>(0x104b545cu, 1.0f);
    detail::writeGuest<f32>(0x104b5404u, 0.5f);
    detail::writeGuest<f32>(0x104b543cu, 1.0f);
    detail::writeGuest<f32>(0x104b5430u, 1.0f);
    detail::writeGuest<f32>(0x104b5438u, 0.0f);
    detail::writeGuest<f32>(0x104b5450u, 0.0f);
    detail::writeGuest<f32>(0x104b5434u, 0.0f);
    detail::writeGuest<f32>(0x104b5460u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x5460u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b5490u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x5490u);
    detail::writeGuest<f32>(0x104b5400u, 0.5f);
    detail::writeGuest<f32>(0x104b54dcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b54e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b54f0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x54f0u);
    detail::writeGuest<f32>(0x104b54ccu, 0.5f);
    detail::writeGuest<f32>(0x104b5508u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b54c0u, 1.0f);
    detail::writeGuest<f32>(0x104b54c4u, 0.0f);
    detail::writeGuest<f32>(0x104b54c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5504u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5500u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b54e4u, 1.0f);
    detail::writeGuest<f32>(0x104b54e0u, 0.0f);
    detail::writeGuest<f32>(0x104b54ecu, 0.5f);
    detail::writeGuest<f32>(0x104b54acu, 0.5f);
    detail::writeGuest<f32>(0x104b54a0u, 1.0f);
    detail::writeGuest<f32>(0x104b54a4u, 1.0f);
    detail::writeGuest<f32>(0x104b54a8u, 0.0f);
    detail::writeGuest<f32>(0x104b54d8u, 1.0f);
    detail::writeGuest<f32>(0x104b54d4u, 1.0f);
    detail::writeGuest<f32>(0x104b54d0u, 0.0f);
    detail::writeGuest<f32>(0x104b54bcu, 1.0f);
    detail::writeGuest<f32>(0x104b54b0u, 1.0f);
    detail::writeGuest<f32>(0x104b54b8u, 1.0f);
    detail::writeGuest<f32>(0x104b54b4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022e7ac8, &action_helper_022e7ac8);

ksys::act::ai::ActionBase* action_helper_022e7d8c(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x022e7d8c, &action_helper_022e7d8c);

ksys::act::ai::ActionBase* action_helper_022e8808(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b5520u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x5520u);
    detail::writeGuest<f32>(0x104b5514u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b551cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b5510u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b5518u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5540u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x5540u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b551du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b5530u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x5530u);
    detail::writeGuest<f32>(0x104b555cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b556cu, 1.0f);
    detail::writeGuest<f32>(0x104b5594u, 0.0f);
    detail::writeGuest<f32>(0x104b5590u, 1.0f);
    detail::writeGuest<f32>(0x104b557cu, 0.5f);
    detail::writeGuest<u32>(0x104b550cu, 0x0u);
    detail::writeGuest<f32>(0x104b5598u, 0.0f);
    detail::writeGuest<f32>(0x104b559cu, 0.5f);
    detail::writeGuest<f32>(0x104b55c0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x55c0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5570u, 1.0f);
    detail::writeGuest<f32>(0x104b5568u, 1.0f);
    detail::writeGuest<f32>(0x104b55d0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x55d0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b55a4u, 1.0f);
    detail::writeGuest<f32>(0x104b55a8u, 0.0f);
    detail::writeGuest<f32>(0x104b5574u, 1.0f);
    detail::writeGuest<f32>(0x104b5578u, 1.0f);
    detail::writeGuest<f32>(0x104b5560u, 1.0f);
    detail::writeGuest<f32>(0x104b5564u, 1.0f);
    detail::writeGuest<f32>(0x104b5558u, 0.5f);
    detail::writeGuest<f32>(0x104b55acu, 1.0f);
    detail::writeGuest<f32>(0x104b5554u, 0.5f);
    detail::writeGuest<f32>(0x104b558cu, 1.0f);
    detail::writeGuest<f32>(0x104b5580u, 1.0f);
    detail::writeGuest<f32>(0x104b5588u, 0.0f);
    detail::writeGuest<f32>(0x104b55a0u, 0.0f);
    detail::writeGuest<f32>(0x104b5584u, 0.0f);
    detail::writeGuest<f32>(0x104b55b0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x55b0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b55e0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x55e0u);
    detail::writeGuest<f32>(0x104b5550u, 0.5f);
    detail::writeGuest<f32>(0x104b562cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5638u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5640u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x5640u);
    detail::writeGuest<f32>(0x104b561cu, 0.5f);
    detail::writeGuest<f32>(0x104b5658u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5610u, 1.0f);
    detail::writeGuest<f32>(0x104b5614u, 0.0f);
    detail::writeGuest<f32>(0x104b5618u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5654u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5650u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b5634u, 1.0f);
    detail::writeGuest<f32>(0x104b5630u, 0.0f);
    detail::writeGuest<f32>(0x104b563cu, 0.5f);
    detail::writeGuest<f32>(0x104b55fcu, 0.5f);
    detail::writeGuest<f32>(0x104b55f0u, 1.0f);
    detail::writeGuest<f32>(0x104b55f4u, 1.0f);
    detail::writeGuest<f32>(0x104b55f8u, 0.0f);
    detail::writeGuest<f32>(0x104b5628u, 1.0f);
    detail::writeGuest<f32>(0x104b5624u, 1.0f);
    detail::writeGuest<f32>(0x104b5620u, 0.0f);
    detail::writeGuest<f32>(0x104b560cu, 1.0f);
    detail::writeGuest<f32>(0x104b5600u, 1.0f);
    detail::writeGuest<f32>(0x104b5608u, 1.0f);
    detail::writeGuest<f32>(0x104b5604u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022e8808, &action_helper_022e8808);

ksys::act::ai::ActionBase* action_helper_022e8ca0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x7c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x022e8ca0, &action_helper_022e8ca0);

ksys::act::ai::ActionBase* action_helper_022e9118(u32 param_u0, void* param_p1) {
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
BOTW_EXPORT(0x022e9118, &action_helper_022e9118);

ksys::act::ai::ActionBase* action_helper_022e917c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x022e917c, &action_helper_022e917c);

ksys::act::ai::ActionBase* action_helper_022ed108(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b56f0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x56f0u);
    detail::writeGuest<f32>(0x104b56e4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b56ecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b56e0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b56e8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5710u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x5710u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b56edu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b5700u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x5700u);
    detail::writeGuest<f32>(0x104b572cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b573cu, 1.0f);
    detail::writeGuest<f32>(0x104b5764u, 0.0f);
    detail::writeGuest<f32>(0x104b5760u, 1.0f);
    detail::writeGuest<f32>(0x104b574cu, 0.5f);
    detail::writeGuest<u32>(0x104b56dcu, 0x0u);
    detail::writeGuest<f32>(0x104b5768u, 0.0f);
    detail::writeGuest<f32>(0x104b576cu, 0.5f);
    detail::writeGuest<f32>(0x104b5790u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x5790u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5740u, 1.0f);
    detail::writeGuest<f32>(0x104b5738u, 1.0f);
    detail::writeGuest<f32>(0x104b57a0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x57a0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5774u, 1.0f);
    detail::writeGuest<f32>(0x104b5778u, 0.0f);
    detail::writeGuest<f32>(0x104b5744u, 1.0f);
    detail::writeGuest<f32>(0x104b5748u, 1.0f);
    detail::writeGuest<f32>(0x104b5730u, 1.0f);
    detail::writeGuest<f32>(0x104b5734u, 1.0f);
    detail::writeGuest<f32>(0x104b5728u, 0.5f);
    detail::writeGuest<f32>(0x104b577cu, 1.0f);
    detail::writeGuest<f32>(0x104b5724u, 0.5f);
    detail::writeGuest<f32>(0x104b575cu, 1.0f);
    detail::writeGuest<f32>(0x104b5750u, 1.0f);
    detail::writeGuest<f32>(0x104b5758u, 0.0f);
    detail::writeGuest<f32>(0x104b5770u, 0.0f);
    detail::writeGuest<f32>(0x104b5754u, 0.0f);
    detail::writeGuest<f32>(0x104b5780u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x5780u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b57b0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x57b0u);
    detail::writeGuest<f32>(0x104b5720u, 0.5f);
    detail::writeGuest<f32>(0x104b57fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5808u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5810u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x5810u);
    detail::writeGuest<f32>(0x104b57ecu, 0.5f);
    detail::writeGuest<f32>(0x104b5828u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b57e0u, 1.0f);
    detail::writeGuest<f32>(0x104b57e4u, 0.0f);
    detail::writeGuest<f32>(0x104b57e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5824u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5820u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b5804u, 1.0f);
    detail::writeGuest<f32>(0x104b5800u, 0.0f);
    detail::writeGuest<f32>(0x104b580cu, 0.5f);
    detail::writeGuest<f32>(0x104b57ccu, 0.5f);
    detail::writeGuest<f32>(0x104b57c0u, 1.0f);
    detail::writeGuest<f32>(0x104b57c4u, 1.0f);
    detail::writeGuest<f32>(0x104b57c8u, 0.0f);
    detail::writeGuest<f32>(0x104b57f8u, 1.0f);
    detail::writeGuest<f32>(0x104b57f4u, 1.0f);
    detail::writeGuest<f32>(0x104b57f0u, 0.0f);
    detail::writeGuest<f32>(0x104b57dcu, 1.0f);
    detail::writeGuest<f32>(0x104b57d0u, 1.0f);
    detail::writeGuest<f32>(0x104b57d8u, 1.0f);
    detail::writeGuest<f32>(0x104b57d4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022ed108, &action_helper_022ed108);

ksys::act::ai::ActionBase* action_helper_022edba8(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x30);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x022edba8, &action_helper_022edba8);

ksys::act::ai::ActionBase* action_helper_022f1a14(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b58b0u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x58b0u);
    detail::writeGuest<f32>(0x104b58a4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b58acu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b58a0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b58a8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b58d0u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x58d0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b58adu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b58ecu, 0.5f);
    detail::writeGuest<f32>(0x104b58c0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x58c0u);
    detail::writeGuest<f32>(0x104b58fcu, 1.0f);
    detail::writeGuest<f32>(0x104b5924u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b590cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b5920u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104b588cu, 0x0u);
    detail::writeGuest<f32>(0x104b5900u, 1.0f);
    detail::writeGuest<f32>(0x104b5940u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x5940u);
    detail::writeGuest<f32>(0x104b5934u, 1.0f);
    detail::writeGuest<f32>(0x104b5938u, 0.0f);
    detail::writeGuest<f32>(0x104b593cu, 1.0f);
    detail::writeGuest<f32>(0x104b5928u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b5950u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x5950u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b5904u, 1.0f);
    detail::writeGuest<f32>(0x104b5908u, 1.0f);
    detail::writeGuest<f32>(0x104b5960u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x5960u);
    detail::writeGuest<f32>(0x104b58f8u, 1.0f);
    detail::writeGuest<f32>(0x104b592cu, 0.5f);
    detail::writeGuest<f32>(0x104b58f0u, 1.0f);
    detail::writeGuest<f32>(0x104b58f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5930u, 0.0f);
    detail::writeGuest<f32>(0x104b58e8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b591cu, 1.0f);
    detail::writeGuest<f32>(0x104b5970u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x5970u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b58e4u, 0.5f);
    detail::writeGuest<f32>(0x104b5910u, 1.0f);
    detail::writeGuest<f32>(0x104b5918u, 0.0f);
    detail::writeGuest<f32>(0x104b5914u, 0.0f);
    detail::writeGuest<f32>(0x104b598cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b59bcu, 1.0f);
    detail::writeGuest<f32>(0x104b58e0u, 0.5f);
    detail::writeGuest<f32>(0x104b59acu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b59d0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x59d0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b599cu, 1.0f);
    detail::writeGuest<f32>(0x104b59c8u, 1.0f);
    detail::writeGuest<u32>(0x104b5898u, 0x0u);
    detail::writeGuest<f32>(0x104b59e8u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104b5894u, 0x0u);
    detail::writeGuest<f32>(0x104b59e4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104b5890u, 0x0u);
    detail::writeGuest<f32>(0x104b59b8u, 1.0f);
    detail::writeGuest<f32>(0x104b59c4u, 1.0f);
    detail::writeGuest<f32>(0x104b59ccu, 0.5f);
    detail::writeGuest<f32>(0x104b5998u, 1.0f);
    detail::writeGuest<f32>(0x104b5994u, 0.0f);
    detail::writeGuest<f32>(0x104b59a0u, 1.0f);
    detail::writeGuest<f32>(0x104b59a4u, 0.0f);
    detail::writeGuest<f32>(0x104b59a8u, 1.0f);
    detail::writeGuest<f32>(0x104b59b4u, 1.0f);
    detail::writeGuest<f32>(0x104b59b0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b5980u, 1.0f);
    detail::writeGuest<f32>(0x104b5984u, 1.0f);
    detail::writeGuest<f32>(0x104b5988u, 0.0f);
    detail::writeGuest<f32>(0x104b59e0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b59c0u, 0.0f);
    detail::writeGuest<u32>(0x104b589cu, 0x0u);
    detail::writeGuest<f32>(0x104b5990u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x022f1a14, &action_helper_022f1a14);

ksys::act::ai::ActionBase* action_helper_022f380c(void* param_p0, void* param_p1, void* param_p2,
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
    detail::writeGuest<f32>(0x104b5a30u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x5a30u);
    detail::writeGuest<f32>(0x104b5a24u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b5a2cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b5a20u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b5a28u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5a50u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x5a50u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b5a2du, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b5a6cu, 0.5f);
    detail::writeGuest<f32>(0x104b5a40u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x5a40u);
    detail::writeGuest<f32>(0x104b5a7cu, 1.0f);
    detail::writeGuest<f32>(0x104b5aa4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b5a8cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b5aa0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x104b5a0cu, 0x0u);
    detail::writeGuest<f32>(0x104b5a80u, 1.0f);
    detail::writeGuest<f32>(0x104b5ac0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x5ac0u);
    detail::writeGuest<f32>(0x104b5ab4u, 1.0f);
    detail::writeGuest<f32>(0x104b5ab8u, 0.0f);
    detail::writeGuest<f32>(0x104b5abcu, 1.0f);
    detail::writeGuest<f32>(0x104b5aa8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b5ad0u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x5ad0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b5a84u, 1.0f);
    detail::writeGuest<f32>(0x104b5a88u, 1.0f);
    detail::writeGuest<f32>(0x104b5ae0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x5ae0u);
    detail::writeGuest<f32>(0x104b5a78u, 1.0f);
    detail::writeGuest<f32>(0x104b5aacu, 0.5f);
    detail::writeGuest<f32>(0x104b5a70u, 1.0f);
    detail::writeGuest<f32>(0x104b5a74u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5ab0u, 0.0f);
    detail::writeGuest<f32>(0x104b5a68u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5a9cu, 1.0f);
    detail::writeGuest<f32>(0x104b5af0u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x5af0u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5a64u, 0.5f);
    detail::writeGuest<f32>(0x104b5a90u, 1.0f);
    detail::writeGuest<f32>(0x104b5a98u, 0.0f);
    detail::writeGuest<f32>(0x104b5a94u, 0.0f);
    detail::writeGuest<f32>(0x104b5b0cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b5b3cu, 1.0f);
    detail::writeGuest<f32>(0x104b5a60u, 0.5f);
    detail::writeGuest<f32>(0x104b5b2cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5b50u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x5b50u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5b1cu, 1.0f);
    detail::writeGuest<f32>(0x104b5b48u, 1.0f);
    detail::writeGuest<u32>(0x104b5a18u, 0x0u);
    detail::writeGuest<f32>(0x104b5b68u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104b5a14u, 0x0u);
    detail::writeGuest<f32>(0x104b5b64u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x104b5a10u, 0x0u);
    detail::writeGuest<f32>(0x104b5b38u, 1.0f);
    detail::writeGuest<f32>(0x104b5b44u, 1.0f);
    detail::writeGuest<f32>(0x104b5b4cu, 0.5f);
    detail::writeGuest<f32>(0x104b5b18u, 1.0f);
    detail::writeGuest<f32>(0x104b5b14u, 0.0f);
    detail::writeGuest<f32>(0x104b5b20u, 1.0f);
    detail::writeGuest<f32>(0x104b5b24u, 0.0f);
    detail::writeGuest<f32>(0x104b5b28u, 1.0f);
    detail::writeGuest<f32>(0x104b5b34u, 1.0f);
    detail::writeGuest<f32>(0x104b5b30u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b5b00u, 1.0f);
    detail::writeGuest<f32>(0x104b5b04u, 1.0f);
    detail::writeGuest<f32>(0x104b5b08u, 0.0f);
    detail::writeGuest<f32>(0x104b5b60u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5b40u, 0.0f);
    detail::writeGuest<u32>(0x104b5a1cu, 0x0u);
    detail::writeGuest<f32>(0x104b5b10u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x022f380c, &action_helper_022f380c);

ksys::act::ai::ActionBase* action_helper_022f4a88(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b5b80u, 0x0u);
    detail::writeGuest<f32>(0x104b5bb8u, 0.5f);
    detail::writeGuest<f32>(0x104b5bc0u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x5bc0u);
    detail::writeGuest<f32>(0x104b5bb4u, 0.5f);
    detail::writeGuest<f32>(0x104b5b88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5bf4u, 0.0f);
    detail::writeGuest<f32>(0x104b5bf0u, 1.0f);
    detail::writeGuest<f32>(0x104b5bf8u, 0.0f);
    detail::writeGuest<f32>(0x104b5bacu, 0.5f);
    detail::writeGuest<f32>(0x104b5bb0u, 0.5f);
    detail::writeGuest<f32>(0x104b5bbcu, 1.0f);
    detail::writeGuest<f32>(0x104b5ba8u, 0.0f);
    detail::writeGuest<f32>(0x104b5ba0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5b98u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b5ba4u, 0.0f);
    detail::writeGuest<f32>(0x104b5becu, 0.5f);
    detail::writeGuest<f32>(0x104b5b84u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b5b90u, 0.0f);
    detail::writeGuest<f32>(0x104b5be8u, 1.0f);
    detail::writeGuest<f32>(0x104b5be4u, 1.0f);
    detail::writeGuest<f32>(0x104b5b94u, 0.0f);
    detail::writeGuest<f32>(0x104b5bdcu, 1.0f);
    detail::writeGuest<f32>(0x104b5c00u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x5c00u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b5b9cu, 1.0f);
    detail::writeGuest<u32>(0x104b5b8cu, 0x8004efu);
    detail::writeGuest<f32>(0x104b5bd0u, 1.0f);
    detail::writeGuest<f32>(0x104b5c10u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x5c10u);
    detail::writeGuest<f32>(0x104b5be0u, 1.0f);
    detail::writeGuest<f32>(0x104b5bd8u, 1.0f);
    detail::writeGuest<f32>(0x104b5bd4u, 1.0f);
    detail::writeGuest<f32>(0x104b5bfcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b5c84u, 0.0f);
    detail::writeGuest<f32>(0x104b5c80u, 1.0f);
    detail::writeGuest<f32>(0x104b5c3cu, 1.0f);
    detail::writeGuest<f32>(0x104b5c38u, 1.0f);
    detail::writeGuest<f32>(0x104b5c34u, 0.0f);
    detail::writeGuest<f32>(0x104b5c6cu, 0.5f);
    detail::writeGuest<f32>(0x104b5c30u, 0.0f);
    detail::writeGuest<f32>(0x104b5c4cu, 0.5f);
    detail::writeGuest<f32>(0x104b5c20u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x5c20u);
    detail::writeGuest<f32>(0x104b5c70u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x5c70u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5c40u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5c60u, 1.0f);
    detail::writeGuest<f32>(0x104b5c64u, 1.0f);
    detail::writeGuest<f32>(0x104b5c68u, 0.0f);
    detail::writeGuest<f32>(0x104b5c90u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x5c90u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b5c44u, 0.0f);
    detail::writeGuest<f32>(0x104b5c48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b5c88u, 1.0f);
    detail::writeGuest<f32>(0x104b5cb0u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x5cb0u);
    detail::writeGuest<f32>(0x104b5cc8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5cc4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5cc0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5c5cu, 1.0f);
    detail::writeGuest<f32>(0x104b5c54u, 1.0f);
    detail::writeGuest<f32>(0x104b5c58u, 0.0f);
    detail::writeGuest<f32>(0x104b5c50u, 1.0f);
    detail::writeGuest<f32>(0x104b5ca0u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x5ca0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5c8cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022f4a88, &action_helper_022f4a88);

ksys::act::ai::ActionBase* action_helper_022f53ac(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b5cccu, 0x0u);
    detail::writeGuest<f32>(0x104b5d04u, 0.5f);
    detail::writeGuest<f32>(0x104b5d0cu, 0.5f);
    u32 val_1 = (0x104b0000u + 0x5d0cu);
    detail::writeGuest<f32>(0x104b5d00u, 0.5f);
    detail::writeGuest<f32>(0x104b5cd4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5d40u, 0.0f);
    detail::writeGuest<f32>(0x104b5d3cu, 1.0f);
    detail::writeGuest<f32>(0x104b5d44u, 0.0f);
    detail::writeGuest<f32>(0x104b5cf8u, 0.5f);
    detail::writeGuest<f32>(0x104b5cfcu, 0.5f);
    detail::writeGuest<f32>(0x104b5d08u, 1.0f);
    detail::writeGuest<f32>(0x104b5cf4u, 0.0f);
    detail::writeGuest<f32>(0x104b5cecu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5ce4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b5cf0u, 0.0f);
    detail::writeGuest<f32>(0x104b5d38u, 0.5f);
    detail::writeGuest<f32>(0x104b5cd0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b5cdcu, 0.0f);
    detail::writeGuest<f32>(0x104b5d34u, 1.0f);
    detail::writeGuest<f32>(0x104b5d30u, 1.0f);
    detail::writeGuest<f32>(0x104b5ce0u, 0.0f);
    detail::writeGuest<f32>(0x104b5d28u, 1.0f);
    detail::writeGuest<f32>(0x104b5d4cu, 1.0f);
    u32 val_2 = (0x104b0000u + 0x5d4cu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b5ce8u, 1.0f);
    detail::writeGuest<u32>(0x104b5cd8u, 0x8004efu);
    detail::writeGuest<f32>(0x104b5d1cu, 1.0f);
    detail::writeGuest<f32>(0x104b5d5cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x5d5cu);
    detail::writeGuest<f32>(0x104b5d2cu, 1.0f);
    detail::writeGuest<f32>(0x104b5d24u, 1.0f);
    detail::writeGuest<f32>(0x104b5d20u, 1.0f);
    detail::writeGuest<f32>(0x104b5d48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b5dd0u, 0.0f);
    detail::writeGuest<f32>(0x104b5dccu, 1.0f);
    detail::writeGuest<f32>(0x104b5d88u, 1.0f);
    detail::writeGuest<f32>(0x104b5d84u, 1.0f);
    detail::writeGuest<f32>(0x104b5d80u, 0.0f);
    detail::writeGuest<f32>(0x104b5db8u, 0.5f);
    detail::writeGuest<f32>(0x104b5d7cu, 0.0f);
    detail::writeGuest<f32>(0x104b5d98u, 0.5f);
    detail::writeGuest<f32>(0x104b5d6cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x5d6cu);
    detail::writeGuest<f32>(0x104b5dbcu, 1.0f);
    u32 val_5 = (0x104b0000u + 0x5dbcu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5d8cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5dacu, 1.0f);
    detail::writeGuest<f32>(0x104b5db0u, 1.0f);
    detail::writeGuest<f32>(0x104b5db4u, 0.0f);
    detail::writeGuest<f32>(0x104b5ddcu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x5ddcu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b5d90u, 0.0f);
    detail::writeGuest<f32>(0x104b5d94u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b5dd4u, 1.0f);
    detail::writeGuest<f32>(0x104b5dfcu, 0.0f);
    u32 val_7 = (0x104b0000u + 0x5dfcu);
    detail::writeGuest<f32>(0x104b5e14u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5e10u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5e0cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5da8u, 1.0f);
    detail::writeGuest<f32>(0x104b5da0u, 1.0f);
    detail::writeGuest<f32>(0x104b5da4u, 0.0f);
    detail::writeGuest<f32>(0x104b5d9cu, 1.0f);
    detail::writeGuest<f32>(0x104b5decu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x5decu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b5dd8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022f53ac, &action_helper_022f53ac);

ksys::act::ai::ActionBase* action_helper_022f62b8(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x3c);
    detail::writeField<u8>(detail::globalPtr(val_1), 0x0, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(param_p0, 0x24);
    detail::writeField<u32>(param_p0, 0x40, 0x0u);
    (void)detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
    detail::vcallWithThis<void>(param_p0, 0x24, 0x1c, detail::addOffset(param_p0, 0x20));
    u32 val_5 = detail::readField<u32>(param_p0, 0x20);
    u32 res_6 = botw::abi::call<u32>(0x037946f0u, param_p0, val_5, 0x0u, 0x0u, 0x0u, -1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_6);
}
BOTW_EXPORT(0x022f62b8, &action_helper_022f62b8);

ksys::act::ai::ActionBase* action_helper_022f7100(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b5f08u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x5f08u);
    detail::writeGuest<f32>(0x104b5efcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b5f04u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b5ef8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b5f00u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5f28u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x5f28u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b5f05u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b5f18u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x5f18u);
    detail::writeGuest<f32>(0x104b5f44u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b5f54u, 1.0f);
    detail::writeGuest<f32>(0x104b5f7cu, 0.0f);
    detail::writeGuest<f32>(0x104b5f78u, 1.0f);
    detail::writeGuest<f32>(0x104b5f64u, 0.5f);
    detail::writeGuest<u32>(0x104b5ef4u, 0x0u);
    detail::writeGuest<f32>(0x104b5f80u, 0.0f);
    detail::writeGuest<f32>(0x104b5f84u, 0.5f);
    detail::writeGuest<f32>(0x104b5fa8u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x5fa8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5f58u, 1.0f);
    detail::writeGuest<f32>(0x104b5f50u, 1.0f);
    detail::writeGuest<f32>(0x104b5fb8u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x5fb8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b5f8cu, 1.0f);
    detail::writeGuest<f32>(0x104b5f90u, 0.0f);
    detail::writeGuest<f32>(0x104b5f5cu, 1.0f);
    detail::writeGuest<f32>(0x104b5f60u, 1.0f);
    detail::writeGuest<f32>(0x104b5f48u, 1.0f);
    detail::writeGuest<f32>(0x104b5f4cu, 1.0f);
    detail::writeGuest<f32>(0x104b5f40u, 0.5f);
    detail::writeGuest<f32>(0x104b5f94u, 1.0f);
    detail::writeGuest<f32>(0x104b5f3cu, 0.5f);
    detail::writeGuest<f32>(0x104b5f74u, 1.0f);
    detail::writeGuest<f32>(0x104b5f68u, 1.0f);
    detail::writeGuest<f32>(0x104b5f70u, 0.0f);
    detail::writeGuest<f32>(0x104b5f88u, 0.0f);
    detail::writeGuest<f32>(0x104b5f6cu, 0.0f);
    detail::writeGuest<f32>(0x104b5f98u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x5f98u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b5fc8u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x5fc8u);
    detail::writeGuest<f32>(0x104b5f38u, 0.5f);
    detail::writeGuest<f32>(0x104b6014u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6020u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6028u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x6028u);
    detail::writeGuest<f32>(0x104b6004u, 0.5f);
    detail::writeGuest<f32>(0x104b6040u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b5ff8u, 1.0f);
    detail::writeGuest<f32>(0x104b5ffcu, 0.0f);
    detail::writeGuest<f32>(0x104b6000u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b603cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6038u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b601cu, 1.0f);
    detail::writeGuest<f32>(0x104b6018u, 0.0f);
    detail::writeGuest<f32>(0x104b6024u, 0.5f);
    detail::writeGuest<f32>(0x104b5fe4u, 0.5f);
    detail::writeGuest<f32>(0x104b5fd8u, 1.0f);
    detail::writeGuest<f32>(0x104b5fdcu, 1.0f);
    detail::writeGuest<f32>(0x104b5fe0u, 0.0f);
    detail::writeGuest<f32>(0x104b6010u, 1.0f);
    detail::writeGuest<f32>(0x104b600cu, 1.0f);
    detail::writeGuest<f32>(0x104b6008u, 0.0f);
    detail::writeGuest<f32>(0x104b5ff4u, 1.0f);
    detail::writeGuest<f32>(0x104b5fe8u, 1.0f);
    detail::writeGuest<f32>(0x104b5ff0u, 1.0f);
    detail::writeGuest<f32>(0x104b5fecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x022f7100, &action_helper_022f7100);

ksys::act::ai::ActionBase* action_helper_022fae54(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x022fae54, &action_helper_022fae54);

ksys::act::ai::ActionBase* action_helper_022fefec(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    u32 gval_1 = detail::readGlobal<u32>(0x104877e0u);
    u32 val_2 = (0x10480000u + 0x77e0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_3 = (0x10080000u + 0xffffd8a4u);
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x104877dcu, val_3);
    }
    if (!((param_u1 == 0x104877dcu))) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485eccu);
        u32 val_5 = (0x10480000u + 0x5eccu);
        if (!(!((static_cast<s32>(gval_4) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10487120u, 0x1007d854u);
        }
        u32 val_6 = (param_u1 ^ 0x10487120u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022fefec, &action_helper_022fefec);

ksys::act::ai::ActionBase* action_helper_022ff064(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_p5;
    (void)param_u6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x104877e8u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x10080000u + 0xffffd8d4u);
        detail::writeGuest<u32>(0x104877e8u, 0x1u);
        detail::writeGuest<u32>(0x104877e4u, val_2);
    }
    if (!((param_u1 == 0x104877e4u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x104877e0u);
        u32 val_4 = (0x10480000u + 0x77e0u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x10080000u + 0xffffd8a4u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x104877dcu, val_5);
        }
        u32 mval_6 = 0u;
        if (!((param_u1 == 0x104877dcu))) {
            u32 gval_7 = detail::readGlobal<u32>(0x10485eccu);
            u32 val_8 = (0x10480000u + 0x5eccu);
            if (!(!((static_cast<s32>(gval_7) == 0)))) {
                u32 val_9 = (0x10080000u + 0xffffd854u);
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10487120u, val_9);
            }
            u32 val_10 = (param_u1 ^ 0x10487120u);
            u32 val_11 = detail::countLeadingZeros(val_10);
            u32 val_12 = ((val_11 >> 5u) & 0xffu);
            mval_6 = val_12;
        } else {
            mval_6 = 0x1u;
        }
        u32 val_13 = (mval_6 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x022ff064, &action_helper_022ff064);

ksys::act::ai::ActionBase* action_helper_023004b0(void* param_p0, void* param_p1, void* param_p2) {
    f32 fval_1 = detail::readField<f32>(param_p2, 0x4);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x4);
    u32 val_3 = detail::readField<u32>(param_p0, 0x10);
    f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_1) - static_cast<f64>(fval_2));
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    if (static_cast<f64>(fval_5) > static_cast<f64>(fval_4)) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x023004b0, &action_helper_023004b0);

ksys::act::ai::ActionBase* action_helper_0230353c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b62bcu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x62bcu);
    detail::writeGuest<f32>(0x104b62b0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b62b8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b62acu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b62b4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b62dcu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x62dcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b62b9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b62ccu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x62ccu);
    detail::writeGuest<f32>(0x104b62f8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6308u, 1.0f);
    detail::writeGuest<f32>(0x104b6330u, 0.0f);
    detail::writeGuest<f32>(0x104b632cu, 1.0f);
    detail::writeGuest<f32>(0x104b6318u, 0.5f);
    detail::writeGuest<u32>(0x104b62a8u, 0x0u);
    detail::writeGuest<f32>(0x104b6334u, 0.0f);
    detail::writeGuest<f32>(0x104b6338u, 0.5f);
    detail::writeGuest<f32>(0x104b635cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x635cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b630cu, 1.0f);
    detail::writeGuest<f32>(0x104b6304u, 1.0f);
    detail::writeGuest<f32>(0x104b636cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x636cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6340u, 1.0f);
    detail::writeGuest<f32>(0x104b6344u, 0.0f);
    detail::writeGuest<f32>(0x104b6310u, 1.0f);
    detail::writeGuest<f32>(0x104b6314u, 1.0f);
    detail::writeGuest<f32>(0x104b62fcu, 1.0f);
    detail::writeGuest<f32>(0x104b6300u, 1.0f);
    detail::writeGuest<f32>(0x104b62f4u, 0.5f);
    detail::writeGuest<f32>(0x104b6348u, 1.0f);
    detail::writeGuest<f32>(0x104b62f0u, 0.5f);
    detail::writeGuest<f32>(0x104b6328u, 1.0f);
    detail::writeGuest<f32>(0x104b631cu, 1.0f);
    detail::writeGuest<f32>(0x104b6324u, 0.0f);
    detail::writeGuest<f32>(0x104b633cu, 0.0f);
    detail::writeGuest<f32>(0x104b6320u, 0.0f);
    detail::writeGuest<f32>(0x104b634cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x634cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b637cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x637cu);
    detail::writeGuest<f32>(0x104b62ecu, 0.5f);
    detail::writeGuest<f32>(0x104b63c8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b63d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b63dcu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x63dcu);
    detail::writeGuest<f32>(0x104b63b8u, 0.5f);
    detail::writeGuest<f32>(0x104b63f4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b63acu, 1.0f);
    detail::writeGuest<f32>(0x104b63b0u, 0.0f);
    detail::writeGuest<f32>(0x104b63b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b63f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b63ecu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b63d0u, 1.0f);
    detail::writeGuest<f32>(0x104b63ccu, 0.0f);
    detail::writeGuest<f32>(0x104b63d8u, 0.5f);
    detail::writeGuest<f32>(0x104b6398u, 0.5f);
    detail::writeGuest<f32>(0x104b638cu, 1.0f);
    detail::writeGuest<f32>(0x104b6390u, 1.0f);
    detail::writeGuest<f32>(0x104b6394u, 0.0f);
    detail::writeGuest<f32>(0x104b63c4u, 1.0f);
    detail::writeGuest<f32>(0x104b63c0u, 1.0f);
    detail::writeGuest<f32>(0x104b63bcu, 0.0f);
    detail::writeGuest<f32>(0x104b63a8u, 1.0f);
    detail::writeGuest<f32>(0x104b639cu, 1.0f);
    detail::writeGuest<f32>(0x104b63a4u, 1.0f);
    detail::writeGuest<f32>(0x104b63a0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0230353c, &action_helper_0230353c);

ksys::act::ai::ActionBase* action_helper_02306294() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02306294, &action_helper_02306294);

ksys::act::ai::ActionBase* action_helper_0230629c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x0230629c, &action_helper_0230629c);

ksys::act::ai::ActionBase* action_helper_023062a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x023062a4, &action_helper_023062a4);

ksys::act::ai::ActionBase* action_helper_02306a44(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p6;
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x11c);
    u32 val_3 = detail::readField<u32>(param_p0, 0x0);
    u32 res_4 = detail::vcallAt<u32>(param_p0, 0xc, 0x11c, param_u1, param_u2, param_u3, param_p4,
                                     param_u5, val_1, param_p7);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_5);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(res_4), 0x4);
    u32 val_7 = detail::readField<u32>(param_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_6);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(res_4), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_7), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_6);
    f32 ps0_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 ps0_15 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_16 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_14) - static_cast<f64>(fval_11));
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_11);
    f32 ps0_18 = static_cast<f32>(static_cast<f64>(ps0_12) - static_cast<f64>(ps0_15));
    f32 ps1_19 = static_cast<f32>(static_cast<f64>(ps1_13) - static_cast<f64>(ps1_16));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_18);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_19);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_17);
    f32 fres_20 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_23 = static_cast<f32>(static_cast<f64>(fval_21) * static_cast<f64>(fval_21));
    f32 fval_24 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22), static_cast<f64>(fval_23)));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    if (!(!((static_cast<f64>(fval_24) > static_cast<f64>(0.0f))))) {
        f64 dval_25 = (1.0 / std::sqrt(static_cast<f64>(fval_24)));
        f32 fval_26 = static_cast<f32>(dval_25 * dval_25);
        f32 fval_27 = static_cast<f32>(dval_25 * static_cast<f64>(0.5f));
        f32 fval_28 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_26), static_cast<f64>(fval_24), -(static_cast<f64>(3.0f))));
        f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_28) * static_cast<f64>(fval_27));
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_32 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_33 = static_cast<f32>(static_cast<f64>(fval_30) * static_cast<f64>(fval_29));
        f32 ps0_34 = static_cast<f32>(static_cast<f64>(ps0_31) * static_cast<f64>(fval_29));
        f32 ps1_35 = static_cast<f32>(static_cast<f64>(ps1_32) * static_cast<f64>(fval_29));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_33);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_34);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_35);
    }
    u32 val_36 = detail::readField<u32>(param_p0, 0x10);
    u32 val_37 = detail::readField<u32>(param_p0, 0x1c);
    u32 val_38 = detail::readField<u32>(detail::globalPtr(val_36), 0x0);
    f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_37), 0x0);
    f32 fres_40 = botw::abi::call<f32>(0x02b6bce4u, val_3, val_38);
    f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_3), 0x200);
    f32 fval_42 = static_cast<f32>(static_cast<f64>(fval_39) + static_cast<f64>(fres_40));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_41);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_3), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_43);
    f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_3), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_44);
    if (static_cast<f64>(fres_20) > static_cast<f64>(fval_42)) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    } else {
        f32 ps0_45 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 ps1_46 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 ps0_47 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_48 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 ps0_49 = static_cast<f32>(static_cast<f64>(ps0_47) * static_cast<f64>(ps0_45));
        f32 ps1_50 = static_cast<f32>(static_cast<f64>(ps1_48) * static_cast<f64>(ps1_46));
        u32 val_51 = detail::readField<u32>(param_p0, 0x20);
        f32 ps0_52 = static_cast<f32>(static_cast<f64>(ps0_49) + static_cast<f64>(ps1_50));
        f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_55 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_54), static_cast<f64>(fval_44), static_cast<f64>(ps0_52)));
        f32 fval_56 = detail::readField<f32>(detail::globalPtr(val_51), 0x0);
        f32 fres_57 = botw::abi::call<f32>(0x04210d48u, fval_56);
        if (static_cast<f64>(fval_55) < static_cast<f64>(fres_57)) {
            return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
        } else {
            u32 res_58 = botw::abi::call<u32>(0x02b68074u, val_3,
                                              detail::addOffset(stack_buf.ptr(), 0x2c), 0x0u);
            if (static_cast<s32>(res_58) == 0) {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
            } else {
                return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
            }
        }
    }
}
BOTW_EXPORT(0x02306a44, &action_helper_02306a44);

ksys::act::ai::ActionBase* action_helper_023078e0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x2c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x023078e0, &action_helper_023078e0);

ksys::act::ai::ActionBase* action_helper_02307a54() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307a54, &action_helper_02307a54);

ksys::act::ai::ActionBase* action_helper_02307a5c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307a5c, &action_helper_02307a5c);

ksys::act::ai::ActionBase* action_helper_02307a64() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02307a64, &action_helper_02307a64);

ksys::act::ai::ActionBase* action_helper_02307a6c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02307a6c, &action_helper_02307a6c);

ksys::act::ai::ActionBase* action_helper_02307a74() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307a74, &action_helper_02307a74);

ksys::act::ai::ActionBase* action_helper_02307a7c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307a7c, &action_helper_02307a7c);

ksys::act::ai::ActionBase* action_helper_02307a84() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02307a84, &action_helper_02307a84);

ksys::act::ai::ActionBase* action_helper_02307a90() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307a90, &action_helper_02307a90);

ksys::act::ai::ActionBase* action_helper_02307a98() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307a98, &action_helper_02307a98);

ksys::act::ai::ActionBase* action_helper_02307aa0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02307aa0, &action_helper_02307aa0);

ksys::act::ai::ActionBase* action_helper_02307aa8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307aa8, &action_helper_02307aa8);

ksys::act::ai::ActionBase* action_helper_02307ac8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02307ac8, &action_helper_02307ac8);

ksys::act::ai::ActionBase* action_helper_02307c60() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02307c60, &action_helper_02307c60);

ksys::act::ai::ActionBase* action_helper_02307c68(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x10489128u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x10489128u, 0x1u);
        detail::writeGuest<u32>(0x1048912cu, 0x1007ff1cu);
    }
    if (!((param_u1 == 0x1048912cu))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487130u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487130u, 0x1u);
            detail::writeGuest<u32>(0x10487158u, 0x1007ff0cu);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10487158u))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x1007fefcu);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x10080000u + 0xfffffeecu);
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
BOTW_EXPORT(0x02307c68, &action_helper_02307c68);

ksys::act::ai::ActionBase* action_helper_023098a8() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02421c94u);
}
BOTW_EXPORT(0x023098a8, &action_helper_023098a8);

ksys::act::ai::ActionBase* action_helper_023098ac() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02421c94u);
}
BOTW_EXPORT(0x023098ac, &action_helper_023098ac);

ksys::act::ai::ActionBase* action_helper_02309ee4(void* param_p0) {
    (void)detail::readField<f32>(param_p0, 0x34);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02309ee4, &action_helper_02309ee4);

ksys::act::ai::ActionBase* action_helper_0230a2b0() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x030ea2ccu);
}
BOTW_EXPORT(0x0230a2b0, &action_helper_0230a2b0);

ksys::act::ai::ActionBase* action_helper_0230bbd8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b6560u, 0.0f);
    u32 val_1 = (0x104b0000u + 0x6560u);
    detail::writeGuest<f32>(0x104b6554u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b655cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b6550u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b6558u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6580u, 0.5f);
    u32 val_2 = (0x104b0000u + 0x6580u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b655du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b6570u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x6570u);
    detail::writeGuest<f32>(0x104b659cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b65acu, 1.0f);
    detail::writeGuest<f32>(0x104b65d4u, 0.0f);
    detail::writeGuest<f32>(0x104b65d0u, 1.0f);
    detail::writeGuest<f32>(0x104b65bcu, 0.5f);
    detail::writeGuest<u32>(0x104b654cu, 0x0u);
    detail::writeGuest<f32>(0x104b65d8u, 0.0f);
    detail::writeGuest<f32>(0x104b65dcu, 0.5f);
    detail::writeGuest<f32>(0x104b6600u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x6600u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b65b0u, 1.0f);
    detail::writeGuest<f32>(0x104b65a8u, 1.0f);
    detail::writeGuest<f32>(0x104b6610u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x6610u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b65e4u, 1.0f);
    detail::writeGuest<f32>(0x104b65e8u, 0.0f);
    detail::writeGuest<f32>(0x104b65b4u, 1.0f);
    detail::writeGuest<f32>(0x104b65b8u, 1.0f);
    detail::writeGuest<f32>(0x104b65a0u, 1.0f);
    detail::writeGuest<f32>(0x104b65a4u, 1.0f);
    detail::writeGuest<f32>(0x104b6598u, 0.5f);
    detail::writeGuest<f32>(0x104b65ecu, 1.0f);
    detail::writeGuest<f32>(0x104b6594u, 0.5f);
    detail::writeGuest<f32>(0x104b65ccu, 1.0f);
    detail::writeGuest<f32>(0x104b65c0u, 1.0f);
    detail::writeGuest<f32>(0x104b65c8u, 0.0f);
    detail::writeGuest<f32>(0x104b65e0u, 0.0f);
    detail::writeGuest<f32>(0x104b65c4u, 0.0f);
    detail::writeGuest<f32>(0x104b65f0u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x65f0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b6620u, 1.0f);
    u32 val_7 = (0x104b0000u + 0x6620u);
    detail::writeGuest<f32>(0x104b6590u, 0.5f);
    detail::writeGuest<f32>(0x104b666cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6678u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6680u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x6680u);
    detail::writeGuest<f32>(0x104b665cu, 0.5f);
    detail::writeGuest<f32>(0x104b6698u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6650u, 1.0f);
    detail::writeGuest<f32>(0x104b6654u, 0.0f);
    detail::writeGuest<f32>(0x104b6658u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6694u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6690u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b6674u, 1.0f);
    detail::writeGuest<f32>(0x104b6670u, 0.0f);
    detail::writeGuest<f32>(0x104b667cu, 0.5f);
    detail::writeGuest<f32>(0x104b663cu, 0.5f);
    detail::writeGuest<f32>(0x104b6630u, 1.0f);
    detail::writeGuest<f32>(0x104b6634u, 1.0f);
    detail::writeGuest<f32>(0x104b6638u, 0.0f);
    detail::writeGuest<f32>(0x104b6668u, 1.0f);
    detail::writeGuest<f32>(0x104b6664u, 1.0f);
    detail::writeGuest<f32>(0x104b6660u, 0.0f);
    detail::writeGuest<f32>(0x104b664cu, 1.0f);
    detail::writeGuest<f32>(0x104b6640u, 1.0f);
    detail::writeGuest<f32>(0x104b6648u, 1.0f);
    detail::writeGuest<f32>(0x104b6644u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0230bbd8, &action_helper_0230bbd8);

ksys::act::ai::ActionBase* action_helper_0230d4b0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b66b0u, 0x0u);
    detail::writeGuest<f32>(0x104b66ecu, 0.5f);
    detail::writeGuest<f32>(0x104b66e8u, 0.5f);
    detail::writeGuest<f32>(0x104b66f4u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x66f4u);
    detail::writeGuest<f32>(0x104b66e4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b66ccu, 0.0f);
    detail::writeGuest<f32>(0x104b66e0u, 0.5f);
    detail::writeGuest<f32>(0x104b66f0u, 1.0f);
    detail::writeGuest<f32>(0x104b66c4u, 0.0f);
    detail::writeGuest<f32>(0x104b66c8u, 0.0f);
    detail::writeGuest<f32>(0x104b6734u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x6734u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b6728u, 0.0f);
    detail::writeGuest<f32>(0x104b6710u, 1.0f);
    detail::writeGuest<f32>(0x104b6720u, 0.5f);
    detail::writeGuest<f32>(0x104b6724u, 1.0f);
    detail::writeGuest<f32>(0x104b66dcu, 0.0f);
    detail::writeGuest<f32>(0x104b66d4u, 0.0f);
    detail::writeGuest<f32>(0x104b66d8u, 0.0f);
    detail::writeGuest<f32>(0x104b671cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b66b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6718u, 1.0f);
    detail::writeGuest<f32>(0x104b66b4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b672cu, 0.0f);
    detail::writeGuest<f32>(0x104b66d0u, 1.0f);
    detail::writeGuest<u32>(0x104b66bcu, 0x8004efu);
    detail::writeGuest<f32>(0x104b6714u, 1.0f);
    detail::writeGuest<f32>(0x104b6704u, 1.0f);
    detail::writeGuest<f32>(0x104b670cu, 1.0f);
    detail::writeGuest<f32>(0x104b6708u, 1.0f);
    detail::writeGuest<f32>(0x104b6730u, 1.0f);
    detail::writeGuest<f32>(0x104b6744u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x6744u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b67a0u, 0.5f);
    detail::writeGuest<f32>(0x104b67b8u, 0.0f);
    detail::writeGuest<f32>(0x104b6780u, 0.5f);
    detail::writeGuest<f32>(0x104b6770u, 1.0f);
    detail::writeGuest<f32>(0x104b67b4u, 1.0f);
    detail::writeGuest<f32>(0x104b676cu, 1.0f);
    detail::writeGuest<f32>(0x104b6754u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x6754u);
    detail::writeGuest<f32>(0x104b6768u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6764u, 0.0f);
    detail::writeGuest<f32>(0x104b6790u, 1.0f);
    detail::writeGuest<f32>(0x104b6788u, 1.0f);
    detail::writeGuest<f32>(0x104b67d4u, 0.0f);
    u32 val_5 = (0x104b0000u + 0x67d4u);
    detail::writeGuest<f32>(0x104b6774u, 0.0f);
    detail::writeGuest<f32>(0x104b6778u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b67e4u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x67e4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b67bcu, 1.0f);
    detail::writeGuest<f32>(0x104b67c4u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x67c4u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6794u, 1.0f);
    detail::writeGuest<f32>(0x104b67a4u, 1.0f);
    u32 val_8 = (0x104b0000u + 0x67a4u);
    detail::writeGuest<f32>(0x104b67fcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b67c0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeGuest<u8>(0x104b66c1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b6784u, 1.0f);
    detail::writeGuest<f32>(0x104b678cu, 0.0f);
    detail::writeGuest<f32>(0x104b6798u, 1.0f);
    detail::writeGuest<f32>(0x104b679cu, 0.0f);
    detail::writeGuest<f32>(0x104b67f8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b67f4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b677cu, 1.0f);
    detail::writeGuest<u8>(0x104b66c0u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0230d4b0, &action_helper_0230d4b0);

ksys::act::ai::ActionBase* action_helper_0230e7c8(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b6820u, 0x0u);
    detail::writeGuest<f32>(0x104b6858u, 0.5f);
    detail::writeGuest<f32>(0x104b6860u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x6860u);
    detail::writeGuest<f32>(0x104b6854u, 0.5f);
    detail::writeGuest<f32>(0x104b6828u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6894u, 0.0f);
    detail::writeGuest<f32>(0x104b6890u, 1.0f);
    detail::writeGuest<f32>(0x104b6898u, 0.0f);
    detail::writeGuest<f32>(0x104b684cu, 0.5f);
    detail::writeGuest<f32>(0x104b6850u, 0.5f);
    detail::writeGuest<f32>(0x104b685cu, 1.0f);
    detail::writeGuest<f32>(0x104b6848u, 0.0f);
    detail::writeGuest<f32>(0x104b6840u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6838u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b6844u, 0.0f);
    detail::writeGuest<f32>(0x104b688cu, 0.5f);
    detail::writeGuest<f32>(0x104b6824u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b6830u, 0.0f);
    detail::writeGuest<f32>(0x104b6888u, 1.0f);
    detail::writeGuest<f32>(0x104b6884u, 1.0f);
    detail::writeGuest<f32>(0x104b6834u, 0.0f);
    detail::writeGuest<f32>(0x104b687cu, 1.0f);
    detail::writeGuest<f32>(0x104b68a0u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x68a0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b683cu, 1.0f);
    detail::writeGuest<u32>(0x104b682cu, 0x8004efu);
    detail::writeGuest<f32>(0x104b6870u, 1.0f);
    detail::writeGuest<f32>(0x104b68b0u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x68b0u);
    detail::writeGuest<f32>(0x104b6880u, 1.0f);
    detail::writeGuest<f32>(0x104b6878u, 1.0f);
    detail::writeGuest<f32>(0x104b6874u, 1.0f);
    detail::writeGuest<f32>(0x104b689cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6924u, 0.0f);
    detail::writeGuest<f32>(0x104b6920u, 1.0f);
    detail::writeGuest<f32>(0x104b68dcu, 1.0f);
    detail::writeGuest<f32>(0x104b68d8u, 1.0f);
    detail::writeGuest<f32>(0x104b68d4u, 0.0f);
    detail::writeGuest<f32>(0x104b690cu, 0.5f);
    detail::writeGuest<f32>(0x104b68d0u, 0.0f);
    detail::writeGuest<f32>(0x104b68ecu, 0.5f);
    detail::writeGuest<f32>(0x104b68c0u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x68c0u);
    detail::writeGuest<f32>(0x104b6910u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x6910u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b68e0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6900u, 1.0f);
    detail::writeGuest<f32>(0x104b6904u, 1.0f);
    detail::writeGuest<f32>(0x104b6908u, 0.0f);
    detail::writeGuest<f32>(0x104b6930u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x6930u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b68e4u, 0.0f);
    detail::writeGuest<f32>(0x104b68e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b6928u, 1.0f);
    detail::writeGuest<f32>(0x104b6950u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x6950u);
    detail::writeGuest<f32>(0x104b6968u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6964u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6960u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b68fcu, 1.0f);
    detail::writeGuest<f32>(0x104b68f4u, 1.0f);
    detail::writeGuest<f32>(0x104b68f8u, 0.0f);
    detail::writeGuest<f32>(0x104b68f0u, 1.0f);
    detail::writeGuest<f32>(0x104b6940u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x6940u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b692cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0230e7c8, &action_helper_0230e7c8);

ksys::act::ai::ActionBase* action_helper_0230ec60(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b696cu, 0x0u);
    detail::writeGuest<f32>(0x104b69a4u, 0.5f);
    detail::writeGuest<f32>(0x104b69acu, 0.5f);
    u32 val_1 = (0x104b0000u + 0x69acu);
    detail::writeGuest<f32>(0x104b69a0u, 0.5f);
    detail::writeGuest<f32>(0x104b6974u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b69e0u, 0.0f);
    detail::writeGuest<f32>(0x104b69dcu, 1.0f);
    detail::writeGuest<f32>(0x104b69e4u, 0.0f);
    detail::writeGuest<f32>(0x104b6998u, 0.5f);
    detail::writeGuest<f32>(0x104b699cu, 0.5f);
    detail::writeGuest<f32>(0x104b69a8u, 1.0f);
    detail::writeGuest<f32>(0x104b6994u, 0.0f);
    detail::writeGuest<f32>(0x104b698cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6984u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b6990u, 0.0f);
    detail::writeGuest<f32>(0x104b69d8u, 0.5f);
    detail::writeGuest<f32>(0x104b6970u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b697cu, 0.0f);
    detail::writeGuest<f32>(0x104b69d4u, 1.0f);
    detail::writeGuest<f32>(0x104b69d0u, 1.0f);
    detail::writeGuest<f32>(0x104b6980u, 0.0f);
    detail::writeGuest<f32>(0x104b69c8u, 1.0f);
    detail::writeGuest<f32>(0x104b69ecu, 1.0f);
    u32 val_2 = (0x104b0000u + 0x69ecu);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b6988u, 1.0f);
    detail::writeGuest<u32>(0x104b6978u, 0x8004efu);
    detail::writeGuest<f32>(0x104b69bcu, 1.0f);
    detail::writeGuest<f32>(0x104b69fcu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x69fcu);
    detail::writeGuest<f32>(0x104b69ccu, 1.0f);
    detail::writeGuest<f32>(0x104b69c4u, 1.0f);
    detail::writeGuest<f32>(0x104b69c0u, 1.0f);
    detail::writeGuest<f32>(0x104b69e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6a70u, 0.0f);
    detail::writeGuest<f32>(0x104b6a6cu, 1.0f);
    detail::writeGuest<f32>(0x104b6a28u, 1.0f);
    detail::writeGuest<f32>(0x104b6a24u, 1.0f);
    detail::writeGuest<f32>(0x104b6a20u, 0.0f);
    detail::writeGuest<f32>(0x104b6a58u, 0.5f);
    detail::writeGuest<f32>(0x104b6a1cu, 0.0f);
    detail::writeGuest<f32>(0x104b6a38u, 0.5f);
    detail::writeGuest<f32>(0x104b6a0cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x6a0cu);
    detail::writeGuest<f32>(0x104b6a5cu, 1.0f);
    u32 val_5 = (0x104b0000u + 0x6a5cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6a2cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6a4cu, 1.0f);
    detail::writeGuest<f32>(0x104b6a50u, 1.0f);
    detail::writeGuest<f32>(0x104b6a54u, 0.0f);
    detail::writeGuest<f32>(0x104b6a7cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x6a7cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6a30u, 0.0f);
    detail::writeGuest<f32>(0x104b6a34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b6a74u, 1.0f);
    detail::writeGuest<f32>(0x104b6a9cu, 0.0f);
    u32 val_7 = (0x104b0000u + 0x6a9cu);
    detail::writeGuest<f32>(0x104b6ab4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6ab0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6aacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6a48u, 1.0f);
    detail::writeGuest<f32>(0x104b6a40u, 1.0f);
    detail::writeGuest<f32>(0x104b6a44u, 0.0f);
    detail::writeGuest<f32>(0x104b6a3cu, 1.0f);
    detail::writeGuest<f32>(0x104b6a8cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x6a8cu);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6a78u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0230ec60, &action_helper_0230ec60);

ksys::act::ai::ActionBase* action_helper_0230fb50(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b6adcu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x6adcu);
    detail::writeGuest<f32>(0x104b6ad0u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b6ad8u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b6accu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b6ad4u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6afcu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x6afcu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b6ad9u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b6aecu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x6aecu);
    detail::writeGuest<f32>(0x104b6b18u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6b28u, 1.0f);
    detail::writeGuest<f32>(0x104b6b50u, 0.0f);
    detail::writeGuest<f32>(0x104b6b4cu, 1.0f);
    detail::writeGuest<f32>(0x104b6b38u, 0.5f);
    detail::writeGuest<u32>(0x104b6ac8u, 0x0u);
    detail::writeGuest<f32>(0x104b6b54u, 0.0f);
    detail::writeGuest<f32>(0x104b6b58u, 0.5f);
    detail::writeGuest<f32>(0x104b6b7cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x6b7cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6b2cu, 1.0f);
    detail::writeGuest<f32>(0x104b6b24u, 1.0f);
    detail::writeGuest<f32>(0x104b6b8cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x6b8cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6b60u, 1.0f);
    detail::writeGuest<f32>(0x104b6b64u, 0.0f);
    detail::writeGuest<f32>(0x104b6b30u, 1.0f);
    detail::writeGuest<f32>(0x104b6b34u, 1.0f);
    detail::writeGuest<f32>(0x104b6b1cu, 1.0f);
    detail::writeGuest<f32>(0x104b6b20u, 1.0f);
    detail::writeGuest<f32>(0x104b6b14u, 0.5f);
    detail::writeGuest<f32>(0x104b6b68u, 1.0f);
    detail::writeGuest<f32>(0x104b6b10u, 0.5f);
    detail::writeGuest<f32>(0x104b6b48u, 1.0f);
    detail::writeGuest<f32>(0x104b6b3cu, 1.0f);
    detail::writeGuest<f32>(0x104b6b44u, 0.0f);
    detail::writeGuest<f32>(0x104b6b5cu, 0.0f);
    detail::writeGuest<f32>(0x104b6b40u, 0.0f);
    detail::writeGuest<f32>(0x104b6b6cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x6b6cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b6b9cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x6b9cu);
    detail::writeGuest<f32>(0x104b6b0cu, 0.5f);
    detail::writeGuest<f32>(0x104b6be8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6bf4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6bfcu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x6bfcu);
    detail::writeGuest<f32>(0x104b6bd8u, 0.5f);
    detail::writeGuest<f32>(0x104b6c14u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6bccu, 1.0f);
    detail::writeGuest<f32>(0x104b6bd0u, 0.0f);
    detail::writeGuest<f32>(0x104b6bd4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6c10u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6c0cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b6bf0u, 1.0f);
    detail::writeGuest<f32>(0x104b6becu, 0.0f);
    detail::writeGuest<f32>(0x104b6bf8u, 0.5f);
    detail::writeGuest<f32>(0x104b6bb8u, 0.5f);
    detail::writeGuest<f32>(0x104b6bacu, 1.0f);
    detail::writeGuest<f32>(0x104b6bb0u, 1.0f);
    detail::writeGuest<f32>(0x104b6bb4u, 0.0f);
    detail::writeGuest<f32>(0x104b6be4u, 1.0f);
    detail::writeGuest<f32>(0x104b6be0u, 1.0f);
    detail::writeGuest<f32>(0x104b6bdcu, 0.0f);
    detail::writeGuest<f32>(0x104b6bc8u, 1.0f);
    detail::writeGuest<f32>(0x104b6bbcu, 1.0f);
    detail::writeGuest<f32>(0x104b6bc4u, 1.0f);
    detail::writeGuest<f32>(0x104b6bc0u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x0230fb50, &action_helper_0230fb50);

ksys::act::ai::ActionBase* action_helper_02310068(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b6c18u, 0x0u);
    detail::writeGuest<f32>(0x104b6c54u, 0.5f);
    detail::writeGuest<f32>(0x104b6c50u, 0.5f);
    detail::writeGuest<f32>(0x104b6c5cu, 0.5f);
    u32 val_1 = (0x104b0000u + 0x6c5cu);
    detail::writeGuest<f32>(0x104b6c4cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b6c34u, 0.0f);
    detail::writeGuest<f32>(0x104b6c48u, 0.5f);
    detail::writeGuest<f32>(0x104b6c58u, 1.0f);
    detail::writeGuest<f32>(0x104b6c2cu, 0.0f);
    detail::writeGuest<f32>(0x104b6c30u, 0.0f);
    detail::writeGuest<f32>(0x104b6c9cu, 1.0f);
    u32 val_2 = (0x104b0000u + 0x6c9cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b6c90u, 0.0f);
    detail::writeGuest<f32>(0x104b6c78u, 1.0f);
    detail::writeGuest<f32>(0x104b6c88u, 0.5f);
    detail::writeGuest<f32>(0x104b6c8cu, 1.0f);
    detail::writeGuest<f32>(0x104b6c44u, 0.0f);
    detail::writeGuest<f32>(0x104b6c3cu, 0.0f);
    detail::writeGuest<f32>(0x104b6c40u, 0.0f);
    detail::writeGuest<f32>(0x104b6c84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6c20u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6c80u, 1.0f);
    detail::writeGuest<f32>(0x104b6c1cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b6c94u, 0.0f);
    detail::writeGuest<f32>(0x104b6c38u, 1.0f);
    detail::writeGuest<u32>(0x104b6c24u, 0x8004efu);
    detail::writeGuest<f32>(0x104b6c7cu, 1.0f);
    detail::writeGuest<f32>(0x104b6c6cu, 1.0f);
    detail::writeGuest<f32>(0x104b6c74u, 1.0f);
    detail::writeGuest<f32>(0x104b6c70u, 1.0f);
    detail::writeGuest<f32>(0x104b6c98u, 1.0f);
    detail::writeGuest<f32>(0x104b6cacu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x6cacu);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6d08u, 0.5f);
    detail::writeGuest<f32>(0x104b6d20u, 0.0f);
    detail::writeGuest<f32>(0x104b6ce8u, 0.5f);
    detail::writeGuest<f32>(0x104b6cd8u, 1.0f);
    detail::writeGuest<f32>(0x104b6d1cu, 1.0f);
    detail::writeGuest<f32>(0x104b6cd4u, 1.0f);
    detail::writeGuest<f32>(0x104b6cbcu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x6cbcu);
    detail::writeGuest<f32>(0x104b6cd0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6cccu, 0.0f);
    detail::writeGuest<f32>(0x104b6cf8u, 1.0f);
    detail::writeGuest<f32>(0x104b6cf0u, 1.0f);
    detail::writeGuest<f32>(0x104b6d3cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x6d3cu);
    detail::writeGuest<f32>(0x104b6cdcu, 0.0f);
    detail::writeGuest<f32>(0x104b6ce0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b6d4cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x6d4cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6d24u, 1.0f);
    detail::writeGuest<f32>(0x104b6d2cu, 0.0f);
    u32 val_7 = (0x104b0000u + 0x6d2cu);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6cfcu, 1.0f);
    detail::writeGuest<f32>(0x104b6d0cu, 1.0f);
    u32 val_8 = (0x104b0000u + 0x6d0cu);
    detail::writeGuest<f32>(0x104b6d64u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b6d28u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeGuest<u8>(0x104b6c29u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x104b6cecu, 1.0f);
    detail::writeGuest<f32>(0x104b6cf4u, 0.0f);
    detail::writeGuest<f32>(0x104b6d00u, 1.0f);
    detail::writeGuest<f32>(0x104b6d04u, 0.0f);
    detail::writeGuest<f32>(0x104b6d60u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6d5cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6ce4u, 1.0f);
    detail::writeGuest<u8>(0x104b6c28u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02310068, &action_helper_02310068);

ksys::act::ai::ActionBase* action_helper_02310638(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x104b6d7cu, 0.0f);
    u32 val_1 = (0x104b0000u + 0x6d7cu);
    detail::writeGuest<f32>(0x104b6d70u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x104b6d78u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x104b6d6cu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x104b6d74u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6d9cu, 0.5f);
    u32 val_2 = (0x104b0000u + 0x6d9cu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x104b6d79u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b6d8cu, 0.0f);
    u32 val_3 = (0x104b0000u + 0x6d8cu);
    detail::writeGuest<f32>(0x104b6db8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6dc8u, 1.0f);
    detail::writeGuest<f32>(0x104b6df0u, 0.0f);
    detail::writeGuest<f32>(0x104b6decu, 1.0f);
    detail::writeGuest<f32>(0x104b6dd8u, 0.5f);
    detail::writeGuest<u32>(0x104b6d68u, 0x0u);
    detail::writeGuest<f32>(0x104b6df4u, 0.0f);
    detail::writeGuest<f32>(0x104b6df8u, 0.5f);
    detail::writeGuest<f32>(0x104b6e1cu, 0.0f);
    u32 val_4 = (0x104b0000u + 0x6e1cu);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6dccu, 1.0f);
    detail::writeGuest<f32>(0x104b6dc4u, 1.0f);
    detail::writeGuest<f32>(0x104b6e2cu, 0.0f);
    u32 val_5 = (0x104b0000u + 0x6e2cu);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6e00u, 1.0f);
    detail::writeGuest<f32>(0x104b6e04u, 0.0f);
    detail::writeGuest<f32>(0x104b6dd0u, 1.0f);
    detail::writeGuest<f32>(0x104b6dd4u, 1.0f);
    detail::writeGuest<f32>(0x104b6dbcu, 1.0f);
    detail::writeGuest<f32>(0x104b6dc0u, 1.0f);
    detail::writeGuest<f32>(0x104b6db4u, 0.5f);
    detail::writeGuest<f32>(0x104b6e08u, 1.0f);
    detail::writeGuest<f32>(0x104b6db0u, 0.5f);
    detail::writeGuest<f32>(0x104b6de8u, 1.0f);
    detail::writeGuest<f32>(0x104b6ddcu, 1.0f);
    detail::writeGuest<f32>(0x104b6de4u, 0.0f);
    detail::writeGuest<f32>(0x104b6dfcu, 0.0f);
    detail::writeGuest<f32>(0x104b6de0u, 0.0f);
    detail::writeGuest<f32>(0x104b6e0cu, 0.0f);
    u32 val_6 = (0x104b0000u + 0x6e0cu);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x104b6e3cu, 1.0f);
    u32 val_7 = (0x104b0000u + 0x6e3cu);
    detail::writeGuest<f32>(0x104b6dacu, 0.5f);
    detail::writeGuest<f32>(0x104b6e88u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6e94u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x104b6e9cu, 0.0f);
    u32 val_8 = (0x104b0000u + 0x6e9cu);
    detail::writeGuest<f32>(0x104b6e78u, 0.5f);
    detail::writeGuest<f32>(0x104b6eb4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6e6cu, 1.0f);
    detail::writeGuest<f32>(0x104b6e70u, 0.0f);
    detail::writeGuest<f32>(0x104b6e74u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6eb0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6eacu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x104b6e90u, 1.0f);
    detail::writeGuest<f32>(0x104b6e8cu, 0.0f);
    detail::writeGuest<f32>(0x104b6e98u, 0.5f);
    detail::writeGuest<f32>(0x104b6e58u, 0.5f);
    detail::writeGuest<f32>(0x104b6e4cu, 1.0f);
    detail::writeGuest<f32>(0x104b6e50u, 1.0f);
    detail::writeGuest<f32>(0x104b6e54u, 0.0f);
    detail::writeGuest<f32>(0x104b6e84u, 1.0f);
    detail::writeGuest<f32>(0x104b6e80u, 1.0f);
    detail::writeGuest<f32>(0x104b6e7cu, 0.0f);
    detail::writeGuest<f32>(0x104b6e68u, 1.0f);
    detail::writeGuest<f32>(0x104b6e5cu, 1.0f);
    detail::writeGuest<f32>(0x104b6e64u, 1.0f);
    detail::writeGuest<f32>(0x104b6e60u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02310638, &action_helper_02310638);

ksys::act::ai::ActionBase* action_helper_02310ad4(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x104b6eb8u, 0x0u);
    detail::writeGuest<f32>(0x104b6ef0u, 0.5f);
    detail::writeGuest<f32>(0x104b6ef8u, 0.5f);
    u32 val_1 = (0x104b0000u + 0x6ef8u);
    detail::writeGuest<f32>(0x104b6eecu, 0.5f);
    detail::writeGuest<f32>(0x104b6ec0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6f2cu, 0.0f);
    detail::writeGuest<f32>(0x104b6f28u, 1.0f);
    detail::writeGuest<f32>(0x104b6f30u, 0.0f);
    detail::writeGuest<f32>(0x104b6ee4u, 0.5f);
    detail::writeGuest<f32>(0x104b6ee8u, 0.5f);
    detail::writeGuest<f32>(0x104b6ef4u, 1.0f);
    detail::writeGuest<f32>(0x104b6ee0u, 0.0f);
    detail::writeGuest<f32>(0x104b6ed8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6ed0u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x104b6edcu, 0.0f);
    detail::writeGuest<f32>(0x104b6f24u, 0.5f);
    detail::writeGuest<f32>(0x104b6ebcu, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x104b6ec8u, 0.0f);
    detail::writeGuest<f32>(0x104b6f20u, 1.0f);
    detail::writeGuest<f32>(0x104b6f1cu, 1.0f);
    detail::writeGuest<f32>(0x104b6eccu, 0.0f);
    detail::writeGuest<f32>(0x104b6f14u, 1.0f);
    detail::writeGuest<f32>(0x104b6f38u, 1.0f);
    u32 val_2 = (0x104b0000u + 0x6f38u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x104b6ed4u, 1.0f);
    detail::writeGuest<u32>(0x104b6ec4u, 0x8004efu);
    detail::writeGuest<f32>(0x104b6f08u, 1.0f);
    detail::writeGuest<f32>(0x104b6f48u, 0.0f);
    u32 val_3 = (0x104b0000u + 0x6f48u);
    detail::writeGuest<f32>(0x104b6f18u, 1.0f);
    detail::writeGuest<f32>(0x104b6f10u, 1.0f);
    detail::writeGuest<f32>(0x104b6f0cu, 1.0f);
    detail::writeGuest<f32>(0x104b6f34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6fbcu, 0.0f);
    detail::writeGuest<f32>(0x104b6fb8u, 1.0f);
    detail::writeGuest<f32>(0x104b6f74u, 1.0f);
    detail::writeGuest<f32>(0x104b6f70u, 1.0f);
    detail::writeGuest<f32>(0x104b6f6cu, 0.0f);
    detail::writeGuest<f32>(0x104b6fa4u, 0.5f);
    detail::writeGuest<f32>(0x104b6f68u, 0.0f);
    detail::writeGuest<f32>(0x104b6f84u, 0.5f);
    detail::writeGuest<f32>(0x104b6f58u, 0.0f);
    u32 val_4 = (0x104b0000u + 0x6f58u);
    detail::writeGuest<f32>(0x104b6fa8u, 1.0f);
    u32 val_5 = (0x104b0000u + 0x6fa8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x104b6f78u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6f98u, 1.0f);
    detail::writeGuest<f32>(0x104b6f9cu, 1.0f);
    detail::writeGuest<f32>(0x104b6fa0u, 0.0f);
    detail::writeGuest<f32>(0x104b6fc8u, 0.0f);
    u32 val_6 = (0x104b0000u + 0x6fc8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x104b6f7cu, 0.0f);
    detail::writeGuest<f32>(0x104b6f80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x104b6fc0u, 1.0f);
    detail::writeGuest<f32>(0x104b6fe8u, 0.0f);
    u32 val_7 = (0x104b0000u + 0x6fe8u);
    detail::writeGuest<f32>(0x104b7000u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6ffcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6ff8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x104b6f94u, 1.0f);
    detail::writeGuest<f32>(0x104b6f8cu, 1.0f);
    detail::writeGuest<f32>(0x104b6f90u, 0.0f);
    detail::writeGuest<f32>(0x104b6f88u, 1.0f);
    detail::writeGuest<f32>(0x104b6fd8u, 0.0f);
    u32 val_8 = (0x104b0000u + 0x6fd8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x104b6fc4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02310ad4, &action_helper_02310ad4);

} // namespace uking::action
