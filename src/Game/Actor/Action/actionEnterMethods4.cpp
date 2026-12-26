// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void action_WaitTimer_enter__0244acf8(ksys::act::ai::ActionBase* self,
                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u8 flag_4 = detail::readField<u8>(self, 0xb);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_4) | 0x4u)));
    detail::writeField<f32>(self, 0x14, static_cast<f32>((dval_3 - 4503601774854144.0)));
}
BOTW_EXPORT(0x0244acf8, &action_WaitTimer_enter__0244acf8);

void action_WarpPLAndResetGimmick_enter__0244d3e0(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x138u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 gval_2 = detail::readGlobal<u32>(0x10463ee8u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    u32 res_4 =
        botw::abi::call<u32>(0x02c5853cu, gval_2, detail::addOffset(stack_buf.ptr(), 0x8),
                             detail::addOffset(stack_buf.ptr(), 0xc), detail::addOffset(self, 0x14),
                             detail::addOffset(self, 0x1c), 0x0u);
    if (!(res_4 != 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x10,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x1c)));
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x10));
        u8 gflag_6 = detail::readGlobal<u8>(0x10263a00u);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u8>(detail::globalPtr(val_7), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_6)));
        detail::writeField<u32>(stack_buf.ptr(), 0x9c,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa8)));
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10263950u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x100b8c4cu);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x9c));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x9c);
        detail::writeField<u8>(detail::globalPtr(val_9), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_6)));
        u32 val_10 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x100b8c4cu);
        botw::abi::call<void>(0x031f6aa0u, val_10, detail::addOffset(stack_buf.ptr(), 0x10),
                              detail::addOffset(stack_buf.ptr(), 0x9c));
        detail::setFailed(self);
    }
}
BOTW_EXPORT(0x0244d3e0, &action_WarpPLAndResetGimmick_enter__0244d3e0);

void action_WaterFloatBase_enter__0245ca10(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (res_3 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x2c), res_3,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(self, 0x0);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x260);
        detail::writeField<f32>(self, 0x28, static_cast<f32>(fval_5 * 30.0f));
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0245ca10, &action_WaterFloatBase_enter__0245ca10);

void action_WaterFloatFreeze_enter__0245d738(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0245f008u, self, params);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    u32 mval_7 = 0u;
    if (val_3 == 0x0u) {
        mval_7 = val_2;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715ea8u);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
        botw::abi::call<void>(0x0370e720u, val_4, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x8), 0.0f);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        mval_7 = val_6;
    }
    u32 val_9 = detail::readField<u32>(detail::globalPtr(mval_7), 0x3a0);
    u32 mval_13 = 0u;
    if (val_9 == 0x0u) {
        mval_13 = mval_7;
    } else {
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_9), 0x10, (val_10 | 0x20000u));
        botw::abi::call<void>(0x034c3e7cu, val_9, 0x1u);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        mval_13 = val_12;
    }
    u32 val_15 = detail::readField<u32>(detail::globalPtr(mval_13), 0x398);
    u32 mval_19 = 0u;
    if (val_15 == 0x0u) {
        mval_19 = mval_13;
    } else {
        u32 val_16 = detail::readField<u32>(detail::globalPtr(mval_13), 0x398);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x90);
        detail::writeField<u32>(detail::globalPtr(val_16), 0x90, (val_17 | 0x800u));
        u32 val_18 = detail::readField<u32>(self, 0x0);
        mval_19 = val_18;
    }
    u32 val_20 = detail::readField<u32>(detail::globalPtr(mval_19), 0x3b4);
    if (!(val_20 == 0x0u)) {
        botw::abi::call<void>(0x031855dcu, val_20);
    }
}
BOTW_EXPORT(0x0245d738, &action_WaterFloatFreeze_enter__0245d738);

void action_WaterUpDownAnmDrivenMove_enter__024611dc(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
    u32 res_2 = botw::abi::call<u32>(0x02b61950u, detail::addOffset(self, 0x2c), val_1);
    botw::abi::call<void>(0x02b61634u, detail::addOffset(self, 0x2c), res_2,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::vcallWithThis<void>(self, 0x24, 0x1c, detail::addOffset(self, 0x20));
    u32 val_3 = detail::readField<u32>(self, 0x20);
    botw::abi::call<void>(0x037946f0u, self, val_3, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x34, -1.0f);
    detail::writeField<f32>(self, 0x38, 0.5f);
    botw::abi::call<void>(0x02b2580cu, detail::addOffset(self, 0x34), val_5);
}
BOTW_EXPORT(0x024611dc, &action_WaterUpDownAnmDrivenMove_enter__024611dc);

void action_WillBallParabolaAttack_enter__024676ec(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0xf0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(self, 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_5);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_4), 0x4);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_10);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_11 - fval_8));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_12 - fval_9));
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_10);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_14 - fval_5));
    f32 fmv_19 = 0.0f;
    f32 fmv_20 = 0.0f;
    f32 fmv_21 = 0.0f;
    f32 fmv_22 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_19 = static_cast<f32>(
            std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                     static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                  static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))));
        fmv_20 = static_cast<f32>(fval_14 - fval_5);
        fmv_21 = static_cast<f32>(fval_11 - fval_8);
        fmv_22 = static_cast<f32>(fval_12 - fval_9);
    } else {
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_17 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_18 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_16 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        0.5f))));
        fmv_19 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                         static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                      static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_13 * fval_13))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                    0.5f)));
        fmv_20 = static_cast<f32>(
            fval_16 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_13 * fval_13))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                    0.5f)));
        fmv_21 = static_cast<f32>(
            fval_17 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_13 * fval_13))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                    0.5f)));
        fmv_22 = static_cast<f32>(
            fval_18 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_13 * fval_13))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 /
                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(fval_14 - fval_5)),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                 static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                    0.5f)));
    }
    u32 val_23 = detail::readField<u32>(self, 0x18);
    f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
    if (!(static_cast<f64>(fmv_19) < static_cast<f64>(fval_24))) {
    } else {
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fmv_20 * fval_24));
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_25);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_27);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                static_cast<f32>(fval_26 + static_cast<f32>(fmv_20 * fval_24)));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fmv_21 * fval_24));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fmv_22 * fval_24));
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                static_cast<f32>(fval_28 + static_cast<f32>(fmv_21 * fval_24)));
        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                static_cast<f32>(fval_29 + static_cast<f32>(fmv_22 * fval_24)));
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                 static_cast<f64>(static_cast<f32>(fval_30 * fval_30)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_33 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_30 * fval_30))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_30 * fval_30))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                    static_cast<f64>(static_cast<f32>(fval_30 * fval_30)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_30 * fval_30))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_34 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_30 * fval_30))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_30 * fval_30))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                    static_cast<f64>(static_cast<f32>(fval_30 * fval_30)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_30 * fval_30))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_35 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_30 * fval_30))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_30 * fval_30))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                    static_cast<f64>(static_cast<f32>(fval_30 * fval_30)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_30 * fval_30))))))))))) *
                            0.5f))));
        }
    }
    u32 val_37 = detail::readField<u32>(self, 0x0);
    u32 val_38 = detail::readField<u32>(detail::globalPtr(val_37), 0xf4);
    u32 mval_48 = 0u;
    if (val_38 == 0x0u) {
        mval_48 = val_37;
    } else {
        f32 fres_39 = botw::abi::call<f32>(0x0348d008u, val_38);
        u32 val_40 = detail::readField<u32>(self, 0x1c);
        detail::writeField<f32>(self, 0x24, fres_39);
        f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_40), 0x0);
        botw::abi::call<void>(0x0348cfa4u, val_38, fval_41);
        detail::writeField<f32>(stack_buf.ptr(), 0x50, -3.40282347e+38f);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, 3.40282347e+38f);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, 3.40282347e+38f);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, -3.40282347e+38f);
        detail::writeField<f32>(stack_buf.ptr(), 0x44, 3.40282347e+38f);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, -3.40282347e+38f);
        botw::abi::call<void>(0x0348c6c4u, val_38, detail::addOffset(stack_buf.ptr(), 0x3c));
        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_47 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(fval_46 + static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_44 - fval_45)),
                                           static_cast<f64>(0.5f), static_cast<f64>(1.0f)))));
        mval_48 = val_47;
    }
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x8c), mval_48);
    u32 val_50 = detail::readField<u32>(stack_buf.ptr(), 0x8c);
    u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x94);
    detail::writeField<u32>(stack_buf.ptr(), 0x70, val_50);
    f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x70);
    u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x90);
    detail::writeField<u32>(stack_buf.ptr(), 0x78, val_51);
    detail::writeField<u32>(stack_buf.ptr(), 0x74, val_53);
    f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x74);
    detail::writeField<f32>(stack_buf.ptr(), 0x54, static_cast<f32>(fval_52 * 0.00111111114f));
    f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x78);
    detail::writeField<f32>(stack_buf.ptr(), 0x58, static_cast<f32>(fval_54 * 0.00111111114f));
    u32 val_56 = detail::readField<u32>(stack_buf.ptr(), 0x58);
    u32 val_57 = detail::readField<u32>(self, 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x5c, static_cast<f32>(fval_55 * 0.00111111114f));
    u32 val_58 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
    detail::writeField<u32>(stack_buf.ptr(), 0x84, val_56);
    u32 val_59 = detail::readField<u32>(stack_buf.ptr(), 0x54);
    detail::writeField<u32>(stack_buf.ptr(), 0x88, val_58);
    detail::writeField<u32>(stack_buf.ptr(), 0x80, val_59);
    u32 res_61 = botw::abi::call<u32>(
        0x02b651a4u, detail::addOffset(stack_buf.ptr(), 0x38),
        detail::addOffset(stack_buf.ptr(), 0x7c), detail::addOffset(stack_buf.ptr(), 0x2c),
        detail::addOffset(stack_buf.ptr(), 0x14), detail::addOffset(stack_buf.ptr(), 0x80),
        detail::readField<f32>(detail::globalPtr(val_57), 0x0));
    if (!(res_61 != 0x0u)) {
        u32 val_62 = detail::readField<u32>(self, 0x10);
        f32 fval_63 = detail::readField<f32>(detail::globalPtr(val_62), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_63);
    }
    u32 val_64 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 val_65 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_64);
    f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_65);
    f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_67);
    f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    u32 mval_86 = 0u;
    f32 fmv_90 = 0.0f;
    f32 fmv_91 = 0.0f;
    f32 fmv_92 = 0.0f;
    f32 fmv_93 = 0.0f;
    if (static_cast<f64>(static_cast<f32>(
            std::fma(static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                  static_cast<f64>(static_cast<f32>(fval_66 * fval_66)))))))) >
        static_cast<f64>(0.0f)) {
        f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        u32 val_71 = detail::readField<u32>(self, 0x10);
        f32 fval_72 = detail::readField<f32>(detail::globalPtr(val_71), 0x0);
        f32 fval_73 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 fval_74 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_75 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        u32 val_76 = detail::readField<u32>(self, 0x14);
        f32 fmv_77 = 0.0f;
        if (!(static_cast<f64>(fval_73) > static_cast<f64>(fval_72))) {
            fmv_77 = fval_73;
        } else {
            fmv_77 = fval_72;
        }
        mval_86 = val_76;
        fmv_90 = static_cast<f32>(
            fval_74 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                    static_cast<f64>(static_cast<f32>(fval_66 * fval_66))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_66 * fval_66))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                     static_cast<f64>(static_cast<f32>(fval_66 * fval_66)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                static_cast<f64>(static_cast<f32>(fval_66 * fval_66))))))))))) *
                    0.5f)));
        fmv_91 = static_cast<f32>(
            fval_75 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                    static_cast<f64>(static_cast<f32>(fval_66 * fval_66))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_66 * fval_66))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                     static_cast<f64>(static_cast<f32>(fval_66 * fval_66)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                static_cast<f64>(static_cast<f32>(fval_66 * fval_66))))))))))) *
                    0.5f)));
        fmv_92 = fmv_77;
        fmv_93 = static_cast<f32>(
            fval_70 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                    static_cast<f64>(static_cast<f32>(fval_66 * fval_66))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_66 * fval_66))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                     static_cast<f64>(static_cast<f32>(fval_66 * fval_66)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_68), static_cast<f64>(fval_68),
                                static_cast<f64>(static_cast<f32>(fval_66 * fval_66))))))))))) *
                    0.5f)));
    } else {
        u32 val_78 = detail::readField<u32>(self, 0x10);
        f32 fval_79 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 fval_80 = detail::readField<f32>(detail::globalPtr(val_78), 0x0);
        u32 val_81 = detail::readField<u32>(self, 0x14);
        f32 fval_82 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_83 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fmv_84 = 0.0f;
        if (static_cast<f64>(fval_79) > static_cast<f64>(fval_80)) {
            fmv_84 = fval_80;
        } else {
            fmv_84 = fval_79;
        }
        mval_86 = val_81;
        fmv_90 = fval_82;
        fmv_91 = fval_83;
        fmv_92 = fmv_84;
        fmv_93 = fval_69;
    }
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fmv_93 * fmv_92));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fmv_90 * fmv_92));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fmv_91 * fmv_92));
    f32 fval_94 = detail::readField<f32>(detail::globalPtr(mval_86), 0x0);
    f32 fres_95 =
        botw::abi::call<f32>(0x02b655a0u, detail::addOffset(stack_buf.ptr(), 0x80), fval_94);
    u32 gval_96 = detail::readGlobal<u32>(0x1046c948u);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fres_95);
    u32 res_97 = botw::abi::call<u32>(0x030c499cu, gval_96);
    detail::writeField<u32>(stack_buf.ptr(), 0x60, ((res_97 >> 9u) | 0x3f800000u));
    f32 fval_98 = detail::readField<f32>(stack_buf.ptr(), 0x60);
    f32 fval_99 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_100 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    u32 val_101 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x64,
        static_cast<f32>(
            fval_99 * static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_98 - 1.0f)),
                                                static_cast<f64>(0.0500000119f),
                                                static_cast<f64>(0.949999988f)))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x68,
        static_cast<f32>(
            fval_100 * static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_98 - 1.0f)),
                                                 static_cast<f64>(0.0500000119f),
                                                 static_cast<f64>(0.949999988f)))));
    u32 val_102 = detail::readField<u32>(stack_buf.ptr(), 0x64);
    u32 val_103 = detail::readField<u32>(stack_buf.ptr(), 0x68);
    detail::writeField<u32>(stack_buf.ptr(), 0x98, val_102);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x6c,
        static_cast<f32>(static_cast<f32>(fmv_93 * fmv_92) *
                         static_cast<f32>(std::fma(
                             static_cast<f64>(static_cast<f32>(fval_98 - 1.0f)),
                             static_cast<f64>(0.0500000119f), static_cast<f64>(0.949999988f)))));
    u32 val_104 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
    detail::writeField<u32>(stack_buf.ptr(), 0x9c, val_103);
    detail::writeField<u32>(stack_buf.ptr(), 0xa0, val_104);
    botw::abi::call<void>(0x0339e0c0u, val_101, detail::addOffset(stack_buf.ptr(), 0x98));
    detail::writeField<u8>(self, 0x28, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x024676ec, &action_WillBallParabolaAttack_enter__024676ec);

void action_WizzrobeChanceTime_enter__0246aa60(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022a01c4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x30);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (static_cast<u32>(flag_4) == static_cast<u32>(gflag_3)) {
    } else {
        detail::vcallWithThis<void>(self, 0x34, 0x1c, detail::addOffset(self, 0x30));
        u32 val_5 = detail::readField<u32>(self, 0x30);
        botw::abi::call<void>(0x037946f0u, self, val_5, 0x0u, 0x0u, 0x0u, -1.0f);
    }
    u32 val_8 = detail::readField<u32>(self, 0x28);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    if (static_cast<f64>(fval_9) > static_cast<f64>(0.0f)) {
        detail::writeField<f32>(self, 0x3c, fval_9);
        detail::writeField<f32>(self, 0x44, -1.0f);
        detail::writeField<f32>(self, 0x40, fval_9);
        return;
    } else {
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x0246aa60, &action_WizzrobeChanceTime_enter__0246aa60);

void action_WizzrobeVisibleWalk_enter__0246c714(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0xe0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(self, 0xf4, -1.0f);
    detail::writeField<f32>(self, 0xf0, fval_2);
    detail::writeField<f32>(self, 0xec, fval_2);
    botw::abi::call<void>(0x022e1334u, self);
    detail::writeField<f32>(self, 0xf8, -1.0f);
}
BOTW_EXPORT(0x0246c714, &action_WizzrobeVisibleWalk_enter__0246c714);

void action_ZoraHeroWaterFallJump_enter__0246f968(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    detail::vcallWithThis<void>(self, 0x14, 0x1c, detail::addOffset(self, 0x10));
    u32 val_4 = detail::readField<u32>(self, 0x10);
    botw::abi::call<void>(0x037946f0u, self, val_4, 0x0u, 0x0u, 0x0u, -1.0f);
    if (!(val_3 == 0x0u)) {
        if (!(val_2 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100be828u);
            botw::abi::call<void>(0x0370e85cu, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
}
BOTW_EXPORT(0x0246f968, &action_ZoraHeroWaterFallJump_enter__0246f968);

void action_PlayerDemoAccelerateHorse_enter__02c7c4a4(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x0370dcf8u, val_2, detail::addOffset(self, 0x14), 0x0u, 0x0u, 0x1u,
                          -1.0f, -1.0f);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    botw::abi::call<void>(0x0370dcf8u, val_4, detail::addOffset(self, 0x14), 0x1u, 0x0u, 0x1u,
                          -1.0f, -1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    u32 val_6 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 res_7 = botw::abi::call<u32>(0x0330c3acu, val_6, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_7 == 0x0u)) {
        u32 res_8 = botw::abi::call<u32>(0x030e45d8u, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_8 != 0x0u)) {
            u32 val_9 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x030e895cu, detail::addOffset(stack_buf.ptr(), 0x8), val_9);
        }
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
}
BOTW_EXPORT(0x02c7c4a4, &action_PlayerDemoAccelerateHorse_enter__02c7c4a4);

void action_PlayerDestinationMove_enter__02c7e8f0(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x44);
    u32 val_2 = detail::readField<u32>(self, 0x40);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(self, 0x48);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_5);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr((val_7 + 0x1238u)), 0x0);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr((val_7 + 0x1238u)), 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_8 - fval_10));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_9 - fval_11));
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_7), 0x1240);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_13);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_14);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_6 - fval_12));
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(self, 0x34, fval_16);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_17);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(self, 0x38, fval_15);
    detail::writeField<f32>(self, 0x3c, fval_18);
    botw::abi::call<void>(0x02c7f47cu, self);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x34);
}
BOTW_EXPORT(0x02c7e8f0, &action_PlayerDestinationMove_enter__02c7e8f0);

void action_PlayerLandDamage_enter__02ca91f8(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x8dc);
    detail::writeField<u32>(detail::globalPtr(val_2), 0x8dc, (val_3 | 0x1u));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x8dc);
    detail::writeField<u32>(detail::globalPtr(val_4), 0x8dc, (val_5 | 0x80000000u));
    u32 val_6 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x1ae8, 0.0f);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_7);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x854);
    detail::writeField<u32>(detail::globalPtr(val_8), 0x854, (val_9 | 0x1u));
    u32 val_10 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d4ad40u, val_10, 0x101d30d4u, 0x1u, -1.0f);
    u32 val_11 = detail::readField<u32>(self, 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x1af8);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x123c);
    u32 val_14 = detail::readField<u32>(self, 0x14);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
    u32 val_16 = detail::readField<u32>(self, 0x18);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
    f32 fmv_18 = 0.0f;
    if (!(static_cast<f64>(
              static_cast<f32>(static_cast<f32>(static_cast<f32>(fval_12 - fval_13) - 20.0f) /
                               static_cast<f32>(50.0f - 20.0f))) > static_cast<f64>(1.0f))) {
        fmv_18 = static_cast<f32>(static_cast<f32>(static_cast<f32>(fval_12 - fval_13) - 20.0f) /
                                  static_cast<f32>(50.0f - 20.0f));
    } else {
        fmv_18 = 1.0f;
    }
    detail::writeField<f32>(detail::globalPtr(val_11), 0x1304, -1.0f);
    detail::writeField<f32>(
        detail::globalPtr(val_11), 0x1300,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_17 - fval_15)),
                                  static_cast<f64>(fmv_18), static_cast<f64>(fval_15))));
    detail::writeField<f32>(
        detail::globalPtr(val_11), 0x12fc,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_17 - fval_15)),
                                  static_cast<f64>(fmv_18), static_cast<f64>(fval_15))));
}
BOTW_EXPORT(0x02ca91f8, &action_PlayerLandDamage_enter__02ca91f8);

void action_PlayerRideHorse_enter__02cc2a70(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 flag_1 = detail::readField<u8>(self, 0xb);
    detail::writeField<f32>(self, 0x80, 0.0f);
    detail::writeField<f32>(self, 0x5c, detail::bitsToFloat(0xff800000u));
    detail::writeField<f32>(self, 0x58, 0.0f);
    detail::writeField<f32>(self, 0x6c, 0.0f);
    detail::writeField<u8>(self, 0xad, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x8c, 0.0f);
    detail::writeField<f32>(self, 0x60, 0.0f);
    detail::writeField<u8>(self, 0xac, static_cast<u8>(0x0u));
    detail::writeField<f32>(self, 0x88, 0.0f);
    detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_1) & 0xfffffffbu)));
    detail::writeField<u32>(self, 0x78, 0x0u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x84, detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(self, 0x7c, 15.0f);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x25c);
    detail::writeField<f32>(self, 0x90, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x260);
    detail::writeField<f32>(self, 0x94, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x264);
    detail::writeField<f32>(self, 0x98, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x25c);
    detail::writeField<f32>(self, 0x9c, fval_6);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x260);
    detail::writeField<f32>(self, 0xa0, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_2), 0x264);
    detail::writeField<f32>(self, 0xa4, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x260);
    detail::writeField<f32>(self, 0xa8, fval_9);
}
BOTW_EXPORT(0x02cc2a70, &action_PlayerRideHorse_enter__02cc2a70);

void action_PlayerTwiceJump_enter__02ced61c(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02c8cd4cu, self, params);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x8dc);
    detail::writeField<u32>(detail::globalPtr(val_2), 0x8dc, (val_3 | 0x10000000u));
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x8dc);
    detail::writeField<u32>(detail::globalPtr(val_4), 0x8dc, (val_5 | 0x2u));
    u32 val_6 = detail::readField<u32>(self, 0x0);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x8e4);
    detail::writeField<u32>(detail::globalPtr(val_6), 0x8e4, (val_7 | 0x20000u));
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x8e0);
    detail::writeField<u32>(detail::globalPtr(val_8), 0x8e0, (val_9 | 0x4u));
    u32 val_10 = detail::readField<u32>(self, 0x0);
    u32 res_11 = botw::abi::call<u32>(0x037966a8u, val_10);
    if (!(res_11 == 0x0u)) {
        botw::abi::call<void>(0x0344a3e8u, res_11, 0x1u);
        u32 val_13 = detail::readField<u32>(self, 0x20);
        u32 val_14 = detail::readField<u32>(self, 0x0);
        f32 fres_15 = botw::abi::call<f32>(0x02d5fe98u, val_14);
        f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
        botw::abi::call<void>(0x0344e840u, res_11, static_cast<f32>(fval_16 * fres_15));
    }
    u32 val_17 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(detail::globalPtr(val_17), 0x18f4, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_17), 0x18ec, 4.0f);
    detail::writeField<f32>(detail::globalPtr(val_17), 0x18f0, 4.0f);
}
BOTW_EXPORT(0x02ced61c, &action_PlayerTwiceJump_enter__02ced61c);

void action_PlayerCaught_enter__02d015f0(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_5 = botw::abi::call<u32>(0x0378af6cu, val_4);
    u32 gval_6 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_6 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101de9a4u);
    }
    u32 mval_9 = 0u;
    if (res_5 == 0x0u) {
        mval_9 = 0x0u;
    } else {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0xe8, 0xc, 0x10485cdcu);
        u32 mval_8 = 0u;
        if (res_7 != 0x0u) {
            mval_8 = res_5;
        } else {
            mval_8 = 0x0u;
        }
        mval_9 = mval_8;
    }
    u32 val_10 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b749d8u, val_10, mval_9);
    u32 res_12 = botw::abi::call<u32>(0x037b7cacu, self);
    if (res_12 == 0x0u) {
        botw::abi::call<void>(0x037b8284u, self, 0x101de9b4u, 0x0u);
        return;
    } else {
        u16 hval_13 = detail::readField<u16>(self, 0x14);
        botw::abi::call<void>(0x037b7e9cu, self, static_cast<u32>(hval_13), 0x0u);
        return;
    }
}
BOTW_EXPORT(0x02d015f0, &action_PlayerCaught_enter__02d015f0);

void action_DemoVisibleOff_enter__031135fc(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_2 | 0x20u));
    u32 gval_3 = detail::readGlobal<u32>(0x1046d3acu);
    u32 res_4 = botw::abi::call<u32>(0x031cb284u, gval_3);
    if (!(res_4 != 0x0u)) {
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
        if (!(val_5 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
            botw::abi::call<void>(0x0382bd34u, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x90);
            detail::writeField<u32>(detail::globalPtr(val_5), 0x90, (val_7 & 0xfffffffbu));
        }
    }
    u32 res_8 = botw::abi::call<u32>(0x03798e3cu, val_1);
    if (!(res_8 == 0x0u)) {
        botw::abi::call<void>(0x03489708u, res_8, 0x10549dd0u, 1.1920929e-07f);
        botw::abi::call<void>(0x03489868u, res_8, 0x10549dd0u, 1.1920929e-07f);
    }
    u32 val_10 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379c1b4u, val_10, 0x2bu, 0x1u);
    u32 val_12 = detail::readField<u32>(self, 0x0);
    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x394);
    if (!(val_13 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x102817b0u);
        botw::abi::call<void>(0x0370ea1cu, val_13, detail::addOffset(stack_buf.ptr(), 0xc));
    }
}
BOTW_EXPORT(0x031135fc, &action_DemoVisibleOff_enter__031135fc);

void action_SendSignalAction_enter__03116fe8(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 res_3 = botw::abi::call<u32>(0x03116f8cu, self, detail::addOffset(stack_buf.ptr(), 0x8),
                                     detail::readField<u32>(detail::globalPtr(val_1), 0x0));
    if (res_3 != 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0x14);
        u8 flag_5 = detail::readField<u8>(stack_buf.ptr(), 0x8);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (static_cast<u32>(flag_5) != static_cast<u32>(flag_6)) {
            detail::writeField<f32>(self, 0x1c, 300.0f);
            detail::writeField<f32>(self, 0x20, -1.0f);
            detail::writeField<f32>(self, 0x18, 300.0f);
            return;
        } else {
            detail::setFinished(self);
            u8 flag_7 = detail::readField<u8>(self, 0xb);
            detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_7) | 0x4u)));
            return;
        }
    } else {
        detail::setFailed(self);
        u8 flag_8 = detail::readField<u8>(self, 0xb);
        detail::writeField<u8>(self, 0xb, static_cast<u8>((static_cast<u32>(flag_8) | 0x4u)));
        return;
    }
}
BOTW_EXPORT(0x03116fe8, &action_SendSignalAction_enter__03116fe8);

void action_TurnToActor_enter__03117f88(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x031196dcu, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        const u32 result = detail::vcallAt<u32>(self, 0xc, 0x134);
        botw::abi::call<void>(0x0370e148u, val_2, -1.0f, result);
    }
}
BOTW_EXPORT(0x03117f88, &action_TurnToActor_enter__03117f88);

void action_AnmArmorBindAction_enter__0325f104(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0325f828u, self);
    botw::abi::call<void>(0x037946f0u, self, 0x10299550u, 0x0u, 0x0u, 0x1u, -1.0f);
    botw::abi::call<void>(0x0325f06cu, self);
}
BOTW_EXPORT(0x0325f104, &action_AnmArmorBindAction_enter__0325f104);

void action_FreezedInIce_enter__03269ce8(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379afc8u, val_1, 0x0u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ae8cu);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    u32 res_5 = botw::abi::call<u32>(0x0370d704u, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_5 == 0x0u)) {
        botw::abi::call<void>(0x037946f0u, self, 0x1029ae8cu, 0x0u, 0x0u, 0x0u, -1.0f);
    }
    u32 val_6 = detail::readField<u32>(self, 0x0);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x3a0);
    u32 mval_10 = 0u;
    if (val_7 == 0x0u) {
        mval_10 = val_6;
    } else {
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x10);
        detail::writeField<u32>(detail::globalPtr(val_7), 0x10, (val_8 | 0x20000u));
        u32 val_9 = detail::readField<u32>(self, 0x0);
        mval_10 = val_9;
    }
    u32 val_11 = detail::readField<u32>(detail::globalPtr(mval_10), 0x398);
    u32 mval_15 = 0u;
    if (val_11 == 0x0u) {
        mval_15 = mval_10;
    } else {
        u32 val_12 = detail::readField<u32>(detail::globalPtr(mval_10), 0x398);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x90);
        detail::writeField<u32>(detail::globalPtr(val_12), 0x90, (val_13 | 0x800u));
        u32 val_14 = detail::readField<u32>(self, 0x0);
        mval_15 = val_14;
    }
    u32 val_16 = detail::readField<u32>(detail::globalPtr(mval_15), 0x388);
    if (!(val_16 == 0x0u)) {
        detail::writeField<u8>(detail::globalPtr(val_16), 0x54, static_cast<u8>(0x1u));
    }
}
BOTW_EXPORT(0x03269ce8, &action_FreezedInIce_enter__03269ce8);

void action_UseNavMeshConnectAction_enter__0326f2ac(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029bf8cu);
        u32 res_3 =
            botw::abi::call<u32>(0x034bcbbcu, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x034a9ae0u, res_3);
        }
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
}
BOTW_EXPORT(0x0326f2ac, &action_UseNavMeshConnectAction_enter__0326f2ac);

void action_AreaActionBase_enter__0327eecc(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x03286fe0u, detail::addOffset(self, 0x10));
}
BOTW_EXPORT(0x0327eecc, &action_AreaActionBase_enter__0327eecc);

void action_EventWaitFrameAction_enter__032baaf4(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x14, static_cast<f32>((dval_3 - 4503601774854144.0)));
}
BOTW_EXPORT(0x032baaf4, &action_EventWaitFrameAction_enter__032baaf4);

void action_DefTurnAction_enter__032c093c(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x34, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x38, static_cast<f32>((dval_3 - 4503601774854144.0)));
    detail::writeField<f32>(self, 0x3c, -1.0f);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_4 ^ 0x80000000u));
    f64 dval_5 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(
        self, 0x40, static_cast<f32>(static_cast<f32>((dval_5 - 4503601774854144.0)) - 1.0f));
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x394);
    botw::abi::call<void>(0x0370dcf8u, val_7, detail::addOffset(self, 0x1c), 0x0u, 0x0u, 0x1u,
                          -1.0f, -1.0f);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x032c093c, &action_DefTurnAction_enter__032c093c);

void action_HorseEatAction_enter__032c733c(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x424);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
        botw::abi::call<void>(0x03713060u, val_4, 0x1u, 0.0f, 0x0u);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x394);
        botw::abi::call<void>(0x03713060u, val_6, 0x2u, 0.0f, 0x0u);
        botw::abi::call<void>(0x032fe034u, (res_2 + 0x8u), 0x1054d6c8u, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        (void)detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u8>(self, 0x2c, static_cast<u8>(0x1u));
        botw::abi::call<void>(0x030b0cb8u, detail::addOffset(self, 0x34), 0x10549fecu);
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x032c733c, &action_HorseEatAction_enter__032c733c);

void action_HorseKickBackAction_enter__032c85a0(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x424);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
        botw::abi::call<void>(0x03713060u, val_4, 0x1u, 0.0f, 0x0u);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x394);
        botw::abi::call<void>(0x03713060u, val_6, 0x2u, 1.0f, 0x0u);
        u8 flag_8 = detail::readField<u8>(self, 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        (void)detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u8>(self, 0x1c, static_cast<u8>((static_cast<u32>(flag_8) | 0x1u)));
        u32 res_10 =
            botw::abi::call<u32>(0x032fe034u, (res_2 + 0x8u), detail::addOffset(self, 0x14), 0x0u);
        u8 flag_11 = detail::readField<u8>(self, 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
        (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
        if (res_10 == 0x0u) {
            detail::writeField<u8>(self, 0x1c,
                                   static_cast<u8>((static_cast<u32>(flag_11) & ~0x2u)));
            return;
        } else {
            detail::writeField<u8>(self, 0x1c, static_cast<u8>((static_cast<u32>(flag_11) | 0x2u)));
            return;
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x032c85a0, &action_HorseKickBackAction_enter__032c85a0);

void action_RideHorseForEventAction_enter__032d6394(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
}
BOTW_EXPORT(0x032d6394, &action_RideHorseForEventAction_enter__032d6394);

void action_NPCLerpAction_enter__03324f50(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x110u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x18);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
        if (static_cast<u32>(flag_4) == 0x0u) {
            u32 val_5 = detail::readField<u32>(self, 0x0);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
            u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
            detail::writeField<u32>(stack_buf.ptr(), 0x48, val_8);
            detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_9);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x48);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
            u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            u32 val_14 = detail::readField<u32>(self, 0x24);
            detail::writeField<u32>(stack_buf.ptr(), 0x50, val_13);
            f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
            f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_14), 0x4);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x50);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_15 - fval_11));
            detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_16 - fval_12));
            f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_14), 0x8);
            u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_19);
            detail::writeField<f32>(stack_buf.ptr(), 0x38, static_cast<f32>(fval_18 - fval_17));
            u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x38);
            detail::writeField<u32>(stack_buf.ptr(), 0x44, val_20);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x44);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x34);
            detail::writeField<f32>(self, 0x2c, fval_22);
            detail::writeField<f32>(self, 0x30, 0.0f);
            detail::writeField<u32>(stack_buf.ptr(), 0x40, val_23);
            detail::writeField<f32>(self, 0x34, fval_21);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                               static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_24 = detail::readField<f32>(self, 0x34);
                f32 fval_25 = detail::readField<f32>(self, 0x2c);
                f32 fval_26 = detail::readField<f32>(self, 0x30);
                detail::writeField<f32>(
                    self, 0x34,
                    static_cast<f32>(
                        fval_24 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_21 * fval_21)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_21 * fval_21)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    self, 0x2c,
                    static_cast<f32>(
                        fval_25 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_21 * fval_21)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_21 * fval_21)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    self, 0x30,
                    static_cast<f32>(
                        fval_26 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_21 * fval_21)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_21 * fval_21)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                0.5f))));
            }
        } else {
            u32 val_28 = detail::readField<u32>(self, 0x24);
            f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_28), 0x0);
            f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_28), 0x8);
            f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_28), 0x4);
            botw::abi::call<void>(0x03c7006cu, detail::addOffset(stack_buf.ptr(), 0x6c), fval_29,
                                  fval_31, fval_30);
            u32 val_33 = detail::readField<u32>(self, 0x28);
            botw::abi::call<void>(0x020225b4u, detail::addOffset(stack_buf.ptr(), 0xcc), val_33);
            f32 gfval_34 = detail::readGlobal<f32>(0x10549df8u);
            f32 gfval_35 = detail::readGlobal<f32>(0x10549dfcu);
            f32 gfval_36 = detail::readGlobal<f32>(0x10549df4u);
            botw::abi::call<void>(0x03c7006cu, detail::addOffset(stack_buf.ptr(), 0x6c), gfval_36,
                                  gfval_34, gfval_35);
            botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0xcc),
                                  detail::addOffset(stack_buf.ptr(), 0x6c),
                                  detail::addOffset(stack_buf.ptr(), 0x9c));
            f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0xc8);
            f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
            detail::writeField<f32>(self, 0x2c, fval_40);
            detail::writeField<f32>(self, 0x34, fval_39);
            detail::writeField<f32>(self, 0x30, 0.0f);
            if (!(!(static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                 static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))) >
                    static_cast<f64>(0.0f)))) {
                f32 fval_41 = detail::readField<f32>(self, 0x34);
                f32 fval_42 = detail::readField<f32>(self, 0x2c);
                f32 fval_43 = detail::readField<f32>(self, 0x30);
                detail::writeField<f32>(
                    self, 0x34,
                    static_cast<f32>(
                        fval_41 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_39 * fval_39)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_39 * fval_39)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39)))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    self, 0x2c,
                    static_cast<f32>(
                        fval_42 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_39 * fval_39)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_39 * fval_39)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39)))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    self, 0x30,
                    static_cast<f32>(
                        fval_43 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_39 * fval_39)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_39 * fval_39)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                    static_cast<f64>(static_cast<f32>(fval_39 * fval_39))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_40), static_cast<f64>(fval_40),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_39 * fval_39)))))))) *
                                0.5f))));
            }
        }
        u32 val_44 = detail::readField<u32>(self, 0x0);
        detail::writeField<u8>(self, 0x38, static_cast<u8>(0x0u));
        f32 fval_45 = detail::readField<f32>(detail::globalPtr(val_44), 0x200);
        (void)detail::readField<f32>(self, 0x2c);
        (void)detail::readField<f32>(self, 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_45);
        f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_44), 0x210);
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_48);
        f32 fval_50 = detail::readField<f32>(detail::globalPtr(val_44), 0x220);
        u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_49);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_51);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x24);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_50);
        u32 val_54 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        (void)detail::readField<f32>(self, 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_54);
        const f32 dot_58 = detail::dotProduct(detail::addOffset(stack_buf.ptr(), 0x24),
                                              detail::addOffset(self, 0x2c));
        botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x24),
                              detail::addOffset(self, 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x60));
        f32 res_58 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x60));
        f32 fres_59 = botw::abi::call<f32>(0x04210e90u, res_58, dot_58);
        if (!(static_cast<f64>(fres_59) < static_cast<f64>(0.0872664601f))) {
            botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x54),
                                  detail::addOffset(stack_buf.ptr(), 0x20),
                                  detail::addOffset(stack_buf.ptr(), 0x24),
                                  detail::addOffset(self, 0x2c), 0x10549de8u);
            u32 val_62 = detail::readField<u32>(self, 0x0);
            u32 val_63 = detail::readField<u32>(detail::globalPtr(val_62), 0x394);
            botw::abi::call<void>(0x03713060u, val_63, 0x9u,
                                  (detail::readField<f32>(stack_buf.ptr(), 0x20) * 57.295776f) *
                                      detail::readField<f32>(stack_buf.ptr(), 0x58));
            u32 res_64 = detail::vcallAt<u32>(self, 0xc, 0x104);
            botw::abi::call<void>(0x037946f0u, self, res_64, 0x0u, 0x0u, 0x0u, -1.0f);
            return;
        } else {
            detail::setFinished(self);
            return;
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x03324f50, &action_NPCLerpAction_enter__03324f50);

} // namespace uking::action
