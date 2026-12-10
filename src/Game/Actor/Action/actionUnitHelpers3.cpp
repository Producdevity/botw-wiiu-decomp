// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_022277f8(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x2c), val_1);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_2);
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_5);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_6)));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_4)));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_9);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_7)));
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_11);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_12);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
    f32 fmv_18 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_18 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                  static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))));
    } else {
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_14 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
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
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
        fmv_18 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                      static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_10 * fval_10))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                    0.5f)));
    }
    if (!(!(static_cast<f64>(fmv_18) < static_cast<f64>(1.1920929e-07f)))) {
        f32 gfval_19 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_20 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_19);
        f32 gfval_21 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_20);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_21);
    }
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(arg_p1, 0x0, val_22);
    u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(arg_p1, 0x4, val_23);
    detail::writeField<u32>(arg_p1, 0x8, val_24);
}
BOTW_EXPORT(0x022277f8, &action_helper_022277f8);

void action_helper_02372cc8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    if (!(val_1 != 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02c1960cu, arg_p0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x3a0);
        u32 res_5 = botw::abi::call<u32>(0x034bcbbcu, val_4);
        if (!(res_5 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10092618u);
            u32 res_6 = botw::abi::call<u32>(0x034a9a10u, res_5);
            u32 gval_7 = detail::readGlobal<u32>(0x1048659cu);
            if (!(gval_7 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x1048659cu), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10487208u), 0x0, 0x100925d4u);
            }
            u32 mval_11 = 0u;
            if (res_6 == 0x0u) {
                mval_11 = 0x0u;
            } else {
                u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_6), 0xc, 0x14, 0x10487208u);
                u32 mval_9 = 0u;
                if (res_8 != 0x0u) {
                    mval_9 = res_6;
                } else {
                    mval_9 = 0x0u;
                }
                mval_11 = mval_9;
            }
            detail::writeField<u32>(arg_p0, 0x28, mval_11);
            if (!(mval_11 == 0x0u)) {
                u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_13 = botw::abi::call<u32>(0x02c199c0u, val_12);
                u32 val_14 = detail::readField<u32>(arg_p0, 0x10);
                u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
                u32 val_16 = detail::readField<u32>(arg_p0, 0x14);
                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffffffu);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_17);
                botw::abi::call<void>(0x02c14f90u, res_13, 0x10u, 0xcu, val_15, 0x64u, 0x0u, 0x1eu,
                                      0xffffffffu, 0.0f);
                u32 val_19 = detail::readField<u32>(arg_p0, 0x28);
                u32 res_20 = botw::abi::call<u32>(0x03487148u, val_19);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, res_20);
                botw::abi::call<void>(0x03487360u, val_19,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
            }
        }
    }
}
BOTW_EXPORT(0x02372cc8, &action_helper_02372cc8);

void action_helper_02430380(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 gval_3 = detail::readGlobal<u32>(0x10485ce0u);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_3 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100b3bf0u);
        }
        if (!(val_4 == 0x0u)) {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0xc, 0x10485ce4u);
            if (!(res_5 == 0x0u)) {
                if (!(val_4 == 0x0u)) {
                    u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x100b3c2cu);
                    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x330);
                    u32 res_8 = botw::abi::call<u32>(0x03985f28u, val_7,
                                                     detail::addOffset(stack_buf.ptr(), 0xc));
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, res_8);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, res_8);
                    u32 gval_9 = detail::readGlobal<u32>(0x10549de8u);
                    u32 gval_10 = detail::readGlobal<u32>(0x10549decu);
                    u32 gval_11 = detail::readGlobal<u32>(0x10549df0u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, gval_10);
                    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, gval_9);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_11);
                    u32 res_13 = botw::abi::call<u32>(0x037966a8u, val_12);
                    if (!(res_13 == 0x0u)) {
                        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_4), 0x550);
                        if (val_14 == 0x0u) {
                            botw::abi::call<void>(0x03c6fe5cu, (val_4 + 0x1f8u),
                                                  detail::addOffset(stack_buf.ptr(), 0x24));
                            botw::abi::call<void>(0x0344b07cu, res_13,
                                                  detail::addOffset(stack_buf.ptr(), 0x24));
                        } else {
                            botw::abi::call<void>(0x02b0cd28u, val_14,
                                                  detail::addOffset(stack_buf.ptr(), 0x24),
                                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                                  detail::addOffset(stack_buf.ptr(), 0x18));
                            botw::abi::call<void>(0x0344b07cu, res_13,
                                                  detail::addOffset(stack_buf.ptr(), 0x24));
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02430380, &action_helper_02430380);

f32 action_helper_02461294(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0xe0u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xfu);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x34), 0x0u,
                          detail::addOffset(stack_buf.ptr(), 0x20));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_7 - 10.0f));
    botw::abi::call<void>(0x034c9dbcu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x034c9dd8u, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x6u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x24));
    u32 res_13 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x34));
    if (res_13 == 0x0u) {
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34), 0x2u);
        return static_cast<f32>(fval_14 - 1.0f);
    } else {
        botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x34),
                              detail::addOffset(stack_buf.ptr(), 0x28));
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34), 0x2u);
        return fval_16;
    }
}
BOTW_EXPORT(0x02461294, &action_helper_02461294);

void action_helper_021eb800(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 == 0x0u) {
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
        u32 res_3 = botw::abi::call<u32>(0x02953354u, val_1, 0x29u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
        if (res_3 == 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x3716640u);
            u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_2, 0x29u, 0x0u, 0x0u, 0x0u,
                                             detail::addOffset(stack_buf.ptr(), 0x18), 0x1u);
            if (res_4 == 0x0u) {
                u8 flag_5 = detail::readField<u8>(arg_p0, 0xb);
                detail::writeField<u8>(arg_p0, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_5) | 0x4u)));
                botw::abi::call<void>(0x021eb7c4u, arg_p0);
                return;
            } else {
                botw::abi::call<void>(0x0379241cu, detail::addOffset(arg_p0, 0x34), -1.0f);
                botw::abi::call<void>(0x021eb79cu, arg_p0);
                return;
            }
        } else {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x1c);
            u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            if (!(static_cast<u32>(flag_8) != 0x0u)) {
                u8 flag_10 = detail::readField<u8>(arg_p0, 0xb);
                detail::writeField<u8>(arg_p0, 0xb,
                                       static_cast<u8>((static_cast<u32>(flag_10) & 0xfffffffbu)));
            }
            detail::writeField<f32>(arg_p0, 0x34, fval_9);
            botw::abi::call<void>(0x021eb628u, arg_p0, 0x0u);
            return;
        }
    }
}
BOTW_EXPORT(0x021eb800, &action_helper_021eb800);

void action_helper_0207c1a0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0xf0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x30);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        f32 fmv_7 = 0.0f;
        if (static_cast<f64>(fval_4) > static_cast<f64>(0.0f)) {
            fmv_7 = fval_4;
        } else {
            u32 val_5 = detail::readField<u32>(arg_p0, 0x1c);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
            fmv_7 = fval_6;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xfu);
        botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x34), 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x14));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x3c);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fmv_7);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_9), 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_12 + fval_10));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_13 + fval_11));
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_9), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x8u);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_14);
        botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                              detail::addOffset(stack_buf.ptr(), 0x18));
        botw::abi::call<void>(0x034c9e7cu, detail::addOffset(stack_buf.ptr(), 0x34),
                              detail::addOffset(stack_buf.ptr(), 0x1c), 0x10549de8u);
        u32 res_16 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x34));
        if (!(res_16 == 0x0u)) {
            botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x34),
                                  detail::addOffset(stack_buf.ptr(), 0x28));
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            u32 val_19 = detail::readField<u32>(arg_p0, 0x3c);
            detail::writeField<f32>(detail::globalPtr(val_19), 0x4,
                                    static_cast<f32>(fval_18 + fmv_7));
        }
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34), 0x2u);
    }
}
BOTW_EXPORT(0x0207c1a0, &action_helper_0207c1a0);

void action_helper_02268720(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu, arg_p0);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::vcallWithThis<void>(arg_p0, 0x34, 0x1c, detail::addOffset(arg_p0, 0x30));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x30);
    u32 res_7 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, val_6);
    if (!(res_7 == 0x0u)) {
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02c19d74u, res_7, val_8, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x20)));
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x40u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u8 gflag_12 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_11), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_12)));
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x1006693cu);
        botw::abi::call<void>(0x0294ccf8u, detail::addOffset(stack_buf.ptr(), 0x14), arg_u1);
        u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_15 = botw::abi::call<u32>(0x02c199c0u, val_14);
        u32 res_16 = botw::abi::call<u32>(0x02c1aa44u, detail::addOffset(stack_buf.ptr(), 0x14));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffffffu);
        botw::abi::call<void>(0x02c14f90u, res_15, 0x2000u, 0x0u, 0x0u, 0x0u, 0x0u, 0x1u, res_16,
                              0.0f);
    }
}
BOTW_EXPORT(0x02268720, &action_helper_02268720);

void action_helper_024185fc(void* arg_p0, f32 arg_f0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    if (static_cast<f64>(arg_f0) > static_cast<f64>(0.00100000005f)) {
        if (!(static_cast<f64>(arg_f0) < static_cast<f64>(0.00100000005f))) {
            u8 flag_2 = detail::readField<u8>(arg_p0, 0x80);
            detail::writeField<f32>(arg_p0, 0x64, 6.0f);
            detail::writeField<f32>(arg_p0, 0x6c, -1.0f);
            detail::writeField<f32>(arg_p0, 0x68, 6.0f);
            if (!(static_cast<u32>(flag_2) == 0x0u)) {
                botw::abi::call<void>(0x0339a0c4u, val_1);
                detail::writeField<u8>(arg_p0, 0x80, static_cast<u8>(0x0u));
                botw::abi::call<void>(0x0359baa8u, val_1);
                botw::abi::call<void>(0x0241857cu, arg_p0);
            }
        }
        return;
    } else {
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x64);
        if (!(static_cast<f64>(fval_5) > static_cast<f64>(1.1920929e-07f))) {
        } else {
            botw::abi::call<void>(0x03125264u, detail::addOffset(arg_p0, 0x60));
        }
        u8 flag_8 = detail::readField<u8>(arg_p0, 0x80);
        if (static_cast<u32>(flag_8) != 0x0u) {
            return;
        } else {
            f32 fval_9 = detail::readField<f32>(arg_p0, 0x64);
            if (static_cast<f64>(fval_9) > static_cast<f64>(1.1920929e-07f)) {
                return;
            } else {
                botw::abi::call<void>(0x0339a080u, val_1);
                detail::writeField<u8>(arg_p0, 0x80, static_cast<u8>(0x1u));
                botw::abi::call<void>(0x0359baa8u, val_1);
                botw::abi::call<void>(0x024184fcu, arg_p0);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x024185fc, &action_helper_024185fc);

void action_helper_0228f250(void* arg_p0, void* arg_p1, u32 arg_u2, f32 arg_f0, f32 arg_f1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x03713060u, val_2, 0x9u);
    f32 fmv_3 = 0.0f;
    if (arg_u2 != 0x0u) {
        fmv_3 = arg_f0;
    } else {
        fmv_3 = static_cast<f32>(
            arg_f0 *
            static_cast<f32>(((static_cast<f64>(static_cast<f32>(1.0f - std::fabs(arg_f1)))) >= 0.0
                                  ? (static_cast<f64>(static_cast<f32>(1.0f - std::fabs(arg_f1))))
                                  : (static_cast<f64>(0.0f)))));
    }
    detail::writeField<f32>(arg_p1, 0x1cc, (-(arg_f0)));
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x220);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x28c);
    if (!(static_cast<f64>(fval_4) < static_cast<f64>(0.0f))) {
        if (!(static_cast<f64>(fval_4) > static_cast<f64>(0.0f))) {
            detail::writeField<f32>(arg_p0, 0x220, fmv_3);
            detail::writeField<u32>(arg_p0, 0x28c, (val_5 & 0x3fffffffu));
        } else {
            detail::writeField<f32>(arg_p0, 0x220, fmv_3);
            detail::writeField<u32>(arg_p0, 0x28c, ((val_5 & 0xbfffffffu) | 0x80000000u));
        }
    } else {
        detail::writeField<f32>(arg_p0, 0x220, fmv_3);
        detail::writeField<u32>(arg_p0, 0x28c, ((val_5 | 0x40000000u) & 0x7fffffffu));
    }
}
BOTW_EXPORT(0x0228f250, &action_helper_0228f250);

void action_helper_022ecfa8(void* arg_p0, f32 arg_f0, f32 arg_f1) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1007aec0u);
    }
    f32 fmv_12 = 0.0f;
    if (val_2 == 0x0u) {
        fmv_12 = 1.0f;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        f32 fmv_11 = 0.0f;
        if (res_3 == 0x0u) {
            fmv_11 = 1.0f;
        } else {
            f32 fmv_10 = 0.0f;
            if (val_2 == 0x0u) {
                fmv_10 = 1.0f;
            } else {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xc28);
                f32 fmv_9 = 0.0f;
                if (val_4 == 0x0u) {
                    fmv_9 = 1.0f;
                } else {
                    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
                    f32 fmv_8 = 0.0f;
                    if (val_5 == 0x0u) {
                        fmv_8 = static_cast<f32>(1.0f + 0.0f);
                    } else {
                        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x1c);
                        fmv_8 = static_cast<f32>(1.0f + fval_6);
                    }
                    fmv_9 = fmv_8;
                }
                fmv_10 = fmv_9;
            }
            fmv_11 = fmv_10;
        }
        fmv_12 = fmv_11;
    }
    botw::abi::call<void>(0x022bbfa4u, arg_p0, static_cast<f32>(arg_f0 * fmv_12),
                          static_cast<f32>(arg_f1 * fmv_12));
}
BOTW_EXPORT(0x022ecfa8, &action_helper_022ecfa8);

u32 action_helper_0242106c(void* arg_p0, u32 arg_u1) {
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100b09a0u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            if (detail::addOffset(arg_p0, 0x20) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x20), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x20), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                if ((res_3 + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x0u);
            }
        }
        if (detail::addOffset(arg_p0, 0x2c) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x2c), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x2c), 0x8, -1.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x2c), 0x4, 0.0f);
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_5 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x8, -1.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
            }
        }
        if (detail::addOffset(arg_p0, 0x38) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x38), 0x4, 0x0u);
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x38), 0x8, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x38), 0xa, static_cast<u8>(0x1u));
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x38), 0x9, static_cast<u8>(0x1u));
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x38), 0x0, 0x1u);
        } else {
            u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_6 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x0u);
                detail::writeField<u8>(detail::globalPtr(res_6), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u8>(detail::globalPtr(res_6), 0xa, static_cast<u8>(0x1u));
                detail::writeField<u8>(detail::globalPtr(res_6), 0x9, static_cast<u8>(0x1u));
                detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x1u);
            }
        }
        detail::writeField<u32>(arg_p0, 0x44, 0x0u);
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x48u);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x100b09a0u);
            if ((res_7 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x0, 0x0u);
                if (((res_7 + 0x10u) + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0x10u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0x10u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_9 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x18, 0x0u);
            } else {
                u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
                if (!(res_10 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x0u);
                    if ((res_10 + 0x10u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_11 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x10263a00u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x18, 0x0u);
                }
            }
            if ((res_7 + 0x2cu) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_7 + 0x2cu)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_7 + 0x2cu)), 0x8, -1.0f);
                detail::writeField<f32>(detail::globalPtr((res_7 + 0x2cu)), 0x4, 0.0f);
            } else {
                u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_12 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x8, -1.0f);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x4, 0.0f);
                }
            }
            if ((res_7 + 0x38u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x38u)), 0x4, 0x0u);
                detail::writeField<u8>(detail::globalPtr((res_7 + 0x38u)), 0x8,
                                       static_cast<u8>(0x0u));
                detail::writeField<u8>(detail::globalPtr((res_7 + 0x38u)), 0xa,
                                       static_cast<u8>(0x1u));
                detail::writeField<u8>(detail::globalPtr((res_7 + 0x38u)), 0x9,
                                       static_cast<u8>(0x1u));
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x38u)), 0x0, 0x1u);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x0u);
                    detail::writeField<u8>(detail::globalPtr(res_13), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u8>(detail::globalPtr(res_13), 0xa, static_cast<u8>(0x1u));
                    detail::writeField<u8>(detail::globalPtr(res_13), 0x9, static_cast<u8>(0x1u));
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x1u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_7), 0x44, 0x0u);
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x0242106c, &action_helper_0242106c);

f32 action_helper_0245a9a0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0xe0u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xfu);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x34), 0x0u,
                          detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_6);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_9);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_7 - 10.0f));
    botw::abi::call<void>(0x034c9dbcu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x034c9dd8u, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x1c));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x6u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x18));
    u32 res_13 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x34));
    if (res_13 == 0x0u) {
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34), 0x2u);
        return 0.0f;
    } else {
        botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x34),
                              detail::addOffset(stack_buf.ptr(), 0x28));
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34), 0x2u);
        return fval_15;
    }
}
BOTW_EXPORT(0x0245a9a0, &action_helper_0245a9a0);

void action_helper_02b9f428(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36b8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x9cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36bcu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36c4u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36dcu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36ecu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xacu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36ccu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xb0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36b0u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xb4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b36d4u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xb8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02b9f428, &action_helper_02b9f428);

void action_helper_02bf9560(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf08u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x8cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf0cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x90u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf10u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x94u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf20u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x98u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf30u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x9cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf40u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf00u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bcf18u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02bf9560, &action_helper_02bf9560);

void action_helper_02bfa814(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd130u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x90u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd15cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x94u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd12cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x98u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd140u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x9cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd14cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd170u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd138u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bd124u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xacu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02bfa814, &action_helper_02bfa814);

u32 action_helper_020e4914(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 mval_18 = 0u;
    if (val_1 == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        u32 res_3 =
            botw::abi::call<u32>(0x020e4888u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        mval_18 = res_3;
    } else {
        u32 val_4 = detail::readField<u32>(arg_p1, 0x0);
        u32 res_5 = botw::abi::call<u32>(0x0378d87cu, val_4);
        (void)detail::readField<u8>(arg_p1, 0x8);
        u32 val_7 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_8 = detail::readField<u32>(arg_p1, 0x4);
        u32 res_9 = botw::abi::call<u32>(0x0378d8dcu, val_7, val_8);
        if (!(res_9 == 0x0u)) {
            u32 gval_10 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_10 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x1001cb60u);
            }
            u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_9), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_12 = 0u;
            if (res_11 != 0x0u) {
                mval_12 = res_9;
            } else {
                mval_12 = 0x0u;
            }
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_12);
        }
        u32 mval_17 = 0u;
        if (res_5 == 0x0u) {
            u32 res_14 =
                botw::abi::call<u32>(0x020e4888u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            mval_17 = res_14;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_5);
            u32 res_16 =
                botw::abi::call<u32>(0x020e4888u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            mval_17 = res_16;
        }
        mval_18 = mval_17;
    }
    return mval_18;
}
BOTW_EXPORT(0x020e4914, &action_helper_020e4914);

u32 action_helper_0210f404(void* arg_p0, u32 arg_u1) {
    u32 mval_16 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10024074u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
            }
        }
        botw::abi::call<void>(0x0379393cu, detail::addOffset(arg_p0, 0x30));
        if (detail::addOffset(arg_p0, 0x54) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x54), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x54), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x54), 0x8, 0.0f);
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_4 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_4), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_4), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_4), 0x8, 0.0f);
            }
        }
        if (detail::addOffset(arg_p0, 0x60) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x60), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x60), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x60), 0x8, 0.0f);
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_5 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x8, 0.0f);
            }
        }
        if (!(detail::addOffset(arg_p0, 0x6c) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x90));
        botw::abi::call<void>(0x02b614e0u, detail::addOffset(arg_p0, 0x9c));
        mval_16 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0xa4u);
        if (!(res_8 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_8, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_8), 0xc, 0x10024074u);
            if ((res_8 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0xc, 0x0u);
            } else {
                u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_10 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x0u);
                }
            }
            botw::abi::call<void>(0x0379393cu, (res_8 + 0x30u));
            if ((res_8 + 0x54u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x54u)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x54u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x54u)), 0x8, 0.0f);
            } else {
                u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_12 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x8, 0.0f);
                }
            }
            if ((res_8 + 0x60u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x60u)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x60u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x60u)), 0x8, 0.0f);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x8, 0.0f);
                }
            }
            if (!((res_8 + 0x6cu) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            botw::abi::call<void>(0x03793f2cu, (res_8 + 0x90u));
            botw::abi::call<void>(0x02b614e0u, (res_8 + 0x9cu));
        }
        mval_16 = res_8;
    }
    return mval_16;
}
BOTW_EXPORT(0x0210f404, &action_helper_0210f404);

u32 action_helper_021da4f4(void* arg_p0, u32 arg_u1) {
    u32 mval_16 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10048bf0u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
            }
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x30));
        if (detail::addOffset(arg_p0, 0x3c) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x3c), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x3c), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x3c), 0x8, 0.0f);
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_4 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_4), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_4), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_4), 0x8, 0.0f);
            }
        }
        if (detail::addOffset(arg_p0, 0x48) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x48), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x48), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x48), 0x8, 0.0f);
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_5 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x8, 0.0f);
            }
        }
        if (!(detail::addOffset(arg_p0, 0x54) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x78));
        botw::abi::call<void>(0x02b614e0u, detail::addOffset(arg_p0, 0x84));
        mval_16 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
        if (!(res_8 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_8, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_8), 0xc, 0x10048bf0u);
            if ((res_8 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_8 + 0x10u)), 0xc, 0x0u);
            } else {
                u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_10 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x0u);
                }
            }
            botw::abi::call<void>(0x03793f2cu, (res_8 + 0x30u));
            if ((res_8 + 0x3cu) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x3cu)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x3cu)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x3cu)), 0x8, 0.0f);
            } else {
                u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_12 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x8, 0.0f);
                }
            }
            if ((res_8 + 0x48u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x48u)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x48u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_8 + 0x48u)), 0x8, 0.0f);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x8, 0.0f);
                }
            }
            if (!((res_8 + 0x54u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            botw::abi::call<void>(0x03793f2cu, (res_8 + 0x78u));
            botw::abi::call<void>(0x02b614e0u, (res_8 + 0x84u));
        }
        mval_16 = res_8;
    }
    return mval_16;
}
BOTW_EXPORT(0x021da4f4, &action_helper_021da4f4);

u32 action_helper_021fe204(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    u32 mval_22 = 0u;
    if (val_2 == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_5 =
            botw::abi::call<u32>(0x02020f6cu, detail::addOffset(stack_buf.ptr(), 0x8), val_4);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        mval_22 = res_5;
    } else {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        u32 res_7 = botw::abi::call<u32>(0x0378d87cu, val_6);
        (void)detail::readField<u8>(detail::globalPtr(val_1), 0x8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
        u32 res_11 = botw::abi::call<u32>(0x0378d8dcu, val_9, val_10);
        if (!(res_11 == 0x0u)) {
            u32 gval_12 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_12 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10050f7cu);
            }
            u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(res_11), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_14 = 0u;
            if (res_13 != 0x0u) {
                mval_14 = res_11;
            } else {
                mval_14 = 0x0u;
            }
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_14);
        }
        u32 mval_21 = 0u;
        if (res_7 == 0x0u) {
            u32 val_16 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_17 =
                botw::abi::call<u32>(0x02020f6cu, detail::addOffset(stack_buf.ptr(), 0x8), val_16);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            mval_21 = res_17;
        } else {
            botw::abi::call<void>(0x030bb69cu, res_7);
            u32 val_19 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_20 =
                botw::abi::call<u32>(0x02020f6cu, detail::addOffset(stack_buf.ptr(), 0x8), val_19);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            mval_21 = res_20;
        }
        mval_22 = mval_21;
    }
    return mval_22;
}
BOTW_EXPORT(0x021fe204, &action_helper_021fe204);

void action_helper_0236b578(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x54, 0x1c, detail::addOffset(arg_p0, 0x50));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x50);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_4, 0x0u, 0x0u, 0x0u, -1.0f);
    }
    u32 val_6 = detail::readField<u32>(arg_p0, 0x34);
    u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
    if (!(static_cast<u32>(flag_7) == 0x0u)) {
        botw::abi::call<void>(0x03794854u, arg_p0);
    }
    u32 res_9 = detail::vcallAt<u32>(arg_p0, 0xc, 0x144);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (res_9 ^ 0x80000000u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    f64 dval_10 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(arg_p0, 0x60, static_cast<f32>((dval_10 - 4503601774854144.0)));
    if (!(static_cast<f64>(static_cast<f32>((dval_10 - 4503601774854144.0))) <
          static_cast<f64>(0.0f))) {
        detail::writeField<u32>(arg_p0, 0x8c, 0x1u);
        return;
    } else {
        u32 val_11 = detail::readField<u32>(arg_p0, 0x34);
        u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_11), 0x0);
        if (static_cast<u32>(flag_12) == 0x0u) {
            botw::abi::call<void>(0x030ea2ccu, arg_p0);
            return;
        } else {
            u32 res_13 = botw::abi::call<u32>(0x03794838u, arg_p0);
            if (res_13 == 0x0u) {
                detail::writeField<u32>(arg_p0, 0x8c, 0x1u);
                return;
            } else {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0236b578, &action_helper_0236b578);

u32 action_helper_02371630(void* arg_p0, void* arg_p1) {
    (void)arg_p0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 mval_18 = 0u;
    if (val_1 == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x030e7854u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        mval_18 = (((0u - res_3) & ~res_3) >> 31u);
    } else {
        u32 val_4 = detail::readField<u32>(arg_p1, 0x0);
        u32 res_5 = botw::abi::call<u32>(0x0378d87cu, val_4);
        (void)detail::readField<u8>(arg_p1, 0x8);
        u32 val_7 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_8 = detail::readField<u32>(arg_p1, 0x4);
        u32 res_9 = botw::abi::call<u32>(0x0378d8dcu, val_7, val_8);
        if (!(res_9 == 0x0u)) {
            u32 gval_10 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_10 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10092144u);
            }
            u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_9), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_12 = 0u;
            if (res_11 != 0x0u) {
                mval_12 = res_9;
            } else {
                mval_12 = 0x0u;
            }
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_12);
        }
        u32 mval_17 = 0u;
        if (res_5 == 0x0u) {
            u32 res_14 = botw::abi::call<u32>(0x030e7854u, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            mval_17 = (((0u - res_14) & ~res_14) >> 31u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_5);
            u32 res_16 = botw::abi::call<u32>(0x030e7854u, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            mval_17 = (((0u - res_16) & ~res_16) >> 31u);
        }
        mval_18 = mval_17;
    }
    return mval_18;
}
BOTW_EXPORT(0x02371630, &action_helper_02371630);

void action_helper_0241304c(void* arg_p0, void* arg_p1) {
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100adb24u);
    }
    if (val_2 == 0x0u) {
        return;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (res_3 == 0x0u) {
            return;
        } else {
            if (val_2 == 0x0u) {
                return;
            } else {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4fc);
                u32 gval_5 = detail::readGlobal<u32>(0x1048651cu);
                if (!(gval_5 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x1048651cu), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10486520u), 0x0, 0x100adb34u);
                }
                if (res_4 == 0x0u) {
                    return;
                } else {
                    u32 res_6 =
                        detail::vcallAt<u32>(detail::globalPtr(res_4), 0xc, 0xc, 0x10486520u);
                    if (res_6 == 0x0u) {
                        return;
                    } else {
                        if (res_4 == 0x0u) {
                            return;
                        } else {
                            u8 flag_7 = detail::readField<u8>(detail::globalPtr(res_4), 0xd8);
                            if (arg_p1 == nullptr) {
                                detail::writeField<u8>(
                                    detail::globalPtr(res_4), 0xd8,
                                    static_cast<u8>((static_cast<u32>(flag_7) & 0xfffffffeu)));
                                return;
                            } else {
                                detail::writeField<u8>(
                                    detail::globalPtr(res_4), 0xd8,
                                    static_cast<u8>((static_cast<u32>(flag_7) | 0x1u)));
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0241304c, &action_helper_0241304c);

void action_helper_02c839e8(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    if (val_1 == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        u32 res_3 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x03c6fe5cu, res_3, arg_p1);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    } else {
        u32 val_5 = detail::readField<u32>(arg_p0, 0x18);
        u32 res_6 = botw::abi::call<u32>(0x0378d87cu, val_5);
        (void)detail::readField<u8>(arg_p0, 0x20);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x18);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x1c);
        u32 res_10 = botw::abi::call<u32>(0x0378d8dcu, val_8, val_9);
        if (!(res_10 == 0x0u)) {
            u32 gval_11 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_11 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101cd32cu);
            }
            u32 res_12 = detail::vcallAt<u32>(detail::globalPtr(res_10), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_13 = 0u;
            if (res_12 != 0x0u) {
                mval_13 = res_10;
            } else {
                mval_13 = 0x0u;
            }
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_13);
        }
        if (res_6 == 0x0u) {
            u32 res_15 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03c6fe5cu, res_15, arg_p1);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_6);
            u32 res_18 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03c6fe5cu, res_18, arg_p1);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        }
    }
}
BOTW_EXPORT(0x02c839e8, &action_helper_02c839e8);

void action_helper_021db368(void* arg_p0, void* arg_p1, void* arg_p2) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_4);
    detail::vcallAt<void>(arg_p0, 0xc, 0x104, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_7 - fval_5));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_8 - fval_6));
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_10 - fval_4));
    f32 fmv_15 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                       static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                    static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_15 =
            static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                      static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                          static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))));
    } else {
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_12 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                     static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                     static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_14 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                     static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        0.5f))));
        fmv_15 = static_cast<f32>(
            static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                      static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                          static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                  static_cast<f64>(static_cast<f32>(fval_10 - fval_4)),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                      static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                    0.5f)));
    }
    if (!(arg_p1 == nullptr)) {
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(arg_p1, 0x0, val_17);
        detail::writeField<u32>(arg_p1, 0x8, val_18);
        detail::writeField<u32>(arg_p1, 0x4, val_16);
    }
    if (!(arg_p2 == nullptr)) {
        detail::writeField<f32>(arg_p2, 0x0, fmv_15);
    }
}
BOTW_EXPORT(0x021db368, &action_helper_021db368);

void action_helper_02b976f4(void* arg_p0) {
    detail::writeField<f32>(arg_p0, 0x58, 1.0f);
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
    } else {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x1e3);
        if (static_cast<u32>(flag_2) != 0x0u) {
            u8 flag_3 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77b);
            if (static_cast<u32>(flag_3) >= 0x4u) {
                u32 res_4 =
                    botw::abi::call<u32>(0x02b976dcu, detail::addOffset(arg_p0, 0x1e0), 0x1u);
                u32 mval_11 = 0u;
                (void)mval_11;
                if (res_4 != 0x0u) {
                    detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                    mval_11 = res_4;
                } else {
                    u32 res_5 =
                        botw::abi::call<u32>(0x02c0fbb4u, ((res_1 + 0x550u) + 0x760u), 0x20000u);
                    u32 mval_10 = 0u;
                    if (res_5 == 0x0u) {
                        u32 res_6 =
                            botw::abi::call<u32>(0x02c0f15cu, ((res_1 + 0x550u) + 0x76cu), 0x40u);
                        if (res_6 == 0x0u) {
                            f32 fval_7 = detail::readField<f32>(arg_p0, 0xe4);
                            detail::writeField<f32>(arg_p0, 0x58, fval_7);
                        } else {
                            f32 fval_8 = detail::readField<f32>(arg_p0, 0xec);
                            detail::writeField<f32>(arg_p0, 0x58, fval_8);
                        }
                        mval_10 = res_6;
                    } else {
                        f32 fval_9 = detail::readField<f32>(arg_p0, 0xe8);
                        detail::writeField<f32>(arg_p0, 0x58, fval_9);
                        mval_10 = res_5;
                    }
                    mval_11 = mval_10;
                }
            } else {
                u32 res_12 = botw::abi::call<u32>(0x02c03790u, detail::addOffset(arg_p0, 0x10));
                if (!(res_12 == 0x0u)) {
                    f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_12), 0x2c);
                    detail::writeField<f32>(arg_p0, 0x58, fval_13);
                }
            }
        } else {
            u32 res_15 = botw::abi::call<u32>(0x02c10cd8u, ((res_1 + 0x550u) + 0x773u), 0x1u);
            if (res_15 == 0x0u) {
                u8 flag_16 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77b);
                u32 mval_27 = 0u;
                (void)mval_27;
                if (static_cast<u32>(flag_16) >= 0x4u) {
                    u32 res_17 =
                        botw::abi::call<u32>(0x02b976dcu, detail::addOffset(arg_p0, 0x1e0), 0x1u);
                    u32 mval_24 = 0u;
                    if (res_17 != 0x0u) {
                        detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                        mval_24 = res_17;
                    } else {
                        u32 res_18 = botw::abi::call<u32>(0x02c0fbb4u, ((res_1 + 0x550u) + 0x760u),
                                                          0x20000u);
                        u32 mval_23 = 0u;
                        if (res_18 == 0x0u) {
                            u32 res_19 = botw::abi::call<u32>(0x02c0f15cu,
                                                              ((res_1 + 0x550u) + 0x76cu), 0x40u);
                            if (res_19 == 0x0u) {
                                f32 fval_20 = detail::readField<f32>(arg_p0, 0xe4);
                                detail::writeField<f32>(arg_p0, 0x58, fval_20);
                            } else {
                                f32 fval_21 = detail::readField<f32>(arg_p0, 0xec);
                                detail::writeField<f32>(arg_p0, 0x58, fval_21);
                            }
                            mval_23 = res_19;
                        } else {
                            f32 fval_22 = detail::readField<f32>(arg_p0, 0xe8);
                            detail::writeField<f32>(arg_p0, 0x58, fval_22);
                            mval_23 = res_18;
                        }
                        mval_24 = mval_23;
                    }
                    mval_27 = mval_24;
                } else {
                    u32 res_25 = botw::abi::call<u32>(0x02c03790u, detail::addOffset(arg_p0, 0x10));
                    if (!(res_25 == 0x0u)) {
                        f32 fval_26 = detail::readField<f32>(detail::globalPtr(res_25), 0x2c);
                        detail::writeField<f32>(arg_p0, 0x58, fval_26);
                    }
                    mval_27 = res_25;
                }
            } else {
                u32 res_28 = botw::abi::call<u32>(0x02c10888u, (res_1 + 0x550u));
                u32 mval_42 = 0u;
                (void)mval_42;
                if (res_28 == 0x0u) {
                    u8 flag_29 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77b);
                    u32 mval_40 = 0u;
                    if (static_cast<u32>(flag_29) >= 0x4u) {
                        u32 res_30 = botw::abi::call<u32>(0x02b976dcu,
                                                          detail::addOffset(arg_p0, 0x1e0), 0x1u);
                        u32 mval_37 = 0u;
                        if (res_30 != 0x0u) {
                            detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                            mval_37 = res_30;
                        } else {
                            u32 res_31 = botw::abi::call<u32>(
                                0x02c0fbb4u, ((res_1 + 0x550u) + 0x760u), 0x20000u);
                            u32 mval_36 = 0u;
                            if (res_31 == 0x0u) {
                                u32 res_32 = botw::abi::call<u32>(
                                    0x02c0f15cu, ((res_1 + 0x550u) + 0x76cu), 0x40u);
                                if (res_32 == 0x0u) {
                                    f32 fval_33 = detail::readField<f32>(arg_p0, 0xe4);
                                    detail::writeField<f32>(arg_p0, 0x58, fval_33);
                                } else {
                                    f32 fval_34 = detail::readField<f32>(arg_p0, 0xec);
                                    detail::writeField<f32>(arg_p0, 0x58, fval_34);
                                }
                                mval_36 = res_32;
                            } else {
                                f32 fval_35 = detail::readField<f32>(arg_p0, 0xe8);
                                detail::writeField<f32>(arg_p0, 0x58, fval_35);
                                mval_36 = res_31;
                            }
                            mval_37 = mval_36;
                        }
                        mval_40 = mval_37;
                    } else {
                        u32 res_38 =
                            botw::abi::call<u32>(0x02c03790u, detail::addOffset(arg_p0, 0x10));
                        if (!(res_38 == 0x0u)) {
                            f32 fval_39 = detail::readField<f32>(detail::globalPtr(res_38), 0x2c);
                            detail::writeField<f32>(arg_p0, 0x58, fval_39);
                        }
                        mval_40 = res_38;
                    }
                    mval_42 = mval_40;
                } else {
                    f32 fval_41 =
                        detail::readField<f32>(detail::globalPtr((res_1 + 0x550u)), 0x748);
                    detail::writeField<f32>(arg_p0, 0x58, fval_41);
                    mval_42 = res_28;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02b976f4, &action_helper_02b976f4);

void action_helper_020bc3fc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x20);
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x24);
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_3)));
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_4)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_5)));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_6);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_10);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                 static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_12 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_8 * fval_8))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_13 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_8 * fval_8))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_14 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_8 * fval_8))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            0.5f))));
        }
        f32 fres_15 = botw::abi::call<f32>(0x0348cd20u, val_2);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_19 = detail::readField<u32>(arg_p0, 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_17 * fres_15));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_18 * fres_15));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_16 * fres_15));
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                static_cast<f32>(static_cast<f32>(fval_17 * fres_15) * fval_20));
        detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                static_cast<f32>(static_cast<f32>(fval_18 * fres_15) * fval_20));
        detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                static_cast<f32>(static_cast<f32>(fval_16 * fres_15) * fval_20));
        botw::abi::call<void>(0x0348ca28u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x020bc3fc, &action_helper_020bc3fc);

void action_helper_020fae10(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xbc);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    botw::abi::call<void>(0x0294d048u, val_3, val_2, 0x2u, 0x0u, 0x0u, 0x1u, 0x1u, 0x0u, 1.0f,
                          1.0f);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_6 = detail::readField<f32>(arg_p0, 0xb8);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x200);
    detail::writeField<f32>(arg_p0, 0xac, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x210);
    detail::writeField<f32>(arg_p0, 0xb0, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x220);
    u32 val_10 = detail::readField<u32>(arg_p0, 0xc0);
    detail::writeField<f32>(arg_p0, 0xb4, fval_9);
    f32 fmv_12 = 0.0f;
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>((-(fval_6)))) {
        fmv_12 = fval_6;
    } else {
        f32 fmv_11 = 0.0f;
        if (static_cast<f64>((-(fval_6))) > static_cast<f64>(1.1920929e-07f)) {
            fmv_11 = fval_6;
        } else {
            detail::writeField<f32>(arg_p0, 0xb8, 1.0f);
            fmv_11 = 1.0f;
        }
        fmv_12 = fmv_11;
    }
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    detail::writeField<f32>(arg_p0, 0x88, static_cast<f32>(fval_13 / fmv_12));
    detail::writeField<f32>(arg_p0, 0x8c, static_cast<f32>(fval_13 / fmv_12));
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x88));
    u32 val_15 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_16 = botw::abi::call<u32>(0x037966a8u, val_15);
    if (!(res_16 == 0x0u)) {
        f32 fval_17 = detail::readField<f32>(arg_p0, 0x88);
        botw::abi::call<void>(0x03448b44u, res_16, static_cast<f32>(fval_17 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_16, detail::addOffset(arg_p0, 0xac));
    }
}
BOTW_EXPORT(0x020fae10, &action_helper_020fae10);

void action_helper_021ef81c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x14, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x02e65ca0u, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0x330);
    if (!(val_6 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1004e1b8u);
        u32 res_7 =
            botw::abi::call<u32>(0x03985f28u, val_6, detail::addOffset(stack_buf.ptr(), 0x20));
        if (!(static_cast<u32>(static_cast<s32>(res_7) >> 16) == 0xffffffffu)) {
            if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_7))) == 0xffffffffu)) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(val_6), 0x1c);
                u32 mval_11 = 0u;
                if (static_cast<u32>(static_cast<s32>(res_7) >> 16) >= val_8) {
                    mval_11 = 0x0u;
                } else {
                    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x24);
                    u32 val_10 = detail::readGuest<u32>(
                        ((static_cast<u32>(static_cast<s32>(res_7) >> 16) << 2u) & 0xfffffffcu) +
                        val_9);
                    mval_11 = val_10;
                }
                u32 val_12 = detail::readField<u32>(detail::globalPtr(mval_11), 0x0);
                detail::vcallAt<void>(detail::globalPtr(val_12), 0x74, 0x74,
                                      detail::addOffset(stack_buf.ptr(), 0x28),
                                      static_cast<u32>(static_cast<s32>(static_cast<s16>(res_7))));
                f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x44);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_14);
                f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x54);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_15);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_16);
            }
        }
    }
    botw::abi::call<void>(0x02c0e218u, detail::addOffset(stack_buf.ptr(), 0x14), (val_2 + 0x1f8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14), 0x2u);
}
BOTW_EXPORT(0x021ef81c, &action_helper_021ef81c);

void action_helper_02256744(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x03c6fe08u, (val_2 + 0x1f8u), val_1,
                          detail::addOffset(stack_buf.ptr(), 0x28));
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x28);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    f32 fval_8 = detail::readField<f32>(arg_p0, 0x38);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x2c);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
    f32 fval_12 = detail::readField<f32>(arg_p0, 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_15 = detail::readField<f32>(arg_p0, 0x30);
    f32 fval_16 = detail::readField<f32>(arg_p0, 0x40);
    f32 fval_17 = detail::readField<f32>(arg_p0, 0x34);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    f32 fval_19 = detail::readField<f32>(arg_p0, 0x3c);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x14,
        static_cast<f32>(std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_11),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_5), static_cast<f64>(fval_10),
                                      static_cast<f64>(static_cast<f32>(fval_9 * fval_6))))))));
    f32 fval_20 = detail::readField<f32>(arg_p0, 0x48);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_18);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x18,
        static_cast<f32>(std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_11),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_17), static_cast<f64>(fval_10),
                                      static_cast<f64>(static_cast<f32>(fval_8 * fval_6))))))));
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x1c,
        static_cast<f32>(std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_11),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_16), static_cast<f64>(fval_10),
                                      static_cast<f64>(static_cast<f32>(fval_12 * fval_6))))))));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_13 - fval_21));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_14 - fval_22));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x10,
        static_cast<f32>(
            fval_23 - static_cast<f32>(
                          std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_11),
                                   static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_16), static_cast<f64>(fval_10),
                                       static_cast<f64>(static_cast<f32>(fval_12 * fval_6)))))))));
    u32 res_24 = botw::abi::call<u32>(0x0344a464u, arg_u1);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, res_24);
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, res_24);
    if (!(val_25 == 0x3u)) {
        u32 val_26 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_26), 0x260);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_27 + fval_28));
    }
    botw::abi::call<void>(0x02b738c8u, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02256744, &action_helper_02256744);

u32 action_helper_022c0478(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_18 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100747ecu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(arg_p0, 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        if (detail::addOffset(arg_p0, 0x38) != nullptr) {
        } else {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        if (detail::addOffset(arg_p0, 0x5c) != nullptr) {
            if (detail::addOffset(arg_p0, 0x5c) != nullptr) {
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x5c), 0x4, 0.0f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x5c), 0x0, 0.0f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x5c), 0x8, 0.0f);
            } else {
                u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_6 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_6), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_6), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_6), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_7 == 0x0u)) {
                if (res_7 != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x8, 0.0f);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_8), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_8), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_8), 0x8, 0.0f);
                    }
                }
            }
        }
        detail::writeField<f32>(arg_p0, 0x68, 0.0f);
        detail::writeField<u32>(arg_p0, 0x6c, 0xffffffffu);
        mval_18 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x70u);
        if (!(res_9 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_9, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x100747ecu);
            if ((res_9 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0xc, 0x0u);
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x0u);
                }
            }
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, (res_9 + 0x2cu),
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            if ((res_9 + 0x38u) != 0x0u) {
            } else {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            if ((res_9 + 0x5cu) != 0x0u) {
                if ((res_9 + 0x5cu) != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr((res_9 + 0x5cu)), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_9 + 0x5cu)), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_9 + 0x5cu)), 0x8, 0.0f);
                } else {
                    u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_15 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_15), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_15), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_15), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_16 == 0x0u)) {
                    if (res_16 != 0x0u) {
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x8, 0.0f);
                    } else {
                        u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!(res_17 == 0x0u)) {
                            detail::writeField<f32>(detail::globalPtr(res_17), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_17), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_17), 0x8, 0.0f);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_9), 0x68, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_9), 0x6c, 0xffffffffu);
        }
        mval_18 = res_9;
    }
    return mval_18;
}
BOTW_EXPORT(0x022c0478, &action_helper_022c0478);

u32 action_helper_0208965c(u32 arg_u0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xfu);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x1c), 0x0u,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x10));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x1u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x18));
    botw::abi::call<void>(0x034c9df4u, detail::addOffset(stack_buf.ptr(), 0x1c), arg_u1, arg_u2);
    detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x0u);
    u32 res_7 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x1c));
    if (res_7 == 0x0u) {
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x1c), 0x2u);
        return 0x0u;
    } else {
        if (!(arg_u3 == 0x0u)) {
            botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x1c), arg_u3);
        }
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x1c), 0x2u);
        return 0x1u;
    }
}
BOTW_EXPORT(0x0208965c, &action_helper_0208965c);

u32 action_helper_020e9664(void* arg_p0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xfc);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xfu);
    u32 res_2 = botw::abi::call<u32>(0x02b74860u, val_1, 0x0u);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x1c), res_2,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xau);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x10));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x2u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x9u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x18));
    botw::abi::call<void>(0x034c9df4u, detail::addOffset(stack_buf.ptr(), 0x1c), arg_u2, arg_u3);
    u32 res_9 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x1c));
    if (res_9 == 0x0u) {
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x1c), 0x2u);
        return 0x0u;
    } else {
        botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x1c), arg_u1);
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x1c), 0x2u);
        return 0x1u;
    }
}
BOTW_EXPORT(0x020e9664, &action_helper_020e9664);

u32 action_helper_021ffeb0(void* arg_p0, u32 arg_u1) {
    u32 mval_18 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1005177cu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
            if (detail::addOffset(arg_p0, 0x30) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0x4, 0x10263910u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x38) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x38), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x38), 0x4, 0x10263910u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x40) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x40), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x40), 0x4, 0x10263910u);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_4 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                }
            }
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x38u);
            if (!(res_5 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0x1c, 0x0u);
                if ((res_5 + 0x20u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x20u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x20u)), 0x4, 0x10263910u);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_6 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x10263910u);
                    }
                }
                if ((res_5 + 0x28u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x28u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x28u)), 0x4, 0x10263910u);
                } else {
                    u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_7 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x10263910u);
                    }
                }
                if ((res_5 + 0x30u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x30u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x30u)), 0x4, 0x10263910u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                    }
                }
            }
        }
        mval_18 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x48u);
        if (!(res_9 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_9, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x1005177cu);
            if ((res_9 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x1c, 0x0u);
                if (((res_9 + 0x10u) + 0x20u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_9 + 0x10u) + 0x20u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_9 + 0x10u) + 0x20u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_11 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x10263910u);
                    }
                }
                if (((res_9 + 0x10u) + 0x28u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_9 + 0x10u) + 0x28u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_9 + 0x10u) + 0x28u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_12 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x10263910u);
                    }
                }
                if (((res_9 + 0x10u) + 0x30u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_9 + 0x10u) + 0x30u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_9 + 0x10u) + 0x30u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_13 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                    }
                }
            } else {
                u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0x38u);
                if (!(res_14 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x1c, 0x0u);
                    if ((res_14 + 0x20u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x20u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x20u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_15 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_15), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_15), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_14 + 0x28u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x28u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x28u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_16 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_14 + 0x30u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_17 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_17), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_17), 0x4, 0x10263910u);
                        }
                    }
                }
            }
        }
        mval_18 = res_9;
    }
    return mval_18;
}
BOTW_EXPORT(0x021ffeb0, &action_helper_021ffeb0);

void action_helper_02366f60(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486b78u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486b78u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486b7cu), 0x0, 0x10090540u);
    }
    if (val_2 == 0x0u) {
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486b7cu);
        if (res_3 == 0x0u) {
        } else {
            if (val_2 == 0x0u) {
            } else {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xee4);
                u32 mval_8 = 0u;
                u32 mval_10 = 0u;
                if (val_4 == 0x0u) {
                    u32 gval_5 = detail::readGlobal<u32>(0x10486b34u);
                    if (!(gval_5 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10486b34u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10486b38u), 0x0, 0x10090530u);
                    }
                    mval_8 = val_4;
                    mval_10 = 0x0u;
                } else {
                    u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x4, 0x3c);
                    u32 gval_7 = detail::readGlobal<u32>(0x10486b34u);
                    if (!(gval_7 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10486b34u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10486b38u), 0x0, 0x10090530u);
                    }
                    mval_8 = res_6;
                    mval_10 = res_6;
                }
                u32 mval_12 = 0u;
                (void)mval_12;
                if (mval_10 == 0x0u) {
                    mval_12 = mval_8;
                } else {
                    u32 res_11 =
                        detail::vcallAt<u32>(detail::globalPtr(mval_10), 0x0, 0x14, 0x10486b38u);
                    if (!(res_11 == 0x0u)) {
                        if (!(mval_10 == 0x0u)) {
                            detail::writeField<u8>(detail::globalPtr(mval_10), 0x70,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    mval_12 = res_11;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02366f60, &action_helper_02366f60);

u32 action_helper_02beaf60(void* arg_p0) {
    u32 mval_26 = 0u;
    if (arg_p0 != nullptr) {
        u32 gval_1 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(arg_p0, 0x0, gval_1);
        u32 gval_2 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(arg_p0, 0x4, gval_2);
        u32 gval_3 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(arg_p0, 0x8, gval_3);
        u32 gval_4 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(arg_p0, 0xc, gval_4);
        u32 gval_5 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(arg_p0, 0x10, gval_5);
        u32 gval_6 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(arg_p0, 0x14, gval_6);
        u32 gval_7 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(arg_p0, 0x18, gval_7);
        u32 gval_8 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(arg_p0, 0x1c, gval_8);
        u32 gval_9 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(arg_p0, 0x20, gval_9);
        if (detail::addOffset(arg_p0, 0x24) != nullptr) {
            if (detail::addOffset(arg_p0, 0x24) != nullptr) {
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x24), 0x4, 0.0f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x24), 0x0, 0.0f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x24), 0x8, 6.0f);
            } else {
                u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_10 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_10), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_10), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_10), 0x8, 6.0f);
                }
            }
        } else {
            u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_11 == 0x0u)) {
                if (res_11 != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x8, 6.0f);
                } else {
                    u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_12 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_12), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_12), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_12), 0x8, 6.0f);
                    }
                }
            }
        }
        detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x30, 1.0f);
        detail::writeField<f32>(arg_p0, 0x40, 2.0f);
        detail::writeField<f32>(arg_p0, 0x44, 0.5f);
        detail::writeField<f32>(arg_p0, 0x34, 0.0f);
        detail::writeField<f32>(arg_p0, 0x38, 0.0f);
        mval_26 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x48u);
        if (!(res_13 == 0x0u)) {
            u32 gval_14 = detail::readGlobal<u32>(0x10549dd0u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x0, gval_14);
            u32 gval_15 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x4, gval_15);
            u32 gval_16 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x8, gval_16);
            u32 gval_17 = detail::readGlobal<u32>(0x10549dd0u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0xc, gval_17);
            u32 gval_18 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x10, gval_18);
            u32 gval_19 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x14, gval_19);
            u32 gval_20 = detail::readGlobal<u32>(0x10549dd0u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x18, gval_20);
            u32 gval_21 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x1c, gval_21);
            u32 gval_22 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(detail::globalPtr(res_13), 0x20, gval_22);
            if ((res_13 + 0x24u) != 0x0u) {
                if ((res_13 + 0x24u) != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr((res_13 + 0x24u)), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_13 + 0x24u)), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_13 + 0x24u)), 0x8, 6.0f);
                } else {
                    u32 res_23 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_23 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_23), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_23), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_23), 0x8, 6.0f);
                    }
                }
            } else {
                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_24 == 0x0u)) {
                    if (res_24 != 0x0u) {
                        detail::writeField<f32>(detail::globalPtr(res_24), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_24), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_24), 0x8, 6.0f);
                    } else {
                        u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!(res_25 == 0x0u)) {
                            detail::writeField<f32>(detail::globalPtr(res_25), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_25), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_25), 0x8, 6.0f);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_13), 0x3c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_13), 0x30, 1.0f);
            detail::writeField<f32>(detail::globalPtr(res_13), 0x40, 2.0f);
            detail::writeField<f32>(detail::globalPtr(res_13), 0x44, 0.5f);
            detail::writeField<f32>(detail::globalPtr(res_13), 0x34, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_13), 0x38, 0.0f);
        }
        mval_26 = res_13;
    }
    return mval_26;
}
BOTW_EXPORT(0x02beaf60, &action_helper_02beaf60);

void action_helper_02bebfa8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02beb568u, arg_p0);
    detail::writeField<f32>(arg_p0, 0xf4, 0.400000006f);
    botw::abi::call<void>(0x02beb5c0u, detail::addOffset(arg_p0, 0x168));
    botw::abi::call<void>(0x02beb5ccu, arg_p0);
    botw::abi::call<void>(0x02bebce4u, arg_p0);
    detail::writeField<f32>(arg_p0, 0xbc, 0.0f);
    botw::abi::call<void>(0x02bebe3cu, arg_p0);
    u32 res_6 = botw::abi::call<u32>(0x02bebe78u, arg_p0);
    detail::writeField<f32>(arg_p0, 0x100, 0.0f);
    f32 gfval_7 = detail::readGlobal<f32>(0x10549810u);
    f32 gfval_8 = detail::readGlobal<f32>(0x10549814u);
    detail::writeField<f32>(arg_p0, 0x108, gfval_7);
    detail::writeField<f32>(arg_p0, 0x10c, gfval_8);
    f32 gfval_9 = detail::readGlobal<f32>(0x10549818u);
    f32 gfval_10 = detail::readGlobal<f32>(0x1054981cu);
    detail::writeField<f32>(arg_p0, 0x110, gfval_9);
    detail::writeField<f32>(arg_p0, 0x114, gfval_10);
    f32 gfval_11 = detail::readGlobal<f32>(0x10549820u);
    f32 gfval_12 = detail::readGlobal<f32>(0x10549824u);
    detail::writeField<f32>(arg_p0, 0x118, gfval_11);
    detail::writeField<f32>(arg_p0, 0x11c, gfval_12);
    f32 gfval_13 = detail::readGlobal<f32>(0x10549828u);
    f32 gfval_14 = detail::readGlobal<f32>(0x1054982cu);
    detail::writeField<f32>(arg_p0, 0x120, gfval_13);
    detail::writeField<f32>(arg_p0, 0x124, gfval_14);
    f32 gfval_15 = detail::readGlobal<f32>(0x10549830u);
    detail::writeField<f32>(arg_p0, 0x128, gfval_15);
    u32 res_16 = botw::abi::call<u32>(0x02bebe84u, res_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, res_16);
    detail::writeField<u32>(arg_p0, 0x12c, res_16);
    detail::writeField<u8>(arg_p0, 0x169, static_cast<u8>(0x5u));
    u32 res_17 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_17 == 0x0u)) {
        f32 fres_18 = botw::abi::call<f32>(0x02bebf58u, arg_p0);
        detail::writeField<f32>(arg_p0, 0xa4, fres_18);
        f32 fres_19 =
            botw::abi::call<f32>(0x03c6fd44u, (res_17 + 0x550u), (res_17 + 0x55cu), fres_18);
        f32 fval_20 = detail::readField<f32>(arg_p0, 0xa4);
        detail::writeField<f32>(arg_p0, 0xa8, static_cast<f32>(fres_19 - fval_20));
        u16 hval_21 = detail::readField<u16>(detail::globalPtr(res_17), 0xcac);
        detail::writeField<u16>(detail::globalPtr(res_17), 0xcac,
                                static_cast<u16>((static_cast<u32>(hval_21) & 0xfffffffeu)));
    }
}
BOTW_EXPORT(0x02bebfa8, &action_helper_02bebfa8);

void action_helper_0208911c(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, arg_u1);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263910u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10263910u);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x100109e8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10010a00u);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x100109e0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x10010a10u);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x100109f0u);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_6 = detail::readField<u32>(arg_p0, 0x24);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc,
                            detail::guestAddrOf(detail::addOffset(arg_p0, 0x30)));
    u32 val_11 = detail::readField<u32>(arg_p0, 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_11);
    botw::abi::call<void>(
        0x02b12268u, detail::addOffset(arg_p0, 0x40), val_3,
        detail::addOffset(stack_buf.ptr(), 0x14), detail::addOffset(stack_buf.ptr(), 0x1c),
        detail::addOffset(stack_buf.ptr(), 0x24), detail::addOffset(stack_buf.ptr(), 0x2c),
        detail::addOffset(stack_buf.ptr(), 0x34), detail::addOffset(stack_buf.ptr(), 0x3c), fval_5,
        fval_8, fval_10, fval_9);
    u32 val_12 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, (val_13 ^ 0x80000000u));
    f64 dval_14 = detail::readField<f64>(stack_buf.ptr(), 0x48);
    detail::writeField<u8>(arg_p0, 0xe4, static_cast<u8>(0x1u));
    detail::writeField<f32>(arg_p0, 0xe0, static_cast<f32>((dval_14 - 4503601774854144.0)));
}
BOTW_EXPORT(0x0208911c, &action_helper_0208911c);

u32 action_helper_020e4fa0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    if (val_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x02c19940u, val_1);
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            u32 res_3 = botw::abi::call<u32>(0x02c19904u, val_1, 0x0u);
            if (res_3 == 0x0u) {
                return 0x0u;
            } else {
                u32 res_4 = botw::abi::call<u32>(0x020e4a7cu, arg_p0, res_3);
                if (res_4 != 0x0u) {
                    return 0x0u;
                } else {
                    u32 val_5 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_5);
                    u32 val_6 = detail::readField<u32>(detail::globalPtr(res_3), 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_6);
                    u32 val_7 = detail::readField<u32>(detail::globalPtr(res_3), 0x8);
                    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
                    u32 val_8 = detail::readField<u32>(detail::globalPtr(res_3), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_8);
                    u32 val_9 = detail::readField<u32>(detail::globalPtr(res_3), 0x10);
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_9);
                    u32 val_10 = detail::readField<u32>(detail::globalPtr(res_3), 0x14);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x102b3138u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_10);
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(res_3), 0x1c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(res_3), 0x20);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_11);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_12);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x102b3138u);
                    botw::abi::call<void>(0x020e4be0u, arg_p0,
                                          detail::addOffset(stack_buf.ptr(), 0x2c),
                                          detail::addOffset(stack_buf.ptr(), 0x20),
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                    botw::abi::call<void>(0x0333bcecu, detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x0333bcecu, detail::addOffset(stack_buf.ptr(), 0x14));
                    return 0x1u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x020e4fa0, &action_helper_020e4fa0);

f32 action_helper_0218f6e0(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003abbcu);
    }
    u32 mval_6 = 0u;
    if (val_2 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_6 = mval_4;
    }
    u32 val_7 = detail::readField<u32>(arg_p0, 0x2c);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
    f32 fmv_34 = 0.0f;
    if (mval_6 == 0x0u) {
        fmv_34 = fval_8;
    } else {
        u32 val_9 = detail::readField<u32>(detail::globalPtr(mval_6), 0x768);
        f32 fmv_33 = 0.0f;
        if (val_9 == 0x6u) {
            u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_6), 0x76c);
            f32 fmv_14 = 0.0f;
            if ((val_10 & 0x6u) == 0x0u) {
                fmv_14 = fval_8;
            } else {
                u32 val_11 = detail::readField<u32>(arg_p0, 0x30);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
                f32 fres_13 = botw::abi::call<f32>(0x0218f5a0u, arg_p0);
                fmv_14 = static_cast<f32>(fval_12 * fres_13);
            }
            fmv_33 = fmv_14;
        } else {
            f32 fmv_32 = 0.0f;
            if (val_9 != 0x7u) {
                u8 flag_15 = detail::readField<u8>(detail::globalPtr(mval_6), 0x950);
                f32 fmv_26 = 0.0f;
                if (static_cast<u32>(flag_15) == 0x0u) {
                    u32 val_16 = detail::readField<u32>(detail::globalPtr(mval_6), 0x878);
                    f32 fmv_20 = 0.0f;
                    if ((val_16 & 0x6u) == 0x0u) {
                        fmv_20 = fval_8;
                    } else {
                        u32 val_17 = detail::readField<u32>(arg_p0, 0x30);
                        f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
                        f32 fres_19 = botw::abi::call<f32>(0x0218f5a0u, arg_p0);
                        fmv_20 = static_cast<f32>(fval_18 * fres_19);
                    }
                    fmv_26 = fmv_20;
                } else {
                    u32 val_21 = detail::readField<u32>(detail::globalPtr(mval_6), 0x93c);
                    f32 fmv_25 = 0.0f;
                    if ((val_21 & 0x6u) == 0x0u) {
                        fmv_25 = fval_8;
                    } else {
                        u32 val_22 = detail::readField<u32>(arg_p0, 0x30);
                        f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
                        f32 fres_24 = botw::abi::call<f32>(0x0218f5a0u, arg_p0);
                        fmv_25 = static_cast<f32>(fval_23 * fres_24);
                    }
                    fmv_26 = fmv_25;
                }
                fmv_32 = fmv_26;
            } else {
                u32 val_27 = detail::readField<u32>(detail::globalPtr(mval_6), 0x76c);
                f32 fmv_31 = 0.0f;
                if ((val_27 & 0x6u) == 0x0u) {
                    fmv_31 = fval_8;
                } else {
                    u32 val_28 = detail::readField<u32>(arg_p0, 0x30);
                    f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_28), 0x0);
                    f32 fres_30 = botw::abi::call<f32>(0x0218f5a0u, arg_p0);
                    fmv_31 = static_cast<f32>(fval_29 * fres_30);
                }
                fmv_32 = fmv_31;
            }
            fmv_33 = fmv_32;
        }
        fmv_34 = fmv_33;
    }
    return static_cast<f32>(fmv_34 * 30.0f);
}
BOTW_EXPORT(0x0218f6e0, &action_helper_0218f6e0);

u32 action_helper_02193138(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003b170u);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 == 0x0u) {
                return 0x0u;
            } else {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x6dc);
                if (res_4 == 0x0u) {
                    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_2), 0x8a0);
                    u32 mval_14 = 0u;
                    if (static_cast<u32>(flag_5) == 0x0u) {
                        mval_14 = 0x0u;
                    } else {
                        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_2), 0x888);
                        u32 mval_13 = 0u;
                        if (((static_cast<u32>(flag_6) >> 3u) & 0x1u) == 0x0u) {
                            mval_13 = 0x0u;
                        } else {
                            u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_2), 0x951);
                            u32 mval_12 = 0u;
                            if (static_cast<u32>(flag_7) != 0x0u) {
                                mval_12 = 0x0u;
                            } else {
                                u32 val_8 = detail::readField<u32>(detail::globalPtr(val_2), 0x874);
                                u32 mval_11 = 0u;
                                if (val_8 == 0x2u) {
                                    mval_11 = 0x0u;
                                } else {
                                    u32 res_9 = botw::abi::call<u32>(0x02193004u, arg_p0);
                                    u32 mval_10 = 0u;
                                    if (res_9 == 0x0u) {
                                        mval_10 = 0x0u;
                                    } else {
                                        mval_10 = 0x1u;
                                    }
                                    mval_11 = mval_10;
                                }
                                mval_12 = mval_11;
                            }
                            mval_13 = mval_12;
                        }
                        mval_14 = mval_13;
                    }
                    return (mval_14 & 0xffu);
                } else {
                    return 0x0u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02193138, &action_helper_02193138);

u32 action_helper_022beffc(void* arg_p0, u32 arg_u1) {
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10074440u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
            }
        }
        if (detail::addOffset(arg_p0, 0x28) != nullptr) {
            if (detail::addOffset(arg_p0, 0x28) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0xc, 0x0u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x4, 0x0u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x10, 0x1007434cu);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x8, 0x0u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x0, 0x0u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x1007434cu);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                }
            }
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x28), 0x14, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x10, 0x101b21bcu);
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!(res_4 == 0x0u)) {
                if (res_4 != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x10, 0x1007434cu);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!(res_5 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x10, 0x1007434cu);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(res_4), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_4), 0x10, 0x101b21bcu);
            }
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x40));
        if (!(detail::addOffset(arg_p0, 0x4c) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        detail::writeField<u8>(arg_p0, 0x59, static_cast<u8>(0x0u));
        detail::writeField<u8>(arg_p0, 0x58, static_cast<u8>(0x0u));
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x5cu);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x10074440u);
            if ((res_7 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x4, 0x0u);
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
                }
            }
            if ((res_7 + 0x28u) != 0x0u) {
                if ((res_7 + 0x28u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x10, 0x1007434cu);
                    detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x0, 0x0u);
                } else {
                    u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!(res_10 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x10, 0x1007434cu);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr((res_7 + 0x28u)), 0x14,
                                       static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x10, 0x101b21bcu);
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_11 == 0x0u)) {
                    if (res_11 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_11), 0x10, 0x1007434cu);
                        detail::writeField<u32>(detail::globalPtr(res_11), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x0u);
                    } else {
                        u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!(res_12 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x10, 0x1007434cu);
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x8, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x0u);
                        }
                    }
                    detail::writeField<u8>(detail::globalPtr(res_11), 0x14, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x10, 0x101b21bcu);
                }
            }
            botw::abi::call<void>(0x03793f2cu, (res_7 + 0x40u));
            if (!((res_7 + 0x4cu) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            detail::writeField<u8>(detail::globalPtr(res_7), 0x59, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::globalPtr(res_7), 0x58, static_cast<u8>(0x0u));
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x022beffc, &action_helper_022beffc);

void action_helper_022bf578(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        botw::abi::call<void>(0x037940ecu, detail::addOffset(arg_p0, 0x40), 0.977999985f);
        botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x40));
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x40);
        botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_4 * 30.0f));
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x220);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_9);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_11);
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x14));
        botw::abi::call<void>(0x02b744a0u, res_2, 0.75f);
        u8 flag_14 = detail::readField<u8>(arg_p0, 0x58);
        if (!(static_cast<u32>(flag_14) == 0x0u)) {
            u32 res_15 = detail::vcallAt<u32>(arg_p0, 0xc, 0x114);
            if (!(res_15 == 0x0u)) {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
            }
        }
        detail::writeField<u8>(arg_p0, 0x58, static_cast<u8>(0x1u));
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x022bf578, &action_helper_022bf578);

void action_helper_0208af44(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x8c);
    botw::abi::call<void>(0x03488a30u, val_1);
    f32 fval_3 = detail::readField<f32>(arg_p1, 0x0);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549dd0u);
    f32 fval_5 = detail::readField<f32>(arg_p1, 0x4);
    if (static_cast<f64>(fval_3) == static_cast<f64>(gfval_4)) {
        f32 gfval_6 = detail::readGlobal<f32>(0x10549dd4u);
        if (static_cast<f64>(fval_5) != static_cast<f64>(gfval_6)) {
            f32 fval_7 = detail::readField<f32>(arg_p1, 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_7);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_3);
            u32 val_8 = detail::readField<u32>(arg_p0, 0x8c);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_5);
            botw::abi::call<void>(0x03486cd4u, val_8, detail::addOffset(stack_buf.ptr(), 0x8),
                                  0x1u);
            u32 val_10 = detail::readField<u32>(arg_p0, 0x90);
            botw::abi::call<void>(0x03486cd4u, val_10, detail::addOffset(stack_buf.ptr(), 0x8),
                                  0x1u);
            u32 val_12 = detail::readField<u32>(arg_p0, 0x94);
            botw::abi::call<void>(0x03486cd4u, val_12, detail::addOffset(stack_buf.ptr(), 0x8),
                                  0x1u);
        } else {
            f32 fval_13 = detail::readField<f32>(arg_p1, 0x8);
            f32 gfval_14 = detail::readGlobal<f32>(0x10549dd8u);
            if (static_cast<f64>(fval_13) != static_cast<f64>(gfval_14)) {
                detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_13);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_3);
                u32 val_15 = detail::readField<u32>(arg_p0, 0x8c);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_5);
                botw::abi::call<void>(0x03486cd4u, val_15, detail::addOffset(stack_buf.ptr(), 0x8),
                                      0x1u);
                u32 val_17 = detail::readField<u32>(arg_p0, 0x90);
                botw::abi::call<void>(0x03486cd4u, val_17, detail::addOffset(stack_buf.ptr(), 0x8),
                                      0x1u);
                u32 val_19 = detail::readField<u32>(arg_p0, 0x94);
                botw::abi::call<void>(0x03486cd4u, val_19, detail::addOffset(stack_buf.ptr(), 0x8),
                                      0x1u);
            }
        }
    } else {
        f32 fval_20 = detail::readField<f32>(arg_p1, 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_20);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_3);
        u32 val_21 = detail::readField<u32>(arg_p0, 0x8c);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_5);
        botw::abi::call<void>(0x03486cd4u, val_21, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        u32 val_23 = detail::readField<u32>(arg_p0, 0x90);
        botw::abi::call<void>(0x03486cd4u, val_23, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        u32 val_25 = detail::readField<u32>(arg_p0, 0x94);
        botw::abi::call<void>(0x03486cd4u, val_25, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    }
    u32 val_26 = detail::readField<u32>(arg_p0, 0x8c);
    botw::abi::call<void>(0x03489708u, val_26, 0x10549dd0u, 1.1920929e-07f);
    u32 val_27 = detail::readField<u32>(arg_p0, 0x90);
    botw::abi::call<void>(0x03489708u, val_27, 0x10549dd0u, 1.1920929e-07f);
    u32 val_28 = detail::readField<u32>(arg_p0, 0x94);
    botw::abi::call<void>(0x03489708u, val_28, 0x10549dd0u, 1.1920929e-07f);
}
BOTW_EXPORT(0x0208af44, &action_helper_0208af44);

void action_helper_021cd0e8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x104);
    detail::writeField<u32>(arg_p0, 0x2c, res_1);
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x30);
        detail::vcallAt<void>(arg_p0, 0xc, 0x114, val_2);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x30);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x2c);
        detail::writeField<u32>(detail::globalPtr(val_5), 0x60, val_4);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x2c);
        f32 fres_7 = botw::abi::call<f32>(0x034aa798u, val_6);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x10);
        detail::writeField<f32>(arg_p0, 0x40, fres_7);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_11 = detail::readField<u32>(arg_p0, 0x2c);
        if (val_9 == 0x0u) {
            detail::writeField<f32>(arg_p0, 0x48, fres_7);
            botw::abi::call<void>(0x03486cd4u, val_11, (val_10 + 0x1f8u), 0x1u);
            u32 val_12 = detail::readField<u32>(arg_p0, 0x2c);
            detail::writeField<f32>(arg_p0, 0x44, 0.00100000005f);
            botw::abi::call<void>(0x034aa718u, val_12);
            u32 val_14 = detail::readField<u32>(arg_p0, 0x2c);
            botw::abi::call<void>(0x02c199ecu, val_14);
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_9 ^ 0x80000000u));
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
            f64 dval_15 = detail::readField<f64>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(
                arg_p0, 0x48,
                static_cast<f32>(fres_7 / static_cast<f32>((dval_15 - 4503601774854144.0))));
            botw::abi::call<void>(0x03486cd4u, val_11, (val_10 + 0x1f8u), 0x1u);
            u32 val_16 = detail::readField<u32>(arg_p0, 0x2c);
            detail::writeField<f32>(arg_p0, 0x44, 0.00100000005f);
            botw::abi::call<void>(0x034aa718u, val_16);
            u32 val_18 = detail::readField<u32>(arg_p0, 0x2c);
            botw::abi::call<void>(0x02c199ecu, val_18);
        }
    }
}
BOTW_EXPORT(0x021cd0e8, &action_helper_021cd0e8);

void action_helper_021f80d0(void* arg_p0, void* arg_p1, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_3);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_5);
    botw::abi::call<void>(0x03c6fdb4u, (val_4 + 0x1f8u), detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_7);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x24,
                            static_cast<f32>(fval_9 + static_cast<f32>(arg_f0 * 0.5f)));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                            static_cast<f32>(fval_10 - static_cast<f32>(arg_f0 * 0.5f)));
    u32 res_11 = botw::abi::call<u32>(0x02b678a8u, detail::addOffset(stack_buf.ptr(), 0x20),
                                      detail::addOffset(stack_buf.ptr(), 0x8),
                                      detail::addOffset(stack_buf.ptr(), 0x2c), 0x0u, 0x0u);
    if (res_11 == 0x0u) {
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(arg_p1, 0x0, fval_12);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(arg_p1, 0x4, fval_13);
        detail::writeField<f32>(arg_p1, 0x8, fval_14);
    } else {
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(arg_p1, 0x8, fval_15);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(arg_p1, 0x4, fval_16);
        detail::writeField<f32>(arg_p1, 0x0, fval_17);
    }
}
BOTW_EXPORT(0x021f80d0, &action_helper_021f80d0);

u32 action_helper_022e2000(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x34);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<f64>(fval_2) < static_cast<f64>(0.0f)) {
        return 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c1b5c4u, val_3, 0x0u);
        if (res_4 == 0x0u) {
            detail::writeField<f32>(arg_p0, 0x70, 0.0f);
            detail::writeField<f32>(arg_p0, 0x6c, 0.0f);
            detail::writeField<f32>(arg_p0, 0x74, 1.0f);
            return 0x0u;
        } else {
            u32 res_5 = botw::abi::call<u32>(0x02c1b650u, val_3, 0x0u);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_5), 0xc);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_5), 0x10);
            f32 fval_8 = detail::readField<f32>(arg_p1, 0x0);
            f32 fval_9 = detail::readField<f32>(arg_p1, 0x4);
            f32 fval_10 = detail::readField<f32>(arg_p1, 0x8);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_5), 0x14);
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(fval_10), static_cast<f64>(fval_11),
                      static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_8 * fval_6) +
                                                        static_cast<f32>(fval_9 * fval_7)))))) <
                  static_cast<f64>(0.0f))) {
                detail::writeField<f32>(arg_p0, 0x70, 0.0f);
                detail::writeField<f32>(arg_p0, 0x6c, 0.0f);
                detail::writeField<f32>(arg_p0, 0x74, 1.0f);
                return 0x0u;
            } else {
                botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x6c));
                f32 fval_12 = detail::readField<f32>(arg_p0, 0x6c);
                if (!(static_cast<f64>(fval_12) > static_cast<f64>(10.0f))) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x022e2000, &action_helper_022e2000);

u32 action_helper_0210f87c(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1b5c4u, val_1, 0x0u);
    if (res_2 == 0x0u) {
        detail::writeField<f32>(arg_p0, 0x58, 0.0f);
        detail::writeField<f32>(arg_p0, 0x54, 0.0f);
        detail::writeField<f32>(arg_p0, 0x5c, 1.0f);
        return 0x0u;
    } else {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x54);
        if (static_cast<f64>(fval_3) > static_cast<f64>(0.0f)) {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x54));
            f32 fval_4 = detail::readField<f32>(arg_p0, 0x54);
            if (!(static_cast<f64>(fval_4) > static_cast<f64>(5.0f))) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        } else {
            u32 res_5 = botw::abi::call<u32>(0x02c1b650u, val_1, 0x0u);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_5), 0xc);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_5), 0x10);
            f32 fval_8 = detail::readField<f32>(arg_p1, 0x0);
            f32 fval_9 = detail::readField<f32>(arg_p1, 0x4);
            f32 fval_10 = detail::readField<f32>(arg_p1, 0x8);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_5), 0x14);
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(fval_10), static_cast<f64>(fval_11),
                      static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_8 * fval_6) +
                                                        static_cast<f32>(fval_9 * fval_7)))))) <
                  static_cast<f64>(0.0f))) {
                detail::writeField<f32>(arg_p0, 0x58, 0.0f);
                detail::writeField<f32>(arg_p0, 0x54, 0.0f);
                detail::writeField<f32>(arg_p0, 0x5c, 1.0f);
                return 0x0u;
            } else {
                botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x54));
                f32 fval_12 = detail::readField<f32>(arg_p0, 0x54);
                if (!(static_cast<f64>(fval_12) > static_cast<f64>(5.0f))) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0210f87c, &action_helper_0210f87c);

void action_helper_0216731c(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x2c));
    f32 fval_2 = detail::readField<f32>(arg_p1, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    f32 fval_3 = detail::readField<f32>(arg_p1, 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0xffffffffu);
    f32 fval_4 = detail::readField<f32>(arg_p1, 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_3);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_4);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x38);
    u32 val_6 = detail::readField<u32>(arg_p0, 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x8u);
    detail::writeField<u8>(stack_buf.ptr(), 0x44, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_7);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    botw::abi::call<void>(0x0294caa0u, val_8, val_9, detail::addOffset(stack_buf.ptr(), 0xc));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x2c));
    u32 val_12 = detail::readField<u32>(arg_p0, 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
    u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x0294e048u, val_14, val_13, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u8>(arg_p0, 0xa2, static_cast<u8>(0x1u));
    f32 fval_15 = detail::readField<f32>(arg_p1, 0x0);
    detail::writeField<f32>(arg_p0, 0xa4, fval_15);
    f32 fval_16 = detail::readField<f32>(arg_p1, 0x4);
    detail::writeField<f32>(arg_p0, 0xa8, fval_16);
    f32 fval_17 = detail::readField<f32>(arg_p1, 0x8);
    detail::writeField<f32>(arg_p0, 0xac, fval_17);
}
BOTW_EXPORT(0x0216731c, &action_helper_0216731c);

f32 action_helper_0218fa4c(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003abbcu);
    }
    u32 mval_6 = 0u;
    if (val_2 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_6 = mval_4;
    }
    u32 val_7 = detail::readField<u32>(arg_p0, 0x50);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
    f32 fmv_34 = 0.0f;
    if (mval_6 == 0x0u) {
        fmv_34 = fval_8;
    } else {
        u32 val_9 = detail::readField<u32>(detail::globalPtr(mval_6), 0x768);
        f32 fmv_33 = 0.0f;
        if (val_9 == 0x6u) {
            u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_6), 0x76c);
            f32 fmv_14 = 0.0f;
            if ((val_10 & 0x6u) == 0x0u) {
                fmv_14 = fval_8;
            } else {
                u32 val_11 = detail::readField<u32>(arg_p0, 0x54);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
                f32 fres_13 = botw::abi::call<f32>(0x0218f90cu, arg_p0);
                fmv_14 = static_cast<f32>(fval_12 * fres_13);
            }
            fmv_33 = fmv_14;
        } else {
            f32 fmv_32 = 0.0f;
            if (val_9 != 0x7u) {
                u8 flag_15 = detail::readField<u8>(detail::globalPtr(mval_6), 0x950);
                f32 fmv_26 = 0.0f;
                if (static_cast<u32>(flag_15) == 0x0u) {
                    u32 val_16 = detail::readField<u32>(detail::globalPtr(mval_6), 0x878);
                    f32 fmv_20 = 0.0f;
                    if ((val_16 & 0x6u) == 0x0u) {
                        fmv_20 = fval_8;
                    } else {
                        u32 val_17 = detail::readField<u32>(arg_p0, 0x54);
                        f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
                        f32 fres_19 = botw::abi::call<f32>(0x0218f90cu, arg_p0);
                        fmv_20 = static_cast<f32>(fval_18 * fres_19);
                    }
                    fmv_26 = fmv_20;
                } else {
                    u32 val_21 = detail::readField<u32>(detail::globalPtr(mval_6), 0x93c);
                    f32 fmv_25 = 0.0f;
                    if ((val_21 & 0x6u) == 0x0u) {
                        fmv_25 = fval_8;
                    } else {
                        u32 val_22 = detail::readField<u32>(arg_p0, 0x54);
                        f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
                        f32 fres_24 = botw::abi::call<f32>(0x0218f90cu, arg_p0);
                        fmv_25 = static_cast<f32>(fval_23 * fres_24);
                    }
                    fmv_26 = fmv_25;
                }
                fmv_32 = fmv_26;
            } else {
                u32 val_27 = detail::readField<u32>(detail::globalPtr(mval_6), 0x76c);
                f32 fmv_31 = 0.0f;
                if ((val_27 & 0x6u) == 0x0u) {
                    fmv_31 = fval_8;
                } else {
                    u32 val_28 = detail::readField<u32>(arg_p0, 0x54);
                    f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_28), 0x0);
                    f32 fres_30 = botw::abi::call<f32>(0x0218f90cu, arg_p0);
                    fmv_31 = static_cast<f32>(fval_29 * fres_30);
                }
                fmv_32 = fmv_31;
            }
            fmv_33 = fmv_32;
        }
        fmv_34 = fmv_33;
    }
    return fmv_34;
}
BOTW_EXPORT(0x0218fa4c, &action_helper_0218fa4c);

u32 action_helper_021d53ac(void* arg_p0, u32 arg_u1) {
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x021d80fcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10047360u);
        if (detail::addOffset(arg_p0, 0x50) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x20, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x30, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x2c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x28, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x24, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x14, 0x0u);
            if (detail::addOffset(arg_p0, 0x84) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x84), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x84), 0x4, 0x10263910u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x8c) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x8c), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x8c), 0x4, 0x10263910u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                }
            }
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x44u);
            if (!(res_4 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x14, 0x0u);
                if ((res_4 + 0x34u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x34u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x34u)), 0x4, 0x10263910u);
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_5 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x10263910u);
                    }
                }
                if ((res_4 + 0x3cu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x3cu)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x3cu)), 0x4, 0x10263910u);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_6 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x10263910u);
                    }
                }
            }
        }
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x94u);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x021d80fcu, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x10047360u);
            if ((res_7 + 0x50u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x50u)), 0x14, 0x0u);
                if (((res_7 + 0x50u) + 0x34u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x50u) + 0x34u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x50u) + 0x34u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_9 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
                    }
                }
                if (((res_7 + 0x50u) + 0x3cu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x50u) + 0x3cu)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x50u) + 0x3cu)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_10 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                    }
                }
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x44u);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x30, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x2c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x14, 0x0u);
                    if ((res_11 + 0x34u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x34u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x34u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_12 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_11 + 0x3cu) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x3cu)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x3cu)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_13 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                        }
                    }
                }
            }
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x021d53ac, &action_helper_021d53ac);

u32 action_helper_023066e4(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02aa9b78u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1007ffc8u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(arg_p0, 0x30),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        if (detail::addOffset(arg_p0, 0x3c) != nullptr) {
        } else {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        if (detail::addOffset(arg_p0, 0x60) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x60), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x60), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x60), 0x8, -1.0f);
        } else {
            u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_6 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_6), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_6), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_6), 0x8, -1.0f);
            }
        }
        detail::writeField<f32>(arg_p0, 0x70, 0.0f);
        detail::writeField<f32>(arg_p0, 0x6c, 0.0f);
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x74u);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x02aa9b78u, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x1007ffc8u);
            if ((res_7 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0xc, 0x0u);
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x0u);
                }
            }
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, (res_7 + 0x30u),
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            if ((res_7 + 0x3cu) != 0x0u) {
            } else {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            if ((res_7 + 0x60u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_7 + 0x60u)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_7 + 0x60u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_7 + 0x60u)), 0x8, -1.0f);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x8, -1.0f);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_7), 0x70, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_7), 0x6c, 0.0f);
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x023066e4, &action_helper_023066e4);

void action_helper_0238b81c(void* arg_p0, u32 arg_u1, u32 arg_u2, void* arg_p3) {
    (void)arg_p0;
    s16 sval_1 = detail::readField<s16>(arg_p3, 0x0);
    if (static_cast<u32>(static_cast<s32>(sval_1)) == 0xffffffffu) {
        u32 res_2 = botw::abi::call<u32>(0x030e3a9cu, arg_u2);
        botw::abi::call<void>(0x03c6fe5cu, res_2, arg_u1);
        botw::abi::call<void>(0x03c700b0u, arg_u1, arg_u1, 0.0f, 2.0f, 0.0f);
        u32 res_4 = botw::abi::call<u32>(0x030e13c4u, arg_u2);
        if (!(res_4 == 0x0u)) {
            f32 fres_5 =
                detail::vcallWithThis<f32>(detail::globalPtr(res_4), 0x124, 0x6c, (res_4 + 0x100u));
            botw::abi::call<void>(0x03c700b0u, arg_u1, arg_u1, 0.0f, fres_5, 0.0f);
        }
    } else {
        s16 sval_6 = detail::readField<s16>(arg_p3, 0x2);
        if (static_cast<u32>(static_cast<s32>(sval_6)) == 0xffffffffu) {
            u32 res_7 = botw::abi::call<u32>(0x030e3a9cu, arg_u2);
            botw::abi::call<void>(0x03c6fe5cu, res_7, arg_u1);
            botw::abi::call<void>(0x03c700b0u, arg_u1, arg_u1, 0.0f, 2.0f, 0.0f);
            u32 res_9 = botw::abi::call<u32>(0x030e13c4u, arg_u2);
            if (!(res_9 == 0x0u)) {
                f32 fres_10 = detail::vcallWithThis<f32>(detail::globalPtr(res_9), 0x124, 0x6c,
                                                         (res_9 + 0x100u));
                botw::abi::call<void>(0x03c700b0u, arg_u1, arg_u1, 0.0f, fres_10, 0.0f);
            }
        } else {
            u32 res_11 = botw::abi::call<u32>(0x030e1470u, arg_u2);
            u32 mval_13 = 0u;
            if (res_11 == 0x0u) {
                mval_13 = 0x10549fecu;
            } else {
                u32 res_12 = botw::abi::call<u32>(0x0331d954u, res_11);
                mval_13 = res_12;
            }
            botw::abi::call<void>(0x030e5e08u, arg_u2, arg_u1, mval_13);
            u32 res_15 = botw::abi::call<u32>(0x030e13c4u, arg_u2);
            if (!(res_15 == 0x0u)) {
                f32 fres_16 = detail::vcallWithThis<f32>(detail::globalPtr(res_15), 0x124, 0x6c,
                                                         (res_15 + 0x100u));
                botw::abi::call<void>(0x03c700b0u, arg_u1, arg_u1, 0.0f, fres_16, 0.0f);
            }
        }
    }
}
BOTW_EXPORT(0x0238b81c, &action_helper_0238b81c);

u32 action_helper_023c6918(void* arg_p0, u32 arg_u1) {
    u32 mval_12 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100a1c9cu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x20, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x34, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x24, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x30, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x28, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x2c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x38, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            if (detail::addOffset(arg_p0, 0x4c) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x4c), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x4c), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x44, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x48u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x34, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x38, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x0u);
                if ((res_3 + 0x3cu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x3cu)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x3cu)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_3), 0x44, 0x0u);
            }
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x58));
        if (!(detail::addOffset(arg_p0, 0x64) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        detail::writeField<u8>(arg_p0, 0x88, static_cast<u8>(0x0u));
        mval_12 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_6, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x100a1c9cu);
            if ((res_6 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x34, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x38, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x10, 0x0u);
                if (((res_6 + 0x10u) + 0x3cu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x10u) + 0x3cu)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x10u) + 0x3cu)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x44, 0x0u);
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x34, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x30, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x2c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x38, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x10, 0x0u);
                    if ((res_9 + 0x3cu) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x3cu)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x3cu)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_10 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x44, 0x0u);
                }
            }
            botw::abi::call<void>(0x03793f2cu, (res_6 + 0x58u));
            if (!((res_6 + 0x64u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            detail::writeField<u8>(detail::globalPtr(res_6), 0x88, static_cast<u8>(0x0u));
        }
        mval_12 = res_6;
    }
    return mval_12;
}
BOTW_EXPORT(0x023c6918, &action_helper_023c6918);

void action_helper_02b9aeb0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02b9781cu, detail::addOffset(arg_p0, 0x1e0), 0x2u);
    if (res_1 == 0x0u) {
        u32 res_2 = botw::abi::call<u32>(0x02b9ad50u, arg_p0);
        if (res_2 == 0x0u) {
            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            botw::abi::call<void>(0x02e5b5a8u, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            if (val_4 == 0x0u) {
                botw::abi::call<void>(0x02b99eb8u, detail::addOffset(arg_p0, 0x1e0), 0x2u);
            } else {
                u32 res_6 =
                    botw::abi::call<u32>(0x02d3da10u, detail::addOffset(stack_buf.ptr(), 0x8));
                if (res_6 != 0x0u) {
                    botw::abi::call<void>(0x02b99eb8u, detail::addOffset(arg_p0, 0x1e0), 0x2u);
                } else {
                    u32 res_8 =
                        botw::abi::call<u32>(0x02d3f130u, detail::addOffset(stack_buf.ptr(), 0x8));
                    if (res_8 != 0x0u) {
                        botw::abi::call<void>(0x02b99eb8u, detail::addOffset(arg_p0, 0x1e0), 0x2u);
                    } else {
                        u32 res_10 =
                            botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                        if (!(res_10 == 0x0u)) {
                            f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_10), 0x7a8);
                            f32 fval_12 = detail::readField<f32>(arg_p0, 0x128);
                            if (!(!(static_cast<f64>(fval_11) < static_cast<f64>(fval_12)))) {
                                botw::abi::call<void>(0x02b99eb8u, detail::addOffset(arg_p0, 0x1e0),
                                                      0x2u);
                            }
                        }
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            return;
        } else {
            botw::abi::call<void>(0x02b99eb8u, detail::addOffset(arg_p0, 0x1e0), 0x2u);
            return;
        }
    } else {
        u32 res_14 = botw::abi::call<u32>(0x02b9ad64u, arg_p0);
        if (res_14 == 0x0u) {
            return;
        } else {
            botw::abi::call<void>(0x02b96850u, detail::addOffset(arg_p0, 0x1e0), 0x2u);
            return;
        }
    }
}
BOTW_EXPORT(0x02b9aeb0, &action_helper_02b9aeb0);

void action_helper_02bcca24(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    f32 fres_1 = botw::abi::call<f32>(0x02e5527cu, arg_p0, 0.0f);
    detail::writeField<f32>(arg_p1, 0x0, fres_1);
    u32 val_2 = detail::readField<u32>(arg_p0, 0xf4);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (static_cast<u32>(flag_3) == 0x0u) {
        botw::abi::call<void>(0x02bcbcd4u, arg_p0, arg_p1);
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
        if (res_4 == 0x0u) {
            botw::abi::call<void>(0x02bcbcd4u, arg_p0, arg_p1);
            return;
        } else {
            botw::abi::call<void>(0x02e53680u, detail::addOffset(stack_buf.ptr(), 0x2c));
            u32 val_6 = detail::readField<u32>(arg_p0, 0xfc);
            u32 mval_7 = 0u;
            if (val_6 != 0x0u) {
                mval_7 = ((res_4 + 0x550u) + 0x6a0u);
            } else {
                mval_7 =
                    (((res_4 + 0x550u) + 0x6a0u) + static_cast<u32>(static_cast<s32>(val_6) * 132));
            }
            u32 res_8 = botw::abi::call<u32>(0x02c0e5d8u, mval_7);
            if (res_8 == 0x0u) {
                botw::abi::call<void>(0x02bcbcd4u, arg_p0, arg_p1);
                return;
            } else {
                f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x38);
                f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x40);
                f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_9 - fval_11));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_10 - fval_12));
                u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_15);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_14 - fval_13));
                u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_16);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_17);
                botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                                      detail::addOffset(stack_buf.ptr(), 0x14));
                f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                detail::writeField<f32>(arg_p1, 0x0, fval_18);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x02bcca24, &action_helper_02bcca24);

void action_helper_02be7110(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    botw::abi::call<void>(0x02be6e64u, arg_p0, 0x0u);
    botw::abi::call<void>(0x02c11390u, detail::addOffset(arg_p0, 0x40));
    u32 res_2 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_2), 0x550);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x554);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_2), 0x55c);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_2), 0x560);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_3 - fval_5));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_4 - fval_6));
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_2), 0x558);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_2), 0x564);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_9);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_7 - fval_8));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_11);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x38));
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x44), 1.0f, fval_13,
                              fval_12);
        f32 fval_14 = detail::readField<f32>(arg_p0, 0xa4);
        f32 fval_15 = detail::readField<f32>(arg_p0, 0xbc);
        botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x50), 1.0f, fval_14,
                              fval_15);
        botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x44));
        botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x50));
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        botw::abi::call<void>(
            0x02b900f4u, arg_p0,
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_22),
                         static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_18 * fval_20) +
                                                           static_cast<f32>(fval_19 * fval_21))))));
    }
}
BOTW_EXPORT(0x02be7110, &action_helper_02be7110);

void action_helper_0214fd5c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_9 - fval_7));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_10 - fval_8));
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_11);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_13 - fval_6));
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_6);
    u32 mval_19 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                       static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))) >
          static_cast<f64>(0.0f))) {
        mval_19 = val_1;
    } else {
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_18 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                            static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_16 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                            static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_17 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                            static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                static_cast<f64>(static_cast<f32>(fval_13 - fval_6)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f))));
        mval_19 = val_18;
    }
    botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(arg_p0, 0x30), mval_19);
    u32 val_20 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_20), 0x0);
    botw::abi::call<void>(0x02b80f50u, detail::addOffset(arg_p0, 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u, 0x1u, fval_21);
    u32 val_23 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b81574u, detail::addOffset(arg_p0, 0x30), val_23);
}
BOTW_EXPORT(0x0214fd5c, &action_helper_0214fd5c);

void action_helper_02261ca0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x03798d08u, val_3);
        if (res_4 == 0x0u) {
            return;
        } else {
            u32 res_5 = botw::abi::call<u32>(0x03812978u, res_4);
            if (res_5 == 0x0u) {
                return;
            } else {
                botw::abi::call<void>(0x0344c0b8u, res_2);
                u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x28);
                u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x24);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_7);
                u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_9);
                f32 fres_10 = botw::abi::call<f32>(0x0348957cu, res_5);
                f32 fres_11 =
                    botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0x14),
                                         detail::addOffset(stack_buf.ptr(), 0x8), fres_10);
                u32 val_12 = detail::readField<u32>(arg_p0, 0x14);
                f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
                if (!(static_cast<f64>(fres_11) > static_cast<f64>(fval_13))) {
                    botw::abi::call<void>(0x0344b168u, res_2,
                                          detail::addOffset(stack_buf.ptr(), 0x14));
                    return;
                } else {
                    botw::abi::call<void>(0x0344b168u, res_2,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x03486d80u, res_5,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x03489708u, res_5, 0x10549dd0u, 1.1920929e-07f);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02261ca0, &action_helper_02261ca0);

void action_helper_023e8e68(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    f32 fmv_10 = 0.0f;
    f32 fmv_11 = 0.0f;
    f32 fmv_12 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                    static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_10 = fval_3;
        fmv_11 = fval_4;
        fmv_12 = fval_2;
    } else {
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_4);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_2);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_5 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                         static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                         static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                        0.5f))));
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        fmv_10 = fval_8;
        fmv_11 = static_cast<f32>(
            fval_7 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                      static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                    0.5f)));
        fmv_12 = fval_9;
    }
    u32 val_13 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_14 = detail::readField<u32>(arg_p0, 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(fmv_12)));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fmv_11)));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(fmv_10)));
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
    f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x14,
                            static_cast<f32>(fval_17 * static_cast<f32>(fval_15 * fval_16)));
    detail::writeField<f32>(stack_buf.ptr(), 0x18,
                            static_cast<f32>(fval_18 * static_cast<f32>(fval_15 * fval_16)));
    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_19);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                            static_cast<f32>((-(fmv_11)) * static_cast<f32>(fval_15 * fval_16)));
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_20);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_21);
    botw::abi::call<void>(0x0295a214u, arg_p1, val_1, detail::addOffset(stack_buf.ptr(), 0x20),
                          0.100000001f);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x34);
}
BOTW_EXPORT(0x023e8e68, &action_helper_023e8e68);

void action_helper_0240dcf4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x02b73c60u, res_2, (res_2 + 0x4cu), fval_4);
        f32 fval_6 = detail::readField<f32>(arg_p0, 0x60);
        if (static_cast<f64>(fval_6) != static_cast<f64>(0.0f)) {
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_2), 0x4c);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(fval_7)));
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_2), 0x50);
            u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(fval_8)));
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_2), 0x54);
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fval_11)));
            u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
            botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(arg_p0, 0x3c), val_9);
            u32 val_14 = detail::readField<u32>(arg_p0, 0x38);
            f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
            botw::abi::call<void>(0x02b80f50u, detail::addOffset(arg_p0, 0x3c),
                                  detail::addOffset(arg_p0, 0x60),
                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x1u, fval_15);
            botw::abi::call<void>(0x02b81480u, detail::addOffset(arg_p0, 0x3c), res_2);
            return;
        } else {
            f32 fval_17 = detail::readField<f32>(arg_p0, 0x68);
            if (static_cast<f64>(fval_17) == static_cast<f64>(0.0f)) {
                u32 val_18 = detail::readField<u32>(arg_p0, 0x1c);
                f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
                botw::abi::call<void>(0x02b744a0u, res_2, fval_19);
                return;
            } else {
                f32 fval_20 = detail::readField<f32>(detail::globalPtr(res_2), 0x4c);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(fval_20)));
                f32 fval_21 = detail::readField<f32>(detail::globalPtr(res_2), 0x50);
                u32 val_22 = detail::readField<u32>(arg_p0, 0x0);
                u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(fval_21)));
                f32 fval_24 = detail::readField<f32>(detail::globalPtr(res_2), 0x54);
                u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_23);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_25);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fval_24)));
                u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_26);
                botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(arg_p0, 0x3c), val_22);
                u32 val_27 = detail::readField<u32>(arg_p0, 0x38);
                f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_27), 0x0);
                botw::abi::call<void>(0x02b80f50u, detail::addOffset(arg_p0, 0x3c),
                                      detail::addOffset(arg_p0, 0x60),
                                      detail::addOffset(stack_buf.ptr(), 0x14), 0x1u, fval_28);
                botw::abi::call<void>(0x02b81480u, detail::addOffset(arg_p0, 0x3c), res_2);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0240dcf4, &action_helper_0240dcf4);

void action_helper_02bd5ddc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x140);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        u32 res_2 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
        if (!(res_2 == 0x0u)) {
            f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_2), 0x55c);
            f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x560);
            f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_2), 0x550);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_2), 0x554);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_5 - fval_3));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_6 - fval_4));
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_2), 0x558);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_2), 0x564);
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, val_9);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_7 - fval_8));
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_10);
            detail::writeField<u32>(stack_buf.ptr(), 0x40, val_11);
            botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x2c),
                                  detail::addOffset(stack_buf.ptr(), 0x38));
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x44), 1.0f,
                                  fval_13, fval_12);
            f32 fval_14 = detail::readField<f32>(arg_p0, 0xa8);
            f32 fval_15 = detail::readField<f32>(arg_p0, 0xac);
            botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x50), 1.0f,
                                  fval_14, fval_15);
            botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x44));
            botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x20),
                                  detail::addOffset(stack_buf.ptr(), 0x50));
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            botw::abi::call<void>(
                0x02b900f4u, arg_p0,
                static_cast<f32>(std::fma(
                    static_cast<f64>(fval_23), static_cast<f64>(fval_22),
                    static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_18 * fval_20) +
                                                      static_cast<f32>(fval_19 * fval_21))))));
        }
    }
}
BOTW_EXPORT(0x02bd5ddc, &action_helper_02bd5ddc);

void action_helper_02be1750(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10463f38u);
    u32 res_2 = botw::abi::call<u32>(0x0378de50u, (gval_1 + 0x40u), 0x0u, 0x0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101bb458u);
    }
    u32 mval_7 = 0u;
    if (res_2 == 0x0u) {
        mval_7 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = res_2;
        } else {
            mval_5 = 0x0u;
        }
        mval_7 = mval_5;
    }
    u32 gval_8 = detail::readGlobal<u32>(0x10486d90u);
    if (!(gval_8 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486d90u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x101bb498u);
    }
    if (!(mval_7 == 0x0u)) {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(mval_7), 0xe8, 0xc, 0x10486d94u);
        if (!(res_9 == 0x0u)) {
            if (!(mval_7 == 0x0u)) {
                u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_7), 0xf4);
                botw::abi::call<void>(0x03488a84u, detail::addOffset(stack_buf.ptr(), 0x8), val_10);
                botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x8),
                                      detail::addOffset(arg_p0, 0xe4));
            }
        }
    }
}
BOTW_EXPORT(0x02be1750, &action_helper_02be1750);

void action_helper_02be7c94(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x1c2);
    if (static_cast<u32>(flag_1) != 0x0u) {
        if (static_cast<u32>(flag_1) != 0x1u) {
            if (static_cast<u32>(flag_1) != 0x2u) {
                if (static_cast<u32>(flag_1) != 0x3u) {
                    if (static_cast<u32>(flag_1) != 0x4u) {
                        botw::abi::call<void>(0x02be7890u, arg_p0);
                        detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                        botw::abi::call<void>(0x02be5f70u, detail::addOffset(arg_p0, 0x1c0), 0x1u);
                    } else {
                        botw::abi::call<void>(0x02be7624u, arg_p0);
                        detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                        botw::abi::call<void>(0x02be5f70u, detail::addOffset(arg_p0, 0x1c0), 0x1u);
                    }
                } else {
                    botw::abi::call<void>(0x02be7224u, arg_p0);
                    detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                    botw::abi::call<void>(0x02be5f70u, detail::addOffset(arg_p0, 0x1c0), 0x1u);
                }
            } else {
                botw::abi::call<void>(0x02be7110u, arg_p0);
                detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                botw::abi::call<void>(0x02be5f70u, detail::addOffset(arg_p0, 0x1c0), 0x1u);
            }
        } else {
            botw::abi::call<void>(0x02be70d4u, arg_p0);
            detail::writeField<f32>(arg_p0, 0x58, 1.0f);
            botw::abi::call<void>(0x02be5f70u, detail::addOffset(arg_p0, 0x1c0), 0x1u);
        }
    } else {
        botw::abi::call<void>(0x02be7098u, arg_p0);
        detail::writeField<f32>(arg_p0, 0x58, 1.0f);
        botw::abi::call<void>(0x02be5f70u, detail::addOffset(arg_p0, 0x1c0), 0x1u);
    }
}
BOTW_EXPORT(0x02be7c94, &action_helper_02be7c94);

void action_helper_02bf4018(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    botw::abi::call<void>(0x02bf3d3cu, arg_p0);
    botw::abi::call<void>(0x02c11390u, detail::addOffset(arg_p0, 0x40));
    u32 res_2 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_2), 0x550);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x554);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_2), 0x55c);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_2), 0x560);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_3 - fval_5));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_4 - fval_6));
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_2), 0x558);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_2), 0x564);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_9);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_7 - fval_8));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_11);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x38));
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x44), 1.0f, fval_13,
                              fval_12);
        f32 fval_14 = detail::readField<f32>(arg_p0, 0xa0);
        f32 fval_15 = detail::readField<f32>(arg_p0, 0xb8);
        botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x50), 1.0f, fval_14,
                              fval_15);
        botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x44));
        botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x50));
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        botw::abi::call<void>(
            0x02b900f4u, arg_p0,
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_22),
                         static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_20 * fval_18) +
                                                           static_cast<f32>(fval_21 * fval_19))))));
    }
}
BOTW_EXPORT(0x02bf4018, &action_helper_02bf4018);

void action_helper_022b4974() {
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x383c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3834, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x382c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x383d, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3830,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x381c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3828, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x4, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3824, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x0, 0x10073280u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0xc, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x8, 0x10073270u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x14, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x10, 0x100732a8u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x1c, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x18, 0x10073290u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x24, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3820, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x20, 0x10073288u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3838, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x2c, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x28, 0x10073278u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x34, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x30, 0x100732b4u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x3c, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x104b3840u), 0x38, 0x1007329cu);
    botw::abi::call<void>(0x0420ce6cu, 0x1046307cu);
}
BOTW_EXPORT(0x022b4974, &action_helper_022b4974);

u32 action_helper_0237adb0(void* arg_p0, u32 arg_u1) {
    u32 mval_12 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100937b0u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            if (detail::addOffset(arg_p0, 0x2c) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x2c), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x2c), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                if ((res_3 + 0x1cu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x1cu)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x1cu)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
            }
        }
        detail::writeField<u8>(arg_p0, 0x34, static_cast<u8>(0x0u));
        if (detail::addOffset(arg_p0, 0x38) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x38), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x38), 0x8, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x38), 0x4, 0.0f);
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_5 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
            }
        }
        detail::writeField<u8>(arg_p0, 0x44, static_cast<u8>(0x0u));
        detail::writeField<f32>(arg_p0, 0x48, 1.0f);
        mval_12 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x4cu);
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_6, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x100937b0u);
            if ((res_6 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x8, 0x0u);
                if (((res_6 + 0x10u) + 0x1cu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x10u) + 0x1cu)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x10u) + 0x1cu)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                    }
                }
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    if ((res_9 + 0x1cu) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x1cu)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x1cu)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_10 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        }
                    }
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_6), 0x34, static_cast<u8>(0x0u));
            if ((res_6 + 0x38u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_6 + 0x38u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_6 + 0x38u)), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_6 + 0x38u)), 0x4, 0.0f);
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x4, 0.0f);
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_6), 0x44, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::globalPtr(res_6), 0x48, 1.0f);
        }
        mval_12 = res_6;
    }
    return mval_12;
}
BOTW_EXPORT(0x0237adb0, &action_helper_0237adb0);

u32 action_helper_0238bc18(void* arg_p0, void* arg_p1) {
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, arg_p1);
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x0378dbbcu, arg_p1, val_2);
        if (res_3 == 0x0u) {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_5 = botw::abi::call<u32>(0x0378de50u, arg_p1, 0x0u, val_4);
            u32 gval_6 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_6 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10096440u);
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
            u32 mval_13 = 0u;
            if (mval_9 == 0x0u) {
                mval_13 = 0x0u;
            } else {
                u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_11 = botw::abi::call<u32>(0x0378af6cu, val_10);
                u32 mval_12 = 0u;
                if (res_11 != mval_9) {
                    mval_12 = 0x0u;
                } else {
                    mval_12 = 0x1u;
                }
                mval_13 = mval_12;
            }
            return (mval_13 & 0xffu);
        } else {
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x0238bc18, &action_helper_0238bc18);

void action_helper_02394c98(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    if (!(val_2 == 0x0u)) {
        s16 sval_3 = detail::readField<s16>(arg_p0, 0xa0);
        if (!(static_cast<u32>(static_cast<s32>(sval_3)) == 0xffffffffu)) {
            s16 sval_4 = detail::readField<s16>(arg_p0, 0xa2);
            if (!(static_cast<u32>(static_cast<s32>(sval_4)) == 0xffffffffu)) {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 mval_8 = 0u;
                if (static_cast<u32>(static_cast<s32>(sval_3)) >= val_5) {
                    mval_8 = 0x0u;
                } else {
                    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0x24);
                    u32 val_7 = detail::readGuest<u32>(
                        ((static_cast<u32>(static_cast<s32>(sval_3)) << 2u) & 0xfffffffcu) + val_6);
                    mval_8 = val_7;
                }
                u32 val_9 = detail::readField<u32>(detail::globalPtr(mval_8), 0x0);
                detail::vcallAt<void>(detail::globalPtr(val_9), 0x74, 0x74,
                                      detail::addOffset(stack_buf.ptr(), 0x2c),
                                      static_cast<u32>(static_cast<s32>(sval_4)));
                f32 gfval_10 = detail::readGlobal<f32>(0x10549de8u);
                f32 gfval_11 = detail::readGlobal<f32>(0x10549decu);
                f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x48);
                f32 gfval_13 = detail::readGlobal<f32>(0x10549df0u);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(gfval_10 * 2.5f));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(gfval_11 * 2.5f));
                u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x38);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, val_14);
                f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x58);
                u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(gfval_13 * 2.5f));
                u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_15);
                f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_18);
                f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, val_17);
                f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                u32 val_24 = detail::readField<u32>(arg_p0, 0x0);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_16 + fval_21));
                detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_19 + fval_22));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_20 + fval_23));
                botw::abi::call<void>(0x02b53964u, detail::addOffset(arg_p0, 0x70), val_24,
                                      detail::addOffset(stack_buf.ptr(), 0x8), 6.0f);
            }
        }
    }
}
BOTW_EXPORT(0x02394c98, &action_helper_02394c98);

void action_helper_023f9ebc(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100a9664u, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x25c);
    detail::writeField<f32>(arg_p0, 0x7c, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x260);
    detail::writeField<f32>(arg_p0, 0x80, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x264);
    detail::writeField<f32>(arg_p0, 0x80, 0.0f);
    detail::writeField<f32>(arg_p0, 0x84, fval_5);
    f32 fmv_9 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_3), static_cast<f64>(fval_3),
              static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))) > static_cast<f64>(0.0f))) {
        fmv_9 = static_cast<f32>(std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                          static_cast<f64>(static_cast<f32>(fval_5 * fval_5))));
    } else {
        f32 fval_6 = detail::readField<f32>(arg_p0, 0x7c);
        f32 fval_7 = detail::readField<f32>(arg_p0, 0x80);
        f32 fval_8 = detail::readField<f32>(arg_p0, 0x84);
        detail::writeField<f32>(
            arg_p0, 0x7c,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x80,
            static_cast<f32>(
                fval_7 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x84,
            static_cast<f32>(
                fval_8 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        0.5f))));
        fmv_9 = static_cast<f32>(
            static_cast<f32>(std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                      static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                 static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                   static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                    0.5f)));
    }
    detail::writeField<f32>(arg_p0, 0x54, -1.0f);
    u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(arg_p0, 0x48, fmv_9);
    detail::writeField<f32>(arg_p0, 0x4c, fmv_9);
    detail::writeField<u32>(arg_p0, 0x88, 0x0u);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(arg_p0, 0x58), val_10);
    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x0294f720u, val_12, 0x4u, detail::addOffset(arg_p0, 0x30));
}
BOTW_EXPORT(0x023f9ebc, &action_helper_023f9ebc);

void action_helper_022e23c4(void* arg_p0, void* arg_p1, f32 arg_f0, f32 arg_f1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, arg_f1);
    if (static_cast<f64>(arg_f0) < static_cast<f64>(0.0f)) {
        u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(fval_2)));
        botw::abi::call<void>(0x037945e8u, arg_p1, detail::addOffset(stack_buf.ptr(), 0xc),
                              static_cast<f32>(fval_2 * 0.100000001f));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x44);
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (static_cast<u32>(flag_5) != 0x0u) {
        } else {
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fval_6)));
            botw::abi::call<void>(0x03794188u, arg_p1, detail::addOffset(stack_buf.ptr(), 0x10));
        }
        botw::abi::call<void>(0x03793fccu, arg_p1);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
        (void)detail::readField<f32>(arg_p1, 0x0);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
        botw::abi::call<void>(0x03713060u, val_11, 0xau);
    } else {
        u32 val_12 = detail::readField<u32>(arg_p0, 0x2c);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
        botw::abi::call<void>(0x037945e8u, arg_p1, val_12,
                              static_cast<f32>(fval_13 * 0.100000001f));
        u32 val_15 = detail::readField<u32>(arg_p0, 0x44);
        u8 flag_16 = detail::readField<u8>(detail::globalPtr(val_15), 0x0);
        if (static_cast<u32>(flag_16) != 0x0u) {
            botw::abi::call<void>(0x03793fccu, arg_p1);
            u32 val_17 = detail::readField<u32>(arg_p0, 0x0);
            (void)detail::readField<f32>(arg_p1, 0x0);
            u32 val_19 = detail::readField<u32>(detail::globalPtr(val_17), 0x394);
            botw::abi::call<void>(0x03713060u, val_19, 0xau);
        } else {
            botw::abi::call<void>(0x037941a4u, arg_p1, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03793fccu, arg_p1);
            u32 val_21 = detail::readField<u32>(arg_p0, 0x0);
            (void)detail::readField<f32>(arg_p1, 0x0);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(val_21), 0x394);
            botw::abi::call<void>(0x03713060u, val_23, 0xau);
        }
    }
}
BOTW_EXPORT(0x022e23c4, &action_helper_022e23c4);

void action_helper_0236c318(void* arg_p0, void* arg_p1) {
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10090f70u);
    }
    if (val_2 == 0x0u) {
        detail::writeField<f32>(arg_p1, 0x0, 1.0f);
        detail::writeField<f32>(arg_p1, 0x4, 0.0f);
        detail::writeField<f32>(arg_p1, 0x8, 0.0f);
        detail::writeField<f32>(arg_p1, 0xc, 0.0f);
        detail::writeField<f32>(arg_p1, 0x28, 1.0f);
        detail::writeField<f32>(arg_p1, 0x2c, 0.0f);
        detail::writeField<f32>(arg_p1, 0x10, 0.0f);
        detail::writeField<f32>(arg_p1, 0x14, 1.0f);
        detail::writeField<f32>(arg_p1, 0x18, 0.0f);
        detail::writeField<f32>(arg_p1, 0x1c, 0.0f);
        detail::writeField<f32>(arg_p1, 0x20, 0.0f);
        detail::writeField<f32>(arg_p1, 0x24, 0.0f);
        return;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (res_3 == 0x0u) {
            detail::writeField<f32>(arg_p1, 0x0, 1.0f);
            detail::writeField<f32>(arg_p1, 0x4, 0.0f);
            detail::writeField<f32>(arg_p1, 0x8, 0.0f);
            detail::writeField<f32>(arg_p1, 0xc, 0.0f);
            detail::writeField<f32>(arg_p1, 0x28, 1.0f);
            detail::writeField<f32>(arg_p1, 0x2c, 0.0f);
            detail::writeField<f32>(arg_p1, 0x10, 0.0f);
            detail::writeField<f32>(arg_p1, 0x14, 1.0f);
            detail::writeField<f32>(arg_p1, 0x18, 0.0f);
            detail::writeField<f32>(arg_p1, 0x1c, 0.0f);
            detail::writeField<f32>(arg_p1, 0x20, 0.0f);
            detail::writeField<f32>(arg_p1, 0x24, 0.0f);
            return;
        } else {
            if (val_2 != 0x0u) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x550);
                if (!(val_4 == 0x0u)) {
                    botw::abi::call<void>(0x02b0cdfcu, val_4, arg_p1,
                                          detail::addOffset(arg_p0, 0x48));
                }
                return;
            } else {
                detail::writeField<f32>(arg_p1, 0x0, 1.0f);
                detail::writeField<f32>(arg_p1, 0x4, 0.0f);
                detail::writeField<f32>(arg_p1, 0x8, 0.0f);
                detail::writeField<f32>(arg_p1, 0xc, 0.0f);
                detail::writeField<f32>(arg_p1, 0x28, 1.0f);
                detail::writeField<f32>(arg_p1, 0x2c, 0.0f);
                detail::writeField<f32>(arg_p1, 0x10, 0.0f);
                detail::writeField<f32>(arg_p1, 0x14, 1.0f);
                detail::writeField<f32>(arg_p1, 0x18, 0.0f);
                detail::writeField<f32>(arg_p1, 0x1c, 0.0f);
                detail::writeField<f32>(arg_p1, 0x20, 0.0f);
                detail::writeField<f32>(arg_p1, 0x24, 0.0f);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0236c318, &action_helper_0236c318);

void action_helper_02bd9f30(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x174, static_cast<u8>(0x1u));
    u32 res_1 = botw::abi::call<u32>(0x02bd9e58u, arg_p0);
    if (res_1 == 0x0u) {
        u32 res_2 = botw::abi::call<u32>(0x02bd9ee8u, arg_p0);
        u32 mval_3 = 0u;
        if (res_2 == 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x2u;
        }
        detail::writeField<u8>(arg_p0, 0x3a0, static_cast<u8>(mval_3));
        f32 gfval_4 = detail::readGlobal<f32>(0x10549dd0u);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x9c);
        detail::writeField<f32>(arg_p0, 0x208, gfval_4);
        f32 gfval_6 = detail::readGlobal<f32>(0x10549dd4u);
        detail::writeField<f32>(arg_p0, 0x20c, gfval_6);
        f32 gfval_7 = detail::readGlobal<f32>(0x10549dd8u);
        detail::writeField<f32>(arg_p0, 0x214, 0.0f);
        detail::writeField<f32>(arg_p0, 0x210, gfval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<f32>(arg_p0, 0x38c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x380, fval_8);
        detail::writeField<f32>(arg_p0, 0x388, 0.0f);
        detail::writeField<u8>(arg_p0, 0x398, static_cast<u8>(0x0u));
        detail::writeField<u8>(arg_p0, 0x390, static_cast<u8>(0x0u));
        detail::writeField<f32>(arg_p0, 0x39c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x394, 0.0f);
    } else {
        detail::writeField<u8>(arg_p0, 0x3a0, static_cast<u8>(0x0u));
        f32 gfval_9 = detail::readGlobal<f32>(0x10549dd0u);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x9c);
        detail::writeField<f32>(arg_p0, 0x208, gfval_9);
        f32 gfval_11 = detail::readGlobal<f32>(0x10549dd4u);
        detail::writeField<f32>(arg_p0, 0x20c, gfval_11);
        f32 gfval_12 = detail::readGlobal<f32>(0x10549dd8u);
        detail::writeField<f32>(arg_p0, 0x214, 0.0f);
        detail::writeField<f32>(arg_p0, 0x210, gfval_12);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
        detail::writeField<u8>(arg_p0, 0x390, static_cast<u8>(0x0u));
        detail::writeField<f32>(arg_p0, 0x380, fval_13);
        detail::writeField<f32>(arg_p0, 0x394, 0.0f);
        detail::writeField<u8>(arg_p0, 0x398, static_cast<u8>(0x0u));
        detail::writeField<f32>(arg_p0, 0x39c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x388, 0.0f);
        detail::writeField<f32>(arg_p0, 0x38c, 0.0f);
    }
}
BOTW_EXPORT(0x02bd9f30, &action_helper_02bd9f30);

void action_helper_032d49a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    if (!(static_cast<u32>(flag_2) != 0x0u)) {
        botw::abi::call<void>(0x03713060u, val_4, 0xeu);
    }
    u32 val_6 = detail::readField<u32>(arg_p0, 0x14);
    u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
    if (!(static_cast<u32>(flag_7) != 0x0u)) {
        botw::abi::call<void>(0x03713120u, val_4, 0x42u, 0x3u);
    }
    u32 val_9 = detail::readField<u32>(arg_p0, 0x18);
    u8 flag_10 = detail::readField<u8>(detail::globalPtr(val_9), 0x0);
    if (!(static_cast<u32>(flag_10) != 0x0u)) {
        botw::abi::call<void>(0x03713120u, val_4, 0x42u, 0xcu);
    }
    botw::abi::call<void>(0x03713060u, val_4, 0x1u);
    botw::abi::call<void>(0x03713060u, val_4, 0x2u);
    botw::abi::call<void>(0x03713060u, val_4, 0x9u);
}
BOTW_EXPORT(0x032d49a0, &action_helper_032d49a0);

void action_helper_0207b4ec(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x5c);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_3) == static_cast<u32>(gflag_2)) {
        u32 val_4 = detail::readField<u32>(arg_p1, 0x0);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x214);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_6);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_4), 0x224);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_8);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(arg_p0, 0x0, val_7);
        detail::writeField<u32>(arg_p0, 0x4, val_9);
        detail::writeField<u32>(arg_p0, 0x8, val_10);
        return;
    } else {
        u32 val_11 = detail::readField<u32>(arg_p1, 0x0);
        u32 res_12 =
            botw::abi::call<u32>(0x037b13f4u, val_11, detail::addOffset(stack_buf.ptr(), 0x20));
        if (res_12 != 0x0u) {
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_13);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_14);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_15);
            botw::abi::call<void>(0x0207b3e0u, arg_p1);
            if (!(detail::addOffset(arg_p1, 0x58) == nullptr)) {
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            }
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(arg_p0, 0x0, val_16);
            u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(arg_p0, 0x8, val_17);
            detail::writeField<u32>(arg_p0, 0x4, val_18);
            return;
        } else {
            u32 val_19 = detail::readField<u32>(arg_p1, 0x0);
            f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_20);
            f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_19), 0x214);
            u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_21);
            f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_19), 0x224);
            u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_23);
            u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(arg_p0, 0x0, val_22);
            detail::writeField<u32>(arg_p0, 0x4, val_24);
            detail::writeField<u32>(arg_p0, 0x8, val_25);
            return;
        }
    }
}
BOTW_EXPORT(0x0207b4ec, &action_helper_0207b4ec);

u32 action_helper_02112390(void* arg_p0, u32 arg_u1) {
    u32 mval_20 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x023099fcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10024604u);
        if (detail::addOffset(arg_p0, 0x3c) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x3c), 0x0, 0x0u);
            if (detail::addOffset(arg_p0, 0x40) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x40), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x40), 0x4, 0x10263910u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x48) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x48), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x48), 0x4, 0x10263910u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x50) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x4, 0x10263910u);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_4 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x3c), 0x20, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x3c), 0x1c, 0x0u);
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!(res_5 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                if ((res_5 + 0x4u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x4u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x4u)), 0x4, 0x10263910u);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_6 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x10263910u);
                    }
                }
                if ((res_5 + 0xcu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0xcu)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0xcu)), 0x4, 0x10263910u);
                } else {
                    u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_7 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x10263910u);
                    }
                }
                if ((res_5 + 0x14u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x14u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_5 + 0x14u)), 0x4, 0x10263910u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_5), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_5), 0x1c, 0x0u);
            }
        }
        u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(arg_p0, 0x60, 0x0u);
        botw::abi::call<void>(0x02b13314u, detail::addOffset(arg_p0, 0x64), val_9);
        mval_20 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0xfcu);
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x023099fcu, res_10, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x10024604u);
            if ((res_10 + 0x3cu) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x3cu)), 0x0, 0x0u);
                if (((res_10 + 0x3cu) + 0x4u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x3cu) + 0x4u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x3cu) + 0x4u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_12 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x10263910u);
                    }
                }
                if (((res_10 + 0x3cu) + 0xcu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x3cu) + 0xcu)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x3cu) + 0xcu)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_13 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                    }
                }
                if (((res_10 + 0x3cu) + 0x14u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x3cu) + 0x14u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x3cu) + 0x14u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_14 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x3cu)), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x3cu)), 0x1c, 0x0u);
            } else {
                u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!(res_15 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_15), 0x0, 0x0u);
                    if ((res_15 + 0x4u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_15 + 0x4u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_15 + 0x4u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_16 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_15 + 0xcu) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_15 + 0xcu)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_15 + 0xcu)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_17 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_17), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_17), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_15 + 0x14u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_15 + 0x14u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_15 + 0x14u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_18 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_18 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_18), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_18), 0x4, 0x10263910u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_15), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_15), 0x1c, 0x0u);
                }
            }
            u32 val_19 = detail::readField<u32>(detail::globalPtr(res_10), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_10), 0x60, 0x0u);
            botw::abi::call<void>(0x02b13314u, (res_10 + 0x64u), val_19);
        }
        mval_20 = res_10;
    }
    return mval_20;
}
BOTW_EXPORT(0x02112390, &action_helper_02112390);

u32 action_helper_02322528(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x48);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_5);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_8);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_3), 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_11 - fval_9));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_12 - fval_10));
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_3), 0x8);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_15);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_13 - fval_14));
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    u32 val_17 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_16);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_18);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
    if (static_cast<f64>(fval_19) < static_cast<f64>(0.0f)) {
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fmv_23 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                           static_cast<f64>(static_cast<f32>(fval_20 * fval_20))))) >
              static_cast<f64>(0.0f))) {
            fmv_23 = 0.0f;
        } else {
            fmv_23 = static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                       static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))) *
                        static_cast<f32>((
                            1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                 static_cast<f64>(static_cast<f32>(fval_20 * fval_20))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                   static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))) *
                    0.5f));
        }
        u32 val_24 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
        if (!(static_cast<f64>(static_cast<f32>(
                  fmv_23 * static_cast<f32>(
                               std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))) >
              static_cast<f64>(fval_25))) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    } else {
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        if (static_cast<f64>(std::fabs(fval_26)) > static_cast<f64>(fval_19)) {
            return 0x0u;
        } else {
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fmv_30 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                               static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))) >
                  static_cast<f64>(0.0f))) {
                fmv_30 = 0.0f;
            } else {
                fmv_30 = static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                     static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                     static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                     static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                       static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) *
                        0.5f));
            }
            u32 val_31 = detail::readField<u32>(arg_p0, 0x18);
            f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_31), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(
                      fmv_30 * static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                   static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))) >
                  static_cast<f64>(fval_32))) {
                return 0x1u;
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x02322528, &action_helper_02322528);

u32 action_helper_02325228(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x60);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_5);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_8);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_3), 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_11 - fval_9));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_12 - fval_10));
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_3), 0x8);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_15);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_13 - fval_14));
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    u32 val_17 = detail::readField<u32>(arg_p0, 0x34);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_16);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_18);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
    if (static_cast<f64>(fval_19) < static_cast<f64>(0.0f)) {
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fmv_23 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                           static_cast<f64>(static_cast<f32>(fval_20 * fval_20))))) >
              static_cast<f64>(0.0f))) {
            fmv_23 = 0.0f;
        } else {
            fmv_23 = static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                       static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))) *
                        static_cast<f32>((
                            1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                      static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                 static_cast<f64>(static_cast<f32>(fval_20 * fval_20))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                   static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))))) *
                    0.5f));
        }
        u32 val_24 = detail::readField<u32>(arg_p0, 0x30);
        f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
        if (!(static_cast<f64>(static_cast<f32>(
                  fmv_23 * static_cast<f32>(
                               std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(fval_20 * fval_20)))))) >
              static_cast<f64>(fval_25))) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    } else {
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        if (static_cast<f64>(std::fabs(fval_26)) > static_cast<f64>(fval_19)) {
            return 0x0u;
        } else {
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fmv_30 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                               static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))) >
                  static_cast<f64>(0.0f))) {
                fmv_30 = 0.0f;
            } else {
                fmv_30 = static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                     static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                     static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                     static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                       static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) *
                        0.5f));
            }
            u32 val_31 = detail::readField<u32>(arg_p0, 0x30);
            f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_31), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(
                      fmv_30 * static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                   static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))) >
                  static_cast<f64>(fval_32))) {
                return 0x1u;
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x02325228, &action_helper_02325228);

void action_helper_023c6d10(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x114);
    u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, (res_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x10);
    u32 res_4 = detail::vcallAt<u32>(arg_p0, 0xc, 0x124);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    botw::abi::call<void>(0x0294d048u, val_5, 0x0u, res_1, arg_u1, 0x0u, res_4, 0x1u, 0x0u,
                          static_cast<f32>((dval_3 - 4503601774854144.0)), 1.0f);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_8 = botw::abi::call<u32>(0x03799d7cu, val_7);
    if (!(res_8 == 0x0u)) {
        botw::abi::call<void>(0x031983c8u, res_8, 0x1u);
    }
}
BOTW_EXPORT(0x023c6d10, &action_helper_023c6d10);

void action_helper_023e8f78(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    f32 fmv_11 = 0.0f;
    f32 fmv_12 = 0.0f;
    f32 fmv_13 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                    static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_11 = fval_3;
        fmv_12 = fval_4;
        fmv_13 = fval_2;
    } else {
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_4);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_3);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_2);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_5 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                         static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_2 * fval_2))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                         static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                        0.5f))));
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        fmv_11 = fval_8;
        fmv_12 = static_cast<f32>(
            fval_7 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                      static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))))))))) *
                    0.5f)));
        fmv_13 = fval_9;
    }
    u32 val_14 = detail::readField<u32>(arg_p0, 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(fmv_11)));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(fmv_13)));
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fmv_12)));
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_15 * fval_17));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_16 * fval_17));
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>((-(fmv_12)) * fval_17));
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_19);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_20);
    botw::abi::call<void>(0x0295a214u, arg_p1, val_1, detail::addOffset(stack_buf.ptr(), 0x20),
                          0.100000001f);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x34);
}
BOTW_EXPORT(0x023e8f78, &action_helper_023e8f78);

void action_helper_0243fd98(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x8c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    u32 gval_3 = detail::readGlobal<u32>(0x10549df0u);
    u32 gval_4 = detail::readGlobal<u32>(0x10549de8u);
    u32 gval_5 = detail::readGlobal<u32>(0x10549decu);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, gval_5);
    u32 gval_6 = detail::readGlobal<u32>(0x10549dd0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, gval_4);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_6);
    u32 gval_8 = detail::readGlobal<u32>(0x10549dd8u);
    u32 gval_9 = detail::readGlobal<u32>(0x10549dd4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_9);
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>((-(fval_1)))) {
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                static_cast<f32>(fval_11 * static_cast<f32>(fval_7 / fval_1)));
        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                static_cast<f32>(fval_12 * static_cast<f32>(fval_7 / fval_1)));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_13);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_14);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                static_cast<f32>(fval_10 * static_cast<f32>(fval_7 / fval_1)));
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_16);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_17);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(arg_p0, 0x5c, fval_16);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_18);
        detail::writeField<f32>(arg_p0, 0x70, fval_18);
        detail::writeField<f32>(arg_p0, 0x64, fval_18);
        detail::writeField<f32>(arg_p0, 0x68, fval_16);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_15);
        detail::writeField<f32>(arg_p0, 0x60, fval_15);
        detail::writeField<f32>(arg_p0, 0x6c, fval_15);
    } else {
        if (static_cast<f64>((-(fval_1))) > static_cast<f64>(1.1920929e-07f)) {
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                    static_cast<f32>(fval_20 * static_cast<f32>(fval_7 / fval_1)));
            detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                    static_cast<f32>(fval_21 * static_cast<f32>(fval_7 / fval_1)));
            u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, val_22);
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_23);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                    static_cast<f32>(fval_19 * static_cast<f32>(fval_7 / fval_1)));
            u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_25);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, val_26);
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            detail::writeField<f32>(arg_p0, 0x5c, fval_25);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_27);
            detail::writeField<f32>(arg_p0, 0x70, fval_27);
            detail::writeField<f32>(arg_p0, 0x64, fval_27);
            detail::writeField<f32>(arg_p0, 0x68, fval_25);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_24);
            detail::writeField<f32>(arg_p0, 0x60, fval_24);
            detail::writeField<f32>(arg_p0, 0x6c, fval_24);
        } else {
            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(arg_p0, 0x64, fval_28);
            f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(arg_p0, 0x5c, fval_29);
            detail::writeField<f32>(arg_p0, 0x60, fval_30);
            detail::writeField<f32>(arg_p0, 0x70, fval_28);
            detail::writeField<f32>(arg_p0, 0x6c, fval_30);
            detail::writeField<f32>(arg_p0, 0x68, fval_29);
        }
    }
}
BOTW_EXPORT(0x0243fd98, &action_helper_0243fd98);

f32 action_helper_02c72348(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x914);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x19b8);
    if (val_2 != 0x1u) {
        if (val_2 != 0x2u) {
            if (val_3 != 0x1u) {
                if (val_3 != 0x2u) {
                    if (val_3 != 0x3u) {
                        return 1.0f;
                    } else {
                        u32 val_4 = detail::readField<u32>(arg_p0, 0x1c);
                        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
                        return fval_5;
                    }
                } else {
                    u32 val_6 = detail::readField<u32>(arg_p0, 0x18);
                    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
                    return fval_7;
                }
            } else {
                u32 val_8 = detail::readField<u32>(arg_p0, 0x14);
                f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
                return fval_9;
            }
        } else {
            if (val_3 != 0x1u) {
                if (val_3 != 0x2u) {
                    if (val_3 != 0x3u) {
                        if (val_3 != 0x4u) {
                            if (val_3 != 0x5u) {
                                return 1.0f;
                            } else {
                                u32 val_10 = detail::readField<u32>(arg_p0, 0x3c);
                                f32 fval_11 =
                                    detail::readField<f32>(detail::globalPtr(val_10), 0x0);
                                return fval_11;
                            }
                        } else {
                            u32 val_12 = detail::readField<u32>(arg_p0, 0x38);
                            f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
                            return fval_13;
                        }
                    } else {
                        u32 val_14 = detail::readField<u32>(arg_p0, 0x34);
                        f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
                        return fval_15;
                    }
                } else {
                    u32 val_16 = detail::readField<u32>(arg_p0, 0x30);
                    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
                    return fval_17;
                }
            } else {
                u32 val_18 = detail::readField<u32>(arg_p0, 0x2c);
                f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
                return fval_19;
            }
        }
    } else {
        if (val_3 != 0x1u) {
            if (val_3 != 0x2u) {
                if (val_3 != 0x3u) {
                    return 1.0f;
                } else {
                    u32 val_20 = detail::readField<u32>(arg_p0, 0x28);
                    f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_20), 0x0);
                    return fval_21;
                }
            } else {
                u32 val_22 = detail::readField<u32>(arg_p0, 0x24);
                f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
                return fval_23;
            }
        } else {
            u32 val_24 = detail::readField<u32>(arg_p0, 0x20);
            f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
            return fval_25;
        }
    }
}
BOTW_EXPORT(0x02c72348, &action_helper_02c72348);

void action_helper_020e5184(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x34);
    detail::writeField<f32>(arg_p0, 0xb0, fval_2);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x4c);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x1c);
    detail::writeField<f32>(
        arg_p0, 0xb0,
        static_cast<f32>(
            std::fma(static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_4 / 20.0f) - 1.0f)),
                     static_cast<f64>(fval_6), static_cast<f64>(fval_2))));
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_4 / 20.0f) - 1.0f)),
              static_cast<f64>(fval_6), static_cast<f64>(fval_2)))) < static_cast<f64>(0.0f))) {
        f32 fmv_9 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_4 / 20.0f) - 1.0f)),
                  static_cast<f64>(fval_6), static_cast<f64>(fval_2)))) >
              static_cast<f64>(fval_8))) {
            fmv_9 = static_cast<f32>(std::fma(
                static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_4 / 20.0f) - 1.0f)),
                static_cast<f64>(fval_6), static_cast<f64>(fval_2)));
        } else {
            fmv_9 = fval_8;
        }
        detail::writeField<f32>(arg_p0, 0xb0, fmv_9);
    } else {
        detail::writeField<f32>(arg_p0, 0xb0, 0.0f);
    }
    u32 val_10 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    u32 val_12 = detail::readField<u32>(arg_p0, 0x28);
    detail::writeField<f32>(arg_p0, 0xac, std::fabs(fval_11));
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
    detail::writeField<f32>(arg_p0, 0xb4, 0.0f);
    detail::writeField<f32>(arg_p0, 0xbc, 0.0f);
    detail::writeField<f32>(arg_p0, 0xb8, fval_13);
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>((-(std::fabs(fval_11))))) {
        f32 fval_14 = detail::readField<f32>(arg_p0, 0xb0);
        if (!(static_cast<f64>(-1.1920929e-07f) > static_cast<f64>((-(fval_14))))) {
            if (!(static_cast<f64>((-(fval_14))) > static_cast<f64>(1.1920929e-07f))) {
                f32 fval_15 = detail::readField<f32>(arg_p0, 0xb8);
                detail::writeField<f32>(arg_p0, 0xb0, std::fabs(fval_15));
            }
        }
    } else {
        if (!(static_cast<f64>((-(std::fabs(fval_11)))) > static_cast<f64>(1.1920929e-07f))) {
            f32 fval_16 = detail::readField<f32>(arg_p0, 0x64);
            detail::writeField<f32>(arg_p0, 0xb0, fval_16);
            if (!(static_cast<f64>(-1.1920929e-07f) > static_cast<f64>((-(fval_16))))) {
                if (!(static_cast<f64>((-(fval_16))) > static_cast<f64>(1.1920929e-07f))) {
                    f32 fval_17 = detail::readField<f32>(arg_p0, 0xb8);
                    detail::writeField<f32>(arg_p0, 0xb0, std::fabs(fval_17));
                }
            }
        } else {
            f32 fval_18 = detail::readField<f32>(arg_p0, 0xb0);
            if (!(static_cast<f64>(-1.1920929e-07f) > static_cast<f64>((-(fval_18))))) {
                if (!(static_cast<f64>((-(fval_18))) > static_cast<f64>(1.1920929e-07f))) {
                    f32 fval_19 = detail::readField<f32>(arg_p0, 0xb8);
                    detail::writeField<f32>(arg_p0, 0xb0, std::fabs(fval_19));
                }
            }
        }
    }
    detail::writeField<f32>(arg_p0, 0xec, 0.0f);
    detail::writeField<u8>(arg_p0, 0xe8, static_cast<u8>(0x1u));
}
BOTW_EXPORT(0x020e5184, &action_helper_020e5184);

u32 action_helper_02111a04(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x3e);
    if (static_cast<u32>(flag_1) != 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 =
            detail::vcallAt<u32>(arg_p0, 0xc, 0x13c, detail::addOffset(stack_buf.ptr(), 0x8));
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            u32 val_3 = detail::readField<u32>(arg_p0, 0x30);
            detail::writeField<u8>(arg_p0, 0x3e, static_cast<u8>(0x1u));
            botw::abi::call<void>(0x03488a30u, val_3);
            f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_4);
            f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            u32 val_7 = detail::readField<u32>(arg_p0, 0x30);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_6);
            detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_5);
            botw::abi::call<void>(0x03489a80u, val_7, detail::addOffset(stack_buf.ptr(), 0x14),
                                  1.1920929e-07f);
            u32 val_8 = detail::readField<u32>(arg_p0, 0x34);
            botw::abi::call<void>(0x03489a80u, val_8, detail::addOffset(stack_buf.ptr(), 0x14),
                                  1.1920929e-07f);
            u32 val_9 = detail::readField<u32>(arg_p0, 0x38);
            if (!(val_9 == 0x0u)) {
                botw::abi::call<void>(0x03489a80u, val_9, detail::addOffset(stack_buf.ptr(), 0x14),
                                      1.1920929e-07f);
            }
            return 0x1u;
        }
    }
}
BOTW_EXPORT(0x02111a04, &action_helper_02111a04);

u32 action_helper_021819e8(void* arg_p0, u32 arg_u1) {
    u32 mval_12 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x14, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x10038530u);
        detail::writeField<u32>(arg_p0, 0x10, 0x0u);
        if (detail::addOffset(arg_p0, 0x18) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x0, 0x0u);
            if (detail::addOffset(arg_p0, 0x28) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                if ((res_3 + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x10u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
            }
        }
        if (!(detail::addOffset(arg_p0, 0x30) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        if (!(detail::addOffset(arg_p0, 0x3c) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        detail::writeField<f32>(arg_p0, 0x48, 0.0f);
        detail::writeField<f32>(arg_p0, 0x4c, 1.0f);
        mval_12 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x50u);
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_6, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_6), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x10038530u);
            detail::writeField<u32>(detail::globalPtr(res_6), 0x10, 0x0u);
            if ((res_6 + 0x18u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x18u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x18u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x18u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x18u)), 0x0, 0x0u);
                if (((res_6 + 0x18u) + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x18u) + 0x10u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x18u) + 0x10u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                    }
                }
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
                    if ((res_9 + 0x10u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x10u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_10 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        }
                    }
                }
            }
            if (!((res_6 + 0x30u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            if (!((res_6 + 0x3cu) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            detail::writeField<f32>(detail::globalPtr(res_6), 0x48, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_6), 0x4c, 1.0f);
        }
        mval_12 = res_6;
    }
    return mval_12;
}
BOTW_EXPORT(0x021819e8, &action_helper_021819e8);

void action_helper_0218fd30(void* arg_p0, void* arg_p1) {
    if (arg_p1 == nullptr) {
        return;
    } else {
        u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_1 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003abbcu);
        }
        if (val_2 == 0x0u) {
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
            if (res_3 == 0x0u) {
                return;
            } else {
                if (val_2 == 0x0u) {
                    return;
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0218f154u, arg_p0);
                    if (res_4 == 0x0u) {
                        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
                        detail::writeField<f32>(arg_p1, 0x0, fval_5);
                        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
                        detail::writeField<f32>(arg_p1, 0x4, fval_6);
                        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
                        detail::writeField<f32>(arg_p1, 0x8, fval_7);
                        return;
                    } else {
                        u32 res_8 = botw::abi::call<u32>(0x024a15ecu, val_2);
                        f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_8), 0x0);
                        detail::writeField<f32>(arg_p1, 0x0, fval_9);
                        f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_8), 0x4);
                        detail::writeField<f32>(arg_p1, 0x4, fval_10);
                        f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_8), 0x8);
                        detail::writeField<f32>(arg_p1, 0x8, fval_11);
                        return;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0218fd30, &action_helper_0218fd30);

u32 action_helper_02250154(void* arg_p0, u32 arg_u1) {
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10061c9cu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            if (detail::addOffset(arg_p0, 0x28) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x20, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                if ((res_3 + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_3), 0x20, 0x0u);
            }
        }
        detail::writeField<u32>(arg_p0, 0x34, 0x0u);
        if (!(detail::addOffset(arg_p0, 0x38) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        if (!(detail::addOffset(arg_p0, 0x5c) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x80));
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x8cu);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x10061c9cu);
            if ((res_7 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x4, 0x0u);
                if (((res_7 + 0x10u) + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0x18u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0x18u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_9 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x20, 0x0u);
            } else {
                u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!(res_10 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x0u);
                    if ((res_10 + 0x18u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_10 + 0x18u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_10 + 0x18u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_11 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x10263a00u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_10), 0x20, 0x0u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_7), 0x34, 0x0u);
            if (!((res_7 + 0x38u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            if (!((res_7 + 0x5cu) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            botw::abi::call<void>(0x03793f2cu, (res_7 + 0x80u));
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x02250154, &action_helper_02250154);

void action_helper_0226d2c8(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, arg_u1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x10067dd0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0x10067de0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10067dc0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x10067df0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10067dc8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10263910u);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_6 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc,
                            detail::guestAddrOf(detail::addOffset(arg_p0, 0x24)));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_1);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_11);
    botw::abi::call<void>(
        0x02b12268u, detail::addOffset(arg_p0, 0x34), val_4,
        detail::addOffset(stack_buf.ptr(), 0x14), detail::addOffset(stack_buf.ptr(), 0x1c),
        detail::addOffset(stack_buf.ptr(), 0x24), detail::addOffset(stack_buf.ptr(), 0x2c),
        detail::addOffset(stack_buf.ptr(), 0x34), detail::addOffset(stack_buf.ptr(), 0x3c), fval_10,
        fval_9, fval_7, fval_8);
    f32 fres_13 = detail::vcallAt<f32>(arg_p0, 0xc, 0x10c);
    botw::abi::call<void>(0x0226d2c0u, arg_p0, fres_13);
}
BOTW_EXPORT(0x0226d2c8, &action_helper_0226d2c8);

void action_helper_023d2728(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10487aa4u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a34c0u);
    }
    if (val_2 == 0x0u) {
        botw::abi::call<void>(0x037b4dd0u, arg_p0, 0x10487aa0u, 0x10487aa4u);
        return;
    } else {
        u32 res_3 =
            detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10487aa0u, 0x10487aa4u);
        if (res_3 == 0x0u) {
            botw::abi::call<void>(0x037b4dd0u, res_3);
            return;
        } else {
            if (val_2 == 0x0u) {
                botw::abi::call<void>(0x037b4dd0u, res_3);
                return;
            } else {
                if ((val_2 + 0xf04u) == 0x0u) {
                    botw::abi::call<void>(0x037b4dd0u, res_3);
                    return;
                } else {
                    u32 val_4 = detail::readField<u32>(arg_p0, 0x8c);
                    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
                    if (val_5 != 0x0u) {
                        if (val_5 != 0x1u) {
                            botw::abi::call<void>(0x037b4dd0u, res_3);
                            return;
                        } else {
                            u32 val_6 = detail::readField<u32>(arg_p0, 0x44);
                            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
                            botw::abi::call<void>(0x02a205c8u, (val_2 + 0xf04u), val_7);
                            return;
                        }
                    } else {
                        u32 val_8 = detail::readField<u32>(arg_p0, 0x44);
                        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
                        botw::abi::call<void>(0x02a205e0u, (val_2 + 0xf04u), val_9);
                        return;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x023d2728, &action_helper_023d2728);

u32 action_helper_023ea75c(void* arg_p0, u32 arg_u1) {
    u32 mval_8 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100a714cu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x24, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x20, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x28u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
            }
        }
        if (detail::addOffset(arg_p0, 0x38) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x38), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x38), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x38), 0x8, 0.0f);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_3 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_3), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_3), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_3), 0x8, 0.0f);
            }
        }
        if (!(detail::addOffset(arg_p0, 0x44) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        detail::writeField<f32>(arg_p0, 0x68, 0.0f);
        mval_8 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x6cu);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_4, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x100a714cu);
            if ((res_4 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x10, 0x0u);
            } else {
                u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x28u);
                if (!(res_6 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x10, 0x0u);
                }
            }
            if ((res_4 + 0x38u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_4 + 0x38u)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_4 + 0x38u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_4 + 0x38u)), 0x8, 0.0f);
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_7 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x8, 0.0f);
                }
            }
            if (!((res_4 + 0x44u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            detail::writeField<f32>(detail::globalPtr(res_4), 0x68, 0.0f);
        }
        mval_8 = res_4;
    }
    return mval_8;
}
BOTW_EXPORT(0x023ea75c, &action_helper_023ea75c);

u32 action_helper_02470580(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_5);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x60);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x64);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_11);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 fval_13 = detail::readField<f32>(arg_p0, 0x68);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_9 - fval_7));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_10 - fval_8));
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_14);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_13 - fval_12));
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_15);
    u32 val_17 = detail::readField<u32>(arg_p0, 0x94);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_16);
    f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
    if (static_cast<f64>(fval_18) < static_cast<f64>(0.0f)) {
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fmv_22 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                           static_cast<f64>(static_cast<f32>(fval_19 * fval_19))))) >
              static_cast<f64>(0.0f))) {
            fmv_22 = 0.0f;
        } else {
            fmv_22 = static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                       static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))) *
                        static_cast<f32>((
                            1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                      static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                 static_cast<f64>(static_cast<f32>(fval_19 * fval_19))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                   static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))) *
                    0.5f));
        }
        u32 val_23 = detail::readField<u32>(arg_p0, 0x90);
        f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
        if (!(static_cast<f64>(static_cast<f32>(
                  fmv_22 * static_cast<f32>(
                               std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))) >
              static_cast<f64>(fval_24))) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    } else {
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        if (static_cast<f64>(std::fabs(fval_25)) > static_cast<f64>(fval_18)) {
            return 0x0u;
        } else {
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fmv_29 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                               static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))) >
                  static_cast<f64>(0.0f))) {
                fmv_29 = 0.0f;
            } else {
                fmv_29 = static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                     static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                     static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                     static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                       static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))) *
                        0.5f));
            }
            u32 val_30 = detail::readField<u32>(arg_p0, 0x90);
            f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_30), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(
                      fmv_29 * static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_27), static_cast<f64>(fval_27),
                                   static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))) >
                  static_cast<f64>(fval_31))) {
                return 0x1u;
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x02470580, &action_helper_02470580);

void action_helper_02bed6f4(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p1, 0x4);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x24);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x28);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x18);
    f32 fval_6 = detail::readField<f32>(arg_p0, 0x1c);
    f32 fval_7 = detail::readField<f32>(arg_p0, 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_1 - fval_3));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_2 - fval_4));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    f32 fval_9 = detail::readField<f32>(arg_p1, 0x8);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_8);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 fval_12 = detail::readField<f32>(arg_p0, 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_9 - fval_7));
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_5 - fval_3));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_6 - fval_4));
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_14);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_12 - fval_10));
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_17);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_18);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_16);
    botw::abi::call<void>(0x02bed66cu, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_19 = detail::readField<f32>(arg_p0, 0x24);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x38);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(arg_p0, 0x24, static_cast<f32>(fval_19 + fval_20));
    botw::abi::call<void>(0x02bed66cu, arg_p0, detail::addOffset(stack_buf.ptr(), 0xc));
    f32 fval_23 = detail::readField<f32>(arg_p0, 0x28);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(arg_p0, 0x28, static_cast<f32>(fval_23 + fval_24));
}
BOTW_EXPORT(0x02bed6f4, &action_helper_02bed6f4);

void action_helper_020fbbfc(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                      static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) >
            static_cast<f64>(0.0f)) {
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                (-(static_cast<f32>(
                    static_cast<f32>(
                        fval_11 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_9 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_10 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
        } else {
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_12 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_13 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(static_cast<f32>(fval_8 * arg_f0))));
        }
        botw::abi::call<void>(0x0344a2fcu, res_2);
    }
}
BOTW_EXPORT(0x020fbbfc, &action_helper_020fbbfc);

void action_helper_022c0e28(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                      static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) >
            static_cast<f64>(0.0f)) {
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                (-(static_cast<f32>(
                    static_cast<f32>(
                        fval_11 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_9 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_10 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
        } else {
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_12 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_13 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(static_cast<f32>(fval_8 * arg_f0))));
        }
        botw::abi::call<void>(0x0344a2fcu, res_2);
    }
}
BOTW_EXPORT(0x022c0e28, &action_helper_022c0e28);

void action_helper_0238bb1c(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x34);
    f32 fmv_17 = 0.0f;
    f32 fmv_18 = 0.0f;
    if (val_1 == 0x2u) {
        f32 fval_2 = detail::readField<f32>(arg_p0, 0x110);
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x10c);
        fmv_17 = fval_2;
        fmv_18 = fval_3;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x03794838u, arg_p0);
        f32 fmv_15 = 0.0f;
        f32 fmv_16 = 0.0f;
        if (res_4 != 0x0u) {
            botw::abi::call<void>(0x037946f0u, arg_p0, 0x10096494u, 0x0u, 0x0u, 0x0u, -1.0f);
            detail::writeField<u32>(arg_p0, 0x34, 0x2u);
            f32 fval_5 = detail::readField<f32>(arg_p0, 0x110);
            f32 fval_6 = detail::readField<f32>(arg_p0, 0x10c);
            fmv_15 = fval_5;
            fmv_16 = fval_6;
        } else {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x24);
            f32 fval_8 = detail::readField<f32>(arg_p0, 0x10c);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
            f32 fval_10 = detail::readField<f32>(arg_p0, 0x110);
            f32 fmv_13 = 0.0f;
            f32 fmv_14 = 0.0f;
            if (static_cast<f64>(static_cast<f32>(fval_8 - fval_9)) > static_cast<f64>(fval_10)) {
                fmv_13 = fval_10;
                fmv_14 = fval_8;
            } else {
                botw::abi::call<void>(0x037946f0u, arg_p0, 0x10096494u, 0x0u, 0x0u, 0x0u, -1.0f);
                detail::writeField<u32>(arg_p0, 0x34, 0x2u);
                f32 fval_11 = detail::readField<f32>(arg_p0, 0x110);
                f32 fval_12 = detail::readField<f32>(arg_p0, 0x10c);
                fmv_13 = fval_11;
                fmv_14 = fval_12;
            }
            fmv_15 = fmv_13;
            fmv_16 = fmv_14;
        }
        fmv_17 = fmv_15;
        fmv_18 = fmv_16;
    }
    if (!(static_cast<f64>(static_cast<f32>(fmv_18 * 0.5f)) < static_cast<f64>(fmv_17))) {
        u32 val_19 = detail::readField<u32>(arg_p0, 0x1c);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
        botw::abi::call<void>(0x0238b93cu, arg_p0, arg_u1, arg_u2, fval_20);
    } else {
        u32 val_21 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_22 = detail::readField<f32>(detail::globalPtr(val_21), 0x0);
        botw::abi::call<void>(0x0238b93cu, arg_p0, arg_u1, arg_u2, fval_22);
    }
}
BOTW_EXPORT(0x0238bb1c, &action_helper_0238bb1c);

void action_helper_023b720c(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                      static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) >
            static_cast<f64>(0.0f)) {
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                (-(static_cast<f32>(
                    static_cast<f32>(
                        fval_11 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_9 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_10 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
        } else {
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_12 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_13 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(static_cast<f32>(fval_8 * arg_f0))));
        }
        botw::abi::call<void>(0x0344a2fcu, res_2);
    }
}
BOTW_EXPORT(0x023b720c, &action_helper_023b720c);

void action_helper_023b7f18(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                      static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) >
            static_cast<f64>(0.0f)) {
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                (-(static_cast<f32>(
                    static_cast<f32>(
                        fval_11 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_9 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    static_cast<f32>(
                        fval_10 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                             static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                                 static_cast<f64>(
                                                     static_cast<f32>(fval_5 * fval_5))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                        static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_5 * fval_5))))))))))) *
                                0.5f))) *
                    (-(arg_f0))));
        } else {
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_12 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_13 * (-(arg_f0))));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(static_cast<f32>(fval_8 * arg_f0))));
        }
        botw::abi::call<void>(0x0344a2fcu, res_2);
    }
}
BOTW_EXPORT(0x023b7f18, &action_helper_023b7f18);

u32 action_helper_024230d8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x24);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fmv_6 = 0.0f;
    if (!(static_cast<f64>(fval_2) > static_cast<f64>(0.0f))) {
        fmv_6 = fval_5;
    } else {
        fmv_6 = fval_2;
    }
    botw::abi::call<void>(0x0379864cu, val_4, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x214);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x224);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
    if (static_cast<f64>(static_cast<f32>(
            std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_9)),
                     static_cast<f64>(static_cast<f32>(fval_13 - fval_9)),
                     static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_11 - fval_12) *
                                                       static_cast<f32>(fval_11 - fval_12)))))) >
        static_cast<f64>(static_cast<f32>(fmv_6 * fmv_6))) {
        return 0x1u;
    } else {
        u32 gval_14 = detail::readGlobal<u32>(0x10463578u);
        if (gval_14 == 0x0u) {
            return 0x0u;
        } else {
            u32 res_15 = botw::abi::call<u32>(0x029fc3b4u, gval_14,
                                              detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
            if (res_15 == 0x0u) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x024230d8, &action_helper_024230d8);

void action_helper_0208a2c4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378af6cu, val_1);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10010d1cu);
    }
    if (res_2 == 0x0u) {
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
        detail::writeField<f32>(arg_p0, 0x2c, fval_4);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
        detail::writeField<f32>(arg_p0, 0x30, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
        detail::writeField<f32>(arg_p0, 0x34, fval_6);
        return;
    } else {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
        if (res_7 == 0x0u) {
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
            detail::writeField<f32>(arg_p0, 0x2c, fval_8);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
            detail::writeField<f32>(arg_p0, 0x30, fval_9);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
            detail::writeField<f32>(arg_p0, 0x34, fval_10);
            return;
        } else {
            if (res_2 == 0x0u) {
                f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
                detail::writeField<f32>(arg_p0, 0x2c, fval_11);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
                detail::writeField<f32>(arg_p0, 0x30, fval_12);
                f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
                detail::writeField<f32>(arg_p0, 0x34, fval_13);
                return;
            } else {
                f32 fval_14 = detail::readField<f32>(detail::globalPtr(res_2), 0x204);
                detail::writeField<f32>(arg_p0, 0x2c, fval_14);
                f32 fval_15 = detail::readField<f32>(detail::globalPtr(res_2), 0x214);
                detail::writeField<f32>(arg_p0, 0x30, fval_15);
                f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_2), 0x224);
                detail::writeField<f32>(arg_p0, 0x34, fval_16);
                botw::abi::call<void>(0x0378b1f0u, val_1);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0208a2c4, &action_helper_0208a2c4);

u32 action_helper_02103a7c(void* arg_p0, u32 arg_u1) {
    u32 mval_12 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x021016f8u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100217a8u);
        if (detail::addOffset(arg_p0, 0x94) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x94), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x94), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x94), 0x4, 0x0u);
            if (detail::addOffset(arg_p0, 0xa0) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0xa0), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0xa0), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x94), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x94), 0x14, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                if ((res_3 + 0xcu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0xcu)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0xcu)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x14, 0x0u);
            }
        }
        if (detail::addOffset(arg_p0, 0xb0) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0xb0), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0xb0), 0x8, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0xb0), 0x4, 0.0f);
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_5 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_5), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_5), 0x4, 0.0f);
            }
        }
        mval_12 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0xbcu);
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x021016f8u, res_6, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x100217a8u);
            if ((res_6 + 0x94u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x94u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x94u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x94u)), 0x4, 0x0u);
                if (((res_6 + 0x94u) + 0xcu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x94u) + 0xcu)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x94u) + 0xcu)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x94u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x94u)), 0x14, 0x0u);
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
                    if ((res_9 + 0xcu) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0xcu)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0xcu)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_10 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x14, 0x0u);
                }
            }
            if ((res_6 + 0xb0u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_6 + 0xb0u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_6 + 0xb0u)), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_6 + 0xb0u)), 0x4, 0.0f);
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_11), 0x4, 0.0f);
                }
            }
        }
        mval_12 = res_6;
    }
    return mval_12;
}
BOTW_EXPORT(0x02103a7c, &action_helper_02103a7c);

u32 action_helper_02117a74(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x0378de50u, detail::addOffset(arg_p0, 0x94), 0x0u, 0x0u);
    u32 gval_2 = detail::readGlobal<u32>(0x10485cd8u);
    u32 mval_3 = 0u;
    if (gval_2 != 0x0u) {
        mval_3 = gval_2;
    } else {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x100259a8u);
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        mval_3 = 0x1u;
    }
    u32 mval_8 = 0u;
    if (res_1 == 0x0u) {
        if (!(mval_3 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x100259a8u);
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        }
        mval_8 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc, 0x10485cdcu);
        u32 gval_5 = detail::readGlobal<u32>(0x10485cd8u);
        u32 mval_6 = 0u;
        if (res_4 == 0x0u) {
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x100259a8u);
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            }
            mval_6 = 0x0u;
        } else {
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x100259a8u);
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            }
            mval_6 = res_1;
        }
        mval_8 = mval_6;
    }
    u32 mval_11 = 0u;
    if (mval_8 == 0x0u) {
        mval_11 = 0x0u;
    } else {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(mval_8), 0xe8, 0xc, 0x10485cdcu);
        u32 mval_10 = 0u;
        if (res_9 != 0x0u) {
            mval_10 = mval_8;
        } else {
            mval_10 = 0x0u;
        }
        mval_11 = mval_10;
    }
    return mval_11;
}
BOTW_EXPORT(0x02117a74, &action_helper_02117a74);

void action_helper_0226c144(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x28);
        if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x1c);
            f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
            botw::abi::call<void>(0x02b73a54u, res_2, fval_5);
            u32 val_6 = detail::readField<u32>(arg_p0, 0x1c);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
            botw::abi::call<void>(0x02b744a0u, res_2, fval_7);
            botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x28));
            u32 res_10 = botw::abi::call<u32>(0x03794838u, arg_p0);
            if (!(res_10 == 0x0u)) {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
            }
        } else {
            botw::abi::call<void>(0x03448b44u, res_2, 0.0f);
            u32 val_11 = detail::readField<u32>(arg_p0, 0x1c);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
            botw::abi::call<void>(0x02b744a0u, res_2, fval_12);
            u32 res_14 = botw::abi::call<u32>(0x03794838u, arg_p0);
            if (!(res_14 == 0x0u)) {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
            }
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x0226c144, &action_helper_0226c144);

void action_helper_022cb02c(void* arg_p0, u32 arg_u1, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    botw::abi::call<void>(0x0344a898u, arg_u1, detail::addOffset(stack_buf.ptr(), 0x20));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x3c), val_2);
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_3);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_6);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_5 * 0.00111111114f));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_4);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_7 * 0.00111111114f));
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_8);
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_9 * 0.00111111114f));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_10);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_11);
    f32 fres_12 =
        botw::abi::call<f32>(0x02b655a0u, detail::addOffset(stack_buf.ptr(), 0x30), arg_f0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fres_12);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x02b738c8u, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x022cb02c, &action_helper_022cb02c);

void action_helper_0238bd24(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100964a4u);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    u32 res_3 = botw::abi::call<u32>(0x03985f28u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    if (static_cast<u32>(static_cast<s32>(res_3) >> 16) == 0xffffffffu) {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x330);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x40);
        detail::writeField<f32>(arg_p1, 0x0, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x50);
        detail::writeField<f32>(arg_p1, 0x4, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x60);
        detail::writeField<f32>(arg_p1, 0x8, fval_8);
    } else {
        if (static_cast<u32>(static_cast<s32>(static_cast<s16>(res_3))) == 0xffffffffu) {
            u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x330);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x40);
            detail::writeField<f32>(arg_p1, 0x0, fval_11);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x50);
            detail::writeField<f32>(arg_p1, 0x4, fval_12);
            f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_10), 0x60);
            detail::writeField<f32>(arg_p1, 0x8, fval_13);
        } else {
            u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x330);
            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x1c);
            u32 mval_19 = 0u;
            if (static_cast<u32>(static_cast<s32>(res_3) >> 16) >= val_16) {
                mval_19 = 0x0u;
            } else {
                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_15), 0x24);
                u32 val_18 = detail::readGuest<u32>(
                    ((static_cast<u32>(static_cast<s32>(res_3) >> 16) << 2u) & 0xfffffffcu) +
                    val_17);
                mval_19 = val_18;
            }
            u32 val_20 = detail::readField<u32>(detail::globalPtr(mval_19), 0x0);
            detail::vcallAt<void>(
                detail::globalPtr(val_20), 0x74, 0x74, detail::addOffset(stack_buf.ptr(), 0x10),
                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_3))), val_15);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            detail::writeField<f32>(arg_p1, 0x0, fval_21);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            detail::writeField<f32>(arg_p1, 0x4, fval_22);
            detail::writeField<f32>(arg_p1, 0x8, fval_23);
        }
    }
}
BOTW_EXPORT(0x0238bd24, &action_helper_0238bd24);

void action_helper_023e863c(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0294e940u, val_1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_6);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(res_2), 0x8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_13 - fval_10));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_14 - fval_11));
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_12 - fval_6));
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                       static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_12 - fval_6) *
                                                         static_cast<f32>(fval_12 - fval_6)))))) >
          static_cast<f64>(0.0f))) {
    } else {
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_16 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_12 - fval_6) *
                                               static_cast<f32>(fval_12 - fval_6))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_12 - fval_6) *
                                               static_cast<f32>(fval_12 - fval_6))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(
                                         static_cast<f32>(static_cast<f32>(fval_12 - fval_6) *
                                                          static_cast<f32>(fval_12 - fval_6)))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_12 - fval_6) *
                                           static_cast<f32>(fval_12 - fval_6))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_17 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_12 - fval_6) *
                                               static_cast<f32>(fval_12 - fval_6))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_12 - fval_6) *
                                               static_cast<f32>(fval_12 - fval_6))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(
                                         static_cast<f32>(static_cast<f32>(fval_12 - fval_6) *
                                                          static_cast<f32>(fval_12 - fval_6)))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_12 - fval_6) *
                                           static_cast<f32>(fval_12 - fval_6))))))))) *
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
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_12 - fval_6) *
                                               static_cast<f32>(fval_12 - fval_6))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_12 - fval_6) *
                                               static_cast<f32>(fval_12 - fval_6))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(
                                         static_cast<f32>(static_cast<f32>(fval_12 - fval_6) *
                                                          static_cast<f32>(fval_12 - fval_6)))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_12 - fval_6) *
                                           static_cast<f32>(fval_12 - fval_6))))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x022f9b40u, arg_p0, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x023e863c, &action_helper_023e863c);

u32 action_helper_024336cc(void* arg_p0, u32 arg_u1, void* arg_p2, u32 arg_u3) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x0339a314u, detail::addOffset(stack_buf.ptr(), 0x8), val_1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x100b45d5u);
    u32 res_4 = botw::abi::call<u32>(0x0339a630u, val_3, arg_u3,
                                     detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 mval_14 = 0u;
    if (val_5 == 0x0u) {
        u32 mval_12 = 0u;
        if (res_4 == 0x0u) {
            mval_12 = 0x0u;
        } else {
            u32 val_6 = detail::readField<u32>(detail::globalPtr(res_4), 0x38);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_6);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(res_4), 0x3c);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_7);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(res_4), 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, val_8);
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(arg_p2, 0x8, fval_9);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(arg_p2, 0x4, fval_10);
            detail::writeField<f32>(arg_p2, 0x0, fval_11);
            mval_12 = 0x1u;
        }
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        mval_14 = mval_12;
    } else {
        botw::abi::call<void>(0x030e005cu, detail::addOffset(stack_buf.ptr(), 0x8), arg_u1);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        mval_14 = 0x1u;
    }
    return mval_14;
}
BOTW_EXPORT(0x024336cc, &action_helper_024336cc);

u32 action_helper_0210a0ac(void* arg_p0, u32 arg_u1) {
    u32 mval_22 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10022f50u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x24, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x20, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x28u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
            }
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x38));
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x44));
        if (detail::addOffset(arg_p0, 0x50) != nullptr) {
        } else {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x74));
        if (detail::addOffset(arg_p0, 0x80) != nullptr) {
        } else {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        botw::abi::call<void>(0x02b614e0u, detail::addOffset(arg_p0, 0x8c));
        botw::abi::call<void>(0x02b14ce4u, detail::addOffset(arg_p0, 0x94), arg_p0);
        mval_22 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xa8u);
        if (!(res_11 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_11, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x10022f50u);
            if ((res_11 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x10, 0x0u);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x28u);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x10, 0x0u);
                }
            }
            botw::abi::call<void>(0x03793f2cu, (res_11 + 0x38u));
            botw::abi::call<void>(0x03793f2cu, (res_11 + 0x44u));
            if ((res_11 + 0x50u) != 0x0u) {
            } else {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            botw::abi::call<void>(0x03793f2cu, (res_11 + 0x74u));
            if ((res_11 + 0x80u) != 0x0u) {
            } else {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            botw::abi::call<void>(0x02b614e0u, (res_11 + 0x8cu));
            botw::abi::call<void>(0x02b14ce4u, (res_11 + 0x94u), res_11);
        }
        mval_22 = res_11;
    }
    return mval_22;
}
BOTW_EXPORT(0x0210a0ac, &action_helper_0210a0ac);

u32 action_helper_0219156c(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003b170u);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 == 0x0u) {
                return 0x0u;
            } else {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x6dc);
                if (res_4 == 0x0u) {
                    u32 val_5 = detail::readField<u32>(arg_p0, 0x58);
                    u32 val_6 = detail::readField<u32>(arg_p0, 0x64);
                    u32 mval_9 = 0u;
                    if (static_cast<s32>(val_5) >= static_cast<s32>(val_6)) {
                        mval_9 = 0x0u;
                    } else {
                        f32 fval_7 = detail::readField<f32>(arg_p0, 0x4c);
                        u32 mval_8 = 0u;
                        if (static_cast<f64>(fval_7) > static_cast<f64>(1.1920929e-07f)) {
                            mval_8 = 0x0u;
                        } else {
                            mval_8 = 0x1u;
                        }
                        mval_9 = mval_8;
                    }
                    return (mval_9 & 0xffu);
                } else {
                    return 0x0u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0219156c, &action_helper_0219156c);

void action_helper_021eb0e8(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004cf64u);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x10u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004cf70u);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x14u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004cf5cu);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x18u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004cf84u);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x1cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004cf90u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x20u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004cfa4u);
    botw::abi::call<void>(0x030e9d18u, arg_u0, (arg_u0 + 0x24u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x021eb0e8, &action_helper_021eb0e8);

void action_helper_02229b00(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xffffffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x2c));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_3 = detail::readField<f32>(arg_p1, 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_3);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x44, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x8u);
    f32 fval_4 = detail::readField<f32>(arg_p1, 0x8);
    f32 fval_5 = detail::readField<f32>(arg_p1, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x0u);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_6);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
    botw::abi::call<void>(0x0294caa0u, val_8, val_9, detail::addOffset(stack_buf.ptr(), 0xc));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x2c));
    u32 val_12 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_13 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
    botw::abi::call<void>(0x0294e048u, val_13, val_14, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02229b00, &action_helper_02229b00);

void action_helper_02289f94(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    botw::abi::call<void>(0x03713060u, val_2, 0x9u);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x28c);
    detail::writeField<f32>(arg_p0, 0x220, 0.0f);
    detail::writeField<u32>(arg_p0, 0x28c, (val_4 & 0x3fffffffu));
    detail::writeField<f32>(arg_p1, 0xdc, 1.0f);
    detail::writeField<f32>(arg_p1, 0x1cc, 0.0f);
    botw::abi::call<void>(0x033a7118u, detail::addOffset(arg_p0, 0x98));
    u8 flag_5 = detail::readField<u8>(arg_p0, 0x28b);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(arg_p0, 0x1a8, 0.0f);
    detail::writeField<f32>(arg_p0, 0x1b4, 0.0f);
    detail::writeField<u8>(arg_p0, 0x28a, static_cast<u8>(0xffffffffu));
    detail::writeField<u8>(arg_p0, 0x28b, static_cast<u8>((static_cast<u32>(flag_5) & ~0x1u)));
    u32 val_7 = detail::readField<u32>(arg_p0, 0x28c);
    detail::writeField<f32>(arg_p0, 0x224, 0.0f);
    detail::writeField<u32>(arg_p0, 0x22c, 0x0u);
    detail::writeField<f32>(arg_p0, 0x184, 0.0f);
    detail::writeField<f32>(arg_p0, 0x158, 0.0f);
    detail::writeField<f32>(arg_p0, 0x17c, 0.0f);
    detail::writeField<f32>(arg_p0, 0x160, 0.0f);
    detail::writeField<f32>(arg_p0, 0x18c, 0.0f);
    detail::writeField<f32>(arg_p0, 0x150, 0.0f);
    detail::writeField<f32>(arg_p0, 0x154, 0.0f);
    detail::writeField<f32>(arg_p0, 0x180, 0.0f);
    detail::writeField<u32>(arg_p0, 0x28c, (val_7 & 0xffffcfffu));
}
BOTW_EXPORT(0x02289f94, &action_helper_02289f94);

void action_helper_02332594(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549dd4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_2);
    u32 gval_4 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, gval_4);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
    if (!(val_5 == 0x0u)) {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x28);
        if (!(val_7 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1008749cu);
            u32 res_8 =
                botw::abi::call<u32>(0x0313dafcu, val_7, detail::addOffset(stack_buf.ptr(), 0x20));
            if (!(res_8 == 0x0u)) {
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                botw::abi::call<void>(0x03138570u, res_8, detail::addOffset(stack_buf.ptr(), 0x8));
                u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                if (!(val_10 == 0x0u)) {
                    u32 res_11 =
                        botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
                    f32 fval_12 = detail::readField<f32>(detail::globalPtr(res_11), 0xc);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_12);
                    f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_11), 0x1c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_13);
                    f32 fval_14 = detail::readField<f32>(detail::globalPtr(res_11), 0x2c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_14);
                }
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            }
        }
    }
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(arg_p0, 0x0, val_15);
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(arg_p0, 0x4, val_16);
    detail::writeField<u32>(arg_p0, 0x8, val_17);
}
BOTW_EXPORT(0x02332594, &action_helper_02332594);

u32 action_helper_0234fe1c(void* arg_p0, u32 arg_u1) {
    u32 mval_10 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1008ca60u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            if (detail::addOffset(arg_p0, 0x28) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                if ((res_3 + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
            }
        }
        detail::writeField<f32>(arg_p0, 0x30, 0.0f);
        botw::abi::call<void>(0x02b614e0u, detail::addOffset(arg_p0, 0x34));
        detail::writeField<u8>(arg_p0, 0x40, static_cast<u8>(0x0u));
        detail::writeField<u8>(arg_p0, 0x44, static_cast<u8>(0x0u));
        detail::writeField<u8>(arg_p0, 0x42, static_cast<u8>(0x0u));
        detail::writeField<u8>(arg_p0, 0x43, static_cast<u8>(0x0u));
        detail::writeField<u32>(arg_p0, 0x3c, 0x0u);
        detail::writeField<u8>(arg_p0, 0x41, static_cast<u8>(0x0u));
        mval_10 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x48u);
        if (!(res_5 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_5, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x1008ca60u);
            if ((res_5 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x4, 0x0u);
                if (((res_5 + 0x10u) + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_5 + 0x10u) + 0x18u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_5 + 0x10u) + 0x18u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_7 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x0, 0x10263a00u);
                    }
                }
            } else {
                u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_8 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_8), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x0u);
                    if ((res_8 + 0x18u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_8 + 0x18u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_8 + 0x18u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_9 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x10263a00u);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_5), 0x30, 0.0f);
            botw::abi::call<void>(0x02b614e0u, (res_5 + 0x34u));
            detail::writeField<u8>(detail::globalPtr(res_5), 0x40, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::globalPtr(res_5), 0x44, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::globalPtr(res_5), 0x42, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::globalPtr(res_5), 0x43, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(res_5), 0x3c, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_5), 0x41, static_cast<u8>(0x0u));
        }
        mval_10 = res_5;
    }
    return mval_10;
}
BOTW_EXPORT(0x0234fe1c, &action_helper_0234fe1c);

u32 action_helper_0239226c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x28);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
        if (static_cast<u32>(flag_4) == 0x0u) {
            return 0x1u;
        } else {
            u32 gval_5 = detail::readGlobal<u32>(0x10488d50u);
            u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
            if (gval_5 != 0x0u) {
            } else {
                detail::writeField<u32>(detail::globalPtr(0x10488d50u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x1048a3b0u), 0x0, 0x10097460u);
            }
            if (val_6 == 0x0u) {
                return 0x1u;
            } else {
                u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0xc, 0x1048a3b0u);
                if (res_8 == 0x0u) {
                    return 0x1u;
                } else {
                    if (val_6 == 0x0u) {
                        return 0x1u;
                    } else {
                        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0xf28);
                        if (!(static_cast<f64>(std::fabs(static_cast<f32>(fval_9 - fval_9))) >
                              static_cast<f64>(0.100000001f))) {
                            return 0x1u;
                        } else {
                            return 0x0u;
                        }
                    }
                }
            }
        }
    } else {
        u32 res_10 = botw::abi::call<u32>(0x03794838u, arg_p0);
        if (res_10 == 0x0u) {
            return 0x0u;
        } else {
            u32 val_11 = detail::readField<u32>(arg_p0, 0x28);
            u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_11), 0x0);
            if (static_cast<u32>(flag_12) == 0x0u) {
                return 0x1u;
            } else {
                u32 gval_13 = detail::readGlobal<u32>(0x10488d50u);
                u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
                if (!(gval_13 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10488d50u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x1048a3b0u), 0x0, 0x10097460u);
                }
                if (val_14 == 0x0u) {
                    return 0x1u;
                } else {
                    u32 res_15 =
                        detail::vcallAt<u32>(detail::globalPtr(val_14), 0xe8, 0xc, 0x1048a3b0u);
                    if (res_15 == 0x0u) {
                        return 0x1u;
                    } else {
                        if (val_14 == 0x0u) {
                            return 0x1u;
                        } else {
                            f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_14), 0xf28);
                            if (!(static_cast<f64>(std::fabs(static_cast<f32>(fval_16 - fval_16))) >
                                  static_cast<f64>(0.100000001f))) {
                                return 0x1u;
                            } else {
                                return 0x0u;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0239226c, &action_helper_0239226c);

void action_helper_023c7f0c(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02485dd8u, arg_p0);
    u32 gval_2 = detail::readGlobal<u32>(0x10487aa4u);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a1b38u);
    }
    if (val_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x18);
        (void)detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x14);
        (void)detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    } else {
        u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10487aa0u);
        if (res_8 == 0x0u) {
            u32 val_9 = detail::readField<u32>(arg_p0, 0x18);
            (void)detail::readField<u32>(detail::globalPtr(val_9), 0x0);
            u32 val_11 = detail::readField<u32>(arg_p0, 0x14);
            (void)detail::readField<u32>(detail::globalPtr(val_11), 0x0);
        } else {
            if (val_3 == 0x0u) {
                u32 val_13 = detail::readField<u32>(arg_p0, 0x18);
                (void)detail::readField<u32>(detail::globalPtr(val_13), 0x0);
                u32 val_15 = detail::readField<u32>(arg_p0, 0x14);
                (void)detail::readField<u32>(detail::globalPtr(val_15), 0x0);
            } else {
                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_3), 0xedc);
                u32 mval_27 = 0u;
                (void)mval_27;
                if ((val_17 - 0x4u) >= 0x4u) {
                    u32 mval_18 = 0u;
                    if ((val_17 - 0x8u) >= 0x4u) {
                        mval_18 = res_1;
                    } else {
                        mval_18 = 0x4u;
                    }
                    u32 val_19 = detail::readField<u32>(arg_p0, 0x18);
                    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
                    u32 val_21 = detail::readField<u32>(arg_p0, 0x14);
                    u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0x0);
                    mval_27 = (val_22 + (mval_18 * val_20));
                } else {
                    u32 val_23 = detail::readField<u32>(arg_p0, 0x18);
                    u32 val_24 = detail::readField<u32>(detail::globalPtr(val_23), 0x0);
                    u32 val_25 = detail::readField<u32>(arg_p0, 0x14);
                    u32 val_26 = detail::readField<u32>(detail::globalPtr(val_25), 0x0);
                    mval_27 = (val_26 + (0x3u * val_24));
                }
            }
        }
    }
}
BOTW_EXPORT(0x023c7f0c, &action_helper_023c7f0c);

void action_helper_023db83c(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02485dd8u, arg_p0);
    u32 gval_2 = detail::readGlobal<u32>(0x10487aa4u);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a48c0u);
    }
    if (val_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x18);
        (void)detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x14);
        (void)detail::readField<u32>(detail::globalPtr(val_6), 0x0);
    } else {
        u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10487aa0u);
        if (res_8 == 0x0u) {
            u32 val_9 = detail::readField<u32>(arg_p0, 0x18);
            (void)detail::readField<u32>(detail::globalPtr(val_9), 0x0);
            u32 val_11 = detail::readField<u32>(arg_p0, 0x14);
            (void)detail::readField<u32>(detail::globalPtr(val_11), 0x0);
        } else {
            if (val_3 == 0x0u) {
                u32 val_13 = detail::readField<u32>(arg_p0, 0x18);
                (void)detail::readField<u32>(detail::globalPtr(val_13), 0x0);
                u32 val_15 = detail::readField<u32>(arg_p0, 0x14);
                (void)detail::readField<u32>(detail::globalPtr(val_15), 0x0);
            } else {
                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_3), 0xedc);
                u32 mval_27 = 0u;
                (void)mval_27;
                if ((val_17 - 0x4u) >= 0x4u) {
                    u32 mval_18 = 0u;
                    if ((val_17 - 0x8u) >= 0x4u) {
                        mval_18 = res_1;
                    } else {
                        mval_18 = 0x4u;
                    }
                    u32 val_19 = detail::readField<u32>(arg_p0, 0x18);
                    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
                    u32 val_21 = detail::readField<u32>(arg_p0, 0x14);
                    u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0x0);
                    mval_27 = (val_22 + (mval_18 * val_20));
                } else {
                    u32 val_23 = detail::readField<u32>(arg_p0, 0x18);
                    u32 val_24 = detail::readField<u32>(detail::globalPtr(val_23), 0x0);
                    u32 val_25 = detail::readField<u32>(arg_p0, 0x14);
                    u32 val_26 = detail::readField<u32>(detail::globalPtr(val_25), 0x0);
                    mval_27 = (val_26 + (0x3u * val_24));
                }
            }
        }
    }
}
BOTW_EXPORT(0x023db83c, &action_helper_023db83c);

void action_helper_023eece0(void* arg_p0, void* arg_p1, void* arg_p2) {
    f32 fval_1 = detail::readField<f32>(arg_p2, 0x8);
    f32 fval_2 = detail::readField<f32>(arg_p2, 0x4);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x2c);
    f32 fval_4 = detail::readField<f32>(arg_p2, 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    if (static_cast<f64>(static_cast<f32>(std::fma(
            static_cast<f64>(fval_4), static_cast<f64>(fval_4),
            static_cast<f64>(static_cast<f32>(fval_1 * fval_1))))) > static_cast<f64>(0.0f)) {
        u32 val_6 = detail::readField<u32>(arg_p1, 0x30);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
        if (!(static_cast<f64>(static_cast<f32>(
                  static_cast<f32>(
                      static_cast<f32>(-std::fma(
                          static_cast<f64>(static_cast<f32>(
                              static_cast<f32>(
                                  (1.0 /
                                   std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                       static_cast<f64>(static_cast<f32>(fval_1 * fval_1)))))))) *
                              static_cast<f32>(
                                  (1.0 /
                                   std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                       static_cast<f64>(static_cast<f32>(fval_1 * fval_1)))))))))),
                          static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                       static_cast<f64>(static_cast<f32>(fval_1 * fval_1))))),
                          -static_cast<f64>(3.0f))) *
                      static_cast<f32>(
                          static_cast<f32>(
                              (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                         static_cast<f64>(static_cast<f32>(fval_1 * fval_1)))))))) *
                          0.5f)) *
                  static_cast<f32>(std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                            static_cast<f64>(static_cast<f32>(
                                                fval_1 * fval_1)))))) > static_cast<f64>(fval_7))) {
            f32 fval_8 = detail::readField<f32>(arg_p2, 0x8);
            f32 fval_9 = detail::readField<f32>(arg_p2, 0x0);
            if (!(!(static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                 static_cast<f64>(static_cast<f32>(fval_8 * fval_8))))) >
                    static_cast<f64>(0.0f)))) {
                detail::writeField<f32>(arg_p2, 0x4, 0.0f);
                f32 fval_10 = detail::readField<f32>(arg_p2, 0x8);
                f32 fval_11 = detail::readField<f32>(arg_p2, 0x0);
                f32 fval_12 = detail::readField<f32>(arg_p2, 0x4);
                detail::writeField<f32>(
                    arg_p2, 0x8,
                    static_cast<f32>(
                        fval_10 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))))),
                                static_cast<f64>(static_cast<f32>(
                                    std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(static_cast<f32>(fval_8 * fval_8))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))) *
                                    fval_7) *
                                0.5f))));
                detail::writeField<f32>(
                    arg_p2, 0x0,
                    static_cast<f32>(
                        fval_11 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))))),
                                static_cast<f64>(static_cast<f32>(
                                    std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(static_cast<f32>(fval_8 * fval_8))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))) *
                                    fval_7) *
                                0.5f))));
                detail::writeField<f32>(
                    arg_p2, 0x4,
                    static_cast<f32>(
                        fval_12 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))))),
                                static_cast<f64>(static_cast<f32>(
                                    std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(static_cast<f32>(fval_8 * fval_8))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8)))))))) *
                                    fval_7) *
                                0.5f))));
            }
        }
    } else {
        u32 val_13 = detail::readField<u32>(arg_p1, 0x30);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
        if (!(static_cast<f64>(static_cast<f32>(
                  0.0f * static_cast<f32>(
                             std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                      static_cast<f64>(static_cast<f32>(fval_1 * fval_1)))))) >
              static_cast<f64>(fval_14))) {
            f32 fval_15 = detail::readField<f32>(arg_p2, 0x8);
            f32 fval_16 = detail::readField<f32>(arg_p2, 0x0);
            if (!(!(static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                 static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))) >
                    static_cast<f64>(0.0f)))) {
                detail::writeField<f32>(arg_p2, 0x4, 0.0f);
                f32 fval_17 = detail::readField<f32>(arg_p2, 0x8);
                f32 fval_18 = detail::readField<f32>(arg_p2, 0x0);
                f32 fval_19 = detail::readField<f32>(arg_p2, 0x4);
                detail::writeField<f32>(
                    arg_p2, 0x8,
                    static_cast<f32>(
                        fval_17 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))) *
                                    fval_14) *
                                0.5f))));
                detail::writeField<f32>(
                    arg_p2, 0x0,
                    static_cast<f32>(
                        fval_18 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))) *
                                    fval_14) *
                                0.5f))));
                detail::writeField<f32>(
                    arg_p2, 0x4,
                    static_cast<f32>(
                        fval_19 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15)))))))) *
                                    fval_14) *
                                0.5f))));
            }
        }
    }
    u32 val_20 = detail::readField<u32>(arg_p2, 0x0);
    detail::writeField<f32>(
        arg_p2, 0x4,
        static_cast<f32>(((static_cast<f64>(static_cast<f32>(fval_5 - fval_2))) >= 0.0
                              ? (static_cast<f64>(fval_5))
                              : (static_cast<f64>(fval_2)))));
    detail::writeField<u32>(arg_p0, 0x0, val_20);
    u32 val_21 = detail::readField<u32>(arg_p2, 0x4);
    detail::writeField<u32>(arg_p0, 0x4, val_21);
    u32 val_22 = detail::readField<u32>(arg_p2, 0x8);
    detail::writeField<u32>(arg_p0, 0x8, val_22);
}
BOTW_EXPORT(0x023eece0, &action_helper_023eece0);

u32 action_helper_0245a838(void* arg_p0, u32 arg_u1) {
    u32 mval_12 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100ba9e4u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            if (detail::addOffset(arg_p0, 0x28) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x0u);
                if ((res_3 + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
            }
        }
        detail::writeField<f32>(arg_p0, 0x40, 0.0f);
        detail::writeField<f32>(arg_p0, 0x30, 0.0f);
        detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
        detail::writeField<f32>(arg_p0, 0x34, 0.0f);
        detail::writeField<f32>(arg_p0, 0x38, 0.0f);
        botw::abi::call<void>(0x02b614e0u, detail::addOffset(arg_p0, 0x44));
        botw::abi::call<void>(0x02b257acu, detail::addOffset(arg_p0, 0x4c));
        mval_12 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x54u);
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_6, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x100ba9e4u);
            if ((res_6 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0x10u)), 0x10, 0x0u);
                if (((res_6 + 0x10u) + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x10u) + 0x18u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0x10u) + 0x18u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                    }
                }
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x10, 0x0u);
                    if ((res_9 + 0x18u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x18u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_9 + 0x18u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_10 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_6), 0x40, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_6), 0x30, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_6), 0x3c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_6), 0x34, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_6), 0x38, 0.0f);
            botw::abi::call<void>(0x02b614e0u, (res_6 + 0x44u));
            botw::abi::call<void>(0x02b257acu, (res_6 + 0x4cu));
        }
        mval_12 = res_6;
    }
    return mval_12;
}
BOTW_EXPORT(0x0245a838, &action_helper_0245a838);

void action_helper_0245c4c8(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x28, 10.0f);
    u32 gval_1 = detail::readGlobal<u32>(0x10549de0u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 gval_3 = detail::readGlobal<u32>(0x10549de4u);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, 30.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 1.0f);
    u32 gval_4 = detail::readGlobal<u32>(0x10549ddcu);
    u32 gval_5 = detail::readGlobal<u32>(0x10549dd4u);
    u32 gval_6 = detail::readGlobal<u32>(0x10549dd0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_5);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, gval_1);
    u32 gval_7 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, gval_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_7);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x1u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
    u32 val_10 = detail::readField<u32>(arg_p0, 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_9);
    f32 fval_11 = detail::readField<f32>(arg_p1, 0x4);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_11);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_12);
    f32 fval_13 = detail::readField<f32>(arg_p1, 0x8);
    f32 fval_14 = detail::readField<f32>(arg_p1, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_13);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_14);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    u32 val_16 = detail::readField<u32>(arg_p0, 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_15);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x7u));
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_17 * 30.0f));
    botw::abi::call<void>(0x03662cc8u, detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0245c4c8, &action_helper_0245c4c8);

void action_helper_0325f4a8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x030e9a18u, arg_p0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0x240);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(res_1), 0x244);
    u32 mval_4 = 0u;
    if (val_2 <= 0x1au) {
        mval_4 = val_3;
    } else {
        mval_4 = (val_3 + 0x68u);
    }
    u32 val_5 = detail::readField<u32>(detail::globalPtr(mval_4), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x2c);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x30);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_5), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_6 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_7 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_8 * 0.0174532924f));
    botw::abi::call<void>(0x020225b4u, detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_10 = detail::readField<u32>(arg_p0, 0x14);
    botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x20), (val_10 + 0x38u));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_6 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_7 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_8 * 0.0174532924f));
    botw::abi::call<void>(0x020225b4u, detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_13 = detail::readField<u32>(arg_p0, 0x14);
    botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x20), (val_13 + 0xacu));
}
BOTW_EXPORT(0x0325f4a8, &action_helper_0325f4a8);

void action_helper_02079894(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xa8);
    if (!(static_cast<u32>(flag_1) == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x28);
        if (!(val_2 == 0x0u)) {
            u32 gval_3 = detail::readGlobal<u32>(0x10486ce0u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10486ce0u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10486cdcu), 0x0, 0x1000d83cu);
            }
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xc, 0x14, 0x10486cdcu);
            if (!(res_4 == 0x0u)) {
                if (!(val_2 == 0x0u)) {
                    f32 fval_5 = detail::readField<f32>(arg_p0, 0xa4);
                    f32 fval_6 = detail::readField<f32>(arg_p0, 0x9c);
                    f32 gfval_7 = detail::readGlobal<f32>(0x10549de8u);
                    f32 gfval_8 = detail::readGlobal<f32>(0x10549decu);
                    f32 gfval_9 = detail::readGlobal<f32>(0x10549df0u);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x8,
                        static_cast<f32>(gfval_7 * static_cast<f32>(fval_6 * fval_5)));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0xc,
                        static_cast<f32>(gfval_8 * static_cast<f32>(fval_6 * fval_5)));
                    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x10,
                        static_cast<f32>(gfval_9 * static_cast<f32>(fval_6 * fval_5)));
                    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_11);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_12);
                    botw::abi::call<void>(0x03491440u, val_2);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02079894, &action_helper_02079894);

void action_helper_02111914(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    if (!(arg_p1 == nullptr)) {
        u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
        botw::abi::call<void>(0x03488a30u, val_1);
        f32 fval_3 = detail::readField<f32>(arg_p1, 0x0);
        f32 fval_4 = detail::readField<f32>(arg_p1, 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_3);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_4);
        f32 fval_5 = detail::readField<f32>(arg_p1, 0x8);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_5);
        botw::abi::call<void>(0x03486cd4u, val_6, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x34);
        botw::abi::call<void>(0x03486cd4u, val_8, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x30);
        botw::abi::call<void>(0x03489708u, val_9, 0x10549dd0u, 1.1920929e-07f);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x34);
        botw::abi::call<void>(0x03489708u, val_10, 0x10549dd0u, 1.1920929e-07f);
        u32 val_12 = detail::readField<u32>(arg_p0, 0x38);
        if (val_12 == 0x0u) {
        } else {
            botw::abi::call<void>(0x03486cd4u, val_12, detail::addOffset(stack_buf.ptr(), 0x8),
                                  0x1u);
            u32 val_13 = detail::readField<u32>(arg_p0, 0x38);
            botw::abi::call<void>(0x03489708u, val_13, 0x10549dd0u, 1.1920929e-07f);
        }
        botw::abi::call<void>(0x030ea2ccu, arg_p0);
    }
}
BOTW_EXPORT(0x02111914, &action_helper_02111914);

u32 action_helper_0218e710(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003aa18u);
    }
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    u32 mval_15 = 0u;
    if (mval_5 == 0x0u) {
        mval_15 = 0x0u;
    } else {
        u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(mval_5), 0xe8, 0x4ec);
        u32 mval_14 = 0u;
        if (res_6 == 0x0u) {
            mval_14 = 0x0u;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(mval_5), 0xe8, 0x6b4);
            u32 mval_13 = 0u;
            if (res_7 == 0x0u) {
                mval_13 = 0x0u;
            } else {
                u8 flag_8 = detail::readField<u8>(detail::globalPtr(mval_5), 0x8a0);
                u32 mval_12 = 0u;
                if (static_cast<u32>(flag_8) == 0x0u) {
                    mval_12 = 0x0u;
                } else {
                    u32 val_9 = detail::readField<u32>(detail::globalPtr(mval_5), 0x874);
                    u32 mval_11 = 0u;
                    if (val_9 == 0x0u) {
                        mval_11 = 0x1u;
                    } else {
                        u32 mval_10 = 0u;
                        if (val_9 != 0x2u) {
                            mval_10 = 0x0u;
                        } else {
                            mval_10 = 0x1u;
                        }
                        mval_11 = mval_10;
                    }
                    mval_12 = mval_11;
                }
                mval_13 = mval_12;
            }
            mval_14 = mval_13;
        }
        mval_15 = mval_14;
    }
    return (mval_15 & 0xffu);
}
BOTW_EXPORT(0x0218e710, &action_helper_0218e710);

void action_helper_023f49bc(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (arg_u1 == 0x0u) {
        botw::abi::call<void>(0x0339bd58u, val_1);
        if (!(res_2 == 0x0u)) {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xe8, (val_4 & 0xfffffbffu));
            botw::abi::call<void>(0x0344f624u, res_2, 0x1u);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x4u);
            botw::abi::call<void>(0x0344baccu, res_2, detail::addOffset(stack_buf.ptr(), 0xc));
            botw::abi::call<void>(0x0344f5ccu, res_2);
        }
        return;
    } else {
        botw::abi::call<void>(0x0339bd70u, val_1);
        if (res_2 == 0x0u) {
            return;
        } else {
            u32 val_8 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xe8, (val_8 | 0x400u));
            botw::abi::call<void>(0x0344f624u, res_2, 0x0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
            botw::abi::call<void>(0x0344ba94u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x0344f5c4u, res_2);
            return;
        }
    }
}
BOTW_EXPORT(0x023f49bc, &action_helper_023f49bc);

void action_helper_0245cd90(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        botw::abi::call<void>(0x0344a890u, res_2);
        f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_3 / 30.0f));
        botw::abi::call<void>(0x0245ca9cu, arg_p0);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x24);
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (static_cast<u32>(flag_5) == 0x0u) {
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(arg_p0, 0x28, static_cast<f32>(fval_6 * 30.0f));
        } else {
            u16 hval_7 = detail::readField<u16>(detail::globalPtr(res_2), 0xe6);
            if (((static_cast<u32>(hval_7) >> 4u) & 0x1u) != 0x0u) {
                detail::writeField<f32>(arg_p0, 0x28, static_cast<f32>(0.0f * 30.0f));
            } else {
                f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(arg_p0, 0x28, static_cast<f32>(fval_8 * 30.0f));
            }
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x0245cd90, &action_helper_0245cd90);

void action_helper_02bf37c0(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x96c);
        detail::writeField<f32>(arg_p1, 0x0, fval_2);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x97c);
        detail::writeField<f32>(arg_p1, 0x4, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x98c);
        detail::writeField<f32>(arg_p1, 0x8, fval_4);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x134);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<f32>(arg_p1, 0x4, static_cast<f32>(fval_3 + fval_6));
        u32 gval_7 = detail::readGlobal<u32>(0x10549df4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_7);
        u32 gval_8 = detail::readGlobal<u32>(0x10549dfcu);
        u32 gval_9 = detail::readGlobal<u32>(0x10549df8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_1), 0x968);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_1), 0x978);
        u32 val_12 = detail::readField<u32>(arg_p0, 0x150);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_1), 0x988);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_15 * fval_14));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_16 * fval_14));
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_17);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_13 * fval_14));
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_18);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_19);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_23 = detail::readField<f32>(arg_p1, 0x0);
        f32 fval_24 = detail::readField<f32>(arg_p1, 0x4);
        detail::writeField<f32>(arg_p1, 0x0, static_cast<f32>(fval_23 + fval_21));
        detail::writeField<f32>(arg_p1, 0x4, static_cast<f32>(fval_24 + fval_22));
        detail::writeField<f32>(arg_p1, 0x8, static_cast<f32>(fval_4 + fval_20));
    }
}
BOTW_EXPORT(0x02bf37c0, &action_helper_02bf37c0);

void action_helper_02bfa724(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        botw::abi::call<void>(0x02c113dcu, detail::addOffset(arg_p0, 0x78));
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x88);
        if (!(static_cast<f64>(fval_3) < static_cast<f64>(1.0f))) {
            detail::writeField<u8>(arg_p0, 0xc0, static_cast<u8>(0x1u));
        }
        botw::abi::call<void>(0x02bfa460u, arg_p0);
        u8 flag_5 = detail::readField<u8>(arg_p0, 0xc0);
        if (static_cast<u32>(flag_5) != 0x0u) {
            u8 flag_6 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c);
            detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                   static_cast<u8>((static_cast<u32>(flag_6) | 0x1u)));
        } else {
            u32 res_7 = botw::abi::call<u32>(0x02e613a0u, (res_1 + 0x550u), 0x0u);
            if (!(res_7 == 0x0u)) {
                botw::abi::call<void>(0x02c11484u, detail::addOffset(arg_p0, 0x78), 1.0f);
                detail::writeField<u8>(arg_p0, 0xc0, static_cast<u8>(0x1u));
                botw::abi::call<void>(0x02bfa460u, arg_p0);
            }
            u8 flag_9 = detail::readField<u8>(arg_p0, 0xc0);
            if (static_cast<u32>(flag_9) == 0x0u) {
                u8 flag_10 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c);
                detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                       static_cast<u8>((static_cast<u32>(flag_10) | 0x2u)));
            } else {
                u8 flag_11 = detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c);
                detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                       static_cast<u8>((static_cast<u32>(flag_11) | 0x1u)));
            }
        }
    }
}
BOTW_EXPORT(0x02bfa724, &action_helper_02bfa724);

u32 action_helper_03117e40(void* arg_p0, u32 arg_u1) {
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x03119614u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x102825ccu);
        if (detail::addOffset(arg_p0, 0x14) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x14), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x14), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x14), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x14), 0xc, 0x0u);
            if (detail::addOffset(arg_p0, 0x24) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x24), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x24), 0x4, 0x10263910u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x2c) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x2c), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x2c), 0x4, 0x10263910u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                }
            }
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!(res_4 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_4), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x0u);
                if ((res_4 + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x4, 0x10263910u);
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_5 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x10263910u);
                    }
                }
                if ((res_4 + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x18u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x18u)), 0x4, 0x10263910u);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_6 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x10263910u);
                    }
                }
            }
        }
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x34u);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x03119614u, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x102825ccu);
            if ((res_7 + 0x14u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x14u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x14u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x14u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x14u)), 0xc, 0x0u);
                if (((res_7 + 0x14u) + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x14u) + 0x10u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x14u) + 0x10u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_9 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
                    }
                }
                if (((res_7 + 0x14u) + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x14u) + 0x18u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x14u) + 0x18u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_10 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                    }
                }
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x0u);
                    if ((res_11 + 0x10u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x10u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_12 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_11 + 0x18u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x18u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x18u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_13 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                        }
                    }
                }
            }
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x03117e40, &action_helper_03117e40);

void action_helper_0327f6e4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ebe0u);
    botw::abi::call<void>(0x030e9facu, arg_p0, detail::addOffset(arg_p0, 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ebecu);
    botw::abi::call<void>(0x030e9facu, arg_p0, detail::addOffset(arg_p0, 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ec00u);
    botw::abi::call<void>(0x030ea0ccu, arg_p0, detail::addOffset(arg_p0, 0x44),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ec14u);
    botw::abi::call<void>(0x030e9ff4u, arg_p0, detail::addOffset(arg_p0, 0x48),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029ebccu);
    botw::abi::call<void>(0x030e9ff4u, arg_p0, detail::addOffset(arg_p0, 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
    if (!(val_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(arg_p0, 0x44);
        u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_7), 0x0);
        botw::abi::call<void>(0x0379c1b4u, val_6, 0x1cu, static_cast<u32>(flag_8));
    }
}
BOTW_EXPORT(0x0327f6e4, &action_helper_0327f6e4);

u32 action_helper_02139884(void* arg_p0, u32 arg_u1) {
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1002aa08u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            if (detail::addOffset(arg_p0, 0x14) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x14), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x14), 0x4, 0x10263910u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x1c) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x1c), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x1c), 0x4, 0x10263910u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                }
            }
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!(res_4 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                if ((res_4 + 0x4u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x4u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x4u)), 0x4, 0x10263910u);
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_5 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x10263910u);
                    }
                }
                if ((res_4 + 0xcu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0xcu)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0xcu)), 0x4, 0x10263910u);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_6 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x10263910u);
                    }
                }
            }
        }
        detail::writeField<u32>(arg_p0, 0x24, 0xffffffffu);
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x28u);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x1002aa08u);
            if ((res_7 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x10u)), 0x0, 0x0u);
                if (((res_7 + 0x10u) + 0x4u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0x4u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0x4u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_9 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
                    }
                }
                if (((res_7 + 0x10u) + 0xcu) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0xcu)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x10u) + 0xcu)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_10 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                    }
                }
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x0u);
                    if ((res_11 + 0x4u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x4u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x4u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_12 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_11 + 0xcu) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0xcu)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0xcu)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_13 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                        }
                    }
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_7), 0x24, 0xffffffffu);
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x02139884, &action_helper_02139884);

void action_helper_021fabc4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x104);
    if (res_1 == 0x0u) {
        u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
        if (res_2 != 0x0u) {
            return;
        } else {
            f32 fval_3 = detail::readField<f32>(arg_p0, 0x64);
            if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
                botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x64));
                return;
            } else {
                botw::abi::call<void>(0x021faae8u, arg_p0);
                return;
            }
        }
    } else {
        botw::abi::call<void>(0x021fa884u, arg_p0);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x38);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_5 ^ 0x80000000u));
        f64 dval_6 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(arg_p0, 0x64, static_cast<f32>((dval_6 - 4503601774854144.0)));
        detail::writeField<f32>(arg_p0, 0x68, static_cast<f32>((dval_6 - 4503601774854144.0)));
        detail::writeField<f32>(arg_p0, 0x6c, -1.0f);
        return;
    }
}
BOTW_EXPORT(0x021fabc4, &action_helper_021fabc4);

u32 action_helper_02258e28(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486b3cu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (gval_1 != 0x0u) {
    } else {
        detail::writeField<u32>(detail::globalPtr(0x10486b3cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486b40u), 0x0, 0x10063964u);
    }
    u32 mval_12 = 0u;
    if (val_2 == 0x0u) {
        mval_12 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486b40u);
        u32 mval_11 = 0u;
        if (res_4 == 0x0u) {
            mval_11 = 0x0u;
        } else {
            u32 mval_10 = 0u;
            if (val_2 == 0x0u) {
                mval_10 = 0x0u;
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0378de50u, (val_2 + 0x818u), 0x0u, 0x0u);
                u32 gval_6 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_6 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10063924u);
                }
                u32 mval_9 = 0u;
                if (res_5 == 0x0u) {
                    mval_9 = 0x0u;
                } else {
                    u32 res_7 =
                        detail::vcallAt<u32>(detail::globalPtr(res_5), 0xe8, 0xc, 0x10485cdcu);
                    u32 mval_8 = 0u;
                    if (res_7 != 0x0u) {
                        mval_8 = res_5;
                    } else {
                        mval_8 = 0x0u;
                    }
                    mval_9 = mval_8;
                }
                mval_10 = mval_9;
            }
            mval_11 = mval_10;
        }
        mval_12 = mval_11;
    }
    return mval_12;
}
BOTW_EXPORT(0x02258e28, &action_helper_02258e28);

void action_helper_02bd6b08(void* arg_p0, void* arg_p1) {
    u32 res_1 = botw::abi::call<u32>(0x02e5b520u, arg_p0);
    if (!(res_1 == 0x0u)) {
        u32 res_2 = botw::abi::call<u32>(0x02e5bbe0u, res_1);
        if (res_2 == 0x0u) {
            botw::abi::call<void>(0x0378dce8u, arg_p1, res_1);
        } else {
            u32 gval_3 = detail::readGlobal<u32>(0x10463f38u);
            u32 res_4 = botw::abi::call<u32>(0x0378de50u, (gval_3 + 0x40u), 0x0u, 0x0u);
            u32 gval_5 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101ba810u);
            }
            u32 mval_8 = 0u;
            if (res_4 == 0x0u) {
                mval_8 = 0x0u;
            } else {
                u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(res_4), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_7 = 0u;
                if (res_6 != 0x0u) {
                    mval_7 = res_4;
                } else {
                    mval_7 = 0x0u;
                }
                mval_8 = mval_7;
            }
            if (mval_8 == 0x0u) {
                botw::abi::call<void>(0x0378dce8u, arg_p1, res_1);
            } else {
                botw::abi::call<void>(0x0378dce8u, arg_p1, mval_8);
            }
        }
    }
}
BOTW_EXPORT(0x02bd6b08, &action_helper_02bd6b08);

u32 action_helper_03268704(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x1048823cu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (gval_1 != 0x0u) {
    } else {
        detail::writeField<u32>(detail::globalPtr(0x1048823cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10488240u), 0x0, 0x1029aa1cu);
    }
    u32 mval_12 = 0u;
    if (val_2 == 0x0u) {
        mval_12 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10488240u);
        u32 mval_11 = 0u;
        if (res_4 == 0x0u) {
            mval_11 = 0x0u;
        } else {
            u32 mval_10 = 0u;
            if (val_2 == 0x0u) {
                mval_10 = 0x0u;
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0378de50u, (val_2 + 0x540u), 0x0u, 0x0u);
                u32 gval_6 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_6 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x1029a9ecu);
                }
                u32 mval_9 = 0u;
                if (res_5 == 0x0u) {
                    mval_9 = 0x0u;
                } else {
                    u32 res_7 =
                        detail::vcallAt<u32>(detail::globalPtr(res_5), 0xe8, 0xc, 0x10485cdcu);
                    u32 mval_8 = 0u;
                    if (res_7 != 0x0u) {
                        mval_8 = res_5;
                    } else {
                        mval_8 = 0x0u;
                    }
                    mval_9 = mval_8;
                }
                mval_10 = mval_9;
            }
            mval_11 = mval_10;
        }
        mval_12 = mval_11;
    }
    return mval_12;
}
BOTW_EXPORT(0x03268704, &action_helper_03268704);

u32 action_helper_021940a8(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003b170u);
    }
    if (val_2 == 0x0u) {
        return (0x0u & 0xffu);
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return (0x0u & 0xffu);
        } else {
            u32 mval_13 = 0u;
            if (val_2 == 0x0u) {
                mval_13 = 0x0u;
            } else {
                u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x8a0);
                u32 mval_12 = 0u;
                if (static_cast<u32>(flag_4) == 0x0u) {
                    mval_12 = 0x0u;
                } else {
                    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x874);
                    u32 mval_11 = 0u;
                    if (val_5 == 0x0u) {
                        u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x6b4);
                        u32 mval_7 = 0u;
                        if (res_6 != 0x0u) {
                            mval_7 = 0x0u;
                        } else {
                            mval_7 = 0x1u;
                        }
                        mval_11 = mval_7;
                    } else {
                        u32 mval_10 = 0u;
                        if (val_5 != 0x2u) {
                            mval_10 = 0x0u;
                        } else {
                            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x6b4);
                            u32 mval_9 = 0u;
                            if (res_8 != 0x0u) {
                                mval_9 = 0x0u;
                            } else {
                                mval_9 = 0x1u;
                            }
                            mval_10 = mval_9;
                        }
                        mval_11 = mval_10;
                    }
                    mval_12 = mval_11;
                }
                mval_13 = mval_12;
            }
            return (mval_13 & 0xffu);
        }
    }
}
BOTW_EXPORT(0x021940a8, &action_helper_021940a8);

void action_helper_023c3478(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10487aa4u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a12e0u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10487aa0u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xf00);
                if (!(((val_4 >> 4u) & 0x1u) == 0x0u)) {
                    botw::abi::call<void>(0x024875dcu, val_2);
                    botw::abi::call<void>(0x024873c4u, val_2, 0x0u);
                    botw::abi::call<void>(0x024873e8u, val_2, 0x0u);
                    u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x031abb78u, val_8, 0x100a1300u);
                    u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x031abb78u, val_10, 0x100a12f0u);
                    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x0359baa8u, val_12);
                }
            }
        }
    }
}
BOTW_EXPORT(0x023c3478, &action_helper_023c3478);
} // namespace uking::action
