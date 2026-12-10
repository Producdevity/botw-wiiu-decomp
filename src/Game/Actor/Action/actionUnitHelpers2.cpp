// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_020c1da4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x40);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_3);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x204);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_6);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_4), 0x214);
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_9);
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_4), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_10);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_11);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_12);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_7 - fval_13));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_8 - fval_14));
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_17);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_15 - fval_18));
    u32 mval_24 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                       static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))) >
          static_cast<f64>(0.0f))) {
        mval_24 = val_4;
    } else {
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_23 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_20 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_21 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_22 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                            static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                static_cast<f64>(static_cast<f32>(fval_15 - fval_18)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                        0.5f))));
        mval_24 = val_23;
    }
    f32 fval_29 = detail::readField<f32>(detail::globalPtr(mval_24), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_29);
    f32 fval_30 = detail::readField<f32>(detail::globalPtr(mval_24), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_30);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(mval_24), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_31);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                      static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_36 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(fval_33 * fval_33))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_37 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(fval_33 * fval_33))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_38 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_33 * fval_33))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                static_cast<f64>(static_cast<f32>(fval_33 * fval_33)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_35), static_cast<f64>(fval_35),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_34), static_cast<f64>(fval_34),
                                    static_cast<f64>(static_cast<f32>(fval_33 * fval_33))))))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x14), 0x10549de8u);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x40);
    u32 val_41 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_42 = detail::readField<u32>(detail::globalPtr(val_41), 0x394);
    botw::abi::call<void>(0x03713060u, val_42, 0x9u);
}
BOTW_EXPORT(0x020c1da4, &action_helper_020c1da4);

void action_helper_022e76a0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallAt<void>(arg_p0, 0xc, 0x10c);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_3 = detail::readField<u32>(arg_p0, 0x24);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549dd0u);
    f32 gfval_5 = detail::readGlobal<f32>(0x10549dd8u);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549dd4u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_6);
    if (val_3 != 0x0u) {
        if (!(val_3 != 0x4u)) {
            u32 res_7 = detail::vcallAt<u32>(
                arg_p0, 0xc, 0x11c, detail::addOffset(stack_buf.ptr(), 0x14),
                detail::addOffset(stack_buf.ptr(), 0x8), detail::addOffset(arg_p0, 0x3c),
                detail::addOffset(arg_p0, 0x44));
            if (!(res_7 != 0x0u)) {
                detail::writeField<u32>(arg_p0, 0x28, 0x0u);
            }
        }
    } else {
        u32 res_8 =
            detail::vcallAt<u32>(arg_p0, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x14),
                                 detail::addOffset(stack_buf.ptr(), 0x8),
                                 detail::addOffset(arg_p0, 0x3c), detail::addOffset(arg_p0, 0x44));
        if (res_8 == 0x0u) {
            detail::writeField<u32>(arg_p0, 0x28, 0x0u);
        }
    }
    u32 res_9 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 mval_16 = 0u;
    if (res_9 == 0x0u) {
        detail::vcallAt<void>(arg_p0, 0xc, 0x124, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 gval_11 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_11 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x1007a244u);
        }
        mval_16 = val_12;
    } else {
        detail::vcallAt<void>(arg_p0, 0xc, 0x124, detail::addOffset(stack_buf.ptr(), 0x14),
                              0x10549dd0u);
        u32 gval_14 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_15 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_14 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x1007a244u);
        }
        mval_16 = val_15;
    }
    if (mval_16 == 0x0u) {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
    } else {
        u32 res_19 = detail::vcallAt<u32>(detail::globalPtr(mval_16), 0xe8, 0xc, 0x104868f8u);
        if (res_19 == 0x0u) {
            botw::abi::call<void>(0x030ea2e0u, arg_p0);
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
        } else {
            if (mval_16 == 0x0u) {
                botw::abi::call<void>(0x030ea2e0u, arg_p0);
                botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
            } else {
                u32 val_22 = detail::readField<u32>(arg_p0, 0x28);
                if (val_22 != 0x0u) {
                    if (val_22 != 0x1u) {
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                    } else {
                        u8 flag_23 = detail::readField<u8>(arg_p0, 0x39);
                        botw::abi::call<void>(0x0202c208u, mval_16, static_cast<u32>(flag_23), 0x0u,
                                              0x10549dd0u, 0x0u, 0x10549dd0u);
                        botw::abi::call<void>(0x0378da14u,
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                    }
                } else {
                    u8 flag_25 = detail::readField<u8>(arg_p0, 0x39);
                    botw::abi::call<void>(0x0202c3e4u, mval_16, static_cast<u32>(flag_25));
                    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
                }
            }
        }
    }
}
BOTW_EXPORT(0x022e76a0, &action_helper_022e76a0);

void action_helper_0210fa34(void* arg_p0, void* arg_p1, void* arg_p2) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0294ecd8u, val_1);
    f32 fval_3 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_4 = detail::readField<f32>(arg_p1, 0x4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_2), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_2), 0x4);
    f32 fval_7 = detail::readField<f32>(arg_p1, 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_5 - fval_3));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_6 - fval_4));
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_2), 0x8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_9 - fval_7));
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                         static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                      static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_11 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                     static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(fval_8 * fval_8))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_12 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                     static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(fval_8 * fval_8))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                     static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                 static_cast<f64>(static_cast<f32>(fval_9 - fval_7)),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(fval_8 * fval_8))))))))))) *
                        0.5f))));
    }
    u32 val_14 = detail::readField<u32>(arg_p2, 0x40);
    u32 val_15 = detail::readField<u32>(arg_p2, 0x48);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_14);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    u32 val_17 = detail::readField<u32>(arg_p2, 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_15);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_17);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_16)));
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(fval_18)));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_19)));
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_21);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_20);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_24);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_25);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_23);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_22);
    f32 fmv_29 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                    static_cast<f64>(static_cast<f32>(fval_22 * fval_22)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_29 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                  static_cast<f64>(static_cast<f32>(fval_22 * fval_22)))))));
    } else {
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_26 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_22 * fval_22))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_22 * fval_22))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(fval_22 * fval_22)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                    static_cast<f64>(static_cast<f32>(fval_22 * fval_22))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_27 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_22 * fval_22))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_22 * fval_22))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(fval_22 * fval_22)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                    static_cast<f64>(static_cast<f32>(fval_22 * fval_22))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_28 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_22 * fval_22))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_22 * fval_22))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(fval_22 * fval_22)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                    static_cast<f64>(static_cast<f32>(fval_22 * fval_22))))))))))) *
                        0.5f))));
        fmv_29 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                      static_cast<f64>(static_cast<f32>(fval_22 * fval_22))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                    static_cast<f64>(static_cast<f32>(fval_22 * fval_22))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_22 * fval_22))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                     static_cast<f64>(static_cast<f32>(fval_22 * fval_22)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_25), static_cast<f64>(fval_25),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(fval_22 * fval_22))))))))))) *
                    0.5f)));
    }
    u32 val_33 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_34 = detail::readField<u32>(arg_p0, 0x24);
    if (!(static_cast<f64>(fmv_29) < static_cast<f64>(1.1920929e-07f))) {
    } else {
        f32 gfval_35 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_36 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_35);
        f32 gfval_37 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_36);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_37);
    }
    u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_40);
    u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_41);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_42);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_33), 0x0);
    f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_34), 0x0);
    botw::abi::call<void>(0x02b7fe28u, detail::addOffset(arg_p0, 0x6c),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x38), 0x1u, fval_44, fval_43,
                          static_cast<f32>(fval_43 / 10.0f));
    botw::abi::call<void>(0x02b81480u, detail::addOffset(arg_p0, 0x6c), arg_p2);
}
BOTW_EXPORT(0x0210fa34, &action_helper_0210fa34);

u32 action_helper_023690ec(void* arg_p0, void* arg_p1, u32 arg_u2, void* arg_p3) {
    botw::GuestLocal<detail::LocalStorage<0xe0u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x98);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 mval_11 = 0u;
    if (static_cast<u32>(flag_1) != 0x0u) {
        mval_11 = val_2;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0378af6cu, val_2);
        u32 mval_10 = 0u;
        if (res_3 == 0x0u) {
            mval_10 = val_2;
        } else {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_5 = botw::abi::call<u32>(0x0378af6cu, val_4);
            u32 gval_6 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_6 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10090a80u);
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
            mval_10 = mval_9;
        }
        mval_11 = mval_10;
    }
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xfu);
    u32 res_12 = botw::abi::call<u32>(0x02b6768cu, mval_11);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x30), res_12,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xau);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x10));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x9u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x2u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x18));
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x0u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x1c));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x4u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x20));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0xdu);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x24));
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x3u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0xcu);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x2c));
    botw::abi::call<void>(0x034c9df4u, detail::addOffset(stack_buf.ptr(), 0x30), arg_p1, arg_u2);
    detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x0u);
    u32 res_24 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x30));
    if (res_24 == 0x0u) {
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x30), 0x2u);
        return 0x0u;
    } else {
        if (!(arg_p3 == nullptr)) {
            botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x30), arg_p3);
        }
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x30), 0x2u);
        return 0x1u;
    }
}
BOTW_EXPORT(0x023690ec, &action_helper_023690ec);

void action_helper_023b8064(void* arg_p0, f32 arg_f0, f32 arg_f1) {
    botw::GuestLocal<detail::LocalStorage<0x78u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x023b7f18u, arg_p0, fval_2);
    botw::abi::call<void>(0x023b8014u, arg_p0, arg_f1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_5);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_7);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_3), 0x1f8);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_3), 0x208);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_11);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_3), 0x218);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_14);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    u32 val_18 = detail::readField<u32>(arg_p0, 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, static_cast<f32>(fval_14 * arg_f0));
    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, static_cast<f32>(fval_15 * arg_f0));
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_16 * arg_f0));
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_19);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_20);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_22);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_17 + fval_21));
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_12 + fval_23));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_13 + fval_24));
    (void)detail::readField<f32>(detail::globalPtr(val_18), 0x0);
    botw::abi::call<void>(0x02956254u, detail::addOffset(stack_buf.ptr(), 0x8), val_3);
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fmv_33 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_33 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                  static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))));
    } else {
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_30 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_31 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_32 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))))))))) *
                        0.5f))));
        fmv_33 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                      static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_27 * fval_27))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                     static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))))))))) *
                    0.5f)));
    }
    detail::writeField<f32>(arg_p0, 0x3c, fmv_33);
    detail::writeField<f32>(arg_p0, 0x40, fmv_33);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x3c));
    u32 val_35 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_36 = botw::abi::call<u32>(0x037966a8u, val_35);
    if (!(res_36 == 0x0u)) {
        f32 fval_37 = detail::readField<f32>(arg_p0, 0x3c);
        botw::abi::call<void>(0x03448b44u, res_36, static_cast<f32>(fval_37 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_36, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344a3e8u, res_36, 0x1u);
    }
}
BOTW_EXPORT(0x023b8064, &action_helper_023b8064);

void action_helper_0206e368(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x2a9);
    if (static_cast<u32>(flag_1) == 0x0u) {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x86f);
        if (!(static_cast<u32>(flag_2) == 0x0u)) {
            botw::abi::call<void>(0x0383f67cu, detail::addOffset(arg_p0, 0x278));
            detail::writeField<f32>(arg_p0, 0x85c, 0.0f);
            detail::writeField<u8>(arg_p0, 0x868, static_cast<u8>(0x0u));
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            detail::writeField<u8>(arg_p0, 0x86f, static_cast<u8>(0x0u));
            detail::writeField<u8>(arg_p0, 0x86e, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x0339a25cu, val_4);
        }
        u8 flag_6 = detail::readField<u8>(arg_p0, 0x86e);
        if (!(static_cast<u32>(flag_6) == 0x0u)) {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
            detail::writeField<u8>(arg_p0, 0x86e, static_cast<u8>(0x0u));
            botw::abi::call<void>(0x0383e968u, val_7);
        }
        return;
    } else {
        u32 res_8 = botw::abi::call<u32>(0x0383f578u, detail::addOffset(arg_p0, 0x7dc), 0x1u);
        u32 mval_14 = 0u;
        if (res_8 == 0x0u) {
            mval_14 = res_8;
        } else {
            u8 flag_9 = detail::readField<u8>(arg_p0, 0x86c);
            u32 mval_13 = 0u;
            if (static_cast<u32>(flag_9) == 0x0u) {
                mval_13 = res_8;
            } else {
                u8 flag_10 = detail::readField<u8>(arg_p0, 0x86e);
                u32 mval_12 = 0u;
                if (static_cast<u32>(flag_10) != 0x0u) {
                    mval_12 = res_8;
                } else {
                    u32 res_11 =
                        botw::abi::call<u32>(0x0383f67cu, detail::addOffset(arg_p0, 0x7dc));
                    detail::writeField<u8>(arg_p0, 0x86e, static_cast<u8>(0x1u));
                    mval_12 = res_11;
                }
                mval_13 = mval_12;
            }
            mval_14 = mval_13;
        }
        u32 val_15 = detail::readField<u32>(arg_p0, 0x1c);
        u32 mval_26 = 0u;
        if (val_15 == 0x0u) {
            mval_26 = mval_14;
        } else {
            u32 res_16 = botw::abi::call<u32>(0x02d3fb60u, detail::addOffset(arg_p0, 0x18));
            u32 mval_25 = 0u;
            if (res_16 == 0x0u) {
                mval_25 = res_16;
            } else {
                u8 flag_17 = detail::readField<u8>(arg_p0, 0x86f);
                u32 mval_24 = 0u;
                if (static_cast<u32>(flag_17) != 0x0u) {
                    mval_24 = res_16;
                } else {
                    u8 flag_18 = detail::readField<u8>(arg_p0, 0x2a8);
                    u32 mval_23 = 0u;
                    if (static_cast<u32>(flag_18) == 0x0u) {
                        mval_23 = res_16;
                    } else {
                        u8 flag_19 = detail::readField<u8>(arg_p0, 0x86d);
                        detail::writeField<u8>(arg_p0, 0x868, static_cast<u8>(0x1u));
                        detail::writeField<u8>(arg_p0, 0x86f, static_cast<u8>(0x1u));
                        u32 mval_22 = 0u;
                        if (static_cast<u32>(flag_19) == 0x0u) {
                            mval_22 = res_16;
                        } else {
                            u32 val_20 = detail::readField<u32>(arg_p0, 0x0);
                            u32 res_21 = botw::abi::call<u32>(0x0339a25cu, val_20);
                            mval_22 = res_21;
                        }
                        detail::writeField<u8>(arg_p0, 0x86a, static_cast<u8>(0x0u));
                        mval_23 = mval_22;
                    }
                    mval_24 = mval_23;
                }
                mval_25 = mval_24;
            }
            mval_26 = mval_25;
        }
        u8 flag_27 = detail::readField<u8>(arg_p0, 0x868);
        if (static_cast<u32>(flag_27) == 0x0u) {
            return;
        } else {
            u32 gval_28 = detail::readGlobal<u32>(0x1047c258u);
            u32 res_29 = botw::abi::call<u32>(0x020077c4u, mval_26);
            u32 val_30 = detail::readGuest<u32>(((res_29 << 2u) & 0xfffffffcu) + 0x1054aba0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_30);
            u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 mval_32 = 0u;
            if (val_31 >= 0x3u) {
                mval_32 = (gval_28 + 0xd8u);
            } else {
                mval_32 = ((gval_28 + 0xd8u) + ((val_31 << 2u) & 0xfffffffcu));
            }
            u32 val_33 = detail::readField<u32>(detail::globalPtr(mval_32), 0x0);
            f32 fval_34 = detail::readField<f32>(arg_p0, 0x85c);
            f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_33), 0x0);
            detail::writeField<f32>(arg_p0, 0x85c, static_cast<f32>(fval_34 + fval_35));
            if (!(static_cast<f64>(static_cast<f32>(fval_34 + fval_35)) > static_cast<f64>(2.0f))) {
                return;
            } else {
                u32 val_36 = detail::readField<u32>(arg_p0, 0x0);
                detail::writeField<u8>(arg_p0, 0x868, static_cast<u8>(0x0u));
                botw::abi::call<void>(0x0339a25cu, val_36);
                detail::writeField<f32>(arg_p0, 0x85c, 0.0f);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0206e368, &action_helper_0206e368);

u32 action_helper_0219253c(void* arg_p0, void* arg_p1, void* arg_p2, void* arg_p3) {
    botw::GuestLocal<detail::LocalStorage<0xe0u>> stack_buf{};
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
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4a4);
                if (res_4 == 0x0u) {
                    return 0x0u;
                } else {
                    f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_4), 0x204);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_5);
                    f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_4), 0x214);
                    f32 fval_7 = detail::readField<f32>(arg_p2, 0x0);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
                    f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_4), 0x224);
                    f32 fval_9 = detail::readField<f32>(arg_p2, 0x4);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
                    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_7);
                    f32 fval_11 = detail::readField<f32>(arg_p2, 0x8);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_9);
                    f32 fval_12 = detail::readField<f32>(arg_p3, 0x8);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
                    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_15 = detail::readField<f32>(arg_p3, 0x0);
                    f32 fval_16 = detail::readField<f32>(arg_p3, 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xfu);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                            static_cast<f32>(fval_11 + fval_12));
                    detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                            static_cast<f32>(fval_13 + fval_15));
                    detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                            static_cast<f32>(fval_14 + fval_16));
                    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x34),
                                          0x0u, detail::addOffset(stack_buf.ptr(), 0x20));
                    botw::abi::call<void>(0x034c9df4u, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x8),
                                          detail::addOffset(stack_buf.ptr(), 0x14));
                    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x8u);
                    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x24));
                    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0xau);
                    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x28));
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x2u);
                    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x2c));
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0xcu);
                    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                                          detail::addOffset(stack_buf.ptr(), 0x30));
                    u32 res_23 =
                        botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x34));
                    if (res_23 == 0x0u) {
                        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34),
                                              0x2u);
                        return 0x0u;
                    } else {
                        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        detail::writeField<f32>(arg_p1, 0x0, fval_25);
                        detail::writeField<f32>(arg_p1, 0x4, fval_26);
                        detail::writeField<f32>(arg_p1, 0x8, fval_24);
                        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34),
                                              0x2u);
                        return 0x1u;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0219253c, &action_helper_0219253c);

void action_helper_02c72104(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 mval_2 = 0u;
    if (static_cast<s32>(arg_u1) >= static_cast<s32>(0x0u)) {
        mval_2 = arg_u1;
    } else {
        mval_2 = 0x0u;
    }
    botw::abi::call<void>(0x02d955ccu, val_1);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x16f0);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    if (val_4 == 0xffffffffu) {
        botw::abi::call<void>(0x037130a8u, val_5, 0x0u, 0x1u);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x394);
        botw::abi::call<void>(0x03713060u, val_7, 0x6u);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x19b0);
        if (val_9 != 0x2u) {
            if (mval_2 != 0x0u) {
                if (mval_2 != 0x1u) {
                    if (mval_2 != 0x2u) {
                        if (!(mval_2 != 0x3u)) {
                            botw::abi::call<void>(0x02d4ad40u, val_8, 0x101cae38u, 0x1u, -1.0f);
                        }
                    } else {
                        botw::abi::call<void>(0x02d4ad40u, val_8, 0x101cae30u, 0x1u, -1.0f);
                    }
                } else {
                    botw::abi::call<void>(0x02d4ad40u, val_8, 0x101cae28u, 0x1u, -1.0f);
                }
            } else {
                botw::abi::call<void>(0x02d4ad40u, val_8, 0x101cae20u, 0x1u, -1.0f);
            }
        } else {
            botw::abi::call<void>(0x02d4ad40u, val_8, 0x101cae18u, 0x1u, -1.0f);
        }
    } else {
        botw::abi::call<void>(0x037130a8u, val_5, 0x0u, 0x1u);
        u32 val_11 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x394);
        u32 res_13 = botw::abi::call<u32>(0x037cd5acu, (val_11 + 0x169cu));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (res_13 ^ 0x80000000u));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        (void)detail::readField<f64>(stack_buf.ptr(), 0x8);
        (void)detail::readGlobal<f32>(0x1058039cu);
        botw::abi::call<void>(0x03713060u, val_12, 0x6u);
        u32 val_16 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x19b0);
        if (val_17 != 0x2u) {
            if (mval_2 != 0x0u) {
                if (mval_2 != 0x1u) {
                    if (mval_2 != 0x2u) {
                        if (!(mval_2 != 0x3u)) {
                            botw::abi::call<void>(0x02d4ad40u, val_16, 0x101cae38u, 0x1u, -1.0f);
                        }
                    } else {
                        botw::abi::call<void>(0x02d4ad40u, val_16, 0x101cae30u, 0x1u, -1.0f);
                    }
                } else {
                    botw::abi::call<void>(0x02d4ad40u, val_16, 0x101cae28u, 0x1u, -1.0f);
                }
            } else {
                botw::abi::call<void>(0x02d4ad40u, val_16, 0x101cae20u, 0x1u, -1.0f);
            }
        } else {
            botw::abi::call<void>(0x02d4ad40u, val_16, 0x101cae18u, 0x1u, -1.0f);
        }
    }
}
BOTW_EXPORT(0x02c72104, &action_helper_02c72104);

void action_helper_021da62c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x3u);
        botw::abi::call<void>(0x02b61634u, detail::addOffset(arg_p0, 0x84), res_2,
                              detail::addOffset(stack_buf.ptr(), 0x20));
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    f32 fres_5 = botw::abi::call<f32>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x3c), val_4);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_7);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_8)));
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_10)));
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_11)));
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_12);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_14);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_17);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_16);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_15);
    f32 fmv_22 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_22 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                  static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))));
    } else {
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_18 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_19 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_20 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))))))))) *
                        0.5f))));
        fmv_22 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                      static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_15 * fval_15))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                     static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))))))))) *
                    0.5f)));
    }
    if (!(!(static_cast<f64>(fmv_22) < static_cast<f64>(1.1920929e-07f)))) {
        f32 gfval_23 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_24 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_23);
        f32 gfval_25 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_24);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_25);
    }
    u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_27);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_28);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_26);
    f32 fres_29 = botw::abi::call<f32>(0x03c6fcf0u, (val_1 + 0x25cu), fres_5);
    detail::writeField<f32>(arg_p0, 0x30, fres_29);
    detail::writeField<f32>(arg_p0, 0x34, fres_29);
    f32 fres_30 = botw::abi::call<f32>(0x037cfd58u, (val_1 + 0x268u),
                                       detail::addOffset(stack_buf.ptr(), 0x30));
    detail::writeField<f32>(arg_p0, 0x78, fres_30);
    detail::writeField<f32>(arg_p0, 0x7c, fres_30);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(arg_p0, 0x54), val_1);
    u8 flag_31 = detail::readField<u8>(arg_p0, 0xb);
    detail::writeField<f32>(arg_p0, 0x48, 0.0f);
    detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
    detail::writeField<f32>(arg_p0, 0x44, 1.0f);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_31) | 0x4u)));
    detail::writeField<f32>(arg_p0, 0x40, 0.0f);
    detail::writeField<f32>(arg_p0, 0x4c, 0.0f);
    detail::writeField<f32>(arg_p0, 0x50, 1.0f);
}
BOTW_EXPORT(0x021da62c, &action_helper_021da62c);

void action_helper_020f7ed8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 == 0x0u) {
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10263a00u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x10263910u);
        u32 res_3 = botw::abi::call<u32>(0x02953354u, val_1, 0x2fu,
                                         detail::addOffset(stack_buf.ptr(), 0x28), 0x0u, 0x0u);
        if (res_3 == 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x3716640u);
            u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_2, 0x2fu, 0x0u, 0x0u, 0x0u,
                                             detail::addOffset(stack_buf.ptr(), 0x20), 0x1u);
            if (res_4 == 0x0u) {
                botw::abi::call<void>(0x02b741a4u, val_1, 0.100000001f);
                return;
            } else {
                u32 val_5 = detail::readField<u32>(arg_p0, 0x54);
                f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
                botw::abi::call<void>(0x02b741a4u, val_1, fval_6);
                return;
            }
        } else {
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
            u32 val_8 = detail::readField<u32>(arg_p0, 0x24);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_7);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_9);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_11);
            u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_12);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_10);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_13);
            f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
            f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_8), 0x4);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_14 - fval_16));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_15 - fval_17));
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_8), 0x8);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_18 - fval_20));
            u32 val_22 = detail::readField<u32>(arg_p0, 0x50);
            f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                               static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                   static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_24 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                    static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))) *
                                    fval_23) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_25 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                    static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))) *
                                    fval_23) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_26 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                    static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(fval_18 - fval_20)),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_21),
                                                          static_cast<f64>(fval_21),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_19 * fval_19))))))))))) *
                                    fval_23) *
                                0.5f))));
            }
            botw::abi::call<void>(0x0339e0c0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
            return;
        }
    }
}
BOTW_EXPORT(0x020f7ed8, &action_helper_020f7ed8);

void action_helper_0218fe30(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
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
        if (res_3 != 0x0u) {
            if (!(val_2 == 0x0u)) {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4a4);
                if (!(res_4 == 0x0u)) {
                    botw::abi::call<void>(0x0218fb60u, arg_p0,
                                          detail::addOffset(stack_buf.ptr(), 0x44));
                    botw::abi::call<void>(0x0218fd30u, arg_p0,
                                          detail::addOffset(stack_buf.ptr(), 0x50));
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, res_4);
                    detail::writeField<f32>(stack_buf.ptr(), 0x2c, 10.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x28, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x3c, 50.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x30, 0.0f);
                    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x58);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_7);
                    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x50);
                    detail::writeField<f32>(stack_buf.ptr(), 0x38, 5.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x34, 30.0f);
                    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x54);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_8);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_9);
                    detail::writeField<f32>(stack_buf.ptr(), 0x24, 1.0f);
                    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x44);
                    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
                    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x48);
                    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_11);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_12);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_10);
                    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x1u));
                    f32 fres_13 = botw::abi::call<f32>(0x0218f4a4u, arg_p0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x24, fres_13);
                    f32 fres_14 = botw::abi::call<f32>(0x0218f6e0u, arg_p0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fres_14);
                    f32 fres_15 = botw::abi::call<f32>(0x0218f7fcu, arg_p0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x28, fres_15);
                    f32 fres_16 = botw::abi::call<f32>(0x0218f808u, arg_p0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x30, fres_16);
                    f32 fres_17 = botw::abi::call<f32>(0x0218f820u, arg_p0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x38, fres_17);
                    f32 fres_18 = botw::abi::call<f32>(0x0218fa4cu, arg_p0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fres_18);
                    if (arg_p1 == nullptr) {
                        detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x30u));
                        botw::abi::call<void>(0x0366dbc0u, detail::addOffset(stack_buf.ptr(), 0x8));
                    } else {
                        detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x38u));
                        botw::abi::call<void>(0x0366dbc0u, detail::addOffset(stack_buf.ptr(), 0x8));
                    }
                }
            }
            return;
        } else {
            return;
        }
    }
}
BOTW_EXPORT(0x0218fe30, &action_helper_0218fe30);

u32 action_helper_0222e1f4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x10);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_6 - fval_4));
    detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_7 - fval_5));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_8 - fval_9));
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_10);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_11);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_12);
    f32 fres_13 = botw::abi::call<f32>(0x037924b4u, detail::addOffset(arg_p0, 0xb8));
    f32 fval_14 = detail::readField<f32>(arg_p0, 0xb8);
    if (static_cast<f64>(fval_14) > static_cast<f64>(1.1920929e-07f)) {
        f32 fres_15 =
            botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x44), fres_13);
        f32 fval_16 = detail::readField<f32>(arg_p0, 0xb4);
        if (!(static_cast<f64>(fres_15) > static_cast<f64>(fval_16))) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    } else {
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, 3.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 gfval_20 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_21 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, static_cast<f32>(fval_6 + fval_18));
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_7 + fval_19));
        u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_17);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(gfval_20)));
        u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        f32 gfval_24 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_23);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(gfval_21)));
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(gfval_24)));
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_22);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_27);
        u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_25);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_28);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_26);
        f32 fres_29 = botw::abi::call<f32>(0x02b67150u, detail::addOffset(stack_buf.ptr(), 0x68),
                                           detail::addOffset(stack_buf.ptr(), 0x50),
                                           detail::addOffset(stack_buf.ptr(), 0x5c), 10.0f);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        u32 val_31 = detail::readField<u32>(arg_p0, 0x88);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_31), 0x0);
        if (!(static_cast<f64>(static_cast<f32>(fval_32 - fval_30)) <
              static_cast<f64>(static_cast<f32>(fval_33 - 0.200000003f)))) {
            return 0x1u;
        } else {
            u32 val_34 = detail::readField<u32>(arg_p0, 0x8c);
            f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_34), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(fval_32 - fval_30)) >
                  static_cast<f64>(static_cast<f32>(fval_35 + 0.200000003f)))) {
                return 0x1u;
            } else {
                detail::writeField<f32>(arg_p0, 0xb8, 6.0f);
                detail::writeField<f32>(arg_p0, 0xc0, -1.0f);
                detail::writeField<f32>(arg_p0, 0xbc, 6.0f);
                f32 fres_36 = botw::abi::call<f32>(
                    0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x44), fres_29);
                f32 fval_37 = detail::readField<f32>(arg_p0, 0xb4);
                if (!(static_cast<f64>(fres_36) > static_cast<f64>(fval_37))) {
                    return 0x0u;
                } else {
                    return 0x1u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0222e1f4, &action_helper_0222e1f4);

void action_helper_0238b93c(void* arg_p0, void* arg_p1, u32 arg_u2, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x030e3a9cu, arg_u2);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_4);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                      static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_5 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_7 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
    }
    u32 val_8 = detail::readField<u32>(arg_p1, 0x40);
    u32 val_9 = detail::readField<u32>(arg_p1, 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_9);
    u32 val_11 = detail::readField<u32>(arg_p1, 0x48);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_11);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_10)));
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_12)));
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_15);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, (-(fval_14)));
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_17);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_16);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_18);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_19);
    f32 fmv_23 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_23 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                  static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))));
    } else {
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_20 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_21 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_22 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_16 * fval_16))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                        0.5f))));
        fmv_23 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                      static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                    static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_16 * fval_16))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                     static_cast<f64>(static_cast<f32>(fval_16 * fval_16)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                static_cast<f64>(static_cast<f32>(fval_16 * fval_16))))))))))) *
                    0.5f)));
    }
    if (!(static_cast<f64>(fmv_23) < static_cast<f64>(1.1920929e-07f))) {
    } else {
        f32 gfval_25 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_26 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_25);
        f32 gfval_27 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_26);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_27);
    }
    u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_30);
    u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_31);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_32);
    botw::abi::call<void>(0x02b80f50u, detail::addOffset(arg_p0, 0x38),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x38), 0x1u, arg_f0);
    botw::abi::call<void>(0x02b81480u, detail::addOffset(arg_p0, 0x38), arg_p1);
}
BOTW_EXPORT(0x0238b93c, &action_helper_0238b93c);

void action_helper_021964e0(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x24, (arg_u1 ^ 0x80000000u));
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x43300000u);
        f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x20);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x5c);
        detail::writeField<f32>(arg_p0, 0x40, static_cast<f32>((dval_3 - 4503601774854144.0)));
        detail::writeField<f32>(arg_p0, 0x44, static_cast<f32>((dval_3 - 4503601774854144.0)));
        detail::writeField<f32>(arg_p0, 0x48, -1.0f);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        detail::writeField<f32>(arg_p0, 0x4c, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x4);
        detail::writeField<f32>(arg_p0, 0x50, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x8);
        detail::writeField<f32>(arg_p0, 0x54, fval_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_10);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_9)));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_11)));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_14);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_15)));
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_18);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_19);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_17);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_16);
        f32 fmv_23 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                               static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_23 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                      static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))));
        } else {
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_20 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_17 * fval_17))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_21 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_17 * fval_17))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_22 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_17 * fval_17))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17))))))))))) *
                            0.5f))));
            fmv_23 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                 static_cast<f64>(static_cast<f32>(fval_17 * fval_17))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_17 * fval_17))))))))))) *
                        0.5f)));
        }
        if (!(static_cast<f64>(fmv_23) < static_cast<f64>(1.1920929e-07f))) {
        } else {
            f32 gfval_24 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_25 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_24);
            f32 gfval_26 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_25);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_26);
        }
        u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_28);
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_29);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_30);
        botw::abi::call<void>(0x021962d0u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x34));
        u32 val_32 = detail::readField<u32>(arg_p0, 0x60);
        f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_32), 0x0);
        detail::writeField<f32>(arg_p0, 0x10, fval_33);
        f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_32), 0x0);
        detail::writeField<f32>(arg_p0, 0x14, fval_34);
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(arg_p0, 0x4c));
    }
}
BOTW_EXPORT(0x021964e0, &action_helper_021964e0);

void action_helper_022c4ba0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02b62bc8u, val_1);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x10);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x03793c14u, detail::addOffset(arg_p0, 0x34), fval_4);
        botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x34));
        detail::vcallAt<void>(arg_p0, 0xc, 0x11c);
        u32 res_8 = detail::vcallAt<u32>(arg_p0, 0xc, 0x12c);
        if (!(res_8 == 0x0u)) {
            botw::abi::call<void>(0x030ea2ccu, arg_p0);
        }
    } else {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x44);
        u32 res_10 = botw::abi::call<u32>(0x02b6c870u, res_9);
        if (res_10 == 0x0u) {
            u32 val_11 = detail::readField<u32>(arg_p0, 0x10);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
            botw::abi::call<void>(0x03793c14u, detail::addOffset(arg_p0, 0x34), fval_12);
            botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x34));
            detail::vcallAt<void>(arg_p0, 0xc, 0x11c);
            u32 res_16 = detail::vcallAt<u32>(arg_p0, 0xc, 0x12c);
            if (!(res_16 == 0x0u)) {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
            }
        } else {
            u32 res_17 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c,
                                              detail::addOffset(stack_buf.ptr(), 0x14), res_2);
            if (res_17 == 0x0u) {
                u32 val_18 = detail::readField<u32>(arg_p0, 0x10);
                f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
                botw::abi::call<void>(0x03793c14u, detail::addOffset(arg_p0, 0x34), fval_19);
                botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x34));
                detail::vcallAt<void>(arg_p0, 0xc, 0x11c);
                u32 res_23 = detail::vcallAt<u32>(arg_p0, 0xc, 0x12c);
                if (!(res_23 == 0x0u)) {
                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                }
            } else {
                u32 res_24 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x13c);
                if (!(res_24 != 0x0u)) {
                    botw::abi::call<void>(0x022c4730u, arg_p0);
                    (void)detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x02959ee0u, detail::addOffset(stack_buf.ptr(), 0x20));
                    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                    detail::writeField<f32>(arg_p0, 0x40, fval_28);
                    detail::writeField<f32>(arg_p0, 0x38, fval_29);
                    detail::writeField<f32>(arg_p0, 0x44, fval_29);
                    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                    u32 val_31 = detail::readField<u32>(arg_p0, 0x0);
                    detail::writeField<f32>(arg_p0, 0x48, fval_30);
                    detail::writeField<f32>(arg_p0, 0x34, fval_28);
                    detail::writeField<f32>(arg_p0, 0x3c, fval_30);
                    u32 res_32 = botw::abi::call<u32>(0x037966a8u, val_31);
                    if (!(res_32 != 0x0u)) {
                        f32 fres_33 = botw::abi::call<f32>(0x022c4730u, arg_p0);
                        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                                static_cast<f32>(fval_34 * fres_33));
                        detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                static_cast<f32>(fval_35 * fres_33));
                        u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_37);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10,
                                                static_cast<f32>(fval_36 * fres_33));
                        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_38);
                        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_39);
                        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_37);
                        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_38);
                        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_39);
                        botw::abi::call<void>(0x022c48c0u, arg_p0);
                    }
                }
                detail::vcallAt<void>(arg_p0, 0xc, 0x114);
                botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x34));
                detail::vcallAt<void>(arg_p0, 0xc, 0x11c);
                u32 res_44 = detail::vcallAt<u32>(arg_p0, 0xc, 0x12c);
                if (!(res_44 == 0x0u)) {
                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                }
            }
        }
    }
}
BOTW_EXPORT(0x022c4ba0, &action_helper_022c4ba0);

void action_helper_02bd8048(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba87cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1b0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba884u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1b4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba8d8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1b8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba8a4u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1bcu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba8b4u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1c0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba8c4u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1c4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba8ecu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1c8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba900u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1ccu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba88cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1d0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba86cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1d4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba874u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1d8u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba894u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x1dcu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101ba89cu);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x1e0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02bd8048, &action_helper_02bd8048);

void action_helper_022e9c18(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    f32 fval_5 = detail::readField<f32>(arg_p1, 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_4);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_9 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_10 = detail::readField<f32>(arg_p1, 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_7 - fval_9));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_8 - fval_10));
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_6 - fval_5));
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                         static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                      static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_14 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
    }
    u32 val_16 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_17);
    f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_16), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_18);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_16), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_19);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))) >
          static_cast<f64>(0.0f))) {
    } else {
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_24 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_25 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_26 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_23), static_cast<f64>(fval_23),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x14), 0x10549de8u);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x20);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x28);
    u32 val_31 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_32 = detail::readField<u32>(detail::globalPtr(val_31), 0x394);
    botw::abi::call<void>(0x03713060u, val_32, 0x9u);
}
BOTW_EXPORT(0x022e9c18, &action_helper_022e9c18);

u32 action_helper_02432724(void* arg_p0, u32 arg_u1) {
    u32 mval_36 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02c6430cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100b45e4u);
        if (detail::addOffset(arg_p0, 0x14) != nullptr) {
            if (detail::addOffset(arg_p0, 0x14) != nullptr) {
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x14), 0x8, 100.0f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x14), 0x4, 1.5f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x14), 0x0, 0.0f);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_2), 0x8, 100.0f);
                    detail::writeField<f32>(detail::globalPtr(res_2), 0x4, 1.5f);
                    detail::writeField<f32>(detail::globalPtr(res_2), 0x0, 0.0f);
                }
            }
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_3 == 0x0u)) {
                if (res_3 != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x8, 100.0f);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x4, 1.5f);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x0, 0.0f);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_4), 0x8, 100.0f);
                        detail::writeField<f32>(detail::globalPtr(res_4), 0x4, 1.5f);
                        detail::writeField<f32>(detail::globalPtr(res_4), 0x0, 0.0f);
                    }
                }
            }
        }
        detail::writeField<u32>(arg_p0, 0x24, 0x0u);
        detail::writeField<f32>(arg_p0, 0x20, 3.0f);
        detail::writeField<u32>(arg_p0, 0x28, 0x0u);
        u32 gval_5 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(arg_p0, 0x2c, gval_5);
        u32 gval_6 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(arg_p0, 0x30, gval_6);
        u32 gval_7 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u8>(arg_p0, 0x38, static_cast<u8>(0x0u));
        detail::writeField<u32>(arg_p0, 0x34, gval_7);
        detail::writeField<u8>(arg_p0, 0x39, static_cast<u8>(0x0u));
        if (detail::addOffset(arg_p0, 0x3c) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x3c), 0x0, 0x100b4570u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x3c), 0x4, 0x10263910u);
        } else {
            u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_8 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x100b4570u);
                detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
            }
        }
        if (detail::addOffset(arg_p0, 0x44) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x44), 0x0, 0x100b4570u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x44), 0x4, 0x10263910u);
        } else {
            u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_9 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x100b4570u);
                detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
            }
        }
        u32 gval_10 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(arg_p0, 0x4c, gval_10);
        u32 gval_11 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(arg_p0, 0x50, gval_11);
        u32 gval_12 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(arg_p0, 0x54, gval_12);
        if (detail::addOffset(arg_p0, 0x58) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x58), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x58), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x58), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x58), 0x8, 0x0u);
            if (detail::addOffset(arg_p0, 0x68) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x68), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x68), 0x4, 0x10263910u);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                }
            }
            if (detail::addOffset(arg_p0, 0x70) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x70), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x70), 0x4, 0x10263910u);
            } else {
                u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_14 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x4, 0x10263910u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x58), 0x24, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x58), 0x20, 0x0u);
        } else {
            u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x28u);
            if (!(res_15 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_15), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_15), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_15), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_15), 0x8, 0x0u);
                if ((res_15 + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_15 + 0x10u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_15 + 0x10u)), 0x4, 0x10263910u);
                } else {
                    u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_16 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_16), 0x4, 0x10263910u);
                    }
                }
                if ((res_15 + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_15 + 0x18u)), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr((res_15 + 0x18u)), 0x4, 0x10263910u);
                } else {
                    u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_17 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_17), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_17), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_15), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_15), 0x20, 0x0u);
            }
        }
        mval_36 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_18 = botw::abi::call<u32>(0x0308e578u, 0x80u);
        if (!(res_18 == 0x0u)) {
            botw::abi::call<void>(0x02c6430cu, res_18, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_18), 0xc, 0x100b45e4u);
            if ((res_18 + 0x14u) != 0x0u) {
                if ((res_18 + 0x14u) != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr((res_18 + 0x14u)), 0x8, 100.0f);
                    detail::writeField<f32>(detail::globalPtr((res_18 + 0x14u)), 0x4, 1.5f);
                    detail::writeField<f32>(detail::globalPtr((res_18 + 0x14u)), 0x0, 0.0f);
                } else {
                    u32 res_20 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_20 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_20), 0x8, 100.0f);
                        detail::writeField<f32>(detail::globalPtr(res_20), 0x4, 1.5f);
                        detail::writeField<f32>(detail::globalPtr(res_20), 0x0, 0.0f);
                    }
                }
            } else {
                u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_21 == 0x0u)) {
                    if (res_21 != 0x0u) {
                        detail::writeField<f32>(detail::globalPtr(res_21), 0x8, 100.0f);
                        detail::writeField<f32>(detail::globalPtr(res_21), 0x4, 1.5f);
                        detail::writeField<f32>(detail::globalPtr(res_21), 0x0, 0.0f);
                    } else {
                        u32 res_22 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!(res_22 == 0x0u)) {
                            detail::writeField<f32>(detail::globalPtr(res_22), 0x8, 100.0f);
                            detail::writeField<f32>(detail::globalPtr(res_22), 0x4, 1.5f);
                            detail::writeField<f32>(detail::globalPtr(res_22), 0x0, 0.0f);
                        }
                    }
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_18), 0x24, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_18), 0x20, 3.0f);
            detail::writeField<u32>(detail::globalPtr(res_18), 0x28, 0x0u);
            u32 gval_23 = detail::readGlobal<u32>(0x10549dd0u);
            detail::writeField<u32>(detail::globalPtr(res_18), 0x2c, gval_23);
            u32 gval_24 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(detail::globalPtr(res_18), 0x30, gval_24);
            u32 gval_25 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u8>(detail::globalPtr(res_18), 0x38, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(res_18), 0x34, gval_25);
            detail::writeField<u8>(detail::globalPtr(res_18), 0x39, static_cast<u8>(0x0u));
            if ((res_18 + 0x3cu) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x3cu)), 0x0, 0x100b4570u);
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x3cu)), 0x4, 0x10263910u);
            } else {
                u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_26 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_26), 0x0, 0x100b4570u);
                    detail::writeField<u32>(detail::globalPtr(res_26), 0x4, 0x10263910u);
                }
            }
            if ((res_18 + 0x44u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x44u)), 0x0, 0x100b4570u);
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x44u)), 0x4, 0x10263910u);
            } else {
                u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_27 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x100b4570u);
                    detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x10263910u);
                }
            }
            u32 gval_28 = detail::readGlobal<u32>(0x10549dd0u);
            detail::writeField<u32>(detail::globalPtr(res_18), 0x4c, gval_28);
            u32 gval_29 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(detail::globalPtr(res_18), 0x50, gval_29);
            u32 gval_30 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(detail::globalPtr(res_18), 0x54, gval_30);
            if ((res_18 + 0x58u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x58u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x58u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x58u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x58u)), 0x8, 0x0u);
                if (((res_18 + 0x58u) + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_18 + 0x58u) + 0x10u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_18 + 0x58u) + 0x10u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_31 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_31 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_31), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_31), 0x4, 0x10263910u);
                    }
                }
                if (((res_18 + 0x58u) + 0x18u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_18 + 0x58u) + 0x18u)), 0x0,
                                            0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(((res_18 + 0x58u) + 0x18u)), 0x4,
                                            0x10263910u);
                } else {
                    u32 res_32 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_32 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_32), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_32), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x58u)), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_18 + 0x58u)), 0x20, 0x0u);
            } else {
                u32 res_33 = botw::abi::call<u32>(0x0308e578u, 0x28u);
                if (!(res_33 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_33), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_33), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_33), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_33), 0x8, 0x0u);
                    if ((res_33 + 0x10u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_33 + 0x10u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_33 + 0x10u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_34 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_34 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_34), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_34), 0x4, 0x10263910u);
                        }
                    }
                    if ((res_33 + 0x18u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_33 + 0x18u)), 0x0,
                                                0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr((res_33 + 0x18u)), 0x4,
                                                0x10263910u);
                    } else {
                        u32 res_35 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_35 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_35), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_35), 0x4, 0x10263910u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_33), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_33), 0x20, 0x0u);
                }
            }
        }
        mval_36 = res_18;
    }
    return mval_36;
}
BOTW_EXPORT(0x02432724, &action_helper_02432724);

u32 action_helper_02beba30(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10549dd8u);
        u32 gval_3 = detail::readGlobal<u32>(0x10549dd0u);
        u32 gval_4 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_3);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_4);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_2);
        u32 res_5 =
            botw::abi::call<u32>(0x02beb8e8u, arg_p0, detail::addOffset(stack_buf.ptr(), 0xc));
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        if (static_cast<f64>(fval_6) != static_cast<f64>(fval_6)) {
            return 0x0u;
        } else {
            f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            if (static_cast<f64>(fval_7) != static_cast<f64>(fval_7)) {
                return 0x0u;
            } else {
                f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                if (static_cast<f64>(fval_8) != static_cast<f64>(fval_8)) {
                    return 0x0u;
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x02e5b520u, res_5);
                    if (res_9 != 0x0u) {
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
                        u32 res_10 = botw::abi::call<u32>(0x02e5b500u,
                                                          detail::addOffset(stack_buf.ptr(), 0xc),
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        if (res_10 != 0x0u) {
                            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                            u32 val_13 = detail::readField<u32>(arg_p0, 0x130);
                            f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
                            if (!(static_cast<f64>(static_cast<f32>(
                                      static_cast<f32>(static_cast<f32>(fval_12 - fval_11) - 1.0f) /
                                      5.0f)) < static_cast<f64>(0.0f))) {
                                f32 fmv_15 = 0.0f;
                                if (!(static_cast<f64>(static_cast<f32>(
                                          static_cast<f32>(static_cast<f32>(fval_12 - fval_11) -
                                                           1.0f) /
                                          5.0f)) > static_cast<f64>(1.0f))) {
                                    fmv_15 = static_cast<f32>(
                                        static_cast<f32>(static_cast<f32>(fval_12 - fval_11) -
                                                         1.0f) /
                                        5.0f);
                                } else {
                                    fmv_15 = 1.0f;
                                }
                                f32 fres_16 = botw::abi::call<f32>(0x02beb800u, arg_p0, fval_14);
                                detail::writeField<f32>(arg_p1, 0x0,
                                                        static_cast<f32>(fres_16 * fmv_15));
                            } else {
                                f32 fres_17 = botw::abi::call<f32>(0x02beb800u, arg_p0, fval_14);
                                detail::writeField<f32>(arg_p1, 0x0,
                                                        static_cast<f32>(fres_17 * 0.0f));
                            }
                            return 0x1u;
                        } else {
                            u32 val_19 = detail::readField<u32>(arg_p0, 0x130);
                            f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
                            f32 fres_21 = botw::abi::call<f32>(0x02beb800u, arg_p0, fval_20);
                            detail::writeField<f32>(arg_p1, 0x0, fres_21);
                            return 0x1u;
                        }
                    } else {
                        return 0x0u;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02beba30, &action_helper_02beba30);

void action_helper_021161c8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x1f8);
    detail::writeField<f32>(arg_p0, 0x10, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x208);
    detail::writeField<f32>(arg_p0, 0x14, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x218);
    detail::writeField<f32>(arg_p0, 0x18, fval_4);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                      static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x18);
        f32 fval_6 = detail::readField<f32>(arg_p0, 0x10);
        f32 fval_7 = detail::readField<f32>(arg_p0, 0x14);
        detail::writeField<f32>(
            arg_p0, 0x18,
            static_cast<f32>(
                fval_5 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x10,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x14,
            static_cast<f32>(
                fval_7 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
    }
    u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x1fc);
    detail::writeField<f32>(arg_p0, 0x28, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x20c);
    detail::writeField<f32>(arg_p0, 0x2c, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_8), 0x21c);
    detail::writeField<f32>(arg_p0, 0x30, fval_11);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                      static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_12 = detail::readField<f32>(arg_p0, 0x30);
        f32 fval_13 = detail::readField<f32>(arg_p0, 0x28);
        f32 fval_14 = detail::readField<f32>(arg_p0, 0x2c);
        detail::writeField<f32>(
            arg_p0, 0x30,
            static_cast<f32>(
                fval_12 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x28,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x2c,
            static_cast<f32>(
                fval_14 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
    }
    u32 val_15 = detail::readField<u32>(arg_p0, 0x3c);
    u8 flag_16 = detail::readField<u8>(detail::globalPtr(val_15), 0x0);
    u32 val_17 = detail::readField<u32>(arg_p0, 0x48);
    f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x0);
    f32 fmv_19 = 0.0f;
    if (static_cast<u32>(flag_16) == 0x0u) {
        fmv_19 = fval_18;
    } else {
        fmv_19 = (-(fval_18));
    }
    f32 fval_20 = detail::readField<f32>(arg_p0, 0x10);
    f32 fval_21 = detail::readField<f32>(arg_p0, 0x14);
    f32 fval_22 = detail::readField<f32>(arg_p0, 0x18);
    detail::writeField<f32>(arg_p0, 0x10,
                            static_cast<f32>(fval_20 * static_cast<f32>(fmv_19 / 30.0f)));
    detail::writeField<f32>(arg_p0, 0x14,
                            static_cast<f32>(fval_21 * static_cast<f32>(fmv_19 / 30.0f)));
    detail::writeField<f32>(arg_p0, 0x18,
                            static_cast<f32>(fval_22 * static_cast<f32>(fmv_19 / 30.0f)));
    u32 gval_23 = detail::readGlobal<u32>(0x1047c258u);
    u32 res_24 = botw::abi::call<u32>(0x020077c4u, arg_p0);
    u32 val_25 = detail::readGuest<u32>(((res_24 << 2u) & 0xfffffffcu) + 0x1054aba0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_25);
    u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 mval_27 = 0u;
    if (val_26 >= 0x3u) {
        mval_27 = (gval_23 + 0xb4u);
    } else {
        mval_27 = ((gval_23 + 0xb4u) + ((val_26 << 2u) & 0xfffffffcu));
    }
    u32 val_28 = detail::readField<u32>(detail::globalPtr(mval_27), 0x0);
    f32 fval_29 = detail::readField<f32>(arg_p0, 0x10);
    f32 fval_30 = detail::readField<f32>(arg_p0, 0x14);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_28), 0x0);
    f32 fval_32 = detail::readField<f32>(arg_p0, 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_29 * fval_31));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_30 * fval_31));
    u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_33);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_34);
    f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_32 * fval_31));
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(arg_p0, 0x1c, fval_35);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_37);
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(arg_p0, 0x20, fval_36);
    detail::writeField<f32>(arg_p0, 0x24, fval_38);
}
BOTW_EXPORT(0x021161c8, &action_helper_021161c8);

void action_helper_023625b0(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0xcc);
    if (!(static_cast<s32>(val_2) >= static_cast<s32>(val_1))) {
        botw::abi::call<void>(0x02b7f3dcu, detail::addOffset(arg_p0, 0x4c), arg_p1);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x204);
        u32 val_6 = detail::readField<u32>(arg_p1, 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_5);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x214);
        u32 val_8 = detail::readField<u32>(arg_p1, 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_7);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_4), 0x224);
        u32 val_10 = detail::readField<u32>(arg_p1, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_10);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_11 - fval_13));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_12 - fval_14));
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_16 - fval_9));
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_9);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                           static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                               static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_18 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                           static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_19 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                           static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_20 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                           static_cast<f64>(static_cast<f32>(fval_16 - fval_9)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            0.5f))));
        }
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_24);
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_27 = detail::readField<u32>(arg_p0, 0xb8);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_26);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_25);
        f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_27), 0x0);
        f32 fval_31 = detail::readField<f32>(arg_p1, 0x0);
        f32 fval_32 = detail::readField<f32>(arg_p1, 0x4);
        u32 val_33 = detail::readField<u32>(arg_p0, 0xcc);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                static_cast<f32>(static_cast<f32>(fval_28 * fval_30) + fval_31));
        detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                static_cast<f32>(static_cast<f32>(fval_29 * fval_30) + fval_32));
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_36 = detail::readField<f32>(arg_p1, 0x8);
        detail::writeField<u8>(arg_p0, 0xa1, static_cast<u8>(0x1u));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_34 * fval_30));
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(arg_p0, 0xa4, fval_35);
        detail::writeField<f32>(arg_p0, 0xa8, fval_37);
        detail::writeField<f32>(arg_p0, 0xac,
                                static_cast<f32>(static_cast<f32>(fval_34 * fval_30) + fval_36));
        if (val_33 != 0x0u) {
            u32 val_38 = detail::readField<u32>(arg_p0, 0xc4);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_38);
            botw::abi::call<void>(0x030b0cb8u, detail::addOffset(arg_p0, 0x94),
                                  detail::addOffset(stack_buf.ptr(), 0x34));
            u32 val_39 = detail::readField<u32>(arg_p0, 0xcc);
            detail::writeField<u32>(arg_p0, 0xcc, (val_39 + 0x1u));
        } else {
            u32 val_40 = detail::readField<u32>(arg_p0, 0xbc);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_40);
            botw::abi::call<void>(0x030b0cb8u, detail::addOffset(arg_p0, 0x94),
                                  detail::addOffset(stack_buf.ptr(), 0x2c));
            u32 val_41 = detail::readField<u32>(arg_p0, 0xcc);
            detail::writeField<u32>(arg_p0, 0xcc, (val_41 + 0x1u));
        }
    }
}
BOTW_EXPORT(0x023625b0, &action_helper_023625b0);

void action_helper_02431efc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x30);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_1);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_3);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, 0.0f);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x94, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x98, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x9c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xa0, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x6c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x70, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x44, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xb4, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xb8, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x48, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x4c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x8c, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x90, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x84, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x88, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x64, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x68, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xa4, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xa8, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x74, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x78, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x5c, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x60, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xac, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xb0, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x7c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x80, 0.0f);
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_5), static_cast<f64>(fval_5),
              static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))) > static_cast<f64>(0.0f))) {
    } else {
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                       static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_7 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                       static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_8 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                       static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x02022aa8u, detail::addOffset(stack_buf.ptr(), 0x5c),
                          detail::addOffset(stack_buf.ptr(), 0x5c),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_13 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x274);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_13), 0x278);
    f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_13), 0x27c);
    botw::abi::call<void>(0x03c700fcu, detail::addOffset(stack_buf.ptr(), 0x20), fval_14, fval_15,
                          fval_16);
    u32 val_17 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_18 = detail::readField<f32>(detail::globalPtr(val_17), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_18);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_17), 0x214);
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_19);
    f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_17), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_20);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x50);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_21);
    u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_23);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x54);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_24);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x58);
    botw::abi::call<void>(0x03c7006cu, detail::addOffset(stack_buf.ptr(), 0x8c), fval_22, fval_25,
                          fval_26);
    botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x5c),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x20));
    botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x8c),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x20));
    u32 val_30 = detail::readField<u32>(arg_p0, 0x0);
    detail::vcallAt<void>(detail::globalPtr(val_30), 0xe8, 0x2ac,
                          detail::addOffset(stack_buf.ptr(), 0x20), 0x0u, 0x1u);
    botw::abi::call<void>(0x030ea2ccu, arg_p0);
}
BOTW_EXPORT(0x02431efc, &action_helper_02431efc);

u32 action_helper_0238de14(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104864c8u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104864c8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864ccu), 0x0, 0x10096930u);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864ccu);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 == 0x0u) {
                return 0x0u;
            } else {
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x7dc);
                if (val_4 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    if (val_6 == 0x0u) {
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        return 0x0u;
                    } else {
                        u32 res_7 = botw::abi::call<u32>(0x030e3a9cu,
                                                         detail::addOffset(stack_buf.ptr(), 0x8));
                        f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_7), 0xc);
                        detail::writeField<f32>(arg_p1, 0x0, fval_8);
                        f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_7), 0x1c);
                        detail::writeField<f32>(arg_p1, 0x4, fval_9);
                        f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_7), 0x2c);
                        detail::writeField<f32>(arg_p1, 0x8, fval_10);
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        return 0x1u;
                    }
                } else {
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_2), 0x7d8);
                    u32 res_12 = botw::abi::call<u32>(0x0378d87cu, val_11);
                    (void)detail::readField<u8>(detail::globalPtr(val_2), 0x7e0);
                    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_2), 0x7d8);
                    u32 val_15 = detail::readField<u32>(detail::globalPtr(val_2), 0x7dc);
                    u32 res_16 = botw::abi::call<u32>(0x0378d8dcu, val_14, val_15);
                    if (!(res_16 == 0x0u)) {
                        u32 gval_17 = detail::readGlobal<u32>(0x10485cd8u);
                        if (!(gval_17 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0,
                                                    0x100968d0u);
                        }
                        u32 res_18 =
                            detail::vcallAt<u32>(detail::globalPtr(res_16), 0xe8, 0xc, 0x10485cdcu);
                        u32 mval_19 = 0u;
                        if (res_18 != 0x0u) {
                            mval_19 = res_16;
                        } else {
                            mval_19 = 0x0u;
                        }
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              mval_19);
                    }
                    if (res_12 == 0x0u) {
                        u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        if (val_21 == 0x0u) {
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                            return 0x0u;
                        } else {
                            u32 res_22 = botw::abi::call<u32>(
                                0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
                            f32 fval_23 = detail::readField<f32>(detail::globalPtr(res_22), 0xc);
                            detail::writeField<f32>(arg_p1, 0x0, fval_23);
                            f32 fval_24 = detail::readField<f32>(detail::globalPtr(res_22), 0x1c);
                            detail::writeField<f32>(arg_p1, 0x4, fval_24);
                            f32 fval_25 = detail::readField<f32>(detail::globalPtr(res_22), 0x2c);
                            detail::writeField<f32>(arg_p1, 0x8, fval_25);
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                            return 0x1u;
                        }
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_12);
                        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        if (val_27 == 0x0u) {
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                            return 0x0u;
                        } else {
                            u32 res_28 = botw::abi::call<u32>(
                                0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
                            f32 fval_29 = detail::readField<f32>(detail::globalPtr(res_28), 0xc);
                            detail::writeField<f32>(arg_p1, 0x0, fval_29);
                            f32 fval_30 = detail::readField<f32>(detail::globalPtr(res_28), 0x1c);
                            detail::writeField<f32>(arg_p1, 0x4, fval_30);
                            f32 fval_31 = detail::readField<f32>(detail::globalPtr(res_28), 0x2c);
                            detail::writeField<f32>(arg_p1, 0x8, fval_31);
                            botw::abi::call<void>(0x031f9d70u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                            return 0x1u;
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0238de14, &action_helper_0238de14);

void action_helper_02bd6ea0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x124);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x130);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x11c);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x128);
    if (static_cast<f64>(static_cast<f32>(
            std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                     static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                     static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_1 - fval_2) *
                                                       static_cast<f32>(fval_1 - fval_2)))))) >
        static_cast<f64>(0.0f)) {
        if (static_cast<f64>(0.0f) !=
            static_cast<f64>(static_cast<f32>(
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_1 - fval_2) *
                                               static_cast<f32>(fval_1 - fval_2))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_1 - fval_2) *
                                               static_cast<f32>(fval_1 - fval_2))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                     static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                     static_cast<f64>(
                                         static_cast<f32>(static_cast<f32>(fval_1 - fval_2) *
                                                          static_cast<f32>(fval_1 - fval_2)))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                       std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                                static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f32>(fval_1 - fval_2) *
                                                    static_cast<f32>(fval_1 - fval_2))))))))) *
                        0.5f)) *
                static_cast<f32>(std::fma(
                    static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                    static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                    static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_1 - fval_2) *
                                                      static_cast<f32>(fval_1 - fval_2)))))))) {
            u32 val_5 = detail::readField<u32>(arg_p0, 0x1d4);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(
                      fval_6 /
                      static_cast<f32>(
                          static_cast<f32>(
                              static_cast<f32>(-std::fma(
                                  static_cast<f64>(static_cast<f32>(
                                      static_cast<f32>(
                                          (1.0 /
                                           std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_1 - fval_2) *
                                                   static_cast<f32>(fval_1 - fval_2))))))))) *
                                      static_cast<f32>(
                                          (1.0 /
                                           std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_1 - fval_2) *
                                                   static_cast<f32>(fval_1 - fval_2))))))))))),
                                  static_cast<f64>(static_cast<f32>(
                                      std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_1 - fval_2) *
                                                   static_cast<f32>(fval_1 - fval_2)))))),
                                  -static_cast<f64>(3.0f))) *
                              static_cast<f32>(
                                  static_cast<f32>((
                                      1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                                static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                                static_cast<f64>(static_cast<f32>(
                                                    static_cast<f32>(fval_1 - fval_2) *
                                                    static_cast<f32>(fval_1 - fval_2))))))))) *
                                  0.5f)) *
                          static_cast<f32>(
                              std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                       static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_1 - fval_2) *
                                           static_cast<f32>(fval_1 - fval_2)))))))) <
                  static_cast<f64>(-1.0f))) {
                if (!(static_cast<f64>(static_cast<f32>(
                          fval_6 /
                          static_cast<f32>(
                              static_cast<f32>(
                                  static_cast<f32>(-std::fma(
                                      static_cast<f64>(static_cast<f32>(
                                          static_cast<f32>(
                                              (1.0 /
                                               std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                   static_cast<f64>(
                                                       static_cast<f32>(fval_3 - fval_4)),
                                                   static_cast<f64>(
                                                       static_cast<f32>(fval_3 - fval_4)),
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f32>(fval_1 - fval_2) *
                                                       static_cast<f32>(fval_1 - fval_2))))))))) *
                                          static_cast<f32>(
                                              (1.0 /
                                               std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                   static_cast<f64>(
                                                       static_cast<f32>(fval_3 - fval_4)),
                                                   static_cast<f64>(
                                                       static_cast<f32>(fval_3 - fval_4)),
                                                   static_cast<f64>(static_cast<f32>(
                                                       static_cast<f32>(fval_1 - fval_2) *
                                                       static_cast<f32>(fval_1 - fval_2))))))))))),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                          static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                          static_cast<f64>(static_cast<f32>(
                                              static_cast<f32>(fval_1 - fval_2) *
                                              static_cast<f32>(fval_1 - fval_2)))))),
                                      -static_cast<f64>(3.0f))) *
                                  static_cast<f32>(
                                      static_cast<f32>(
                                          (1.0 /
                                           std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_1 - fval_2) *
                                                   static_cast<f32>(fval_1 - fval_2))))))))) *
                                      0.5f)) *
                              static_cast<f32>(
                                  std::fma(static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                           static_cast<f64>(static_cast<f32>(
                                               static_cast<f32>(fval_1 - fval_2) *
                                               static_cast<f32>(fval_1 - fval_2)))))))) >
                      static_cast<f64>(1.0f))) {
                } else {
                }
            } else {
            }
            f32 fres_9 = botw::abi::call<f32>(0x04211088u, arg_p0);
            f32 fval_10 = detail::readField<f32>(arg_p0, 0x128);
            f32 fval_11 = detail::readField<f32>(arg_p0, 0x12c);
            f32 fval_12 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_13 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_14 = detail::readField<f32>(arg_p0, 0x124);
            f32 fval_15 = detail::readField<f32>(arg_p0, 0x130);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_12 - fval_10));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_13 - fval_11));
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_16);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_14 - fval_15));
            u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_17);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_18);
            u32 res_19 = botw::abi::call<u32>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                                              detail::addOffset(stack_buf.ptr(), 0x14));
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fres_21 = botw::abi::call<f32>(
                0x02e5527cu, res_19,
                static_cast<f32>(std::fma(static_cast<f64>(fres_9), static_cast<f64>(57.2957764f),
                                          static_cast<f64>(fval_20))));
            detail::writeField<f32>(arg_p0, 0x140, fres_21);
        } else {
            f32 fres_22 = botw::abi::call<f32>(0x04211088u, arg_p0);
            f32 fval_23 = detail::readField<f32>(arg_p0, 0x128);
            f32 fval_24 = detail::readField<f32>(arg_p0, 0x12c);
            f32 fval_25 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_26 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_27 = detail::readField<f32>(arg_p0, 0x124);
            f32 fval_28 = detail::readField<f32>(arg_p0, 0x130);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_25 - fval_23));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_26 - fval_24));
            u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_29);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_27 - fval_28));
            u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_30);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_31);
            u32 res_32 = botw::abi::call<u32>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                                              detail::addOffset(stack_buf.ptr(), 0x14));
            f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fres_34 = botw::abi::call<f32>(
                0x02e5527cu, res_32,
                static_cast<f32>(std::fma(static_cast<f64>(fres_22), static_cast<f64>(57.2957764f),
                                          static_cast<f64>(fval_33))));
            detail::writeField<f32>(arg_p0, 0x140, fres_34);
        }
    } else {
        if (static_cast<f64>(0.0f) !=
            static_cast<f64>(static_cast<f32>(
                0.0f *
                static_cast<f32>(std::fma(
                    static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                    static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                    static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_1 - fval_2) *
                                                      static_cast<f32>(fval_1 - fval_2)))))))) {
            u32 val_36 = detail::readField<u32>(arg_p0, 0x1d4);
            f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(
                      fval_37 / static_cast<f32>(
                                    0.0f * static_cast<f32>(std::fma(
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_1 - fval_2) *
                                                   static_cast<f32>(fval_1 - fval_2)))))))) <
                  static_cast<f64>(-1.0f))) {
                if (!(static_cast<f64>(static_cast<f32>(
                          fval_37 /
                          static_cast<f32>(0.0f *
                                           static_cast<f32>(std::fma(
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(fval_3 - fval_4)),
                                               static_cast<f64>(static_cast<f32>(
                                                   static_cast<f32>(fval_1 - fval_2) *
                                                   static_cast<f32>(fval_1 - fval_2)))))))) >
                      static_cast<f64>(1.0f))) {
                } else {
                }
            } else {
            }
            f32 fres_40 = botw::abi::call<f32>(0x04211088u, arg_p0);
            f32 fval_41 = detail::readField<f32>(arg_p0, 0x128);
            f32 fval_42 = detail::readField<f32>(arg_p0, 0x12c);
            f32 fval_43 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_44 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_45 = detail::readField<f32>(arg_p0, 0x124);
            f32 fval_46 = detail::readField<f32>(arg_p0, 0x130);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_43 - fval_41));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_44 - fval_42));
            u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_47);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_45 - fval_46));
            u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_48);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_49);
            u32 res_50 = botw::abi::call<u32>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                                              detail::addOffset(stack_buf.ptr(), 0x14));
            f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fres_52 = botw::abi::call<f32>(
                0x02e5527cu, res_50,
                static_cast<f32>(std::fma(static_cast<f64>(fres_40), static_cast<f64>(57.2957764f),
                                          static_cast<f64>(fval_51))));
            detail::writeField<f32>(arg_p0, 0x140, fres_52);
        } else {
            f32 fres_53 = botw::abi::call<f32>(0x04211088u, arg_p0);
            f32 fval_54 = detail::readField<f32>(arg_p0, 0x128);
            f32 fval_55 = detail::readField<f32>(arg_p0, 0x12c);
            f32 fval_56 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_57 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_58 = detail::readField<f32>(arg_p0, 0x124);
            f32 fval_59 = detail::readField<f32>(arg_p0, 0x130);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_56 - fval_54));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_57 - fval_55));
            u32 val_60 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_61 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_60);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_58 - fval_59));
            u32 val_62 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_61);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_62);
            u32 res_63 = botw::abi::call<u32>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                                              detail::addOffset(stack_buf.ptr(), 0x14));
            f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fres_65 = botw::abi::call<f32>(
                0x02e5527cu, res_63,
                static_cast<f32>(std::fma(static_cast<f64>(fres_53), static_cast<f64>(57.2957764f),
                                          static_cast<f64>(fval_64))));
            detail::writeField<f32>(arg_p0, 0x140, fres_65);
        }
    }
}
BOTW_EXPORT(0x02bd6ea0, &action_helper_02bd6ea0);

void action_helper_02201c00(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_2);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_2);
    u32 res_3 = botw::abi::call<u32>(0x02201b18u, arg_p0);
    u32 res_4 = botw::abi::call<u32>(0x0378da88u, res_3);
    if (!(res_4 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_3), 0x4);
        if (val_5 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            u32 res_7 = botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(res_7 == 0x0u)) {
                botw::abi::call<void>(0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8), arg_p1,
                                      0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u,
                                      0x0u, 0xffffffffu);
                u32 val_9 = detail::readField<u32>(arg_p0, 0x18);
                detail::writeField<u8>(arg_p0, 0x48, static_cast<u8>(0x1u));
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x43300000u);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, (val_10 ^ 0x80000000u));
                f64 dval_11 = detail::readField<f64>(stack_buf.ptr(), 0x20);
                detail::writeField<f32>(arg_p0, 0x58,
                                        static_cast<f32>((dval_11 - 4503601774854144.0)));
                detail::writeField<f32>(arg_p0, 0x5c,
                                        static_cast<f32>((dval_11 - 4503601774854144.0)));
                detail::writeField<f32>(arg_p0, 0x60, -1.0f);
            }
        } else {
            u32 val_12 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
            u32 res_13 = botw::abi::call<u32>(0x0378d87cu, val_12);
            (void)detail::readField<u8>(detail::globalPtr(res_3), 0x8);
            u32 val_15 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
            u32 val_16 = detail::readField<u32>(detail::globalPtr(res_3), 0x4);
            u32 res_17 = botw::abi::call<u32>(0x0378d8dcu, val_15, val_16);
            if (!(res_17 == 0x0u)) {
                u32 gval_18 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_18 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10051a80u);
                }
                u32 res_19 =
                    detail::vcallAt<u32>(detail::globalPtr(res_17), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_20 = 0u;
                if (res_19 != 0x0u) {
                    mval_20 = res_17;
                } else {
                    mval_20 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_20);
            }
            if (res_13 == 0x0u) {
                u32 res_22 =
                    botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(res_22 == 0x0u)) {
                    botw::abi::call<void>(
                        0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8), arg_p1, 0x0u, 0x0u,
                        detail::addOffset(stack_buf.ptr(), 0x14), 0x0u, 0x0u, 0xffffffffu);
                    u32 val_24 = detail::readField<u32>(arg_p0, 0x18);
                    detail::writeField<u8>(arg_p0, 0x48, static_cast<u8>(0x1u));
                    u32 val_25 = detail::readField<u32>(detail::globalPtr(val_24), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x43300000u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x24, (val_25 ^ 0x80000000u));
                    f64 dval_26 = detail::readField<f64>(stack_buf.ptr(), 0x20);
                    detail::writeField<f32>(arg_p0, 0x58,
                                            static_cast<f32>((dval_26 - 4503601774854144.0)));
                    detail::writeField<f32>(arg_p0, 0x5c,
                                            static_cast<f32>((dval_26 - 4503601774854144.0)));
                    detail::writeField<f32>(arg_p0, 0x60, -1.0f);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_13);
                u32 res_28 =
                    botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(res_28 == 0x0u)) {
                    botw::abi::call<void>(
                        0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8), arg_p1, 0x0u, 0x0u,
                        detail::addOffset(stack_buf.ptr(), 0x14), 0x0u, 0x0u, 0xffffffffu);
                    u32 val_30 = detail::readField<u32>(arg_p0, 0x18);
                    detail::writeField<u8>(arg_p0, 0x48, static_cast<u8>(0x1u));
                    u32 val_31 = detail::readField<u32>(detail::globalPtr(val_30), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x43300000u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x24, (val_31 ^ 0x80000000u));
                    f64 dval_32 = detail::readField<f64>(stack_buf.ptr(), 0x20);
                    detail::writeField<f32>(arg_p0, 0x58,
                                            static_cast<f32>((dval_32 - 4503601774854144.0)));
                    detail::writeField<f32>(arg_p0, 0x5c,
                                            static_cast<f32>((dval_32 - 4503601774854144.0)));
                    detail::writeField<f32>(arg_p0, 0x60, -1.0f);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    }
}
BOTW_EXPORT(0x02201c00, &action_helper_02201c00);

void action_helper_023d1c94(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    if (!(val_1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x14,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x20)));
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x9u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u8 gflag_4 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_3), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_4)));
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x100a323cu);
        botw::abi::call<void>(0x0294ccf8u, detail::addOffset(stack_buf.ptr(), 0x14), arg_p1);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x24);
        u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02c19d74u, val_6, val_7, 0x0u);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_10 = botw::abi::call<u32>(0x02c199c0u, val_9);
        u32 res_11 = botw::abi::call<u32>(0x02c1aa44u, detail::addOffset(stack_buf.ptr(), 0x14));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        u32 val_12 = detail::readField<u32>(arg_p0, 0x10);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_13);
        botw::abi::call<void>(0x02c14f90u, res_10, 0x1u, 0x101u, 0x0u, 0x0u, 0x3u, 0x1u, res_11,
                              0.0f);
        u32 gval_15 = detail::readGlobal<u32>(0x10487aa4u);
        u32 val_16 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_15 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a31fcu);
        }
        if (!(val_16 == 0x0u)) {
            u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(val_16), 0xe8, 0xc, 0x10487aa0u);
            if (!(res_17 == 0x0u)) {
                if (!(val_16 == 0x0u)) {
                    u32 val_18 = detail::readField<u32>(detail::globalPtr(val_16), 0xf00);
                    if (!(((val_18 >> 5u) & 0x1u) == 0x0u)) {
                        u32 val_19 = detail::readField<u32>(arg_p0, 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10263910u);
                        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x100a32f4u);
                        u32 res_20 = botw::abi::call<u32>(0x03799dd4u, val_19);
                        if (!(res_20 == 0x0u)) {
                            botw::abi::call<void>(0x03197fb8u, res_20, 0x0u);
                            botw::abi::call<void>(0x031983c8u, res_20, 0x1u);
                            botw::abi::call<void>(0x03199310u, res_20, 0x1u);
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x023d1c94, &action_helper_023d1c94);

u32 action_helper_023eaa4c(void* arg_p0, void* arg_p1, void* arg_p2, void* arg_p3) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02b6882cu, val_1, arg_p1, 0x0u, 0x1u, 0x0u, 2.0f);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_4 = botw::abi::call<u32>(0x02c1b5c4u, val_3, 0x0u);
    if (res_4 == 0x0u) {
        if (res_2 == 0x0u) {
            detail::writeField<f32>(arg_p0, 0x38, 0.0f);
            detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
            detail::writeField<f32>(arg_p0, 0x40, 1.0f);
            if (!(arg_p3 == nullptr)) {
                detail::writeField<u8>(arg_p3, 0x0, static_cast<u8>(res_2));
            }
        } else {
            f32 fval_5 = detail::readField<f32>(arg_p2, 0x0);
            f32 fval_6 = detail::readField<f32>(arg_p2, 0x4);
            f32 fval_7 = detail::readField<f32>(arg_p1, 0x0);
            f32 fval_8 = detail::readField<f32>(arg_p1, 0x4);
            f32 fval_9 = detail::readField<f32>(arg_p2, 0x8);
            f32 fval_10 = detail::readField<f32>(arg_p1, 0x8);
            f32 fres_11 = botw::abi::call<f32>(0x04210d48u, res_4, 0.261799395f);
            if (static_cast<f64>(static_cast<f32>(std::fma(
                    static_cast<f64>(fval_9), static_cast<f64>(fval_10),
                    static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_5 * fval_7) +
                                                      static_cast<f32>(fval_6 * fval_8)))))) <
                static_cast<f64>(fres_11)) {
                detail::writeField<f32>(arg_p0, 0x38, 0.0f);
                detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
                detail::writeField<f32>(arg_p0, 0x40, 1.0f);
                if (!(arg_p3 == nullptr)) {
                    detail::writeField<u8>(arg_p3, 0x0, static_cast<u8>(res_2));
                }
            } else {
                botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x38));
                if (!(arg_p3 == nullptr)) {
                    detail::writeField<u8>(arg_p3, 0x0, static_cast<u8>(res_2));
                }
            }
        }
    } else {
        u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_13 = botw::abi::call<u32>(0x02c1b650u, val_12, 0x0u);
        f32 fval_14 = detail::readField<f32>(arg_p2, 0x0);
        f32 fval_15 = detail::readField<f32>(arg_p2, 0x4);
        f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_13), 0xc);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(res_13), 0x10);
        f32 fval_18 = detail::readField<f32>(detail::globalPtr(res_13), 0x14);
        f32 fval_19 = detail::readField<f32>(arg_p2, 0x8);
        if (static_cast<f64>(static_cast<f32>(std::fma(
                static_cast<f64>(fval_19), static_cast<f64>(fval_18),
                static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_14 * fval_16) +
                                                  static_cast<f32>(fval_15 * fval_17)))))) <
            static_cast<f64>(0.0f)) {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x38));
            if (!(arg_p3 == nullptr)) {
                detail::writeField<u8>(arg_p3, 0x0, static_cast<u8>(res_2));
            }
        } else {
            if (res_2 == 0x0u) {
                detail::writeField<f32>(arg_p0, 0x38, 0.0f);
                detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
                detail::writeField<f32>(arg_p0, 0x40, 1.0f);
                if (!(arg_p3 == nullptr)) {
                    detail::writeField<u8>(arg_p3, 0x0, static_cast<u8>(res_2));
                }
            } else {
                f32 fval_20 = detail::readField<f32>(arg_p2, 0x0);
                f32 fval_21 = detail::readField<f32>(arg_p2, 0x4);
                f32 fval_22 = detail::readField<f32>(arg_p1, 0x0);
                f32 fval_23 = detail::readField<f32>(arg_p1, 0x4);
                f32 fval_24 = detail::readField<f32>(arg_p2, 0x8);
                f32 fval_25 = detail::readField<f32>(arg_p1, 0x8);
                f32 fres_26 = botw::abi::call<f32>(0x04210d48u, res_13, 0.261799395f);
                if (static_cast<f64>(static_cast<f32>(std::fma(
                        static_cast<f64>(fval_24), static_cast<f64>(fval_25),
                        static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_20 * fval_22) +
                                                          static_cast<f32>(fval_21 * fval_23)))))) <
                    static_cast<f64>(fres_26)) {
                    detail::writeField<f32>(arg_p0, 0x38, 0.0f);
                    detail::writeField<f32>(arg_p0, 0x3c, 0.0f);
                    detail::writeField<f32>(arg_p0, 0x40, 1.0f);
                    if (!(arg_p3 == nullptr)) {
                        detail::writeField<u8>(arg_p3, 0x0, static_cast<u8>(res_2));
                    }
                } else {
                    botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x38));
                    if (!(arg_p3 == nullptr)) {
                        detail::writeField<u8>(arg_p3, 0x0, static_cast<u8>(res_2));
                    }
                }
            }
        }
    }
    u32 val_27 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_28 = detail::readField<u32>(detail::globalPtr(val_27), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_28 ^ 0x80000000u));
    f64 dval_29 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    f32 fval_30 = detail::readField<f32>(arg_p0, 0x38);
    if (static_cast<f64>(fval_30) >
        static_cast<f64>(static_cast<f32>((dval_29 - 4503601774854144.0)))) {
        return 0x0u;
    } else {
        if (res_2 == 0x0u) {
            return 0x1u;
        } else {
            if (!(static_cast<f64>(fval_30) > static_cast<f64>(10.0f))) {
                return 0x1u;
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x023eaa4c, &action_helper_023eaa4c);

void action_helper_0218d8b0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02b26288u, val_2);
    if (res_3 == 0x0u) {
        u32 gval_4 = detail::readGlobal<u32>(0x10487c50u);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x14);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        if (!(gval_4 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7c50, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7c54, 0x1003a60cu);
        }
        if (!(val_6 == 0x0u)) {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0x0, 0xc, 0x10487c54u);
            if (!(res_7 == 0x0u)) {
                if (!(val_6 == 0x0u)) {
                    botw::abi::call<void>(0x0378da14u, (val_6 + 0x4u));
                }
            }
        }
        return;
    } else {
        u32 val_8 = detail::readField<u32>(arg_p0, 0x10);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
        botw::abi::call<void>(0x02b26610u, val_9);
        u32 gval_11 = detail::readGlobal<u32>(0x10487c50u);
        u32 val_12 = detail::readField<u32>(arg_p0, 0x14);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
        if (!(gval_11 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7c50, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7c54, 0x1003a60cu);
        }
        if (val_13 == 0x0u) {
            return;
        } else {
            u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0x0, 0xc, 0x10487c54u);
            if (res_14 == 0x0u) {
                return;
            } else {
                if (val_13 == 0x0u) {
                    return;
                } else {
                    u32 res_15 = botw::abi::call<u32>(0x0378de50u, (val_13 + 0x4u), 0x0u, 0x0u);
                    u32 gval_16 = detail::readGlobal<u32>(0x10485cd8u);
                    if (!(gval_16 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x1003a5fcu);
                    }
                    if (!(res_15 == 0x0u)) {
                        u32 res_17 =
                            detail::vcallAt<u32>(detail::globalPtr(res_15), 0xe8, 0xc, 0x10485cdcu);
                        if (!(res_17 == 0x0u)) {
                            if (!(res_15 == 0x0u)) {
                                u32 val_18 = detail::readField<u32>(arg_p0, 0x0);
                                botw::abi::call<void>(0x0339c360u, val_18, res_15, (res_15 + 0x4u));
                                botw::abi::call<void>(0x03073d10u, res_15);
                                botw::abi::call<void>(0x0378a374u, res_15, 0x0u);
                            }
                        }
                    }
                    botw::abi::call<void>(0x0378da14u, (val_13 + 0x4u));
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0218d8b0, &action_helper_0218d8b0);

void action_helper_02bcfac4(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b84u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x78u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b8cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x7cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b9cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x80u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b94u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x84u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b54u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x88u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b5cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x8cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b7cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x90u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b64u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x94u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b6cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x98u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9b74u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x9cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9ba8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa0u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b9bc0u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0xa4u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02bcfac4, &action_helper_02bcfac4);

void action_helper_02bef188(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc1c0u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x130u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc1c8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x134u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc1d0u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x138u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc1e0u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x13cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc22cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x140u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc238u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x144u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc1d8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x148u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc244u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x14cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc1ecu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x150u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc1fcu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x158u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc214u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x15cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101bc250u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x160u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02bef188, &action_helper_02bef188);

void action_helper_0232d43c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x16c);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x030bb668u, (res_2 + 0x198u));
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x1f0);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x1f4);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_5);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0x1f8);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_6);
        botw::abi::call<void>(0x030bb69cu, (res_2 + 0x198u));
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_10);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_8), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_11);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_14);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                             static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))) >
                static_cast<f64>(0.0f)))) {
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
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) *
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
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) *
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
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) *
                            0.5f))));
        }
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_19);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_20);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                           static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_23 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_24 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_25 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_21 * fval_21)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(fval_21 * fval_21))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                    static_cast<f64>(static_cast<f32>(fval_21 * fval_21)))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                              detail::addOffset(stack_buf.ptr(), 0x2c),
                              detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x14), 0x10549de8u);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x40);
        u32 val_30 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_31 = detail::readField<u32>(detail::globalPtr(val_30), 0x394);
        botw::abi::call<void>(0x03713060u, val_31, 0x9u);
    }
}
BOTW_EXPORT(0x0232d43c, &action_helper_0232d43c);

void action_helper_023ed7fc(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_4);
    u32 mval_9 = 0u;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                    static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))) >
          static_cast<f64>(0.0f))) {
        mval_9 = val_1;
    } else {
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_5 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_7 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_3 * fval_3))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                         static_cast<f64>(static_cast<f32>(fval_3 * fval_3)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                     static_cast<f64>(static_cast<f32>(fval_3 * fval_3))))))))))) *
                        0.5f))));
        mval_9 = val_8;
    }
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(mval_9), 0x1fc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(mval_9), 0x20c);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(mval_9), 0x21c);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                      static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_14 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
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
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11))))))))))) *
                        0.5f))));
    }
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_18 = detail::readField<f32>(arg_p0, 0xa8);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_16 * fval_18));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_17 * fval_18));
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_20);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_19 * fval_18));
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_21);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_22);
    botw::abi::call<void>(0x020344ecu, detail::addOffset(stack_buf.ptr(), 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x50));
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x8,
        static_cast<f32>(std::fma(static_cast<f64>(fval_25), static_cast<f64>(fval_31),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_28), static_cast<f64>(fval_29),
                                      static_cast<f64>(static_cast<f32>(fval_23 * fval_24))))))));
    u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
    detail::writeField<f32>(
        stack_buf.ptr(), 0xc,
        static_cast<f32>(std::fma(static_cast<f64>(fval_32), static_cast<f64>(fval_31),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_30), static_cast<f64>(fval_29),
                                      static_cast<f64>(static_cast<f32>(fval_26 * fval_24))))))));
    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(arg_p1, 0x0, val_34);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x10,
        static_cast<f32>(std::fma(static_cast<f64>(fval_35), static_cast<f64>(fval_31),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_33), static_cast<f64>(fval_29),
                                      static_cast<f64>(static_cast<f32>(fval_27 * fval_24))))))));
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(arg_p1, 0x4, val_36);
    detail::writeField<u32>(arg_p1, 0x8, val_37);
}
BOTW_EXPORT(0x023ed7fc, &action_helper_023ed7fc);

u32 action_helper_024036cc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02b62bc8u, val_1);
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x44);
        u32 res_4 = botw::abi::call<u32>(0x02b6c870u, res_3);
        if (res_4 == 0x0u) {
            return 0x0u;
        } else {
            u32 gval_5 = detail::readGlobal<u32>(0x10549dd0u);
            u32 gval_6 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_5);
            u32 gval_7 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_6);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_7);
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0xf4,
                                             detail::addOffset(stack_buf.ptr(), 0x8));
            if (res_8 == 0x0u) {
                return 0x0u;
            } else {
                f32 fres_9 = botw::abi::call<f32>(0x02403650u, arg_p0);
                f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                u32 val_13 = detail::readField<u32>(arg_p0, 0x0);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_11 * fres_9));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_12 * fres_9));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_10 * fres_9));
                f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x25c);
                f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_13), 0x260);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(static_cast<f32>(fval_11 * fres_9) + fval_14));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(static_cast<f32>(fval_12 * fres_9) + fval_15));
                f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_13), 0x264);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(static_cast<f32>(fval_10 * fres_9) + fval_16));
                u32 res_17 = botw::abi::call<u32>(0x037966a8u, val_13);
                if (!(res_17 == 0x0u)) {
                    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fmv_24 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(std::fma(
                              static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                              static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                  static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))) >
                          static_cast<f64>(0.0f))) {
                        fmv_24 = static_cast<f32>(
                            std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                         static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))));
                    } else {
                        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x8,
                            static_cast<f32>(
                                fval_21 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_18 * fval_18))))))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_18 * fval_18))))))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_19),
                                                         static_cast<f64>(fval_19),
                                                         static_cast<f64>(static_cast<f32>(
                                                             fval_18 * fval_18)))))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_18 * fval_18))))))))))) *
                                        0.5f))));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0xc,
                            static_cast<f32>(
                                fval_22 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_18 * fval_18))))))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_18 * fval_18))))))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_19),
                                                         static_cast<f64>(fval_19),
                                                         static_cast<f64>(static_cast<f32>(
                                                             fval_18 * fval_18)))))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_18 * fval_18))))))))))) *
                                        0.5f))));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x10,
                            static_cast<f32>(
                                fval_23 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_18 * fval_18))))))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(fval_20),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(fval_19),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_18 * fval_18))))))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_19),
                                                         static_cast<f64>(fval_19),
                                                         static_cast<f64>(static_cast<f32>(
                                                             fval_18 * fval_18)))))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_18 * fval_18))))))))))) *
                                        0.5f))));
                        fmv_24 = static_cast<f32>(
                            static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18))))))) *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_18 * fval_18))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(fval_20),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_18 * fval_18))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_18 * fval_18)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_19),
                                                          static_cast<f64>(fval_19),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_18 * fval_18))))))))))) *
                                    0.5f)));
                    }
                    detail::writeField<f32>(arg_p0, 0x2c, fmv_24);
                    detail::writeField<f32>(arg_p0, 0x30, fmv_24);
                    botw::abi::call<void>(0x02b63230u, res_17,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                }
                u32 val_25 = detail::readField<u32>(arg_p0, 0x0);
                f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_25), 0x268);
                detail::writeField<f32>(arg_p0, 0x38, fval_26);
                f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_25), 0x26c);
                detail::writeField<f32>(arg_p0, 0x3c, fval_27);
                f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_25), 0x270);
                detail::writeField<f32>(arg_p0, 0x40, fval_28);
                f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_25), 0x268);
                detail::writeField<f32>(arg_p0, 0x44, fval_29);
                f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_25), 0x26c);
                detail::writeField<f32>(arg_p0, 0x48, fval_30);
                f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_25), 0x270);
                detail::writeField<f32>(arg_p0, 0x4c, fval_31);
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x024036cc, &action_helper_024036cc);

void action_helper_022cc728(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x4c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    detail::writeField<f32>(
        stack_buf.ptr(), 0xc,
        static_cast<f32>(
            ((static_cast<f64>(static_cast<f32>(10.0f - static_cast<f32>(fval_2 + fval_2)))) >= 0.0
                 ? (static_cast<f64>(10.0f))
                 : (static_cast<f64>(static_cast<f32>(fval_2 + fval_2))))));
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_7);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_9);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_10);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_11 - fval_5));
    detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_12 - fval_6));
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_13);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_14);
    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, static_cast<f32>(fval_15 - 0.0f));
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_16);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_17);
    u32 res_18 = botw::abi::call<u32>(0x02b678a8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                                      detail::addOffset(stack_buf.ptr(), 0x48),
                                      detail::addOffset(stack_buf.ptr(), 0x24),
                                      detail::addOffset(stack_buf.ptr(), 0x54), 0x0u);
    if (res_18 == 0x0u) {
        botw::abi::call<void>(0x02421c9cu, arg_p0);
        return;
    } else {
        u32 val_19 = detail::readField<u32>(arg_p0, 0x4c);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
        if (!(!(static_cast<f64>(fval_20) > static_cast<f64>(0.0f)))) {
            u32 res_21 = botw::abi::call<u32>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x60),
                                              detail::addOffset(stack_buf.ptr(), 0x20),
                                              detail::addOffset(stack_buf.ptr(), 0x54), 0x10549de8u,
                                              0x10549de8u);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fres_23 = botw::abi::call<f32>(0x04210340u, res_21, fval_22);
            u32 val_24 = detail::readField<u32>(arg_p0, 0x4c);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
            f32 fmv_27 = 0.0f;
            if (!(static_cast<f64>(fres_23) > static_cast<f64>(1.0f))) {
                fmv_27 = fres_23;
            } else {
                fmv_27 = 1.0f;
            }
            detail::writeField<f32>(stack_buf.ptr(), 0x28,
                                    static_cast<f32>(fval_25 + static_cast<f32>(fval_26 + fmv_27)));
        }
        u32 res_28 = detail::vcallAt<u32>(arg_p0, 0xc, 0x114);
        botw::abi::call<void>(0x024212d0u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x24),
                              res_28);
        return;
    }
}
BOTW_EXPORT(0x022cc728, &action_helper_022cc728);

void action_helper_02101dd4(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(arg_p0, 0x6c));
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        if (val_2 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        } else {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x6c);
            u32 res_5 = botw::abi::call<u32>(0x0378d87cu, val_4);
            (void)detail::readField<u8>(arg_p0, 0x74);
            u32 val_7 = detail::readField<u32>(arg_p0, 0x6c);
            u32 val_8 = detail::readField<u32>(arg_p0, 0x70);
            u32 res_9 = botw::abi::call<u32>(0x0378d8dcu, val_7, val_8);
            u32 mval_14 = 0u;
            if (res_9 == 0x0u) {
                mval_14 = 0x0u;
            } else {
                u32 gval_10 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_10 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100213f4u);
                }
                u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_9), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_12 = 0u;
                if (res_11 != 0x0u) {
                    mval_12 = res_9;
                } else {
                    mval_12 = 0x0u;
                }
                u32 res_13 = botw::abi::call<u32>(0x031f9dc0u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), mval_12);
                mval_14 = res_13;
            }
            if (res_5 == 0x0u) {
                if (!(mval_14 == 0x0u)) {
                    if (arg_p1 == nullptr) {
                        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x80000bdu);
                        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 val_16 = detail::readField<u32>(arg_p0, 0x0);
                        botw::abi::call<void>(0x03799f3cu, val_16);
                    } else {
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x80000bcu);
                        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 val_19 = detail::readField<u32>(arg_p0, 0x0);
                        botw::abi::call<void>(0x03799f3cu, val_19);
                    }
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_5);
                if (mval_14 == 0x0u) {
                } else {
                    if (arg_p1 == nullptr) {
                        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x80000bdu);
                        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 val_24 = detail::readField<u32>(arg_p0, 0x0);
                        botw::abi::call<void>(0x03799f3cu, val_24);
                    } else {
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x80000bcu);
                        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 val_27 = detail::readField<u32>(arg_p0, 0x0);
                        botw::abi::call<void>(0x03799f3cu, val_27);
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        }
    }
}
BOTW_EXPORT(0x02101dd4, &action_helper_02101dd4);

void action_helper_02266d04(void* arg_p0) {
    botw::abi::call<void>(0x023fe96cu, arg_p0);
    u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
    if (res_2 == 0x0u) {
        u32 res_3 = botw::abi::call<u32>(0x03794838u, arg_p0);
        if (res_3 == 0x0u) {
            return;
        } else {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_5 = botw::abi::call<u32>(0x0378af4cu, val_4);
            if (res_5 != 0x0u) {
                u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_7 = botw::abi::call<u32>(0x0378af4cu, val_6);
                u32 gval_8 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_8 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x10066568u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8, 0x1u);
                }
                if (!(res_7 == 0x0u)) {
                    u32 res_9 =
                        detail::vcallAt<u32>(detail::globalPtr(res_7), 0xe8, 0xc, 0x10485cdcu);
                    if (!(res_9 == 0x0u)) {
                        if (!(res_7 == 0x0u)) {
                            botw::abi::call<void>(0x02951a88u, res_7);
                        }
                    }
                }
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
                return;
            } else {
                botw::abi::call<void>(0x030ea2e0u, arg_p0);
                return;
            }
        }
    } else {
        u32 val_11 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_12 = botw::abi::call<u32>(0x0378af4cu, val_11);
        u32 gval_13 = detail::readGlobal<u32>(0x10485cd8u);
        if (!(gval_13 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x10066568u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8, 0x1u);
        }
        if (res_12 == 0x0u) {
            u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
            botw::abi::call<void>(0x0378b19cu, val_14);
            u32 res_16 = botw::abi::call<u32>(0x03794838u, arg_p0);
            if (res_16 == 0x0u) {
                return;
            } else {
                u32 val_17 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_18 = botw::abi::call<u32>(0x0378af4cu, val_17);
                if (res_18 != 0x0u) {
                    u32 val_19 = detail::readField<u32>(arg_p0, 0x0);
                    u32 res_20 = botw::abi::call<u32>(0x0378af4cu, val_19);
                    u32 gval_21 = detail::readGlobal<u32>(0x10485cd8u);
                    if (!(gval_21 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc,
                                                0x10066568u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8, 0x1u);
                    }
                    if (!(res_20 == 0x0u)) {
                        u32 res_22 =
                            detail::vcallAt<u32>(detail::globalPtr(res_20), 0xe8, 0xc, 0x10485cdcu);
                        if (!(res_22 == 0x0u)) {
                            if (!(res_20 == 0x0u)) {
                                botw::abi::call<void>(0x02951a88u, res_20);
                            }
                        }
                    }
                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                    return;
                } else {
                    botw::abi::call<void>(0x030ea2e0u, arg_p0);
                    return;
                }
            }
        } else {
            u32 res_24 = detail::vcallAt<u32>(detail::globalPtr(res_12), 0xe8, 0xc, 0x10485cdcu);
            if (res_24 == 0x0u) {
                u32 val_25 = detail::readField<u32>(arg_p0, 0x0);
                botw::abi::call<void>(0x0378b19cu, val_25);
                u32 res_27 = botw::abi::call<u32>(0x03794838u, arg_p0);
                if (res_27 == 0x0u) {
                    return;
                } else {
                    u32 val_28 = detail::readField<u32>(arg_p0, 0x0);
                    u32 res_29 = botw::abi::call<u32>(0x0378af4cu, val_28);
                    if (res_29 != 0x0u) {
                        u32 val_30 = detail::readField<u32>(arg_p0, 0x0);
                        u32 res_31 = botw::abi::call<u32>(0x0378af4cu, val_30);
                        u32 gval_32 = detail::readGlobal<u32>(0x10485cd8u);
                        if (!(gval_32 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc,
                                                    0x10066568u);
                            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8, 0x1u);
                        }
                        if (!(res_31 == 0x0u)) {
                            u32 res_33 = detail::vcallAt<u32>(detail::globalPtr(res_31), 0xe8, 0xc,
                                                              0x10485cdcu);
                            if (!(res_33 == 0x0u)) {
                                if (!(res_31 == 0x0u)) {
                                    botw::abi::call<void>(0x02951a88u, res_31);
                                }
                            }
                        }
                        botw::abi::call<void>(0x030ea2ccu, arg_p0);
                        return;
                    } else {
                        botw::abi::call<void>(0x030ea2e0u, arg_p0);
                        return;
                    }
                }
            } else {
                if (res_12 == 0x0u) {
                    u32 val_35 = detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x0378b19cu, val_35);
                    u32 res_37 = botw::abi::call<u32>(0x03794838u, arg_p0);
                    if (res_37 == 0x0u) {
                        return;
                    } else {
                        u32 val_38 = detail::readField<u32>(arg_p0, 0x0);
                        u32 res_39 = botw::abi::call<u32>(0x0378af4cu, val_38);
                        if (res_39 != 0x0u) {
                            u32 val_40 = detail::readField<u32>(arg_p0, 0x0);
                            u32 res_41 = botw::abi::call<u32>(0x0378af4cu, val_40);
                            u32 gval_42 = detail::readGlobal<u32>(0x10485cd8u);
                            if (!(gval_42 != 0x0u)) {
                                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc,
                                                        0x10066568u);
                                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8,
                                                        0x1u);
                            }
                            if (!(res_41 == 0x0u)) {
                                u32 res_43 = detail::vcallAt<u32>(detail::globalPtr(res_41), 0xe8,
                                                                  0xc, 0x10485cdcu);
                                if (!(res_43 == 0x0u)) {
                                    if (!(res_41 == 0x0u)) {
                                        botw::abi::call<void>(0x02951a88u, res_41);
                                    }
                                }
                            }
                            botw::abi::call<void>(0x030ea2ccu, arg_p0);
                            return;
                        } else {
                            botw::abi::call<void>(0x030ea2e0u, arg_p0);
                            return;
                        }
                    }
                } else {
                    u32 res_45 = detail::vcallAt<u32>(arg_p0, 0xc, 0x114);
                    if (res_45 != 0x0u) {
                        u32 val_46 = detail::readField<u32>(arg_p0, 0x18);
                        u32 val_47 = detail::readField<u32>(arg_p0, 0x0);
                        u32 val_48 = detail::readField<u32>(detail::globalPtr(val_46), 0x0);
                        botw::abi::call<void>(0x029517e8u, val_47, res_12, val_48);
                        u32 res_50 = botw::abi::call<u32>(0x03794838u, arg_p0);
                        if (res_50 == 0x0u) {
                            return;
                        } else {
                            u32 val_51 = detail::readField<u32>(arg_p0, 0x0);
                            u32 res_52 = botw::abi::call<u32>(0x0378af4cu, val_51);
                            if (res_52 != 0x0u) {
                                u32 val_53 = detail::readField<u32>(arg_p0, 0x0);
                                u32 res_54 = botw::abi::call<u32>(0x0378af4cu, val_53);
                                u32 gval_55 = detail::readGlobal<u32>(0x10485cd8u);
                                if (!(gval_55 != 0x0u)) {
                                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc,
                                                            0x10066568u);
                                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8,
                                                            0x1u);
                                }
                                if (!(res_54 == 0x0u)) {
                                    u32 res_56 = detail::vcallAt<u32>(detail::globalPtr(res_54),
                                                                      0xe8, 0xc, 0x10485cdcu);
                                    if (!(res_56 == 0x0u)) {
                                        if (!(res_54 == 0x0u)) {
                                            botw::abi::call<void>(0x02951a88u, res_54);
                                        }
                                    }
                                }
                                botw::abi::call<void>(0x030ea2ccu, arg_p0);
                                return;
                            } else {
                                botw::abi::call<void>(0x030ea2e0u, arg_p0);
                                return;
                            }
                        }
                    } else {
                        u32 val_58 = detail::readField<u32>(arg_p0, 0x0);
                        botw::abi::call<void>(0x0378b19cu, val_58);
                        u32 res_60 = botw::abi::call<u32>(0x03794838u, arg_p0);
                        if (res_60 == 0x0u) {
                            return;
                        } else {
                            u32 val_61 = detail::readField<u32>(arg_p0, 0x0);
                            u32 res_62 = botw::abi::call<u32>(0x0378af4cu, val_61);
                            if (res_62 != 0x0u) {
                                u32 val_63 = detail::readField<u32>(arg_p0, 0x0);
                                u32 res_64 = botw::abi::call<u32>(0x0378af4cu, val_63);
                                u32 gval_65 = detail::readGlobal<u32>(0x10485cd8u);
                                if (!(gval_65 != 0x0u)) {
                                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc,
                                                            0x10066568u);
                                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cd8,
                                                            0x1u);
                                }
                                if (!(res_64 == 0x0u)) {
                                    u32 res_66 = detail::vcallAt<u32>(detail::globalPtr(res_64),
                                                                      0xe8, 0xc, 0x10485cdcu);
                                    if (!(res_66 == 0x0u)) {
                                        if (!(res_64 == 0x0u)) {
                                            botw::abi::call<void>(0x02951a88u, res_64);
                                        }
                                    }
                                }
                                botw::abi::call<void>(0x030ea2ccu, arg_p0);
                                return;
                            } else {
                                botw::abi::call<void>(0x030ea2e0u, arg_p0);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02266d04, &action_helper_02266d04);

void action_helper_022d1050(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x3c));
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x3c);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (!(static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f))) {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x58);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        detail::writeField<f32>(arg_p0, 0x44, -1.0f);
        detail::writeField<f32>(arg_p0, 0x40, fval_6);
        detail::writeField<f32>(arg_p0, 0x58, (-(fval_5)));
        detail::writeField<f32>(arg_p0, 0x3c, fval_6);
    }
    u32 res_7 = botw::abi::call<u32>(0x037966a8u, val_3);
    if (!(res_7 == 0x0u)) {
        detail::vcallAt<void>(arg_p0, 0xc, 0x104, detail::addOffset(stack_buf.ptr(), 0x18));
        botw::abi::call<void>(0x0344b07cu, res_7, detail::addOffset(stack_buf.ptr(), 0x18));
    }
    u32 val_10 = detail::readField<u32>(arg_p0, 0x2c);
    u8 flag_11 = detail::readField<u8>(detail::globalPtr(val_10), 0x0);
    if (!(static_cast<u32>(flag_11) == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
        u32 res_13 = botw::abi::call<u32>(0x02953498u, val_12);
        if (!(res_13 == 0x0u)) {
            detail::vcallAt<void>(arg_p0, 0xc, 0x114);
        }
    }
    u32 val_15 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_16 = botw::abi::call<u32>(0x02b62bc8u, val_15);
    if (!(res_16 == 0x0u)) {
        u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(res_16), 0x1c, 0x24);
        if (!(static_cast<s32>(res_17) <= static_cast<s32>(0x0u))) {
            u32 val_18 = detail::readField<u32>(arg_p0, 0x5c);
            u32 val_19 = detail::readField<u32>(arg_p0, 0x10);
            detail::writeField<u32>(arg_p0, 0x5c, (val_18 + 0x1u));
            u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
            if (!(static_cast<s32>(val_20) <= static_cast<s32>(0x0u))) {
                if (!(static_cast<s32>(val_20) >= static_cast<s32>((val_18 + 0x1u)))) {
                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                }
            }
        }
    }
    u32 val_22 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
    if (!(static_cast<f64>(fval_23) < static_cast<f64>(0.0f))) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x48));
        f32 fval_25 = detail::readField<f32>(arg_p0, 0x48);
        if (!(static_cast<f64>(fval_25) > static_cast<f64>(1.1920929e-07f))) {
            botw::abi::call<void>(0x030ea2ccu, arg_p0);
        }
    }
}
BOTW_EXPORT(0x022d1050, &action_helper_022d1050);

void action_helper_02170b74(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_2)) {
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_4);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_4)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_5)));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_6)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_11);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
        if (!(static_cast<f64>(
                  static_cast<f32>(std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                            static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_13 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) *
                                fval_12) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_14 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) *
                                fval_12) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_15 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) *
                                fval_12) *
                            0.5f))));
        }
        u32 val_18 = detail::readField<u32>(arg_p0, 0x2c);
        u32 val_19 = detail::readField<u32>(arg_p0, 0x30);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_20);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_19), 0x0);
        botw::abi::call<void>(0x037ce568u, detail::addOffset(stack_buf.ptr(), 0x8), fval_21);
    } else {
        if (static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)) {
            f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_3), 0x200);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_23);
            f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_3), 0x210);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_24);
            f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_3), 0x220);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_23)));
            u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, (-(fval_24)));
            detail::writeField<f32>(stack_buf.ptr(), 0x24, (-(fval_25)));
            u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_27);
            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, val_26);
            f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_28);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_30);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_29);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                               static_cast<f64>(static_cast<f32>(fval_28 * fval_28))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_32 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                    static_cast<f64>(static_cast<f32>(fval_28 * fval_28))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))) *
                                    fval_31) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_33 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                    static_cast<f64>(static_cast<f32>(fval_28 * fval_28))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))) *
                                    fval_31) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_34 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                    static_cast<f64>(static_cast<f32>(fval_28 * fval_28))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_28 * fval_28)))))))) *
                                    fval_31) *
                                0.5f))));
            }
            u32 val_37 = detail::readField<u32>(arg_p0, 0x2c);
            u32 val_38 = detail::readField<u32>(arg_p0, 0x30);
            f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_37), 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_39);
            f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_38), 0x0);
            botw::abi::call<void>(0x037ce568u, detail::addOffset(stack_buf.ptr(), 0x8), fval_40);
        } else {
            u32 val_42 = detail::readField<u32>(arg_p0, 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
            f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_42), 0x0);
            u32 val_44 = detail::readField<u32>(arg_p0, 0x30);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_43);
            f32 fval_45 = detail::readField<f32>(detail::globalPtr(val_44), 0x0);
            botw::abi::call<void>(0x037ce568u, detail::addOffset(stack_buf.ptr(), 0x8), fval_45);
        }
    }
    u32 val_49 = detail::readField<u32>(arg_p0, 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10035204u);
    detail::writeField<u8>(stack_buf.ptr(), 0x18, static_cast<u8>(0x0u));
    u8 flag_50 = detail::readField<u8>(detail::globalPtr(val_49), 0x0);
    u32 val_51 = detail::readField<u32>(arg_p0, 0x24);
    if (!(static_cast<u32>(flag_50) == 0x0u)) {
        detail::writeField<u8>(stack_buf.ptr(), 0x18, static_cast<u8>(0x2u));
    }
    u32 val_52 = detail::readField<u32>(detail::globalPtr(val_51), 0x0);
    botw::abi::call<void>(0x0294d96cu, val_3, detail::addOffset(stack_buf.ptr(), 0x8), val_52, 0x1u,
                          0x0u, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
}
BOTW_EXPORT(0x02170b74, &action_helper_02170b74);

void action_helper_0226f2a0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x03488a30u, val_2);
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_4);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
        botw::abi::call<void>(0x03488aecu, val_2);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                           static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                        static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_11 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_8 * fval_8))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_12 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_8 * fval_8))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_13 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_8 * fval_8))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_8 * fval_8))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                    static_cast<f64>(static_cast<f32>(fval_8 * fval_8)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_9), static_cast<f64>(fval_9),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_8 * fval_8))))))))))) *
                            0.5f))));
        }
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                               static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_18 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_15 * fval_15))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_19 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_15 * fval_15))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_20 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_15 * fval_15))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_15 * fval_15))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                    static_cast<f64>(static_cast<f32>(fval_15 * fval_15)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_17), static_cast<f64>(fval_17),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_15 * fval_15))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x48),
                              detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x14), 0x10549de8u);
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_25);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_28);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_30 * fval_29));
        detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                static_cast<f32>(static_cast<f32>(fval_26 * fval_29) * 30.0f));
        detail::writeField<f32>(stack_buf.ptr(), 0x34,
                                static_cast<f32>(static_cast<f32>(fval_27 * fval_29) * 30.0f));
        u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x38,
                                static_cast<f32>(static_cast<f32>(fval_30 * fval_29) * 30.0f));
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_31);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_32);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_33);
        botw::abi::call<void>(0x03489868u, val_2, detail::addOffset(stack_buf.ptr(), 0x3c));
    }
}
BOTW_EXPORT(0x0226f2a0, &action_helper_0226f2a0);

void action_helper_02074d90(void* arg_p0, void* arg_p1, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x120u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x20);
    if (!(static_cast<s32>(val_2) >= static_cast<s32>(val_1))) {
        u32 val_3 = detail::readField<u32>(arg_p1, 0x0);
        if (!(val_3 != 0x0u)) {
            u8 flag_4 = detail::readField<u8>(arg_p1, 0x4);
            if (!(static_cast<u32>(flag_4) != 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x0u);
                detail::writeField<u32>(stack_buf.ptr(), 0x100, 0x1000c928u);
                botw::abi::call<void>(0x031f9818u, detail::addOffset(stack_buf.ptr(), 0x3c));
                u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
                f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_7);
                f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x214);
                u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_8);
                f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_6), 0x224);
                u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_9);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_10);
                u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_11);
                detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1000c96cu);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_12);
                botw::abi::call<void>(0x031f9870u, detail::addOffset(stack_buf.ptr(), 0x3c),
                                      detail::addOffset(stack_buf.ptr(), 0x2c),
                                      detail::addOffset(stack_buf.ptr(), 0x24), 0xcu, 0x4u);
                u32 val_14 = detail::readField<u32>(arg_p0, 0x1c);
                f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_15);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000c970u);
                botw::abi::call<void>(0x031f9870u, detail::addOffset(stack_buf.ptr(), 0x3c),
                                      detail::addOffset(stack_buf.ptr(), 0x1c),
                                      detail::addOffset(stack_buf.ptr(), 0x8), 0x4u, 0x2u);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000c980u);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, arg_f0);
                botw::abi::call<void>(0x031f9870u, detail::addOffset(stack_buf.ptr(), 0x3c),
                                      detail::addOffset(stack_buf.ptr(), 0x20),
                                      detail::addOffset(stack_buf.ptr(), 0x8), 0x4u, 0x2u);
                detail::vcallWithThis<void>(arg_p0, 0x14, 0x1c, detail::addOffset(arg_p0, 0x10));
                u32 gval_19 = detail::readGlobal<u32>(0x10463f6cu);
                u32 gval_20 = detail::readGlobal<u32>(0x1047c2b8u);
                u32 val_21 = detail::readField<u32>(detail::globalPtr(gval_19), 0x10);
                u32 val_22 = detail::readField<u32>(arg_p0, 0x10);
                botw::abi::call<void>(0x037b5e8cu, gval_20, val_22, val_21, arg_p1,
                                      detail::addOffset(stack_buf.ptr(), 0x38), 0x0u, 0x1u);
            }
        }
    }
}
BOTW_EXPORT(0x02074d90, &action_helper_02074d90);

void action_helper_022c4f34(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        botw::abi::call<void>(0x0344a890u, res_2);
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_4 * 0.0333333351f));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_7);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_6 * 0.0333333351f));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_5 * 0.0333333351f));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_9);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_11);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
        if (!(static_cast<f64>(fval_14) > static_cast<f64>(0.0f))) {
            u32 val_15 = detail::readField<u32>(arg_p0, 0x38);
            u32 val_16 = detail::readField<u32>(arg_p0, 0x34);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_15);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_16);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            u32 val_19 = detail::readField<u32>(arg_p0, 0x3c);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_19);
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                   static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x14,
                    static_cast<f32>(
                        fval_21 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x18,
                    static_cast<f32>(
                        fval_22 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x1c,
                    static_cast<f32>(
                        fval_23 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_18),
                                                          static_cast<f64>(fval_18),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17))))))))))) *
                                0.5f))));
            }
            botw::abi::call<void>(0x02b738c4u, res_2, detail::addOffset(stack_buf.ptr(), 0x14),
                                  0x10070000u, val_8);
            return;
        } else {
            if (static_cast<f64>(fval_12) < static_cast<f64>(fval_14)) {
                u32 val_26 = detail::readField<u32>(arg_p0, 0x38);
                u32 val_27 = detail::readField<u32>(arg_p0, 0x34);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_26);
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_27);
                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                u32 val_30 = detail::readField<u32>(arg_p0, 0x3c);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_30);
                f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                   static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                       static_cast<f64>(static_cast<f32>(fval_28 * fval_28)))))))) >
                      static_cast<f64>(0.0f))) {
                } else {
                    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x14,
                        static_cast<f32>(
                            fval_32 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_29),
                                                              static_cast<f64>(fval_29),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_28 * fval_28))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_29),
                                                              static_cast<f64>(fval_29),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_28 * fval_28))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_28 * fval_28)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_29),
                                                          static_cast<f64>(fval_29),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_28 * fval_28))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x18,
                        static_cast<f32>(
                            fval_33 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_29),
                                                              static_cast<f64>(fval_29),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_28 * fval_28))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_29),
                                                              static_cast<f64>(fval_29),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_28 * fval_28))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_28 * fval_28)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_29),
                                                          static_cast<f64>(fval_29),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_28 * fval_28))))))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x1c,
                        static_cast<f32>(
                            fval_34 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_29),
                                                              static_cast<f64>(fval_29),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_28 * fval_28))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(fval_31),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_29),
                                                              static_cast<f64>(fval_29),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_28 * fval_28))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_29), static_cast<f64>(fval_29),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_28 * fval_28)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_29),
                                                          static_cast<f64>(fval_29),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_28 * fval_28))))))))))) *
                                    0.5f))));
                }
                botw::abi::call<void>(0x02b738c4u, res_2, detail::addOffset(stack_buf.ptr(), 0x14),
                                      0x10070000u, val_8);
                return;
            } else {
                u32 val_37 = detail::readField<u32>(arg_p0, 0x18);
                u32 val_38 = detail::readField<u32>(arg_p0, 0x38);
                f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_37), 0x0);
                u32 val_40 = detail::readField<u32>(arg_p0, 0x34);
                u32 val_41 = detail::readField<u32>(arg_p0, 0x3c);
                detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_38);
                detail::writeField<u32>(stack_buf.ptr(), 0x38, val_40);
                detail::writeField<u32>(stack_buf.ptr(), 0x40, val_41);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_12 * fval_39));
                detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_12 * fval_39));
                botw::abi::call<void>(0x02b738c8u, res_2, detail::addOffset(stack_buf.ptr(), 0x38),
                                      val_38, val_8);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x022c4f34, &action_helper_022c4f34);

void action_helper_0237edf8(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x18);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_5 = detail::readField<u32>(arg_p1, 0x0);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(gfval_2 * fval_4));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(gfval_3 * fval_4));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_7);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(gfval_6 * fval_4));
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_9);
    u32 res_10 = botw::abi::call<u32>(0x02b62bc8u, val_5);
    if (res_10 == 0x0u) {
    } else {
        detail::vcallAt<void>(detail::globalPtr(res_10), 0x1c, 0x44);
        detail::vcallAt<void>(detail::globalPtr(res_10), 0x1c, 0x3c);
        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_10), 0x1c, 0x3c);
        if (res_11 == 0x0u) {
            u32 val_12 = detail::readField<u32>(arg_p1, 0x1c);
            f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(gfval_2 * fval_13));
            detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(gfval_3 * fval_13));
            u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_14);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(gfval_6 * fval_13));
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_15);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_16);
        } else {
            u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(res_10), 0x1c, 0x3c);
            if (res_17 == 0x2u) {
                u32 val_18 = detail::readField<u32>(arg_p1, 0x1c);
                f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(gfval_2 * fval_19));
                detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(gfval_3 * fval_19));
                u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_20);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(gfval_6 * fval_19));
                u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                detail::writeField<u32>(stack_buf.ptr(), 0x30, val_21);
                detail::writeField<u32>(stack_buf.ptr(), 0x34, val_22);
            } else {
                u32 res_23 = detail::vcallAt<u32>(detail::globalPtr(res_10), 0x1c, 0x3c);
                if (!(res_23 != 0x1u)) {
                    u32 val_24 = detail::readField<u32>(arg_p1, 0x1c);
                    f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                            static_cast<f32>(gfval_2 * fval_25));
                    detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                            static_cast<f32>(gfval_3 * fval_25));
                    u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                    u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_26);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                            static_cast<f32>(gfval_6 * fval_25));
                    u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_27);
                    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_28);
                }
            }
        }
    }
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_32 * 30.0f));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_33 * 30.0f));
    u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(arg_p0, 0x0, val_35);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_34 * 30.0f));
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(arg_p0, 0x4, val_36);
    detail::writeField<u32>(arg_p0, 0x8, val_37);
}
BOTW_EXPORT(0x0237edf8, &action_helper_0237edf8);

void action_helper_0214790c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x03638aacu, detail::addOffset(arg_p0, 0x20));
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
        if (!(val_3 == 0x0u)) {
            f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
            f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
            u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_5);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
            u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_7);
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_8);
            detail::writeField<u32>(stack_buf.ptr(), 0x38, val_6);
            f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            detail::writeField<u32>(stack_buf.ptr(), 0x40, val_9);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(res_1), 0x34);
            f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_1), 0x38);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x40);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_12 - fval_10));
            detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_13 - fval_11));
            u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_1), 0x3c);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_15);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_18);
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_16 - fval_14));
            u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_20);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            if (static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                 static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))) >
                static_cast<f64>(0.0f)) {
                f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_25 = detail::readField<f32>(arg_p0, 0x48);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_24 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_19),
                                                          static_cast<f64>(fval_19),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_19),
                                                          static_cast<f64>(fval_19),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x2c,
                    static_cast<f32>(
                        static_cast<f32>(
                            fval_22 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_17 * fval_17))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_17 * fval_17))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_19),
                                                          static_cast<f64>(fval_19),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))) *
                                    0.5f))) *
                        fval_25));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x30,
                    static_cast<f32>(
                        static_cast<f32>(
                            fval_23 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_17 * fval_17))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_17 * fval_17))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_19),
                                                          static_cast<f64>(fval_19),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))) *
                                    0.5f))) *
                        fval_25));
                u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x34,
                    static_cast<f32>(
                        static_cast<f32>(
                            fval_24 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_17 * fval_17))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(fval_21),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_19),
                                                              static_cast<f64>(fval_19),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_17 * fval_17))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_17 * fval_17)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_21), static_cast<f64>(fval_21),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_19),
                                                          static_cast<f64>(fval_19),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_17 * fval_17))))))))))) *
                                    0.5f))) *
                        fval_25));
                u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                detail::writeField<u32>(stack_buf.ptr(), 0x48, val_26);
                detail::writeField<u32>(stack_buf.ptr(), 0x44, val_27);
                detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_28);
                botw::abi::call<void>(0x03489708u, val_3, detail::addOffset(stack_buf.ptr(), 0x44),
                                      1.1920929e-07f);
            } else {
                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_31 = detail::readField<f32>(arg_p0, 0x48);
                detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_29 * fval_31));
                detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_30 * fval_31));
                u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                detail::writeField<u32>(stack_buf.ptr(), 0x44, val_32);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_21 * fval_31));
                u32 val_34 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                detail::writeField<u32>(stack_buf.ptr(), 0x48, val_33);
                detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_34);
                botw::abi::call<void>(0x03489708u, val_3, detail::addOffset(stack_buf.ptr(), 0x44),
                                      1.1920929e-07f);
            }
        }
    }
}
BOTW_EXPORT(0x0214790c, &action_helper_0214790c);

u32 action_helper_0211e954(void* arg_p0, u32 arg_u1, u32 arg_u2, u32 arg_u3, u32 arg_u4) {
    botw::GuestLocal<detail::LocalStorage<0xd8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xfu);
    u32 res_2 = botw::abi::call<u32>(0x02b6768cu, val_1);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x24), res_2,
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xau);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x10));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x9u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x6u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x18));
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x2u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x1c));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0xcu);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x20));
    botw::abi::call<void>(0x034c9df4u, detail::addOffset(stack_buf.ptr(), 0x24), arg_u1, arg_u2);
    detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x0u);
    u32 res_11 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x24));
    if (res_11 == 0x0u) {
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x24), 0x2u);
        return 0x0u;
    } else {
        if (!(arg_u3 == 0x0u)) {
            botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x24), arg_u3);
        }
        if (!(arg_u4 == 0x0u)) {
            botw::abi::call<void>(0x034ca034u, detail::addOffset(stack_buf.ptr(), 0x24), arg_u4);
        }
        u8 gflag_14 = detail::readGlobal<u8>(0x1046300cu);
        if (!(static_cast<u32>(gflag_14) == 0x0u)) {
            botw::abi::call<void>(0x034c9f68u, detail::addOffset(stack_buf.ptr(), 0x24),
                                  detail::addOffset(stack_buf.ptr(), 0xbc));
        }
        botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x24), 0x2u);
        return 0x1u;
    }
}
BOTW_EXPORT(0x0211e954, &action_helper_0211e954);

void action_helper_021e3b7c(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x25c);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x260);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x264);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_4);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    f32 fmv_12 = 0.0f;
    f32 fmv_13 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_6), static_cast<f64>(fval_6),
              static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))) > static_cast<f64>(0.0f))) {
        fmv_12 = fval_5;
        fmv_13 = fval_6;
    } else {
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_8 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_9 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        0.5f))));
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_7 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        0.5f))));
        fmv_12 = static_cast<f32>(
            fval_7 *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                       static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                 static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                   static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) *
                    0.5f)));
        fmv_13 = fval_10;
    }
    if (static_cast<f64>(fmv_13) != static_cast<f64>(0.0f)) {
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 gfval_16 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_17 = detail::readGlobal<f32>(0x10549decu);
        f32 gfval_18 = detail::readGlobal<f32>(0x10549df0u);
        f32 fres_19 = botw::abi::call<f32>(0x0205495cu, arg_p0);
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(fmv_12), static_cast<f64>(gfval_18),
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_14 * gfval_16) +
                                                    static_cast<f32>(fval_15 * gfval_17)))))) >
              static_cast<f64>(fres_19))) {
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(arg_p1, 0x0, fmv_13);
            detail::writeField<f32>(arg_p1, 0x4, fval_20);
            detail::writeField<f32>(arg_p1, 0x8, fmv_12);
            return;
        } else {
            botw::abi::call<void>(0x021e49f8u, arg_p0, arg_p1);
            return;
        }
    } else {
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        if (static_cast<f64>(fval_21) != static_cast<f64>(0.0f)) {
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 gfval_24 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_25 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_26 = detail::readGlobal<f32>(0x10549df0u);
            f32 fres_27 = botw::abi::call<f32>(0x0205495cu, arg_p0);
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(fmv_12), static_cast<f64>(gfval_26),
                      static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_22 * gfval_24) +
                                                        static_cast<f32>(fval_23 * gfval_25)))))) >
                  static_cast<f64>(fres_27))) {
                f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(arg_p1, 0x0, fmv_13);
                detail::writeField<f32>(arg_p1, 0x4, fval_28);
                detail::writeField<f32>(arg_p1, 0x8, fmv_12);
                return;
            } else {
                botw::abi::call<void>(0x021e49f8u, arg_p0, arg_p1);
                return;
            }
        } else {
            if (static_cast<f64>(fmv_12) == static_cast<f64>(0.0f)) {
                botw::abi::call<void>(0x021e49f8u, arg_p0, arg_p1);
                return;
            } else {
                f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 gfval_31 = detail::readGlobal<f32>(0x10549de8u);
                f32 gfval_32 = detail::readGlobal<f32>(0x10549decu);
                f32 gfval_33 = detail::readGlobal<f32>(0x10549df0u);
                f32 fres_34 = botw::abi::call<f32>(0x0205495cu, arg_p0);
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(fmv_12), static_cast<f64>(gfval_33),
                                   static_cast<f64>(
                                       static_cast<f32>(static_cast<f32>(fval_29 * gfval_31) +
                                                        static_cast<f32>(fval_30 * gfval_32)))))) >
                      static_cast<f64>(fres_34))) {
                    f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    detail::writeField<f32>(arg_p1, 0x0, fmv_13);
                    detail::writeField<f32>(arg_p1, 0x4, fval_35);
                    detail::writeField<f32>(arg_p1, 0x8, fmv_12);
                    return;
                } else {
                    botw::abi::call<void>(0x021e49f8u, arg_p0, arg_p1);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x021e3b7c, &action_helper_021e3b7c);

void action_helper_02bd0ecc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x02e5b6b0u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 res_2 = botw::abi::call<u32>(0x030e440cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u8 flag_3 = detail::readField<u8>(arg_p0, 0x1ab);
    if (static_cast<u32>(flag_3) == 0x2u) {
        u32 res_4 = botw::abi::call<u32>(0x030e4334u, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_4), 0x0);
        if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_5)) {
            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
            f32 fval_6 = detail::readField<f32>(arg_p0, 0x1a4);
            u32 res_7 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
            f32 fres_8 = botw::abi::call<f32>(0x02e590f0u, res_7);
            botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                  detail::addOffset(stack_buf.ptr(), 0x14), fres_8, fval_6);
        } else {
            if (static_cast<f64>(fval_5) > static_cast<f64>(1.1920929e-07f)) {
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                f32 fval_10 = detail::readField<f32>(arg_p0, 0x1a4);
                u32 res_11 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                f32 fres_12 = botw::abi::call<f32>(0x02e590f0u, res_11);
                botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                      detail::addOffset(stack_buf.ptr(), 0x14), fres_12, fval_10);
            } else {
                f32 fval_14 = detail::readField<f32>(detail::globalPtr(res_4), 0x4);
                if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_14)) {
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                    f32 fval_15 = detail::readField<f32>(arg_p0, 0x1a4);
                    u32 res_16 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                    f32 fres_17 = botw::abi::call<f32>(0x02e590f0u, res_16);
                    botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                          detail::addOffset(stack_buf.ptr(), 0x14), fres_17,
                                          fval_15);
                } else {
                    if (static_cast<f64>(fval_14) > static_cast<f64>(1.1920929e-07f)) {
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                        f32 fval_19 = detail::readField<f32>(arg_p0, 0x1a4);
                        u32 res_20 =
                            botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                        f32 fres_21 = botw::abi::call<f32>(0x02e590f0u, res_20);
                        botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                              detail::addOffset(stack_buf.ptr(), 0x14), fres_21,
                                              fval_19);
                    } else {
                        f32 fval_23 = detail::readField<f32>(detail::globalPtr(res_4), 0x8);
                        if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_23)) {
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                            f32 fval_24 = detail::readField<f32>(arg_p0, 0x1a4);
                            u32 res_25 =
                                botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                            f32 fres_26 = botw::abi::call<f32>(0x02e590f0u, res_25);
                            botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                                  detail::addOffset(stack_buf.ptr(), 0x14), fres_26,
                                                  fval_24);
                        } else {
                            if (!(!(static_cast<f64>(fval_23) >
                                    static_cast<f64>(1.1920929e-07f)))) {
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                                f32 fval_28 = detail::readField<f32>(arg_p0, 0x1a4);
                                u32 res_29 = botw::abi::call<u32>(0x02c0378cu,
                                                                  detail::addOffset(arg_p0, 0x10));
                                f32 fres_30 = botw::abi::call<f32>(0x02e590f0u, res_29);
                                botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                                      fres_30, fval_28);
                            }
                        }
                    }
                }
            }
        }
    } else {
        f32 fval_32 = detail::readField<f32>(detail::globalPtr(res_2), 0x4);
        if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_32)) {
            f32 fval_33 = detail::readField<f32>(detail::globalPtr(res_2), 0x4);
            detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                    static_cast<f32>(((static_cast<f64>((-(fval_33)))) >= 0.0
                                                          ? (static_cast<f64>(-1.0f))
                                                          : (static_cast<f64>(1.0f)))));
            f32 fval_34 = detail::readField<f32>(detail::globalPtr(res_2), 0x4);
            f32 fval_35 = detail::readField<f32>(arg_p0, 0x1a0);
            u32 res_36 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
            f32 fres_37 = botw::abi::call<f32>(0x02e590f0u, res_36);
            botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                  detail::addOffset(stack_buf.ptr(), 0x18), fres_37,
                                  static_cast<f32>(std::fabs(fval_34) * fval_35));
        } else {
            if (static_cast<f64>(fval_32) > static_cast<f64>(1.1920929e-07f)) {
                f32 fval_39 = detail::readField<f32>(detail::globalPtr(res_2), 0x4);
                detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                        static_cast<f32>(((static_cast<f64>((-(fval_39)))) >= 0.0
                                                              ? (static_cast<f64>(-1.0f))
                                                              : (static_cast<f64>(1.0f)))));
                f32 fval_40 = detail::readField<f32>(detail::globalPtr(res_2), 0x4);
                f32 fval_41 = detail::readField<f32>(arg_p0, 0x1a0);
                u32 res_42 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                f32 fres_43 = botw::abi::call<f32>(0x02e590f0u, res_42);
                botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                      detail::addOffset(stack_buf.ptr(), 0x18), fres_43,
                                      static_cast<f32>(std::fabs(fval_40) * fval_41));
            } else {
                u32 res_45 =
                    botw::abi::call<u32>(0x030e4334u, detail::addOffset(stack_buf.ptr(), 0x8));
                f32 fval_46 = detail::readField<f32>(detail::globalPtr(res_45), 0x0);
                if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_46)) {
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                    f32 fval_47 = detail::readField<f32>(arg_p0, 0x1a4);
                    u32 res_48 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                    f32 fres_49 = botw::abi::call<f32>(0x02e590f0u, res_48);
                    botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                          detail::addOffset(stack_buf.ptr(), 0x14), fres_49,
                                          fval_47);
                } else {
                    if (static_cast<f64>(fval_46) > static_cast<f64>(1.1920929e-07f)) {
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                        f32 fval_51 = detail::readField<f32>(arg_p0, 0x1a4);
                        u32 res_52 =
                            botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                        f32 fres_53 = botw::abi::call<f32>(0x02e590f0u, res_52);
                        botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                              detail::addOffset(stack_buf.ptr(), 0x14), fres_53,
                                              fval_51);
                    } else {
                        f32 fval_55 = detail::readField<f32>(detail::globalPtr(res_45), 0x4);
                        if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_55)) {
                            detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                            f32 fval_56 = detail::readField<f32>(arg_p0, 0x1a4);
                            u32 res_57 =
                                botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                            f32 fres_58 = botw::abi::call<f32>(0x02e590f0u, res_57);
                            botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                                  detail::addOffset(stack_buf.ptr(), 0x14), fres_58,
                                                  fval_56);
                        } else {
                            if (static_cast<f64>(fval_55) > static_cast<f64>(1.1920929e-07f)) {
                                detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                                f32 fval_60 = detail::readField<f32>(arg_p0, 0x1a4);
                                u32 res_61 = botw::abi::call<u32>(0x02c0378cu,
                                                                  detail::addOffset(arg_p0, 0x10));
                                f32 fres_62 = botw::abi::call<f32>(0x02e590f0u, res_61);
                                botw::abi::call<void>(0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                                      fres_62, fval_60);
                            } else {
                                f32 fval_64 =
                                    detail::readField<f32>(detail::globalPtr(res_45), 0x8);
                                if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_64)) {
                                    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                                    f32 fval_65 = detail::readField<f32>(arg_p0, 0x1a4);
                                    u32 res_66 = botw::abi::call<u32>(
                                        0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                                    f32 fres_67 = botw::abi::call<f32>(0x02e590f0u, res_66);
                                    botw::abi::call<void>(
                                        0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                        detail::addOffset(stack_buf.ptr(), 0x14), fres_67, fval_65);
                                } else {
                                    if (!(!(static_cast<f64>(fval_64) >
                                            static_cast<f64>(1.1920929e-07f)))) {
                                        detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
                                        f32 fval_69 = detail::readField<f32>(arg_p0, 0x1a4);
                                        u32 res_70 = botw::abi::call<u32>(
                                            0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                                        f32 fres_71 = botw::abi::call<f32>(0x02e590f0u, res_70);
                                        botw::abi::call<void>(
                                            0x02bd3b0cu, detail::addOffset(arg_p0, 0x30),
                                            detail::addOffset(stack_buf.ptr(), 0x14), fres_71,
                                            fval_69);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
}
BOTW_EXPORT(0x02bd0ecc, &action_helper_02bd0ecc);

u32 action_helper_020ba444(void* arg_p0, void* arg_p1) {
    (void)arg_p0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104865b4u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104865b4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486c48u), 0x0, 0x10015884u);
    }
    if (arg_p1 == nullptr) {
        return 0x0u;
    } else {
        u32 res_2 = detail::vcallAt<u32>(arg_p1, 0x0, 0xc, 0x10486c48u);
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            if (arg_p1 != nullptr) {
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                u32 val_3 = detail::readField<u32>(arg_p1, 0x8);
                u32 mval_20 = 0u;
                if (val_3 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    u32 res_5 =
                        botw::abi::call<u32>(0x030e01e4u, detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    mval_20 = res_5;
                } else {
                    u32 val_6 = detail::readField<u32>(arg_p1, 0x4);
                    u32 res_7 = botw::abi::call<u32>(0x0378d87cu, val_6);
                    (void)detail::readField<u8>(arg_p1, 0xc);
                    u32 val_9 = detail::readField<u32>(arg_p1, 0x4);
                    u32 val_10 = detail::readField<u32>(arg_p1, 0x8);
                    u32 res_11 = botw::abi::call<u32>(0x0378d8dcu, val_9, val_10);
                    if (!(res_11 == 0x0u)) {
                        u32 gval_12 = detail::readGlobal<u32>(0x10485cd8u);
                        if (!(gval_12 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0,
                                                    0x1001582cu);
                        }
                        u32 res_13 =
                            detail::vcallAt<u32>(detail::globalPtr(res_11), 0xe8, 0xc, 0x10485cdcu);
                        u32 mval_14 = 0u;
                        if (res_13 != 0x0u) {
                            mval_14 = res_11;
                        } else {
                            mval_14 = 0x0u;
                        }
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              mval_14);
                    }
                    u32 mval_19 = 0u;
                    if (res_7 == 0x0u) {
                        u32 res_16 = botw::abi::call<u32>(0x030e01e4u,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        mval_19 = res_16;
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_7);
                        u32 res_18 = botw::abi::call<u32>(0x030e01e4u,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        mval_19 = res_18;
                    }
                    mval_20 = mval_19;
                }
                return mval_20;
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x020ba444, &action_helper_020ba444);

u32 action_helper_020ba5d4(void* arg_p0, void* arg_p1) {
    (void)arg_p0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104865b4u);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104865b4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486c48u), 0x0, 0x10015884u);
    }
    if (arg_p1 == nullptr) {
        return 0x0u;
    } else {
        u32 res_2 = detail::vcallAt<u32>(arg_p1, 0x0, 0xc, 0x10486c48u);
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            if (arg_p1 != nullptr) {
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                u32 val_3 = detail::readField<u32>(arg_p1, 0x8);
                u32 mval_20 = 0u;
                if (val_3 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    u32 res_5 =
                        botw::abi::call<u32>(0x030e818cu, detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    mval_20 = res_5;
                } else {
                    u32 val_6 = detail::readField<u32>(arg_p1, 0x4);
                    u32 res_7 = botw::abi::call<u32>(0x0378d87cu, val_6);
                    (void)detail::readField<u8>(arg_p1, 0xc);
                    u32 val_9 = detail::readField<u32>(arg_p1, 0x4);
                    u32 val_10 = detail::readField<u32>(arg_p1, 0x8);
                    u32 res_11 = botw::abi::call<u32>(0x0378d8dcu, val_9, val_10);
                    if (!(res_11 == 0x0u)) {
                        u32 gval_12 = detail::readGlobal<u32>(0x10485cd8u);
                        if (!(gval_12 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0,
                                                    0x1001582cu);
                        }
                        u32 res_13 =
                            detail::vcallAt<u32>(detail::globalPtr(res_11), 0xe8, 0xc, 0x10485cdcu);
                        u32 mval_14 = 0u;
                        if (res_13 != 0x0u) {
                            mval_14 = res_11;
                        } else {
                            mval_14 = 0x0u;
                        }
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              mval_14);
                    }
                    u32 mval_19 = 0u;
                    if (res_7 == 0x0u) {
                        u32 res_16 = botw::abi::call<u32>(0x030e818cu,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        mval_19 = res_16;
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_7);
                        u32 res_18 = botw::abi::call<u32>(0x030e818cu,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        mval_19 = res_18;
                    }
                    mval_20 = mval_19;
                }
                return mval_20;
            } else {
                return 0x0u;
            }
        }
    }
}
BOTW_EXPORT(0x020ba5d4, &action_helper_020ba5d4);

void action_helper_02c82ae4(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(arg_p0, 0x2c));
    if (res_1 == 0x0u) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_2);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x101cd1a9u);
        u32 res_3 = botw::abi::call<u32>(
            0x0339a6f8u, detail::addOffset(arg_p0, 0x20), detail::addOffset(stack_buf.ptr(), 0x18),
            detail::addOffset(arg_p0, 0x14), detail::addOffset(stack_buf.ptr(), 0x14));
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x0339fc38u, res_3, arg_p1);
        }
        return;
    } else {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        if (val_4 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            u32 res_6 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03c6fe5cu, res_6, arg_p1);
        } else {
            u32 val_8 = detail::readField<u32>(arg_p0, 0x2c);
            u32 res_9 = botw::abi::call<u32>(0x0378d87cu, val_8);
            (void)detail::readField<u8>(arg_p0, 0x34);
            u32 val_11 = detail::readField<u32>(arg_p0, 0x2c);
            u32 val_12 = detail::readField<u32>(arg_p0, 0x30);
            u32 res_13 = botw::abi::call<u32>(0x0378d8dcu, val_11, val_12);
            if (!(res_13 == 0x0u)) {
                u32 gval_14 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_14 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101cd160u);
                }
                u32 res_15 =
                    detail::vcallAt<u32>(detail::globalPtr(res_13), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_16 = 0u;
                if (res_15 != 0x0u) {
                    mval_16 = res_13;
                } else {
                    mval_16 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_16);
            }
            if (res_9 == 0x0u) {
                u32 res_18 =
                    botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
                botw::abi::call<void>(0x03c6fe5cu, res_18, arg_p1);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_9);
                u32 res_21 =
                    botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
                botw::abi::call<void>(0x03c6fe5cu, res_21, arg_p1);
            }
        }
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        return;
    }
}
BOTW_EXPORT(0x02c82ae4, &action_helper_02c82ae4);

void action_helper_022c11b8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(arg_p0, 0x38), val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_7);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_6)));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_8)));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_10);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_9)));
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_11);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_14);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_13);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_15);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
        f32 fmv_20 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                               static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_20 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                      static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))));
        } else {
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_16 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_12 * fval_12))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_12 * fval_12))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_18 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_12 * fval_12))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_12 * fval_12))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            0.5f))));
            fmv_20 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                 static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f)));
        }
        if (!(static_cast<f64>(fmv_20) < static_cast<f64>(1.1920929e-07f))) {
        } else {
            f32 gfval_21 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_22 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_21);
            f32 gfval_23 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_22);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_23);
        }
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_27);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_28);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_26);
        botw::abi::call<void>(
            0x02b7fe28u, detail::addOffset(arg_p0, 0x38), detail::addOffset(arg_p0, 0x5c),
            detail::addOffset(stack_buf.ptr(), 0x2c), 0x1u, 0.100000001f, 6.28318548f, 0.0f);
        botw::abi::call<void>(0x02b81480u, detail::addOffset(arg_p0, 0x38), res_2);
    }
}
BOTW_EXPORT(0x022c11b8, &action_helper_022c11b8);

void action_helper_0240827c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02407cccu, arg_p0);
    u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x2c);
    if (res_2 != 0x0u) {
        return;
    } else {
        u32 res_3 = detail::vcallAt<u32>(arg_p0, 0xc, 0x24);
        if (res_3 != 0x0u) {
            return;
        } else {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0xf78);
            if (val_5 != 0x0u) {
                detail::vcallAt<void>(arg_p0, 0xc, 0x104, val_4);
                u32 val_7 = detail::readField<u32>(arg_p0, 0x14);
                u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_8 ^ 0x80000000u));
                f64 dval_9 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                f32 fval_10 = detail::readField<f32>(arg_p0, 0x34);
                if (!(static_cast<f64>(fval_10) >
                      static_cast<f64>(static_cast<f32>((dval_9 - 4503601774854144.0))))) {
                    botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x34));
                    u32 res_12 = botw::abi::call<u32>(0x02b5f938u, val_4);
                    if (!(res_12 == 0x0u)) {
                        u32 val_13 = detail::readField<u32>(arg_p0, 0x10);
                        u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_14 ^ 0x80000000u));
                        f64 dval_15 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                        f32 fval_16 = detail::readField<f32>(arg_p0, 0x34);
                        if (static_cast<f64>(fval_16) >
                            static_cast<f64>(static_cast<f32>((dval_15 - 4503601774854144.0)))) {
                            botw::abi::call<void>(0x02407cccu, arg_p0);
                            botw::abi::call<void>(0x02408154u, arg_p0);
                            botw::abi::call<void>(0x030ea2e0u, arg_p0);
                        } else {
                            u32 res_19 = botw::abi::call<u32>(0x02b5f9bcu, val_4);
                            if (!(res_19 != 0x4u)) {
                                botw::abi::call<void>(0x02407cccu, arg_p0);
                                botw::abi::call<void>(0x02408154u, arg_p0);
                                botw::abi::call<void>(0x030ea2e0u, arg_p0);
                            }
                        }
                    }
                } else {
                    botw::abi::call<void>(0x02407cccu, arg_p0);
                    botw::abi::call<void>(0x02408154u, arg_p0);
                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                    u32 res_25 = botw::abi::call<u32>(0x02b5f938u, val_4);
                    if (!(res_25 == 0x0u)) {
                        u32 val_26 = detail::readField<u32>(arg_p0, 0x10);
                        u32 val_27 = detail::readField<u32>(detail::globalPtr(val_26), 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_27 ^ 0x80000000u));
                        f64 dval_28 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                        f32 fval_29 = detail::readField<f32>(arg_p0, 0x34);
                        if (static_cast<f64>(fval_29) >
                            static_cast<f64>(static_cast<f32>((dval_28 - 4503601774854144.0)))) {
                            botw::abi::call<void>(0x02407cccu, arg_p0);
                            botw::abi::call<void>(0x02408154u, arg_p0);
                            botw::abi::call<void>(0x030ea2e0u, arg_p0);
                        } else {
                            u32 res_32 = botw::abi::call<u32>(0x02b5f9bcu, val_4);
                            if (!(res_32 != 0x4u)) {
                                botw::abi::call<void>(0x02407cccu, arg_p0);
                                botw::abi::call<void>(0x02408154u, arg_p0);
                                botw::abi::call<void>(0x030ea2e0u, arg_p0);
                            }
                        }
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0240827c, &action_helper_0240827c);

u32 action_helper_02133764(void* arg_p0, void* arg_p1, u32 arg_u2) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378af6cu, val_1);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100293d0u);
    }
    u32 mval_6 = 0u;
    if (res_2 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = res_2;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    if (mval_6 == 0x0u) {
        return 0x0u;
    } else {
        if (arg_p1 == nullptr) {
            return 0x0u;
        } else {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_8 = botw::abi::call<u32>(0x02b74f60u, val_7, arg_u2, arg_p1);
            if (res_8 == 0x0u) {
                return 0x0u;
            } else {
                u32 val_9 = detail::readField<u32>(arg_p0, 0x10);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
                if (!(val_10 != 0x1u)) {
                    f32 fval_11 = detail::readField<f32>(arg_p1, 0x2c);
                    f32 fval_12 = detail::readField<f32>(arg_p1, 0xc);
                    f32 fval_13 = detail::readField<f32>(arg_p1, 0x1c);
                    botw::abi::call<void>(0x03c6fe5cu, (mval_6 + 0x1f8u), arg_p1);
                    detail::writeField<f32>(arg_p1, 0x2c, fval_11);
                    detail::writeField<f32>(arg_p1, 0x1c, fval_13);
                    detail::writeField<f32>(arg_p1, 0xc, fval_12);
                }
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x02133764, &action_helper_02133764);

void action_helper_02bd6d18(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(arg_p0, 0x104));
    if (res_1 == 0x0u) {
        return;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
        if (res_2 == 0x0u) {
            return;
        } else {
            u32 res_3 = botw::abi::call<u32>(0x037d1604u, (res_2 + 0x834u));
            if (res_3 == 0x0u) {
                f32 fval_4 = detail::readField<f32>(detail::globalPtr((res_2 + 0x834u)), 0x0);
                detail::writeField<f32>(arg_p0, 0x128, fval_4);
                f32 fval_5 = detail::readField<f32>(detail::globalPtr((res_2 + 0x834u)), 0x4);
                detail::writeField<f32>(arg_p0, 0x12c, fval_5);
                f32 fval_6 = detail::readField<f32>(detail::globalPtr((res_2 + 0x834u)), 0x8);
                detail::writeField<f32>(arg_p0, 0x130, fval_6);
                return;
            } else {
                u32 val_7 = detail::readField<u32>(arg_p0, 0x108);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
                detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
                if (val_7 == 0xffffffffu) {
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    return;
                } else {
                    u32 val_9 = detail::readField<u32>(arg_p0, 0x104);
                    u32 res_10 = botw::abi::call<u32>(0x0378d87cu, val_9);
                    (void)detail::readField<u8>(arg_p0, 0x10c);
                    u32 val_12 = detail::readField<u32>(arg_p0, 0x104);
                    u32 val_13 = detail::readField<u32>(arg_p0, 0x108);
                    u32 res_14 = botw::abi::call<u32>(0x0378d8dcu, val_12, val_13);
                    if (!(res_14 == 0x0u)) {
                        u32 gval_15 = detail::readGlobal<u32>(0x10485cd8u);
                        if (!(gval_15 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0,
                                                    0x101ba810u);
                        }
                        u32 res_16 =
                            detail::vcallAt<u32>(detail::globalPtr(res_14), 0xe8, 0xc, 0x10485cdcu);
                        u32 mval_17 = 0u;
                        if (res_16 != 0x0u) {
                            mval_17 = res_14;
                        } else {
                            mval_17 = 0x0u;
                        }
                        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              mval_17);
                    }
                    if (res_10 == 0x0u) {
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        return;
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_10);
                        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x2u);
                        return;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bd6d18, &action_helper_02bd6d18);

void action_helper_02be83b0(void* arg_p0, f32 arg_f0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x180);
    if (!(static_cast<f64>(arg_f0) < static_cast<f64>(-1.0f))) {
        f32 fmv_2 = 0.0f;
        if (!(static_cast<f64>(arg_f0) > static_cast<f64>(1.0f))) {
            fmv_2 = arg_f0;
        } else {
            fmv_2 = 1.0f;
        }
        f32 fres_3 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_1);
        if (!(static_cast<f64>(0.0f) < static_cast<f64>(fmv_2))) {
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(0.399999976f),
                               static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                               static_cast<f64>(0.600000024f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_4 = 0.0f;
                (void)fmv_4;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(0.399999976f),
                                   static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                   static_cast<f64>(0.600000024f)))) > static_cast<f64>(1.0f))) {
                    fmv_4 =
                        static_cast<f32>(std::fma(static_cast<f64>(0.399999976f),
                                                  static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                                  static_cast<f64>(0.600000024f)));
                } else {
                    fmv_4 = 1.0f;
                }
                f32 fmv_6 = 0.0f;
                (void)fmv_6;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                          static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f))) {
                    f32 fmv_5 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_5 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_5 = 1.0f;
                    }
                    fmv_6 = fmv_5;
                } else {
                    fmv_6 = 0.0f;
                }
            } else {
                f32 fmv_8 = 0.0f;
                (void)fmv_8;
                if (static_cast<f64>(static_cast<f32>(std::fma(
                        static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                        static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f)) {
                    fmv_8 = 0.0f;
                } else {
                    f32 fmv_7 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_7 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_7 = 1.0f;
                    }
                    fmv_8 = fmv_7;
                }
            }
        } else {
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - fmv_2)),
                      static_cast<f64>(0.5f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_12 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - fmv_2)),
                          static_cast<f64>(0.5f)))) > static_cast<f64>(1.0f))) {
                    fmv_12 = static_cast<f32>(std::fma(
                        static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - fmv_2)),
                        static_cast<f64>(0.5f)));
                } else {
                    fmv_12 = 1.0f;
                }
                f32 fmv_14 = 0.0f;
                (void)fmv_14;
                if (!(static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) < static_cast<f64>(0.0f))) {
                    f32 fmv_13 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) >
                          static_cast<f64>(1.0f))) {
                        fmv_13 = static_cast<f32>(1.0f - fmv_2);
                    } else {
                        fmv_13 = 1.0f;
                    }
                    fmv_14 = static_cast<f32>(static_cast<f32>(fres_3 * fmv_12) * fmv_13);
                } else {
                    fmv_14 = static_cast<f32>(static_cast<f32>(fres_3 * fmv_12) * 0.0f);
                }
            } else {
                f32 fmv_16 = 0.0f;
                (void)fmv_16;
                if (static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) < static_cast<f64>(0.0f)) {
                    fmv_16 = static_cast<f32>(static_cast<f32>(fres_3 * 0.0f) * 0.0f);
                } else {
                    f32 fmv_15 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) >
                          static_cast<f64>(1.0f))) {
                        fmv_15 = static_cast<f32>(1.0f - fmv_2);
                    } else {
                        fmv_15 = 1.0f;
                    }
                    fmv_16 = static_cast<f32>(static_cast<f32>(fres_3 * 0.0f) * fmv_15);
                }
            }
        }
    } else {
        f32 fres_19 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_1);
        if (!(static_cast<f64>(0.0f) < static_cast<f64>(-1.0f))) {
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(0.399999976f),
                               static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                               static_cast<f64>(0.600000024f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_20 = 0.0f;
                (void)fmv_20;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(0.399999976f),
                                   static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                   static_cast<f64>(0.600000024f)))) > static_cast<f64>(1.0f))) {
                    fmv_20 =
                        static_cast<f32>(std::fma(static_cast<f64>(0.399999976f),
                                                  static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                                  static_cast<f64>(0.600000024f)));
                } else {
                    fmv_20 = 1.0f;
                }
                f32 fmv_22 = 0.0f;
                (void)fmv_22;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                          static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f))) {
                    f32 fmv_21 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_21 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_21 = 1.0f;
                    }
                    fmv_22 = fmv_21;
                } else {
                    fmv_22 = 0.0f;
                }
            } else {
                f32 fmv_24 = 0.0f;
                (void)fmv_24;
                if (static_cast<f64>(static_cast<f32>(std::fma(
                        static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                        static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f)) {
                    fmv_24 = 0.0f;
                } else {
                    f32 fmv_23 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_23 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_23 = 1.0f;
                    }
                    fmv_24 = fmv_23;
                }
            }
        } else {
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - -1.0f)),
                      static_cast<f64>(0.5f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_28 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - -1.0f)),
                          static_cast<f64>(0.5f)))) > static_cast<f64>(1.0f))) {
                    fmv_28 = static_cast<f32>(std::fma(
                        static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - -1.0f)),
                        static_cast<f64>(0.5f)));
                } else {
                    fmv_28 = 1.0f;
                }
                f32 fmv_30 = 0.0f;
                (void)fmv_30;
                if (!(static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) < static_cast<f64>(0.0f))) {
                    f32 fmv_29 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) >
                          static_cast<f64>(1.0f))) {
                        fmv_29 = static_cast<f32>(1.0f - -1.0f);
                    } else {
                        fmv_29 = 1.0f;
                    }
                    fmv_30 = static_cast<f32>(static_cast<f32>(fres_19 * fmv_28) * fmv_29);
                } else {
                    fmv_30 = static_cast<f32>(static_cast<f32>(fres_19 * fmv_28) * 0.0f);
                }
            } else {
                f32 fmv_32 = 0.0f;
                (void)fmv_32;
                if (static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) < static_cast<f64>(0.0f)) {
                    fmv_32 = static_cast<f32>(static_cast<f32>(fres_19 * 0.0f) * 0.0f);
                } else {
                    f32 fmv_31 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) >
                          static_cast<f64>(1.0f))) {
                        fmv_31 = static_cast<f32>(1.0f - -1.0f);
                    } else {
                        fmv_31 = 1.0f;
                    }
                    fmv_32 = static_cast<f32>(static_cast<f32>(fres_19 * 0.0f) * fmv_31);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02be83b0, &action_helper_02be83b0);

void action_helper_02bf539c(void* arg_p0, f32 arg_f0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x19c);
    if (!(static_cast<f64>(arg_f0) < static_cast<f64>(-1.0f))) {
        f32 fmv_2 = 0.0f;
        if (!(static_cast<f64>(arg_f0) > static_cast<f64>(1.0f))) {
            fmv_2 = arg_f0;
        } else {
            fmv_2 = 1.0f;
        }
        f32 fres_3 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_1);
        if (!(static_cast<f64>(0.0f) < static_cast<f64>(fmv_2))) {
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(0.399999976f),
                               static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                               static_cast<f64>(0.600000024f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_4 = 0.0f;
                (void)fmv_4;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(0.399999976f),
                                   static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                   static_cast<f64>(0.600000024f)))) > static_cast<f64>(1.0f))) {
                    fmv_4 =
                        static_cast<f32>(std::fma(static_cast<f64>(0.399999976f),
                                                  static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                                  static_cast<f64>(0.600000024f)));
                } else {
                    fmv_4 = 1.0f;
                }
                f32 fmv_6 = 0.0f;
                (void)fmv_6;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                          static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f))) {
                    f32 fmv_5 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_5 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_5 = 1.0f;
                    }
                    fmv_6 = fmv_5;
                } else {
                    fmv_6 = 0.0f;
                }
            } else {
                f32 fmv_8 = 0.0f;
                (void)fmv_8;
                if (static_cast<f64>(static_cast<f32>(std::fma(
                        static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                        static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f)) {
                    fmv_8 = 0.0f;
                } else {
                    f32 fmv_7 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_7 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(fmv_2 + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_7 = 1.0f;
                    }
                    fmv_8 = fmv_7;
                }
            }
        } else {
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - fmv_2)),
                      static_cast<f64>(0.5f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_12 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - fmv_2)),
                          static_cast<f64>(0.5f)))) > static_cast<f64>(1.0f))) {
                    fmv_12 = static_cast<f32>(std::fma(
                        static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - fmv_2)),
                        static_cast<f64>(0.5f)));
                } else {
                    fmv_12 = 1.0f;
                }
                f32 fmv_14 = 0.0f;
                (void)fmv_14;
                if (!(static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) < static_cast<f64>(0.0f))) {
                    f32 fmv_13 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) >
                          static_cast<f64>(1.0f))) {
                        fmv_13 = static_cast<f32>(1.0f - fmv_2);
                    } else {
                        fmv_13 = 1.0f;
                    }
                    fmv_14 = static_cast<f32>(static_cast<f32>(fres_3 * fmv_12) * fmv_13);
                } else {
                    fmv_14 = static_cast<f32>(static_cast<f32>(fres_3 * fmv_12) * 0.0f);
                }
            } else {
                f32 fmv_16 = 0.0f;
                (void)fmv_16;
                if (static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) < static_cast<f64>(0.0f)) {
                    fmv_16 = static_cast<f32>(static_cast<f32>(fres_3 * 0.0f) * 0.0f);
                } else {
                    f32 fmv_15 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - fmv_2)) >
                          static_cast<f64>(1.0f))) {
                        fmv_15 = static_cast<f32>(1.0f - fmv_2);
                    } else {
                        fmv_15 = 1.0f;
                    }
                    fmv_16 = static_cast<f32>(static_cast<f32>(fres_3 * 0.0f) * fmv_15);
                }
            }
        }
    } else {
        f32 fres_19 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_1);
        if (!(static_cast<f64>(0.0f) < static_cast<f64>(-1.0f))) {
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(0.399999976f),
                               static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                               static_cast<f64>(0.600000024f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_20 = 0.0f;
                (void)fmv_20;
                if (!(static_cast<f64>(static_cast<f32>(
                          std::fma(static_cast<f64>(0.399999976f),
                                   static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                   static_cast<f64>(0.600000024f)))) > static_cast<f64>(1.0f))) {
                    fmv_20 =
                        static_cast<f32>(std::fma(static_cast<f64>(0.399999976f),
                                                  static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                                  static_cast<f64>(0.600000024f)));
                } else {
                    fmv_20 = 1.0f;
                }
                f32 fmv_22 = 0.0f;
                (void)fmv_22;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                          static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f))) {
                    f32 fmv_21 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_21 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_21 = 1.0f;
                    }
                    fmv_22 = fmv_21;
                } else {
                    fmv_22 = 0.0f;
                }
            } else {
                f32 fmv_24 = 0.0f;
                (void)fmv_24;
                if (static_cast<f64>(static_cast<f32>(std::fma(
                        static_cast<f64>(0.0f), static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                        static_cast<f64>(1.0f)))) < static_cast<f64>(0.0f)) {
                    fmv_24 = 0.0f;
                } else {
                    f32 fmv_23 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(0.0f),
                                       static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                       static_cast<f64>(1.0f)))) > static_cast<f64>(1.0f))) {
                        fmv_23 = static_cast<f32>(
                            std::fma(static_cast<f64>(0.0f),
                                     static_cast<f64>(static_cast<f32>(-1.0f + 1.0f)),
                                     static_cast<f64>(1.0f)));
                    } else {
                        fmv_23 = 1.0f;
                    }
                    fmv_24 = fmv_23;
                }
            }
        } else {
            if (!(static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - -1.0f)),
                      static_cast<f64>(0.5f)))) < static_cast<f64>(0.0f))) {
                f32 fmv_28 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(std::fma(
                          static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - -1.0f)),
                          static_cast<f64>(0.5f)))) > static_cast<f64>(1.0f))) {
                    fmv_28 = static_cast<f32>(std::fma(
                        static_cast<f64>(0.5f), static_cast<f64>(static_cast<f32>(1.0f - -1.0f)),
                        static_cast<f64>(0.5f)));
                } else {
                    fmv_28 = 1.0f;
                }
                f32 fmv_30 = 0.0f;
                (void)fmv_30;
                if (!(static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) < static_cast<f64>(0.0f))) {
                    f32 fmv_29 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) >
                          static_cast<f64>(1.0f))) {
                        fmv_29 = static_cast<f32>(1.0f - -1.0f);
                    } else {
                        fmv_29 = 1.0f;
                    }
                    fmv_30 = static_cast<f32>(static_cast<f32>(fres_19 * fmv_28) * fmv_29);
                } else {
                    fmv_30 = static_cast<f32>(static_cast<f32>(fres_19 * fmv_28) * 0.0f);
                }
            } else {
                f32 fmv_32 = 0.0f;
                (void)fmv_32;
                if (static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) < static_cast<f64>(0.0f)) {
                    fmv_32 = static_cast<f32>(static_cast<f32>(fres_19 * 0.0f) * 0.0f);
                } else {
                    f32 fmv_31 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(1.0f - -1.0f)) >
                          static_cast<f64>(1.0f))) {
                        fmv_31 = static_cast<f32>(1.0f - -1.0f);
                    } else {
                        fmv_31 = 1.0f;
                    }
                    fmv_32 = static_cast<f32>(static_cast<f32>(fres_19 * 0.0f) * fmv_31);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bf539c, &action_helper_02bf539c);

void action_helper_02431c34(void* arg_p0) {
    botw::abi::call<void>(0x022e78a8u, arg_p0);
    u32 gval_2 = detail::readGlobal<u32>(0x104868f4u);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100b415cu);
    }
    if (val_3 == 0x0u) {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        return;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x104868f8u);
        if (res_4 == 0x0u) {
            botw::abi::call<void>(0x030ea2e0u, arg_p0);
            return;
        } else {
            if (val_3 == 0x0u) {
                botw::abi::call<void>(0x030ea2e0u, arg_p0);
                return;
            } else {
                detail::writeField<u8>(arg_p0, 0x84, static_cast<u8>(0x0u));
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0xb34);
                if (((val_5 >> 20u) & 0x1u) != 0x0u) {
                    u32 val_6 = detail::readField<u32>(arg_p0, 0x28);
                    detail::writeField<u8>(arg_p0, 0x84, static_cast<u8>(0x1u));
                    if (!(val_6 != 0x0u)) {
                        botw::abi::call<void>(0x030ea2e0u, arg_p0);
                    }
                } else {
                    if (!(((val_5 >> 14u) & 0x1u) == 0x0u)) {
                        u32 val_8 = detail::readField<u32>(arg_p0, 0x28);
                        detail::writeField<u8>(arg_p0, 0x84, static_cast<u8>(0x1u));
                        if (!(val_8 != 0x0u)) {
                            botw::abi::call<void>(0x030ea2e0u, arg_p0);
                        }
                    }
                }
                u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(val_10), 0xe8, 0x414);
                if (!(res_11 == 0x0u)) {
                    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
                    u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(val_12), 0xe8, 0x414);
                    u16 hval_14 = detail::readField<u16>(detail::globalPtr(res_13), 0x18);
                    if (!((static_cast<u32>(hval_14) & 0x1u) == 0x0u)) {
                        u32 val_15 = detail::readField<u32>(arg_p0, 0x28);
                        detail::writeField<u8>(arg_p0, 0x84, static_cast<u8>(0x1u));
                        if (!(val_15 != 0x0u)) {
                            botw::abi::call<void>(0x030ea2e0u, arg_p0);
                        }
                    }
                }
                u32 val_16 = detail::readField<u32>(detail::globalPtr(val_3), 0x404);
                if (!(val_16 == 0x0u)) {
                    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0x60);
                    u8 gflag_18 = detail::readGlobal<u8>(0x10263a00u);
                    u8 flag_19 = detail::readField<u8>(detail::globalPtr(val_17), 0x0);
                    if (!(static_cast<u32>(flag_19) == static_cast<u32>(gflag_18))) {
                        u32 val_20 = detail::readField<u32>(arg_p0, 0x24);
                        if (val_20 != 0xffffffffu) {
                            detail::writeField<u32>(detail::globalPtr(val_3), 0xb80, 0x1u);
                        } else {
                            detail::writeField<u32>(detail::globalPtr(val_3), 0xb80, 0x2u);
                        }
                    }
                }
                return;
            }
        }
    }
}
BOTW_EXPORT(0x02431c34, &action_helper_02431c34);

void action_helper_02b9b000(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x1e5);
    if (static_cast<u32>(flag_1) < 0x1u) {
        f32 fval_2 = detail::readField<f32>(arg_p0, 0x118);
        u32 mval_3 = 0u;
        if (!(static_cast<f64>(12.0f) < static_cast<f64>(fval_2))) {
            mval_3 = static_cast<u32>(flag_1);
        } else {
            detail::writeField<u8>(arg_p0, 0x1e5, static_cast<u8>(0x1u));
            mval_3 = 0x1u;
        }
        if (static_cast<u32>(flag_1) != mval_3) {
            u8 flag_4 = detail::readField<u8>(arg_p0, 0x1e5);
            detail::writeField<f32>(arg_p0, 0x118, 0.0f);
            if (static_cast<u32>(flag_4) < 0x1u) {
                detail::writeField<f32>(arg_p0, 0x11c, 0.0f);
            } else {
                f32 fmv_8 = 0.0f;
                if (static_cast<u32>(flag_4) == 0x1u) {
                    f32 fval_5 = detail::readField<f32>(arg_p0, 0x118);
                    f32 fmv_7 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(fval_5 / 12.0f)) <
                          static_cast<f64>(0.0f))) {
                        f32 fmv_6 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(fval_5 / 12.0f)) >
                              static_cast<f64>(1.0f))) {
                            fmv_6 = static_cast<f32>(fval_5 / 12.0f);
                        } else {
                            fmv_6 = 1.0f;
                        }
                        fmv_7 = fmv_6;
                    } else {
                        fmv_7 = 0.0f;
                    }
                    fmv_8 = fmv_7;
                } else {
                    fmv_8 = 1.0f;
                }
                detail::writeField<f32>(arg_p0, 0x11c, fmv_8);
            }
        } else {
            u32 gval_9 = detail::readGlobal<u32>(0x1047c258u);
            u32 res_10 = botw::abi::call<u32>(0x0434c300u, arg_p0);
            u32 val_11 = detail::readField<u32>(
                detail::globalPtr((((res_10 << 2u) & 0xfffffffcu) + 0x10550000u)), -0x5460);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_11);
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 mval_13 = 0u;
            if (val_12 >= 0x3u) {
                mval_13 = (gval_9 + 0xc0u);
            } else {
                mval_13 = ((gval_9 + 0xc0u) + ((val_12 << 2u) & 0xfffffffcu));
            }
            u32 val_14 = detail::readField<u32>(detail::globalPtr(mval_13), 0x0);
            (void)detail::readField<f32>(detail::globalPtr(val_14), 0x0);
            botw::abi::call<void>(0x02034490u, detail::addOffset(arg_p0, 0x118), 150.0f);
            u8 flag_16 = detail::readField<u8>(arg_p0, 0x1e5);
            if (static_cast<u32>(flag_16) < 0x1u) {
                detail::writeField<f32>(arg_p0, 0x11c, 0.0f);
            } else {
                f32 fmv_20 = 0.0f;
                if (static_cast<u32>(flag_16) == 0x1u) {
                    f32 fval_17 = detail::readField<f32>(arg_p0, 0x118);
                    f32 fmv_19 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(fval_17 / 12.0f)) <
                          static_cast<f64>(0.0f))) {
                        f32 fmv_18 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(fval_17 / 12.0f)) >
                              static_cast<f64>(1.0f))) {
                            fmv_18 = static_cast<f32>(fval_17 / 12.0f);
                        } else {
                            fmv_18 = 1.0f;
                        }
                        fmv_19 = fmv_18;
                    } else {
                        fmv_19 = 0.0f;
                    }
                    fmv_20 = fmv_19;
                } else {
                    fmv_20 = 1.0f;
                }
                detail::writeField<f32>(arg_p0, 0x11c, fmv_20);
            }
        }
    } else {
        if (static_cast<u32>(flag_1) == 0x1u) {
            f32 fval_21 = detail::readField<f32>(arg_p0, 0x118);
            u32 mval_22 = 0u;
            if (!(static_cast<f64>(12.0f) < static_cast<f64>(fval_21))) {
                mval_22 = static_cast<u32>(flag_1);
            } else {
                detail::writeField<u8>(arg_p0, 0x1e5, static_cast<u8>(0x2u));
                mval_22 = 0x2u;
            }
            if (static_cast<u32>(flag_1) != mval_22) {
                u8 flag_23 = detail::readField<u8>(arg_p0, 0x1e5);
                detail::writeField<f32>(arg_p0, 0x118, 0.0f);
                if (static_cast<u32>(flag_23) < 0x1u) {
                    detail::writeField<f32>(arg_p0, 0x11c, 0.0f);
                } else {
                    f32 fmv_27 = 0.0f;
                    if (static_cast<u32>(flag_23) == 0x1u) {
                        f32 fval_24 = detail::readField<f32>(arg_p0, 0x118);
                        f32 fmv_26 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(fval_24 / 12.0f)) <
                              static_cast<f64>(0.0f))) {
                            f32 fmv_25 = 0.0f;
                            if (!(static_cast<f64>(static_cast<f32>(fval_24 / 12.0f)) >
                                  static_cast<f64>(1.0f))) {
                                fmv_25 = static_cast<f32>(fval_24 / 12.0f);
                            } else {
                                fmv_25 = 1.0f;
                            }
                            fmv_26 = fmv_25;
                        } else {
                            fmv_26 = 0.0f;
                        }
                        fmv_27 = fmv_26;
                    } else {
                        fmv_27 = 1.0f;
                    }
                    detail::writeField<f32>(arg_p0, 0x11c, fmv_27);
                }
            } else {
                u32 gval_28 = detail::readGlobal<u32>(0x1047c258u);
                u32 res_29 = botw::abi::call<u32>(0x0434c300u, arg_p0);
                u32 val_30 = detail::readField<u32>(
                    detail::globalPtr((((res_29 << 2u) & 0xfffffffcu) + 0x10550000u)), -0x5460);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_30);
                u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                u32 mval_32 = 0u;
                if (val_31 >= 0x3u) {
                    mval_32 = (gval_28 + 0xc0u);
                } else {
                    mval_32 = ((gval_28 + 0xc0u) + ((val_31 << 2u) & 0xfffffffcu));
                }
                u32 val_33 = detail::readField<u32>(detail::globalPtr(mval_32), 0x0);
                (void)detail::readField<f32>(detail::globalPtr(val_33), 0x0);
                botw::abi::call<void>(0x02034490u, detail::addOffset(arg_p0, 0x118), 150.0f);
                u8 flag_35 = detail::readField<u8>(arg_p0, 0x1e5);
                if (static_cast<u32>(flag_35) < 0x1u) {
                    detail::writeField<f32>(arg_p0, 0x11c, 0.0f);
                } else {
                    f32 fmv_39 = 0.0f;
                    if (static_cast<u32>(flag_35) == 0x1u) {
                        f32 fval_36 = detail::readField<f32>(arg_p0, 0x118);
                        f32 fmv_38 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(fval_36 / 12.0f)) <
                              static_cast<f64>(0.0f))) {
                            f32 fmv_37 = 0.0f;
                            if (!(static_cast<f64>(static_cast<f32>(fval_36 / 12.0f)) >
                                  static_cast<f64>(1.0f))) {
                                fmv_37 = static_cast<f32>(fval_36 / 12.0f);
                            } else {
                                fmv_37 = 1.0f;
                            }
                            fmv_38 = fmv_37;
                        } else {
                            fmv_38 = 0.0f;
                        }
                        fmv_39 = fmv_38;
                    } else {
                        fmv_39 = 1.0f;
                    }
                    detail::writeField<f32>(arg_p0, 0x11c, fmv_39);
                }
            }
        } else {
            if (static_cast<u32>(flag_1) != static_cast<u32>(flag_1)) {
                u8 flag_40 = detail::readField<u8>(arg_p0, 0x1e5);
                detail::writeField<f32>(arg_p0, 0x118, 0.0f);
                if (static_cast<u32>(flag_40) < 0x1u) {
                    detail::writeField<f32>(arg_p0, 0x11c, 0.0f);
                } else {
                    f32 fmv_44 = 0.0f;
                    if (static_cast<u32>(flag_40) == 0x1u) {
                        f32 fval_41 = detail::readField<f32>(arg_p0, 0x118);
                        f32 fmv_43 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(fval_41 / 12.0f)) <
                              static_cast<f64>(0.0f))) {
                            f32 fmv_42 = 0.0f;
                            if (!(static_cast<f64>(static_cast<f32>(fval_41 / 12.0f)) >
                                  static_cast<f64>(1.0f))) {
                                fmv_42 = static_cast<f32>(fval_41 / 12.0f);
                            } else {
                                fmv_42 = 1.0f;
                            }
                            fmv_43 = fmv_42;
                        } else {
                            fmv_43 = 0.0f;
                        }
                        fmv_44 = fmv_43;
                    } else {
                        fmv_44 = 1.0f;
                    }
                    detail::writeField<f32>(arg_p0, 0x11c, fmv_44);
                }
            } else {
                u32 gval_45 = detail::readGlobal<u32>(0x1047c258u);
                u32 res_46 = botw::abi::call<u32>(0x0434c300u, arg_p0);
                u32 val_47 = detail::readField<u32>(
                    detail::globalPtr((((res_46 << 2u) & 0xfffffffcu) + 0x10550000u)), -0x5460);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_47);
                u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                u32 mval_49 = 0u;
                if (val_48 >= 0x3u) {
                    mval_49 = (gval_45 + 0xc0u);
                } else {
                    mval_49 = ((gval_45 + 0xc0u) + ((val_48 << 2u) & 0xfffffffcu));
                }
                u32 val_50 = detail::readField<u32>(detail::globalPtr(mval_49), 0x0);
                (void)detail::readField<f32>(detail::globalPtr(val_50), 0x0);
                botw::abi::call<void>(0x02034490u, detail::addOffset(arg_p0, 0x118), 150.0f);
                u8 flag_52 = detail::readField<u8>(arg_p0, 0x1e5);
                if (static_cast<u32>(flag_52) < 0x1u) {
                    detail::writeField<f32>(arg_p0, 0x11c, 0.0f);
                } else {
                    f32 fmv_56 = 0.0f;
                    if (static_cast<u32>(flag_52) == 0x1u) {
                        f32 fval_53 = detail::readField<f32>(arg_p0, 0x118);
                        f32 fmv_55 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(fval_53 / 12.0f)) <
                              static_cast<f64>(0.0f))) {
                            f32 fmv_54 = 0.0f;
                            if (!(static_cast<f64>(static_cast<f32>(fval_53 / 12.0f)) >
                                  static_cast<f64>(1.0f))) {
                                fmv_54 = static_cast<f32>(fval_53 / 12.0f);
                            } else {
                                fmv_54 = 1.0f;
                            }
                            fmv_55 = fmv_54;
                        } else {
                            fmv_55 = 0.0f;
                        }
                        fmv_56 = fmv_55;
                    } else {
                        fmv_56 = 1.0f;
                    }
                    detail::writeField<f32>(arg_p0, 0x11c, fmv_56);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02b9b000, &action_helper_02b9b000);

u32 action_helper_020fb6f8(void* arg_p0, u32 arg_u1) {
    u32 mval_20 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02aa9b78u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1002042cu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x14, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
            }
        }
        detail::writeField<f32>(arg_p0, 0x2c, 0.0f);
        if (!(detail::addOffset(arg_p0, 0x30) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        if (detail::addOffset(arg_p0, 0x54) != nullptr) {
            if (detail::addOffset(arg_p0, 0x54) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x54), 0xc, 0x0u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x54), 0x4, 0x0u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x54), 0x10, 0x1002036cu);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x54), 0x8, 0x0u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x54), 0x0, 0x0u);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!(res_4 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x10, 0x1002036cu);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                }
            }
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x54), 0x14, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x54), 0x10, 0x101b21bcu);
        } else {
            u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!(res_5 == 0x0u)) {
                if (res_5 != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x10, 0x1002036cu);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!(res_6 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x10, 0x1002036cu);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(res_5), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_5), 0x10, 0x101b21bcu);
            }
        }
        if (detail::addOffset(arg_p0, 0x6c) != nullptr) {
            if (detail::addOffset(arg_p0, 0x6c) != nullptr) {
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x6c), 0x4, 0.0f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x6c), 0x0, 0.0f);
                detail::writeField<f32>(detail::addOffset(arg_p0, 0x6c), 0x8, 0.0f);
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_7 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_7), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_8 == 0x0u)) {
                if (res_8 != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr(res_8), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_8), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_8), 0x8, 0.0f);
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_9 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_9), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_9), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_9), 0x8, 0.0f);
                    }
                }
            }
        }
        detail::writeField<f32>(arg_p0, 0x78, 0.0f);
        detail::writeField<f32>(arg_p0, 0x7c, 0.0f);
        detail::writeField<u8>(arg_p0, 0x80, static_cast<u8>(0xffffffffu));
        mval_20 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x84u);
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x02aa9b78u, res_10, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x1002042cu);
            if ((res_10 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x14, 0x0u);
            } else {
                u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
                if (!(res_12 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x14, 0x0u);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_10), 0x2c, 0.0f);
            if (!((res_10 + 0x30u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            if ((res_10 + 0x54u) != 0x0u) {
                if ((res_10 + 0x54u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x54u)), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x54u)), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x54u)), 0x10, 0x1002036cu);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x54u)), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x54u)), 0x0, 0x0u);
                } else {
                    u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!(res_14 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_14), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x10, 0x1002036cu);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr((res_10 + 0x54u)), 0x14,
                                       static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x54u)), 0x10, 0x101b21bcu);
            } else {
                u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_15 == 0x0u)) {
                    if (res_15 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_15), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_15), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_15), 0x10, 0x1002036cu);
                        detail::writeField<u32>(detail::globalPtr(res_15), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_15), 0x0, 0x0u);
                    } else {
                        u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!(res_16 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_16), 0xc, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x10, 0x1002036cu);
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x8, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x0u);
                        }
                    }
                    detail::writeField<u8>(detail::globalPtr(res_15), 0x14, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_15), 0x10, 0x101b21bcu);
                }
            }
            if ((res_10 + 0x6cu) != 0x0u) {
                if ((res_10 + 0x6cu) != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr((res_10 + 0x6cu)), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_10 + 0x6cu)), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_10 + 0x6cu)), 0x8, 0.0f);
                } else {
                    u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_17 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_17), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_17), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_17), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_18 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_18 == 0x0u)) {
                    if (res_18 != 0x0u) {
                        detail::writeField<f32>(detail::globalPtr(res_18), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_18), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_18), 0x8, 0.0f);
                    } else {
                        u32 res_19 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!(res_19 == 0x0u)) {
                            detail::writeField<f32>(detail::globalPtr(res_19), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_19), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_19), 0x8, 0.0f);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_10), 0x78, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_10), 0x7c, 0.0f);
            detail::writeField<u8>(detail::globalPtr(res_10), 0x80, static_cast<u8>(0xffffffffu));
        }
        mval_20 = res_10;
    }
    return mval_20;
}
BOTW_EXPORT(0x020fb6f8, &action_helper_020fb6f8);

u32 action_helper_022e6004(void* arg_p0, u32 arg_u1) {
    u32 mval_20 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10079f78u);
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
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x10, 0x10079eb8u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x8, 0x0u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x0, 0x0u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x10079eb8u);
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
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x10, 0x10079eb8u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!(res_5 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x10, 0x10079eb8u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(res_4), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_4), 0x10, 0x101b21bcu);
            }
        }
        if (!(detail::addOffset(arg_p0, 0x40) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        if (detail::addOffset(arg_p0, 0x64) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x64), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x64), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x64), 0x8, 0.0f);
        } else {
            u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_7 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_7), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_7), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_7), 0x8, 0.0f);
            }
        }
        if (!(detail::addOffset(arg_p0, 0x70) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        detail::writeField<f32>(arg_p0, 0x7c, 0.0f);
        if (!(detail::addOffset(arg_p0, 0x80) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x8c));
        detail::writeField<u8>(arg_p0, 0x98, static_cast<u8>(0x0u));
        mval_20 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x9cu);
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_10, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x10079f78u);
            if ((res_10 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x4, 0x0u);
            } else {
                u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_12 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x0u);
                }
            }
            if ((res_10 + 0x28u) != 0x0u) {
                if ((res_10 + 0x28u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x28u)), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x28u)), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x28u)), 0x10, 0x10079eb8u);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x28u)), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr((res_10 + 0x28u)), 0x0, 0x0u);
                } else {
                    u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!(res_13 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_13), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x10, 0x10079eb8u);
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr((res_10 + 0x28u)), 0x14,
                                       static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x28u)), 0x10, 0x101b21bcu);
            } else {
                u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_14 == 0x0u)) {
                    if (res_14 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_14), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x10, 0x10079eb8u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_14), 0x0, 0x0u);
                    } else {
                        u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!(res_15 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_15), 0xc, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_15), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_15), 0x10, 0x10079eb8u);
                            detail::writeField<u32>(detail::globalPtr(res_15), 0x8, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_15), 0x0, 0x0u);
                        }
                    }
                    detail::writeField<u8>(detail::globalPtr(res_14), 0x14, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_14), 0x10, 0x101b21bcu);
                }
            }
            if (!((res_10 + 0x40u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            if ((res_10 + 0x64u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_10 + 0x64u)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_10 + 0x64u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_10 + 0x64u)), 0x8, 0.0f);
            } else {
                u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_17 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_17), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_17), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_17), 0x8, 0.0f);
                }
            }
            if (!((res_10 + 0x70u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            detail::writeField<f32>(detail::globalPtr(res_10), 0x7c, 0.0f);
            if (!((res_10 + 0x80u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            botw::abi::call<void>(0x03793f2cu, (res_10 + 0x8cu));
            detail::writeField<u8>(detail::globalPtr(res_10), 0x98, static_cast<u8>(0x0u));
        }
        mval_20 = res_10;
    }
    return mval_20;
}
BOTW_EXPORT(0x022e6004, &action_helper_022e6004);

void action_helper_02103d8c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    botw::abi::call<void>(0x02103584u, detail::addOffset(stack_buf.ptr(), 0x20), arg_p0);
    f32 fval_2 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fmv_5 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_3), static_cast<f64>(fval_3),
              static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))) > static_cast<f64>(0.0f))) {
        fmv_5 = 0.0f;
    } else {
        fmv_5 = static_cast<f32>(
            static_cast<f32>(-std::fma(
                static_cast<f64>(static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                   static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                   static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))))),
                static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                             static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))),
                -static_cast<f64>(3.0f))) *
            static_cast<f32>(
                static_cast<f32>(
                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                        static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                0.5f));
    }
    if (!(static_cast<f64>(static_cast<f32>(
              fmv_5 *
              static_cast<f32>(std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                        static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))) <
          static_cast<f64>(1.0f))) {
    } else {
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x2c), val_6);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_9);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_8 * 0.00111111114f));
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_11);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_10 * 0.00111111114f));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_14);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_13 * 0.00111111114f));
        u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_16 = detail::readField<u32>(arg_p0, 0x9c);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_15);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
        botw::abi::call<void>(0x02b74230u, val_6, fval_17);
    }
    f32 fval_20 = detail::readField<f32>(arg_p0, 0xb0);
    if (!(!(static_cast<f64>(fval_20) > static_cast<f64>(1.1920929e-07f)))) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0xb0));
        f32 fval_22 = detail::readField<f32>(arg_p0, 0xb0);
        if (!(static_cast<f64>(fval_22) > static_cast<f64>(1.1920929e-07f))) {
            u32 val_23 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_24 = botw::abi::call<u32>(0x0378af4cu, val_23);
            if (!(res_24 == 0x0u)) {
                botw::abi::call<void>(0x0378b19cu, val_23);
            }
        }
    }
    botw::abi::call<void>(0x02102254u, arg_p0);
}
BOTW_EXPORT(0x02103d8c, &action_helper_02103d8c);

void action_helper_022e2248(void* arg_p0, void* arg_p1, void* arg_p2) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x40);
    u32 val_2 = detail::readField<u32>(arg_p1, 0x44);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_1);
    f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    u32 val_4 = detail::readField<u32>(arg_p1, 0x48);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_2);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_3)));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_4);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_5)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_7);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_6)));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_11);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
    f32 fmv_19 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_19 =
            static_cast<f32>(std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                          static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))));
    } else {
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_14 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_9 * fval_9))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                         static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        0.5f))));
        fmv_19 = static_cast<f32>(
            static_cast<f32>(std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                      static_cast<f64>(static_cast<f32>(std::fma(
                                          static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                          static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(fval_9 * fval_9)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                      static_cast<f64>(static_cast<f32>(fval_9 * fval_9))))))))))) *
                    0.5f)));
    }
    if (!(static_cast<f64>(fmv_19) < static_cast<f64>(1.1920929e-07f))) {
    } else {
        f32 gfval_20 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_21 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_20);
        f32 gfval_22 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_21);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_22);
    }
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 val_26 = detail::readField<u32>(arg_p0, 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_25);
    u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_27);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_28);
    f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_26), 0x0);
    u32 val_30 = detail::readField<u32>(arg_p0, 0x28);
    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_30), 0x0);
    botw::abi::call<void>(0x02b7fe28u, detail::addOffset(arg_p0, 0x84), arg_p2,
                          detail::addOffset(stack_buf.ptr(), 0x2c), 0x1u, fval_31, fval_29,
                          static_cast<f32>(fval_29 * 0.25f));
    botw::abi::call<void>(0x02b81480u, detail::addOffset(arg_p0, 0x84), arg_p1);
}
BOTW_EXPORT(0x022e2248, &action_helper_022e2248);

u32 action_helper_02393060(u32 arg_u0, u32 arg_u1, void* arg_p2, void* arg_p3) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02b678a8u, arg_u1, arg_p2, 0x0u, 0x0u, 0x0u);
    if (res_1 != 0x0u) {
        return 0x0u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p2, 0x4);
        u32 val_3 = detail::readField<u32>(arg_p2, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_2);
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_5 = detail::readField<u32>(arg_p2, 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_5);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_4 - 6.0f));
        u32 res_6 = botw::abi::call<u32>(0x02b678a8u, arg_p2,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u, 0x0u);
        if (res_6 != 0x0u) {
            return 0x0u;
        } else {
            u32 res_7 = botw::abi::call<u32>(0x02b678a8u, arg_p2, arg_p3, 0x0u, 0x0u, 0x0u);
            if (res_7 != 0x0u) {
                return 0x0u;
            } else {
                u32 val_8 = detail::readField<u32>(arg_p3, 0x0);
                u32 val_9 = detail::readField<u32>(arg_p3, 0x4);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_8);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_9);
                f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                u32 val_11 = detail::readField<u32>(arg_p3, 0x8);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_11);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_10 - 6.0f));
                u32 res_12 = botw::abi::call<u32>(
                    0x02b678a8u, arg_p3, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u, 0x0u);
                if (res_12 == 0x0u) {
                    return 0x1u;
                } else {
                    return 0x0u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02393060, &action_helper_02393060);

f32 action_helper_020cea90(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    f32 fmv_30 = 0.0f;
    if (static_cast<u32>(flag_2) == 0x0u) {
        fmv_30 = arg_f0;
    } else {
        botw::abi::call<void>(0x020cea28u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x50));
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_9);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, static_cast<f32>(fval_7 * arg_f0));
        detail::writeField<f32>(stack_buf.ptr(), 0x30, static_cast<f32>(fval_8 * arg_f0));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, static_cast<f32>(fval_4 * arg_f0));
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_11);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_16);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_19);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, static_cast<f32>(fval_17 + fval_18));
        u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, static_cast<f32>(fval_14 + fval_20));
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_15 + fval_21));
        u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_23);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_22);
        botw::abi::call<void>(0x02b683c4u, val_3, detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x20), 0xffffffffu, 0.0f, -1.0f);
        f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fmv_29 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                  static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_26 - fval_25) *
                                                    static_cast<f32>(fval_26 - fval_25)))))) >
              static_cast<f64>(0.0f))) {
            fmv_29 = 0.0f;
        } else {
            fmv_29 = static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                                       static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_26 - fval_25) *
                                           static_cast<f32>(fval_26 - fval_25))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                                       static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                                       static_cast<f64>(static_cast<f32>(
                                           static_cast<f32>(fval_26 - fval_25) *
                                           static_cast<f32>(fval_26 - fval_25))))))))))),
                    static_cast<f64>(static_cast<f32>(std::fma(
                        static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                        static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                        static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_26 - fval_25) *
                                                          static_cast<f32>(fval_26 - fval_25)))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>(
                        (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                   std::fma(static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                                            static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(fval_26 - fval_25) *
                                                static_cast<f32>(fval_26 - fval_25))))))))) *
                    0.5f));
        }
        fmv_30 = static_cast<f32>(
            fmv_29 * static_cast<f32>(std::fma(
                         static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                         static_cast<f64>(static_cast<f32>(fval_28 - fval_27)),
                         static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_26 - fval_25) *
                                                           static_cast<f32>(fval_26 - fval_25))))));
    }
    return fmv_30;
}
BOTW_EXPORT(0x020cea90, &action_helper_020cea90);

u32 action_helper_02289cd4(void* arg_p0, u32 arg_u1, f32 arg_f0) {
    (void)arg_f0;
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    u32 res_1 =
        botw::abi::call<u32>(0x0330cb1cu, arg_u1, 0x0u, detail::addOffset(stack_buf.ptr(), 0x20),
                             detail::addOffset(stack_buf.ptr(), 0x8));
    if (res_1 == 0x0u) {
        detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        botw::abi::call<void>(0x0344e6a0u, arg_u1);
        botw::abi::call<void>(0x03c6fdb4u, detail::addOffset(stack_buf.ptr(), 0xcc),
                              detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x8));
    } else {
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(std::fma(static_cast<f64>(fval_4), static_cast<f64>(0.5f),
                                      static_cast<f64>(fval_5))));
        botw::abi::call<void>(0x0344e6a0u, arg_u1);
        botw::abi::call<void>(0x03c6fdb4u, detail::addOffset(stack_buf.ptr(), 0xcc),
                              detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_11);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_9), 0x220);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0xfu);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_12);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x34), 0x0u,
                          detail::addOffset(stack_buf.ptr(), 0x24));
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x9u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x2c));
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0xcu);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x30));
    botw::abi::call<void>(0x034c9e7cu, detail::addOffset(stack_buf.ptr(), 0x34),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    u32 res_17 = botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x34));
    botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x34), 0x2u);
    return res_17;
}
BOTW_EXPORT(0x02289cd4, &action_helper_02289cd4);

void action_helper_02bdf9a8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x6c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<f64>(fval_2) < static_cast<f64>(0.0f))) {
        f32 fmv_3 = 0.0f;
        if (!(static_cast<f64>(fval_2) > static_cast<f64>(1.0f))) {
            fmv_3 = fval_2;
        } else {
            fmv_3 = 1.0f;
        }
        f32 fres_4 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fmv_3);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x70);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        if (!(static_cast<f64>(fval_6) < static_cast<f64>(0.0f))) {
            f32 fmv_7 = 0.0f;
            if (!(static_cast<f64>(fval_6) > static_cast<f64>(1.0f))) {
                fmv_7 = fval_6;
            } else {
                fmv_7 = 1.0f;
            }
            f32 fres_8 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fmv_7);
            f32 fval_9 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_10 = detail::readField<f32>(arg_p0, 0x13c);
            f32 fval_11 = detail::readField<f32>(arg_p0, 0x138);
            f32 fval_12 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_13 = detail::readField<f32>(arg_p0, 0x140);
            f32 fval_14 = detail::readField<f32>(arg_p0, 0x124);
            detail::writeField<f32>(
                arg_p0, 0x138,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_11)),
                                          static_cast<f64>(fres_4), static_cast<f64>(fval_11))));
            detail::writeField<f32>(
                arg_p0, 0x13c,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_12 - fval_10)),
                                          static_cast<f64>(fres_8), static_cast<f64>(fval_10))));
            detail::writeField<f32>(
                arg_p0, 0x140,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_14 - fval_13)),
                                          static_cast<f64>(fres_4), static_cast<f64>(fval_13))));
        } else {
            f32 fres_15 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), 0.0f);
            f32 fval_16 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_17 = detail::readField<f32>(arg_p0, 0x13c);
            f32 fval_18 = detail::readField<f32>(arg_p0, 0x138);
            f32 fval_19 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_20 = detail::readField<f32>(arg_p0, 0x140);
            f32 fval_21 = detail::readField<f32>(arg_p0, 0x124);
            detail::writeField<f32>(
                arg_p0, 0x138,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_16 - fval_18)),
                                          static_cast<f64>(fres_4), static_cast<f64>(fval_18))));
            detail::writeField<f32>(
                arg_p0, 0x13c,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_19 - fval_17)),
                                          static_cast<f64>(fres_15), static_cast<f64>(fval_17))));
            detail::writeField<f32>(
                arg_p0, 0x140,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_21 - fval_20)),
                                          static_cast<f64>(fres_4), static_cast<f64>(fval_20))));
        }
    } else {
        f32 fres_23 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), 0.0f);
        u32 val_24 = detail::readField<u32>(arg_p0, 0x70);
        f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
        if (static_cast<f64>(fval_25) < static_cast<f64>(0.0f)) {
            f32 fres_26 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), 0.0f);
            f32 fval_27 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_28 = detail::readField<f32>(arg_p0, 0x13c);
            f32 fval_29 = detail::readField<f32>(arg_p0, 0x138);
            f32 fval_30 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_31 = detail::readField<f32>(arg_p0, 0x140);
            f32 fval_32 = detail::readField<f32>(arg_p0, 0x124);
            detail::writeField<f32>(
                arg_p0, 0x138,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_27 - fval_29)),
                                          static_cast<f64>(fres_23), static_cast<f64>(fval_29))));
            detail::writeField<f32>(
                arg_p0, 0x13c,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_30 - fval_28)),
                                          static_cast<f64>(fres_26), static_cast<f64>(fval_28))));
            detail::writeField<f32>(
                arg_p0, 0x140,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_32 - fval_31)),
                                          static_cast<f64>(fres_23), static_cast<f64>(fval_31))));
        } else {
            f32 fmv_33 = 0.0f;
            if (!(static_cast<f64>(fval_25) > static_cast<f64>(1.0f))) {
                fmv_33 = fval_25;
            } else {
                fmv_33 = 1.0f;
            }
            f32 fres_34 =
                botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fmv_33);
            f32 fval_35 = detail::readField<f32>(arg_p0, 0x11c);
            f32 fval_36 = detail::readField<f32>(arg_p0, 0x13c);
            f32 fval_37 = detail::readField<f32>(arg_p0, 0x138);
            f32 fval_38 = detail::readField<f32>(arg_p0, 0x120);
            f32 fval_39 = detail::readField<f32>(arg_p0, 0x140);
            f32 fval_40 = detail::readField<f32>(arg_p0, 0x124);
            detail::writeField<f32>(
                arg_p0, 0x138,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_35 - fval_37)),
                                          static_cast<f64>(fres_23), static_cast<f64>(fval_37))));
            detail::writeField<f32>(
                arg_p0, 0x13c,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_38 - fval_36)),
                                          static_cast<f64>(fres_34), static_cast<f64>(fval_36))));
            detail::writeField<f32>(
                arg_p0, 0x140,
                static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_40 - fval_39)),
                                          static_cast<f64>(fres_23), static_cast<f64>(fval_39))));
        }
    }
}
BOTW_EXPORT(0x02bdf9a8, &action_helper_02bdf9a8);

u32 action_helper_022e4748(void* arg_p0, u32 arg_u1) {
    u32 mval_20 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10079900u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            if (detail::addOffset(arg_p0, 0x24) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x24), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x24), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x1c, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x20u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                if ((res_3 + 0x14u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x14u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x14u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_3), 0x1c, 0x0u);
            }
        }
        detail::writeField<f32>(arg_p0, 0x30, 0.0f);
        detail::writeField<f32>(arg_p0, 0x34, 0.0f);
        if (!(detail::addOffset(arg_p0, 0x38) != nullptr)) {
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
        if (detail::addOffset(arg_p0, 0x68) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x68), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x68), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x68), 0x8, 0.0f);
        } else {
            u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_9 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_9), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_9), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_9), 0x8, 0.0f);
            }
        }
        detail::writeField<f32>(arg_p0, 0x74, 0.0f);
        mval_20 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x78u);
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_10, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_10), 0xc, 0x10079900u);
            if ((res_10 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0xc, 0x0u);
                if (((res_10 + 0x10u) + 0x14u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x10u) + 0x14u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_10 + 0x10u) + 0x14u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_12 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_12), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_10 + 0x10u)), 0x1c, 0x0u);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0xc, 0x0u);
                    if ((res_13 + 0x14u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_13 + 0x14u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_13 + 0x14u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_14 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_14), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_14), 0x0, 0x10263a00u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x1c, 0x0u);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_10), 0x30, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_10), 0x34, 0.0f);
            if (!((res_10 + 0x38u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            if ((res_10 + 0x5cu) != 0x0u) {
                if ((res_10 + 0x5cu) != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr((res_10 + 0x5cu)), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_10 + 0x5cu)), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr((res_10 + 0x5cu)), 0x8, 0.0f);
                } else {
                    u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_16 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_17 == 0x0u)) {
                    if (res_17 != 0x0u) {
                        detail::writeField<f32>(detail::globalPtr(res_17), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_17), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_17), 0x8, 0.0f);
                    } else {
                        u32 res_18 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!(res_18 == 0x0u)) {
                            detail::writeField<f32>(detail::globalPtr(res_18), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_18), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_18), 0x8, 0.0f);
                        }
                    }
                }
            }
            if ((res_10 + 0x68u) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_10 + 0x68u)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_10 + 0x68u)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_10 + 0x68u)), 0x8, 0.0f);
            } else {
                u32 res_19 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_19 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_19), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_19), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_19), 0x8, 0.0f);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_10), 0x74, 0.0f);
        }
        mval_20 = res_10;
    }
    return mval_20;
}
BOTW_EXPORT(0x022e4748, &action_helper_022e4748);

void action_helper_0240bed0(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x120u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p1, 0x8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_4);
    u32 res_5 = botw::abi::call<u32>(0x02b636b4u, detail::addOffset(stack_buf.ptr(), 0x18),
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_6 = detail::readField<u32>(arg_p1, 0x8);
    if (!(res_5 != 0x2u)) {
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(((static_cast<f64>(static_cast<f32>(
                                  fval_8 - static_cast<f32>(fval_7 + 0.100000001f)))) >= 0.0
                                  ? (static_cast<f64>(fval_8))
                                  : (static_cast<f64>(static_cast<f32>(fval_7 + 0.100000001f))))));
    }
    botw::abi::call<void>(0x020227f0u, detail::addOffset(stack_buf.ptr(), 0x3c), val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x110, 0x100ac1c8u);
    botw::abi::call<void>(0x031f9818u, detail::addOffset(stack_buf.ptr(), 0x4c));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x100ac2c4u);
    botw::abi::call<void>(0x031f9870u, detail::addOffset(stack_buf.ptr(), 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x1c), 0xcu, 0x4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x100ac2c7u);
    botw::abi::call<void>(0x031f9870u, detail::addOffset(stack_buf.ptr(), 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x24), 0xcu, 0x4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x100ac2cau);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xau);
    botw::abi::call<void>(0x031f9870u, detail::addOffset(stack_buf.ptr(), 0x4c),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x2c), 0x4u, 0x0u);
    u32 val_14 = detail::readField<u32>(arg_p1, 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x100ac2d0u);
    botw::abi::call<void>(0x037b53f4u, detail::addOffset(stack_buf.ptr(), 0x48), val_14,
                          detail::addOffset(stack_buf.ptr(), 0x34));
    u32 val_16 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b60d20u, val_16, 0x0u, detail::addOffset(stack_buf.ptr(), 0x48));
}
BOTW_EXPORT(0x0240bed0, &action_helper_0240bed0);

void action_helper_020e3bec(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c1960cu, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(res_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x3a0);
    u32 res_5 = botw::abi::call<u32>(0x034bcbbcu, val_4);
    if (res_5 != 0x0u) {
        u32 val_6 = detail::readField<u32>(arg_p0, 0x10);
        u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
        u32 mval_18 = 0u;
        if (static_cast<u32>(flag_7) == 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x1001cc84u);
            u32 res_8 =
                botw::abi::call<u32>(0x034a9908u, res_5, detail::addOffset(stack_buf.ptr(), 0x18));
            u32 val_9 = detail::readField<u32>(detail::globalPtr(res_5), 0xc);
            u32 mval_12 = 0u;
            if (res_8 >= val_9) {
                mval_12 = 0x0u;
            } else {
                u32 val_10 = detail::readField<u32>(detail::globalPtr(res_5), 0x14);
                u32 val_11 = detail::readGuest<u32>(((res_8 << 2u) & 0xfffffffcu) + val_10);
                mval_12 = val_11;
            }
            detail::writeField<u32>(arg_p0, 0xe4, mval_12);
            mval_18 = mval_12;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x1001cc74u);
            u32 res_13 =
                botw::abi::call<u32>(0x034a9908u, res_5, detail::addOffset(stack_buf.ptr(), 0x10));
            u32 val_14 = detail::readField<u32>(detail::globalPtr(res_5), 0xc);
            u32 mval_17 = 0u;
            if (res_13 >= val_14) {
                mval_17 = 0x0u;
            } else {
                u32 val_15 = detail::readField<u32>(detail::globalPtr(res_5), 0x14);
                u32 val_16 = detail::readGuest<u32>(((res_13 << 2u) & 0xfffffffcu) + val_15);
                mval_17 = val_16;
            }
            detail::writeField<u32>(arg_p0, 0xe4, mval_17);
            mval_18 = mval_17;
        }
        u32 val_19 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0xf4);
        if (!(mval_18 == 0x0u)) {
            if (!(val_20 == 0x0u)) {
                botw::abi::call<void>(0x03488a30u, val_20);
                u32 val_22 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x03486cd4u, val_22, detail::addOffset(stack_buf.ptr(), 0x20),
                                      0x1u);
                u32 val_24 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x02c199ecu, val_24);
                u32 val_26 = detail::readField<u32>(arg_p0, 0x0);
                u32 val_27 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x02c19d74u, val_27, val_26, 0x0u);
                u32 val_29 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x0348799cu, val_29);
                botw::abi::call<void>(0x020e3ad0u, arg_p0);
            }
        }
    } else {
        u32 val_31 = detail::readField<u32>(arg_p0, 0xe4);
        u32 val_32 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_33 = detail::readField<u32>(detail::globalPtr(val_32), 0xf4);
        if (!(val_31 == 0x0u)) {
            if (!(val_33 == 0x0u)) {
                botw::abi::call<void>(0x03488a30u, val_33);
                u32 val_35 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x03486cd4u, val_35, detail::addOffset(stack_buf.ptr(), 0x20),
                                      0x1u);
                u32 val_37 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x02c199ecu, val_37);
                u32 val_39 = detail::readField<u32>(arg_p0, 0x0);
                u32 val_40 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x02c19d74u, val_40, val_39, 0x0u);
                u32 val_42 = detail::readField<u32>(arg_p0, 0xe4);
                botw::abi::call<void>(0x0348799cu, val_42);
                botw::abi::call<void>(0x020e3ad0u, arg_p0);
            }
        }
    }
}
BOTW_EXPORT(0x020e3bec, &action_helper_020e3bec);

void action_helper_02bf8b3c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02e5b520u, arg_p0);
    if (res_1 == 0x0u) {
        return;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x28);
        u32 gval_3 = detail::readGlobal<u32>(0x10549db0u);
        u32 gval_4 = detail::readGlobal<u32>(0x10549db4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_3);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_4);
        botw::abi::call<void>(0x02e58d1cu, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        if (static_cast<f64>(fval_6) != static_cast<f64>(0.0f)) {
            detail::writeField<u32>(arg_p0, 0x28, 0x2u);
            if (val_2 == 0x2u) {
            } else {
                botw::abi::call<void>(0x02bf8b1cu, arg_p0);
            }
        } else {
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            if (static_cast<f64>(fval_9) != static_cast<f64>(0.0f)) {
                detail::writeField<u32>(arg_p0, 0x28, 0x2u);
                if (val_2 == 0x2u) {
                } else {
                    botw::abi::call<void>(0x02bf8b1cu, arg_p0);
                }
            } else {
                u32 val_12 = detail::readField<u32>(arg_p0, 0x28);
                if (val_12 == 0x0u) {
                    u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0x5fc);
                    if (res_13 != 0x0u) {
                        detail::writeField<u32>(arg_p0, 0x28, 0x1u);
                        if (!(val_2 == 0x1u)) {
                            botw::abi::call<void>(0x02bf8b1cu, arg_p0);
                        }
                    } else {
                        u32 val_15 = detail::readField<u32>(arg_p0, 0x28);
                        if (!(val_2 == val_15)) {
                            botw::abi::call<void>(0x02bf8b1cu, arg_p0);
                        }
                    }
                } else {
                    u32 mval_19 = 0u;
                    if (val_12 <= 0x2u) {
                        mval_19 = val_12;
                    } else {
                        u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0x5fc);
                        u32 mval_18 = 0u;
                        if (res_17 != 0x0u) {
                            detail::writeField<u32>(arg_p0, 0x28, 0x1u);
                            mval_18 = 0x1u;
                        } else {
                            detail::writeField<u32>(arg_p0, 0x28, 0x0u);
                            mval_18 = 0x0u;
                        }
                        mval_19 = mval_18;
                    }
                    if (!(val_2 == mval_19)) {
                        botw::abi::call<void>(0x02bf8b1cu, arg_p0);
                    }
                }
            }
        }
        u32 res_21 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
        if (res_21 == 0x0u) {
            return;
        } else {
            u32 val_22 = detail::readField<u32>(arg_p0, 0x28);
            u16 hval_23 = detail::readField<u16>(detail::globalPtr(res_21), 0xcac);
            if (((((val_22 ^ 0x2u)) == 0u ? 32u
                                          : static_cast<u32>(__builtin_clz((val_22 ^ 0x2u)))) >>
                 5u) == 0x0u) {
                detail::writeField<u16>(
                    detail::globalPtr((res_21 + 0x550u)), 0x75c,
                    static_cast<u16>((static_cast<u32>(hval_23) & 0xfffffffeu)));
                return;
            } else {
                detail::writeField<u16>(detail::globalPtr((res_21 + 0x550u)), 0x75c,
                                        static_cast<u16>((static_cast<u32>(hval_23) | 0x1u)));
                return;
            }
        }
    }
}
BOTW_EXPORT(0x02bf8b3c, &action_helper_02bf8b3c);

u32 action_helper_020e4a7c(void* arg_p0, void* arg_p1) {
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(arg_p1, 0x34));
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0378dbbcu, detail::addOffset(arg_p1, 0x34), 0x0u);
        if (res_2 != 0x0u) {
            return 0x0u;
        } else {
            u32 res_3 =
                botw::abi::call<u32>(0x0378de50u, detail::addOffset(arg_p1, 0x34), 0x0u, 0x0u);
            u32 gval_4 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_4 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x1001cb60u);
            }
            if (res_3 == 0x0u) {
                return 0x0u;
            } else {
                u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0xe8, 0xc, 0x10485cdcu);
                if (res_5 == 0x0u) {
                    return 0x0u;
                } else {
                    if (res_3 == 0x0u) {
                        return 0x0u;
                    } else {
                        u32 gval_6 = detail::readGlobal<u32>(0x104867bcu);
                        if (!(gval_6 != 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
                            detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0,
                                                    0x1001cb90u);
                        }
                        detail::vcallAt<void>(detail::globalPtr(res_3), 0xe8, 0xc, 0x104867b8u);
                        u32 res_8 = botw::abi::call<u32>(0x020e4914u, arg_p0,
                                                         detail::addOffset(arg_p1, 0x34));
                        if (res_8 != 0x0u) {
                            return 0x1u;
                        } else {
                            u32 res_9 = botw::abi::call<u32>(0x020e4a44u, arg_p0,
                                                             detail::addOffset(arg_p1, 0x40));
                            if (res_9 == 0x0u) {
                                return 0x0u;
                            } else {
                                return 0x1u;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x020e4a7c, &action_helper_020e4a7c);

u32 action_helper_02bd9404(void* arg_p0, void* arg_p1, void* arg_p2) {
    detail::writeField<f32>(arg_p1, 0x0, 1.0f);
    detail::writeField<f32>(arg_p2, 0x0, 0.0f);
    u32 res_1 = botw::abi::call<u32>(0x02bf132cu, arg_p0);
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0xd0);
        if (val_2 == 0x1u) {
            detail::writeField<f32>(arg_p1, 0x0, 0.5f);
            detail::writeField<f32>(arg_p2, 0x0, 0.0f);
            return 0x1u;
        } else {
            if (val_2 == 0x2u) {
                detail::writeField<f32>(arg_p1, 0x0, 0.0f);
                detail::writeField<f32>(arg_p2, 0x0, 0.0f);
                return 0x1u;
            } else {
                detail::writeField<f32>(arg_p1, 0x0, 1.0f);
                detail::writeField<f32>(arg_p2, 0x0, 0.0f);
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x02bd9404, &action_helper_02bd9404);

f32 action_helper_02bdaae4(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10463f38u);
    u32 res_2 = botw::abi::call<u32>(0x0378de50u, (gval_1 + 0x40u), 0x0u, 0x0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101bad70u);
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
        detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x101badb0u);
    }
    if (mval_7 == 0x0u) {
        return 0.0f;
    } else {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(mval_7), 0xe8, 0xc, 0x10486d94u);
        if (res_9 == 0x0u) {
            return 0.0f;
        } else {
            if (mval_7 != 0x0u) {
                u32 val_10 = detail::readField<u32>(arg_p0, 0x50);
                u32 val_11 = detail::readField<u32>(arg_p0, 0x54);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
                f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
                f32 fval_14 = detail::readField<f32>(arg_p0, 0x10c);
                u32 val_15 = detail::readField<u32>(arg_p0, 0x58);
                f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
                f32 fval_17 = detail::readField<f32>(arg_p0, 0x218);
                f32 fmv_19 = 0.0f;
                if (!(static_cast<f64>(static_cast<f32>(
                          static_cast<f32>(
                              std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_12)),
                                       static_cast<f64>(fval_14), static_cast<f64>(fval_12))) *
                          fval_17)) < static_cast<f64>((-(fval_16))))) {
                    f32 fmv_18 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(
                              static_cast<f32>(
                                  std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_12)),
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_12))) *
                              fval_17)) > static_cast<f64>(fval_16))) {
                        fmv_18 = static_cast<f32>(
                            static_cast<f32>(
                                std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_12)),
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_12))) *
                            fval_17);
                    } else {
                        fmv_18 = fval_16;
                    }
                    fmv_19 = fmv_18;
                } else {
                    fmv_19 = (-(fval_16));
                }
                return fmv_19;
            } else {
                return 0.0f;
            }
        }
    }
}
BOTW_EXPORT(0x02bdaae4, &action_helper_02bdaae4);

void action_helper_0233ad30(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        f32 gfval_4 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_5 = detail::readGlobal<f32>(0x10549decu);
        f32 gfval_6 = detail::readGlobal<f32>(0x10549df0u);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_4)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_5)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_6)));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_9);
        botw::abi::call<void>(0x02b74230u, val_3, 0.0f);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02b746c0u, val_10, 0.0f);
        u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_13 = botw::abi::call<u32>(0x02b4006cu, val_12);
        if (!(res_13 == 0x0u)) {
            u32 val_14 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_15 = botw::abi::call<u32>(0x037966a8u, val_14);
            if (!(res_15 == 0x0u)) {
                u32 val_16 = detail::readField<u32>(arg_p0, 0x1c);
                if (!(val_16 == 0x0u)) {
                    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_16), 0xb34);
                    if (!(((val_17 >> 27u) & 0x1u) == 0x0u)) {
                        botw::abi::call<void>(0x0344a890u, res_15);
                        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                        u32 val_20 = detail::readField<u32>(arg_p0, 0x1c);
                        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_19);
                        u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                        u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
                        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_21);
                        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_22);
                        f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_20), 0xbdc);
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_23);
                        botw::abi::call<void>(0x0344ae90u, res_15,
                                              detail::addOffset(stack_buf.ptr(), 0x14));
                    }
                }
            }
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x0233ad30, &action_helper_0233ad30);

void action_helper_02429234(void* arg_p0, void* arg_p1, void* arg_p2, void* arg_p3) {
    (void)arg_p0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p2, 0x838);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(arg_p2, 0x83c);
    u32 mval_3 = 0u;
    if (detail::guestAddrOf(arg_p3) >= val_1) {
        mval_3 = val_2;
    } else {
        mval_3 = (val_2 + static_cast<u32>(static_cast<s32>(detail::guestAddrOf(arg_p3)) * 12));
    }
    u32 val_4 = detail::readField<u32>(detail::globalPtr(mval_3), 0x4);
    if (val_4 == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        u32 res_6 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_6), 0xc);
        detail::writeField<f32>(arg_p1, 0x0, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(res_6), 0x1c);
        detail::writeField<f32>(arg_p1, 0x4, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_6), 0x2c);
        detail::writeField<f32>(arg_p1, 0x8, fval_9);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    } else {
        u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
        u32 res_11 = botw::abi::call<u32>(0x0378d87cu, val_10);
        (void)detail::readField<u8>(detail::globalPtr(mval_3), 0x8);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(mval_3), 0x0);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(mval_3), 0x4);
        u32 res_15 = botw::abi::call<u32>(0x0378d8dcu, val_13, val_14);
        if (!(res_15 == 0x0u)) {
            u32 gval_16 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_16 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100b1ff4u);
            }
            u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(res_15), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_18 = 0u;
            if (res_17 != 0x0u) {
                mval_18 = res_15;
            } else {
                mval_18 = 0x0u;
            }
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_18);
        }
        if (res_11 == 0x0u) {
            u32 res_20 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
            f32 fval_21 = detail::readField<f32>(detail::globalPtr(res_20), 0xc);
            detail::writeField<f32>(arg_p1, 0x0, fval_21);
            f32 fval_22 = detail::readField<f32>(detail::globalPtr(res_20), 0x1c);
            detail::writeField<f32>(arg_p1, 0x4, fval_22);
            f32 fval_23 = detail::readField<f32>(detail::globalPtr(res_20), 0x2c);
            detail::writeField<f32>(arg_p1, 0x8, fval_23);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_11);
            u32 res_25 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
            f32 fval_26 = detail::readField<f32>(detail::globalPtr(res_25), 0xc);
            detail::writeField<f32>(arg_p1, 0x0, fval_26);
            f32 fval_27 = detail::readField<f32>(detail::globalPtr(res_25), 0x1c);
            detail::writeField<f32>(arg_p1, 0x4, fval_27);
            f32 fval_28 = detail::readField<f32>(detail::globalPtr(res_25), 0x2c);
            detail::writeField<f32>(arg_p1, 0x8, fval_28);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        }
    }
}
BOTW_EXPORT(0x02429234, &action_helper_02429234);

u32 action_helper_02bc6910(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0378da88u, (res_1 + 0x768u));
        if (res_2 != 0x0u) {
            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
            u32 val_3 = detail::readField<u32>(detail::globalPtr((res_1 + 0x550u)), 0x21c);
            u32 mval_20 = 0u;
            if (val_3 == 0xffffffffu) {
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                u32 res_5 = botw::abi::call<u32>(0x030e2cb4u,
                                                 detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                mval_20 = res_5;
            } else {
                u32 val_6 = detail::readField<u32>(detail::globalPtr((res_1 + 0x550u)), 0x218);
                u32 res_7 = botw::abi::call<u32>(0x0378d87cu, val_6);
                (void)detail::readField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x220);
                u32 val_9 = detail::readField<u32>(detail::globalPtr((res_1 + 0x550u)), 0x218);
                u32 val_10 = detail::readField<u32>(detail::globalPtr((res_1 + 0x550u)), 0x21c);
                u32 res_11 = botw::abi::call<u32>(0x0378d8dcu, val_9, val_10);
                if (!(res_11 == 0x0u)) {
                    u32 gval_12 = detail::readGlobal<u32>(0x10485cd8u);
                    if (!(gval_12 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101b8a74u);
                    }
                    u32 res_13 =
                        detail::vcallAt<u32>(detail::globalPtr(res_11), 0xe8, 0xc, 0x10485cdcu);
                    u32 mval_14 = 0u;
                    if (res_13 != 0x0u) {
                        mval_14 = res_11;
                    } else {
                        mval_14 = 0x0u;
                    }
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          mval_14);
                }
                u32 mval_19 = 0u;
                if (res_7 == 0x0u) {
                    u32 res_16 = botw::abi::call<u32>(
                        0x030e2cb4u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    mval_19 = res_16;
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_7);
                    u32 res_18 = botw::abi::call<u32>(
                        0x030e2cb4u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    mval_19 = res_18;
                }
                mval_20 = mval_19;
            }
            return mval_20;
        } else {
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x02bc6910, &action_helper_02bc6910);

void action_helper_02bcc8c4(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    f32 fres_1 = botw::abi::call<f32>(0x02e5527cu, arg_p0, 0.0f);
    detail::writeField<f32>(arg_p1, 0x0, fres_1);
    u32 val_2 = detail::readField<u32>(arg_p0, 0xf4);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (static_cast<u32>(flag_3) == 0x0u) {
        botw::abi::call<void>(0x02bcbbe8u, arg_p0, arg_p1);
        return;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
        if (res_4 == 0x0u) {
            botw::abi::call<void>(0x02bcbbe8u, arg_p0, arg_p1);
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
                botw::abi::call<void>(0x02bcbbe8u, arg_p0, arg_p1);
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
                u32 res_18 =
                    botw::abi::call<u32>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x20),
                                         detail::addOffset(stack_buf.ptr(), 0x14));
                f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                detail::writeField<f32>(arg_p1, 0x0, fval_19);
                f32 fval_20 = detail::readField<f32>(arg_p0, 0xa0);
                f32 fval_21 = detail::readField<f32>(arg_p0, 0xa4);
                if (!(static_cast<f64>(fval_19) < static_cast<f64>(fval_20))) {
                    f32 fmv_22 = 0.0f;
                    if (!(static_cast<f64>(fval_19) > static_cast<f64>(fval_21))) {
                        fmv_22 = fval_19;
                    } else {
                        fmv_22 = fval_21;
                    }
                    f32 fres_23 = botw::abi::call<f32>(0x02e5527cu, res_18, fmv_22);
                    detail::writeField<f32>(arg_p1, 0x0, fres_23);
                    return;
                } else {
                    f32 fres_24 = botw::abi::call<f32>(0x02e5527cu, res_18, fval_20);
                    detail::writeField<f32>(arg_p1, 0x0, fres_24);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bcc8c4, &action_helper_02bcc8c4);

void action_helper_021217d0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x02121708u, arg_p0);
    if (res_3 == 0x0u) {
        botw::abi::call<void>(0x03713120u, val_2, 0x42u, 0x17u);
        botw::abi::call<void>(0x037946f0u, arg_p0, 0x10027238u, 0x0u, 0x0u, 0x0u, -1.0f);
        return;
    } else {
        botw::abi::call<void>(0x03713120u, val_2, 0x42u, 0x17u);
        botw::abi::call<void>(0x037946f0u, arg_p0, 0x10027238u, 0x0u, 0x0u, 0x0u, -1.0f);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x02d3d268u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3715ea8u);
        botw::abi::call<void>(0x0370e720u, val_2, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x14));
        return;
    }
}
BOTW_EXPORT(0x021217d0, &action_helper_021217d0);

void action_helper_02122710(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x02122648u, arg_p0);
    if (res_3 == 0x0u) {
        botw::abi::call<void>(0x03713120u, val_2, 0x42u, 0x17u);
        botw::abi::call<void>(0x037946f0u, arg_p0, 0x100275a8u, 0x0u, 0x0u, 0x0u, -1.0f);
        return;
    } else {
        botw::abi::call<void>(0x03713120u, val_2, 0x42u, 0x17u);
        botw::abi::call<void>(0x037946f0u, arg_p0, 0x100275a8u, 0x0u, 0x0u, 0x0u, -1.0f);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x02d3d268u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3715ea8u);
        botw::abi::call<void>(0x0370e720u, val_2, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x14));
        return;
    }
}
BOTW_EXPORT(0x02122710, &action_helper_02122710);

void action_helper_0206bd80(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x24);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x18);
    u32 mval_8 = 0u;
    f32 fmv_9 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(fval_2 / fval_1)) < static_cast<f64>(0.0f))) {
        f32 fmv_3 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(fval_2 / fval_1)) > static_cast<f64>(1.0f))) {
            fmv_3 = static_cast<f32>(fval_2 / fval_1);
        } else {
            fmv_3 = 1.0f;
        }
        u32 gval_4 = detail::readGlobal<u32>(0x10486d90u);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_4 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486d90u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x1000b31cu);
        }
        mval_8 = val_5;
        fmv_9 = fmv_3;
    } else {
        u32 gval_6 = detail::readGlobal<u32>(0x10486d90u);
        u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_6 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486d90u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x1000b31cu);
        }
        mval_8 = val_7;
        fmv_9 = 0.0f;
    }
    if (mval_8 == 0x0u) {
        return;
    } else {
        u32 res_10 = detail::vcallAt<u32>(detail::globalPtr(mval_8), 0xe8, 0xc, 0x10486d94u);
        if (res_10 == 0x0u) {
            return;
        } else {
            if (mval_8 == 0x0u) {
                return;
            } else {
                u32 val_11 = detail::readField<u32>(arg_p0, 0x10);
                u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x0);
                if (val_12 == 0x0u) {
                    botw::abi::call<void>(0x0209c974u, mval_8, fmv_9);
                    return;
                } else {
                    botw::abi::call<void>(0x0209c974u, mval_8, static_cast<f32>(1.0f - fmv_9));
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0206bd80, &action_helper_0206bd80);

void action_helper_020ef3b4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0294e940u, val_1);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(res_2), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x204);
    u8 flag_8 = detail::readField<u8>(arg_p0, 0x94);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_7);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_5), 0x214);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_9);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_5), 0x224);
    detail::writeField<u32>(
        stack_buf.ptr(), 0x34,
        (static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_8)))) ^
         0x80000000u));
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_11);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    u32 val_16 = detail::readField<u32>(arg_p0, 0x44);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_10 - fval_11));
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x43300000u);
    f64 dval_17 = detail::readField<f64>(stack_buf.ptr(), 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_12 - fval_14));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_13 - fval_15));
    u32 val_18 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_18);
    u32 val_19 = detail::readField<u32>(detail::globalPtr(val_16), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_19);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    u32 val_22 = detail::readField<u32>(detail::globalPtr(val_16), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_22);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x20,
        static_cast<f32>(fval_20 * static_cast<f32>((dval_17 - 4503601774854144.0))));
    detail::writeField<f32>(
        stack_buf.ptr(), 0x24,
        static_cast<f32>(fval_21 * static_cast<f32>((dval_17 - 4503601774854144.0))));
    u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_24);
    detail::writeField<f32>(
        stack_buf.ptr(), 0x28,
        static_cast<f32>(fval_23 * static_cast<f32>((dval_17 - 4503601774854144.0))));
    u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_25);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_26);
    botw::abi::call<void>(0x020225b4u, detail::addOffset(stack_buf.ptr(), 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x44));
    botw::abi::call<void>(0x03c6fe08u, detail::addOffset(stack_buf.ptr(), 0x50),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_28 + fval_14));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_29 + fval_15));
    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(arg_p0, 0x88, fval_32);
    detail::writeField<f32>(arg_p0, 0x8c, fval_33);
    detail::writeField<f32>(arg_p0, 0x90, static_cast<f32>(fval_31 + fval_30));
}
BOTW_EXPORT(0x020ef3b4, &action_helper_020ef3b4);

void action_helper_0225ae6c(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486b78u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486b78u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486b7cu), 0x0, 0x100642c0u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10486b7cu);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0xee4);
                u32 mval_8 = 0u;
                if (val_4 == 0x0u) {
                    u32 gval_5 = detail::readGlobal<u32>(0x10486b34u);
                    if (!(gval_5 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10486b34u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10486b38u), 0x0, 0x100642b0u);
                    }
                    mval_8 = 0x0u;
                } else {
                    u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x4, 0x3c);
                    u32 gval_7 = detail::readGlobal<u32>(0x10486b34u);
                    if (!(gval_7 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10486b34u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10486b38u), 0x0, 0x100642b0u);
                    }
                    mval_8 = res_6;
                }
                if (!(mval_8 == 0x0u)) {
                    u32 res_9 =
                        detail::vcallAt<u32>(detail::globalPtr(mval_8), 0x0, 0x14, 0x10486b38u);
                    if (!(res_9 == 0x0u)) {
                        if (!(mval_8 == 0x0u)) {
                            u8 flag_10 = detail::readField<u8>(detail::globalPtr(mval_8), 0x24);
                            u8 flag_11 = detail::readField<u8>(detail::globalPtr(mval_8), 0x70);
                            detail::writeField<u8>(
                                detail::globalPtr(mval_8), 0x24,
                                static_cast<u8>((static_cast<u32>(flag_10) & 0xfcu)));
                            detail::writeField<u8>(
                                detail::globalPtr(mval_8), 0x70,
                                static_cast<u8>((static_cast<u32>(flag_11) & 0xfcu)));
                        }
                    }
                }
            }
        }
    }
    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_13 = botw::abi::call<u32>(0x037a4ed8u, val_12);
    if (!(res_13 == 0x0u)) {
        u32 val_14 = detail::readField<u32>(detail::globalPtr(res_13), 0xa8);
        detail::writeField<u32>(detail::globalPtr(res_13), 0xa8, (val_14 & 0xffffffbfu));
    }
}
BOTW_EXPORT(0x0225ae6c, &action_helper_0225ae6c);

void action_helper_022e6c54(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x38), val_1);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_5)));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_7);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_9)));
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_12);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_11);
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
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_22);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_23);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_25);
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(arg_p1, 0x0, fval_26);
    detail::writeField<f32>(arg_p1, 0x4, fval_24);
    detail::writeField<f32>(arg_p1, 0x8, fval_27);
}
BOTW_EXPORT(0x022e6c54, &action_helper_022e6c54);

void action_helper_023b7358(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x023b720cu, arg_p0, fval_2);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    botw::abi::call<void>(0x023b7308u, arg_p0, fval_4);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x1c);
    (void)detail::readField<f32>(detail::globalPtr(val_5), 0x0);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_8 = detail::readField<u32>(arg_p0, 0x20);
    (void)detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    (void)detail::readField<u32>(arg_p0, 0x24);
    botw::abi::call<void>(0x02956254u, detail::addOffset(stack_buf.ptr(), 0x8), val_7);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fmv_18 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))) >
          static_cast<f64>(0.0f))) {
        fmv_18 = static_cast<f32>(
            std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                     static_cast<f64>(static_cast<f32>(
                         std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                  static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))));
    } else {
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_16 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_17 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_12 * fval_12))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        0.5f))));
        fmv_18 = static_cast<f32>(
            static_cast<f32>(
                std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                      static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))) *
            static_cast<f32>(
                static_cast<f32>(-std::fma(
                    static_cast<f64>(static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                    static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                       static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                           static_cast<f64>(
                                               static_cast<f32>(fval_12 * fval_12))))))))))))),
                    static_cast<f64>(static_cast<f32>(
                        std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                     static_cast<f64>(static_cast<f32>(fval_12 * fval_12)))))))),
                    -static_cast<f64>(3.0f))) *
                static_cast<f32>(
                    static_cast<f32>((
                        1.0 /
                        std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_13), static_cast<f64>(fval_13),
                                static_cast<f64>(static_cast<f32>(fval_12 * fval_12))))))))))) *
                    0.5f)));
    }
    detail::writeField<f32>(arg_p0, 0x28, fmv_18);
    detail::writeField<f32>(arg_p0, 0x2c, fmv_18);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x28));
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(arg_p0, 0x84, fval_20);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    u32 val_23 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(arg_p0, 0x7c, fval_22);
    detail::writeField<f32>(arg_p0, 0x80, fval_21);
    u32 res_24 = botw::abi::call<u32>(0x037966a8u, val_23);
    if (!(res_24 == 0x0u)) {
        f32 fval_25 = detail::readField<f32>(arg_p0, 0x28);
        botw::abi::call<void>(0x03448b44u, res_24, static_cast<f32>(fval_25 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_24, detail::addOffset(arg_p0, 0x7c));
        botw::abi::call<void>(0x0344a3e8u, res_24, 0x1u);
    }
    detail::writeField<u8>(arg_p0, 0x9c, static_cast<u8>(0x1u));
}
BOTW_EXPORT(0x023b7358, &action_helper_023b7358);

void action_helper_02baff00(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe0);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    if (val_1 == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3000001u);
        botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x030e9a28u, arg_p0);
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    } else {
        u32 val_5 = detail::readField<u32>(arg_p0, 0xdc);
        u32 res_6 = botw::abi::call<u32>(0x0378d87cu, val_5);
        (void)detail::readField<u8>(arg_p0, 0xe4);
        u32 val_8 = detail::readField<u32>(arg_p0, 0xdc);
        u32 val_9 = detail::readField<u32>(arg_p0, 0xe0);
        u32 res_10 = botw::abi::call<u32>(0x0378d8dcu, val_8, val_9);
        if (!(res_10 == 0x0u)) {
            u32 gval_11 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_11 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101b6590u);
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
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3000001u);
            botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x030e9a28u, arg_p0);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_6);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x3000001u);
            botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x030e9a28u, arg_p0);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        }
    }
}
BOTW_EXPORT(0x02baff00, &action_helper_02baff00);

void action_helper_02182aac(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(arg_p0, 0x18));
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        if (val_2 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            u32 res_4 = botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(res_4 == 0x0u)) {
                u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
                botw::abi::call<void>(0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      (val_5 + 0x1f8u), 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0xffffffffu);
            }
        } else {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x18);
            u32 res_8 = botw::abi::call<u32>(0x0378d87cu, val_7);
            (void)detail::readField<u8>(arg_p0, 0x20);
            u32 val_10 = detail::readField<u32>(arg_p0, 0x18);
            u32 val_11 = detail::readField<u32>(arg_p0, 0x1c);
            u32 res_12 = botw::abi::call<u32>(0x0378d8dcu, val_10, val_11);
            if (!(res_12 == 0x0u)) {
                u32 gval_13 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_13 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10038690u);
                }
                u32 res_14 =
                    detail::vcallAt<u32>(detail::globalPtr(res_12), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_15 = 0u;
                if (res_14 != 0x0u) {
                    mval_15 = res_12;
                } else {
                    mval_15 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_15);
            }
            if (res_8 == 0x0u) {
                u32 res_17 =
                    botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(res_17 == 0x0u)) {
                    u32 val_18 = detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          (val_18 + 0x1f8u), 0x0u, 0x0u, 0x0u, 0x0u, 0x0u,
                                          0xffffffffu);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_8);
                u32 res_21 =
                    botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(res_21 == 0x0u)) {
                    u32 val_22 = detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x030e0e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          (val_22 + 0x1f8u), 0x0u, 0x0u, 0x0u, 0x0u, 0x0u,
                                          0xffffffffu);
                }
            }
        }
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    }
}
BOTW_EXPORT(0x02182aac, &action_helper_02182aac);

void action_helper_02102104(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        if (val_2 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            botw::abi::call<void>(0x0338b48cu, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        } else {
            u32 val_6 = detail::readField<u32>(arg_p0, 0x10);
            u32 res_7 = botw::abi::call<u32>(0x0378d87cu, val_6);
            (void)detail::readField<u8>(arg_p0, 0x18);
            u32 val_9 = detail::readField<u32>(arg_p0, 0x10);
            u32 val_10 = detail::readField<u32>(arg_p0, 0x14);
            u32 res_11 = botw::abi::call<u32>(0x0378d8dcu, val_9, val_10);
            if (!(res_11 == 0x0u)) {
                u32 gval_12 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_12 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x100213f4u);
                }
                u32 res_13 =
                    detail::vcallAt<u32>(detail::globalPtr(res_11), 0xe8, 0xc, 0x10485cdcu);
                u32 mval_14 = 0u;
                if (res_13 != 0x0u) {
                    mval_14 = res_11;
                } else {
                    mval_14 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_14);
            }
            if (res_7 == 0x0u) {
                botw::abi::call<void>(0x0338b48cu, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            } else {
                botw::abi::call<void>(0x030bb69cu, res_7);
                botw::abi::call<void>(0x0338b48cu, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            }
        }
    }
    botw::abi::call<void>(0x02101dd4u, arg_p0, 0x0u);
    botw::abi::call<void>(0x0378da14u, detail::addOffset(arg_p0, 0x6c));
    botw::abi::call<void>(0x02101f7cu, arg_p0);
}
BOTW_EXPORT(0x02102104, &action_helper_02102104);

void action_helper_02126a5c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 res_2 = botw::abi::call<u32>(0x0378de50u, val_1, 0x0u, 0x0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    u32 mval_4 = 0u;
    if (gval_3 != 0x0u) {
        mval_4 = gval_3;
    } else {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x10027a0cu);
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        mval_4 = 0x1u;
    }
    u32 mval_9 = 0u;
    if (res_2 == 0x0u) {
        if (!(mval_4 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x10027a0cu);
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        }
        mval_9 = 0x0u;
    } else {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
        u32 gval_6 = detail::readGlobal<u32>(0x10485cd8u);
        u32 mval_7 = 0u;
        if (res_5 == 0x0u) {
            if (!(gval_6 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x10027a0cu);
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            }
            mval_7 = 0x0u;
        } else {
            if (!(gval_6 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x5cdc, 0x10027a0cu);
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            }
            mval_7 = res_2;
        }
        mval_9 = mval_7;
    }
    if (!(mval_9 == 0x0u)) {
        u32 res_10 = detail::vcallAt<u32>(detail::globalPtr(mval_9), 0xe8, 0xc, 0x10485cdcu);
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x0378dce8u, detail::addOffset(arg_p0, 0x18), mval_9);
            detail::vcallWithThis<void>(arg_p0, 0x2c, 0x54, detail::addOffset(arg_p0, 0x18),
                                        detail::addOffset(arg_p0, 0x18));
            u32 val_13 = detail::readField<u32>(arg_p0, 0x10);
            u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
            u32 res_15 = botw::abi::call<u32>(0x02126a34u, arg_p0, val_14);
            detail::writeField<u32>(arg_p0, 0x30, res_15);
            detail::writeField<u16>(arg_p0, 0x34, static_cast<u16>(0xffffffffu));
            detail::writeField<u16>(arg_p0, 0x36, static_cast<u16>(0xffffffffu));
            botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, detail::addOffset(arg_p0, 0x54));
            u32 val_17 = detail::readField<u32>(arg_p0, 0x0);
            detail::writeField<u8>(arg_p0, 0x24, static_cast<u8>(0x1u));
            detail::writeField<u32>(arg_p0, 0x84, 0x0u);
            botw::abi::call<void>(0x03798804u, val_17, detail::addOffset(arg_p0, 0x18));
        }
    }
}
BOTW_EXPORT(0x02126a5c, &action_helper_02126a5c);

f32 action_helper_021d5518(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02b62bc8u, val_1);
    if (res_2 != 0x0u) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x44);
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x3c);
        u32 res_5 = botw::abi::call<u32>(0x02b726b4u, res_3);
        f32 fmv_28 = 0.0f;
        if (res_4 < 0x1u) {
            f32 fmv_12 = 0.0f;
            if ((res_5 & 0xffu) == 0x0u) {
                u32 val_6 = detail::readField<u32>(arg_p0, 0x50);
                f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
                f32 fres_8 = botw::abi::call<f32>(0x02ae7a74u, res_2);
                fmv_12 = static_cast<f32>(fval_7 * fres_8);
            } else {
                u32 val_9 = detail::readField<u32>(arg_p0, 0x54);
                f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
                f32 fres_11 = botw::abi::call<f32>(0x02ae7a74u, res_2);
                fmv_12 = static_cast<f32>(fval_10 * fres_11);
            }
            fmv_28 = fmv_12;
        } else {
            f32 fmv_27 = 0.0f;
            if (res_4 > 0x2u) {
                f32 fmv_19 = 0.0f;
                if ((res_5 & 0xffu) == 0x0u) {
                    u32 val_13 = detail::readField<u32>(arg_p0, 0x50);
                    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
                    f32 fres_15 = botw::abi::call<f32>(0x02ae7a74u, res_2);
                    fmv_19 = static_cast<f32>(fval_14 * fres_15);
                } else {
                    u32 val_16 = detail::readField<u32>(arg_p0, 0x54);
                    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
                    f32 fres_18 = botw::abi::call<f32>(0x02ae7a74u, res_2);
                    fmv_19 = static_cast<f32>(fval_17 * fres_18);
                }
                fmv_27 = fmv_19;
            } else {
                f32 fmv_26 = 0.0f;
                if ((res_5 & 0xffu) == 0x0u) {
                    u32 val_20 = detail::readField<u32>(arg_p0, 0x60);
                    f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_20), 0x0);
                    f32 fres_22 = botw::abi::call<f32>(0x02ae7a74u, res_2);
                    fmv_26 = static_cast<f32>(fval_21 * fres_22);
                } else {
                    u32 val_23 = detail::readField<u32>(arg_p0, 0x64);
                    f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
                    f32 fres_25 = botw::abi::call<f32>(0x02ae7a74u, res_2);
                    fmv_26 = static_cast<f32>(fval_24 * fres_25);
                }
                fmv_27 = fmv_26;
            }
            fmv_28 = fmv_27;
        }
        return fmv_28;
    } else {
        u32 val_29 = detail::readField<u32>(arg_p0, 0x50);
        f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_29), 0x0);
        return fval_30;
    }
}
BOTW_EXPORT(0x021d5518, &action_helper_021d5518);

u32 action_helper_02254b00(void* arg_p0, u32 arg_u1) {
    u32 mval_22 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x14, 0xffffffffu);
        detail::writeField<f32>(arg_p0, 0x10, 0.0f);
        detail::writeField<u32>(arg_p0, 0xc, 0x10062dccu);
        if (detail::addOffset(arg_p0, 0x18) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x4, 0x10263910u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x0, 0x10263a00u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
            }
        }
        detail::writeField<f32>(arg_p0, 0x24, 0.0f);
        detail::writeField<u32>(arg_p0, 0x20, 0x0u);
        if (!(detail::addOffset(arg_p0, 0x28) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        if (detail::addOffset(arg_p0, 0x4c) != nullptr) {
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x4c), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x4c), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x4c), 0x8, 0.0f);
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_4 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_4), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_4), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_4), 0x8, 0.0f);
            }
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x58));
        detail::writeField<u8>(arg_p0, 0x64, static_cast<u8>(0x0u));
        u32 gval_6 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(arg_p0, 0x68, gval_6);
        u32 gval_7 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(arg_p0, 0x6c, gval_7);
        u32 gval_8 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(arg_p0, 0x70, gval_8);
        botw::abi::call<void>(0x0312496cu, detail::addOffset(arg_p0, 0x74));
        if (detail::addOffset(arg_p0, 0xe8) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xe8), 0x0, 0x0u);
        } else {
            u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x4u);
            if (!(res_10 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x0u);
            }
        }
        detail::writeField<u32>(arg_p0, 0xec, 0x0u);
        mval_22 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xf0u);
        if (!(res_11 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_11, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x14, 0xffffffffu);
            detail::writeField<f32>(detail::globalPtr(res_11), 0x10, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x10062dccu);
            if ((res_11 + 0x18u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x18u)), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr((res_11 + 0x18u)), 0x0, 0x10263a00u);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_11), 0x24, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x20, 0x0u);
            if (!((res_11 + 0x28u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            if ((res_11 + 0x4cu) != 0x0u) {
                detail::writeField<f32>(detail::globalPtr((res_11 + 0x4cu)), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_11 + 0x4cu)), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr((res_11 + 0x4cu)), 0x8, 0.0f);
            } else {
                u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_15 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_15), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_15), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_15), 0x8, 0.0f);
                }
            }
            botw::abi::call<void>(0x03793f2cu, (res_11 + 0x58u));
            detail::writeField<u8>(detail::globalPtr(res_11), 0x64, static_cast<u8>(0x0u));
            u32 gval_17 = detail::readGlobal<u32>(0x10549dd0u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x68, gval_17);
            u32 gval_18 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x6c, gval_18);
            u32 gval_19 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(detail::globalPtr(res_11), 0x70, gval_19);
            botw::abi::call<void>(0x0312496cu, (res_11 + 0x74u));
            if ((res_11 + 0xe8u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_11 + 0xe8u)), 0x0, 0x0u);
            } else {
                u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                if (!(res_21 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_21), 0x0, 0x0u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_11), 0xec, 0x0u);
        }
        mval_22 = res_11;
    }
    return mval_22;
}
BOTW_EXPORT(0x02254b00, &action_helper_02254b00);

u32 action_helper_0229ac98(void* arg_p0, u32 arg_u1) {
    u32 mval_28 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02297c08u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1006ef24u);
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(arg_p0, 0x2c, 0x0u);
        if (detail::addOffset(arg_p0, 0x30) != nullptr) {
            if (detail::addOffset(arg_p0, 0x30) != nullptr) {
                if (detail::addOffset(arg_p0, 0x30) != nullptr) {
                    detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0xc, 0x1006eea4u);
                    detail::writeField<u8>(detail::addOffset(arg_p0, 0x30), 0x8,
                                           static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0x4, 0x380000bu);
                    detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0x0, (val_2 + 0x3d4u));
                } else {
                    u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!(res_3 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x1006eea4u);
                        detail::writeField<u8>(detail::globalPtr(res_3), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x380000bu);
                        detail::writeField<u32>(detail::globalPtr(res_3), 0x0, (val_2 + 0x3d4u));
                    }
                }
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0xc, 0x1006eebcu);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_4 == 0x0u)) {
                    if (res_4 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x1006eea4u);
                        detail::writeField<u8>(detail::globalPtr(res_4), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x380000bu);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, (val_2 + 0x3d4u));
                    } else {
                        u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!(res_5 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x1006eea4u);
                            detail::writeField<u8>(detail::globalPtr(res_5), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_5), 0x0,
                                                    (val_2 + 0x3d4u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x1006eebcu);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x30), 0xc, 0x1006eed4u);
        } else {
            u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!(res_6 == 0x0u)) {
                if (res_6 != 0x0u) {
                    if (res_6 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x1006eea4u);
                        detail::writeField<u8>(detail::globalPtr(res_6), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x380000bu);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, (val_2 + 0x3d4u));
                    } else {
                        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!(res_7 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x1006eea4u);
                            detail::writeField<u8>(detail::globalPtr(res_7), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_7), 0x0,
                                                    (val_2 + 0x3d4u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x1006eebcu);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!(res_8 == 0x0u)) {
                        if (res_8 != 0x0u) {
                            detail::writeField<u32>(detail::globalPtr(res_8), 0xc, 0x1006eea4u);
                            detail::writeField<u8>(detail::globalPtr(res_8), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_8), 0x0,
                                                    (val_2 + 0x3d4u));
                        } else {
                            u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!(res_9 == 0x0u)) {
                                detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x1006eea4u);
                                detail::writeField<u8>(detail::globalPtr(res_9), 0x8,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_9), 0x0,
                                                        (val_2 + 0x3d4u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_8), 0xc, 0x1006eebcu);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_6), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x1006eed4u);
            }
        }
        u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
        if (detail::addOffset(arg_p0, 0x44) != nullptr) {
            if (detail::addOffset(arg_p0, 0x44) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x44), 0xc, 0x1006eea4u);
                detail::writeField<u8>(detail::addOffset(arg_p0, 0x44), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x44), 0x4, 0x380000cu);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x44), 0x0, (val_10 + 0x3d4u));
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x1006eea4u);
                    detail::writeField<u8>(detail::globalPtr(res_11), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x380000cu);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x0, (val_10 + 0x3d4u));
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x44), 0xc, 0x1006eefcu);
        } else {
            u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!(res_12 == 0x0u)) {
                if (res_12 != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x1006eea4u);
                    detail::writeField<u8>(detail::globalPtr(res_12), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x4, 0x380000cu);
                    detail::writeField<u32>(detail::globalPtr(res_12), 0x0, (val_10 + 0x3d4u));
                } else {
                    u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!(res_13 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_13), 0xc, 0x1006eea4u);
                        detail::writeField<u8>(detail::globalPtr(res_13), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x380000cu);
                        detail::writeField<u32>(detail::globalPtr(res_13), 0x0, (val_10 + 0x3d4u));
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_12), 0xc, 0x1006eefcu);
            }
        }
        mval_28 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0x54u);
        if (!(res_14 == 0x0u)) {
            botw::abi::call<void>(0x02297c08u, res_14, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_14), 0xc, 0x1006ef24u);
            u32 val_16 = detail::readField<u32>(detail::globalPtr(res_14), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_14), 0x2c, 0x0u);
            if ((res_14 + 0x30u) != 0x0u) {
                if ((res_14 + 0x30u) != 0x0u) {
                    if ((res_14 + 0x30u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0xc,
                                                0x1006eea4u);
                        detail::writeField<u8>(detail::globalPtr((res_14 + 0x30u)), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0x4,
                                                0x380000bu);
                        detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0x0,
                                                (val_16 + 0x3d4u));
                    } else {
                        u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!(res_17 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_17), 0xc, 0x1006eea4u);
                            detail::writeField<u8>(detail::globalPtr(res_17), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_17), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_17), 0x0,
                                                    (val_16 + 0x3d4u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0xc, 0x1006eebcu);
                } else {
                    u32 res_18 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!(res_18 == 0x0u)) {
                        if (res_18 != 0x0u) {
                            detail::writeField<u32>(detail::globalPtr(res_18), 0xc, 0x1006eea4u);
                            detail::writeField<u8>(detail::globalPtr(res_18), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_18), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_18), 0x0,
                                                    (val_16 + 0x3d4u));
                        } else {
                            u32 res_19 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!(res_19 == 0x0u)) {
                                detail::writeField<u32>(detail::globalPtr(res_19), 0xc,
                                                        0x1006eea4u);
                                detail::writeField<u8>(detail::globalPtr(res_19), 0x8,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(detail::globalPtr(res_19), 0x4, 0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_19), 0x0,
                                                        (val_16 + 0x3d4u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_18), 0xc, 0x1006eebcu);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_14 + 0x30u)), 0xc, 0x1006eed4u);
            } else {
                u32 res_20 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!(res_20 == 0x0u)) {
                    if (res_20 != 0x0u) {
                        if (res_20 != 0x0u) {
                            detail::writeField<u32>(detail::globalPtr(res_20), 0xc, 0x1006eea4u);
                            detail::writeField<u8>(detail::globalPtr(res_20), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_20), 0x4, 0x380000bu);
                            detail::writeField<u32>(detail::globalPtr(res_20), 0x0,
                                                    (val_16 + 0x3d4u));
                        } else {
                            u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                            if (!(res_21 == 0x0u)) {
                                detail::writeField<u32>(detail::globalPtr(res_21), 0xc,
                                                        0x1006eea4u);
                                detail::writeField<u8>(detail::globalPtr(res_21), 0x8,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(detail::globalPtr(res_21), 0x4, 0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_21), 0x0,
                                                        (val_16 + 0x3d4u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_20), 0xc, 0x1006eebcu);
                    } else {
                        u32 res_22 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!(res_22 == 0x0u)) {
                            if (res_22 != 0x0u) {
                                detail::writeField<u32>(detail::globalPtr(res_22), 0xc,
                                                        0x1006eea4u);
                                detail::writeField<u8>(detail::globalPtr(res_22), 0x8,
                                                       static_cast<u8>(0x0u));
                                detail::writeField<u32>(detail::globalPtr(res_22), 0x4, 0x380000bu);
                                detail::writeField<u32>(detail::globalPtr(res_22), 0x0,
                                                        (val_16 + 0x3d4u));
                            } else {
                                u32 res_23 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                                if (!(res_23 == 0x0u)) {
                                    detail::writeField<u32>(detail::globalPtr(res_23), 0xc,
                                                            0x1006eea4u);
                                    detail::writeField<u8>(detail::globalPtr(res_23), 0x8,
                                                           static_cast<u8>(0x0u));
                                    detail::writeField<u32>(detail::globalPtr(res_23), 0x4,
                                                            0x380000bu);
                                    detail::writeField<u32>(detail::globalPtr(res_23), 0x0,
                                                            (val_16 + 0x3d4u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_22), 0xc, 0x1006eebcu);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_20), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_20), 0xc, 0x1006eed4u);
                }
            }
            u32 val_24 = detail::readField<u32>(detail::globalPtr(res_14), 0x0);
            if ((res_14 + 0x44u) != 0x0u) {
                if ((res_14 + 0x44u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_14 + 0x44u)), 0xc, 0x1006eea4u);
                    detail::writeField<u8>(detail::globalPtr((res_14 + 0x44u)), 0x8,
                                           static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr((res_14 + 0x44u)), 0x4, 0x380000cu);
                    detail::writeField<u32>(detail::globalPtr((res_14 + 0x44u)), 0x0,
                                            (val_24 + 0x3d4u));
                } else {
                    u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!(res_25 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_25), 0xc, 0x1006eea4u);
                        detail::writeField<u8>(detail::globalPtr(res_25), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_25), 0x4, 0x380000cu);
                        detail::writeField<u32>(detail::globalPtr(res_25), 0x0, (val_24 + 0x3d4u));
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_14 + 0x44u)), 0xc, 0x1006eefcu);
            } else {
                u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_26 == 0x0u)) {
                    if (res_26 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_26), 0xc, 0x1006eea4u);
                        detail::writeField<u8>(detail::globalPtr(res_26), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_26), 0x4, 0x380000cu);
                        detail::writeField<u32>(detail::globalPtr(res_26), 0x0, (val_24 + 0x3d4u));
                    } else {
                        u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!(res_27 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_27), 0xc, 0x1006eea4u);
                            detail::writeField<u8>(detail::globalPtr(res_27), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x380000cu);
                            detail::writeField<u32>(detail::globalPtr(res_27), 0x0,
                                                    (val_24 + 0x3d4u));
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_26), 0xc, 0x1006eefcu);
                }
            }
        }
        mval_28 = res_14;
    }
    return mval_28;
}
BOTW_EXPORT(0x0229ac98, &action_helper_0229ac98);

void action_helper_0236668c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x10);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3715f50u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        f32 fres_7 = botw::abi::call<f32>(0x03712cfcu, val_2, val_5, val_6,
                                          detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_8), 0x214);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_8), 0x224);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_12);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_14);
        f32 fres_15 = botw::abi::call<f32>(0x03c6fd44u, detail::addOffset(arg_p0, 0x20),
                                           detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
        u32 val_16 = detail::readField<u32>(arg_p0, 0x10);
        if (!(static_cast<f64>(static_cast<f32>(fres_7 - fres_15)) < static_cast<f64>(0.0f))) {
            if (!(static_cast<f64>(static_cast<f32>(fres_7 - fres_15)) >
                  static_cast<f64>(fres_7))) {
            } else {
            }
            u32 val_18 = detail::readField<u32>(arg_p0, 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x3716258u);
            u32 val_19 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
            u32 val_20 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
            botw::abi::call<void>(0x0370e720u, val_2, val_19, val_20,
                                  detail::addOffset(stack_buf.ptr(), 0x1c));
        } else {
            u32 val_21 = detail::readField<u32>(arg_p0, 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffu);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x3716258u);
            u32 val_22 = detail::readField<u32>(detail::globalPtr(val_16), 0x0);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(val_21), 0x0);
            botw::abi::call<void>(0x0370e720u, val_2, val_22, val_23,
                                  detail::addOffset(stack_buf.ptr(), 0x1c));
        }
    }
}
BOTW_EXPORT(0x0236668c, &action_helper_0236668c);

void action_helper_02bda998(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10463f38u);
    u32 res_2 = botw::abi::call<u32>(0x0378de50u, (gval_1 + 0x40u), 0x0u, 0x0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x101bad70u);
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
        detail::writeField<u32>(detail::globalPtr(0x10486d94u), 0x0, 0x101badb0u);
    }
    if (!(mval_7 == 0x0u)) {
        u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(mval_7), 0xe8, 0xc, 0x10486d94u);
        if (!(res_9 == 0x0u)) {
            if (!(mval_7 == 0x0u)) {
                u32 res_10 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
                if (!(res_10 == 0x0u)) {
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(mval_7), 0xf4);
                    botw::abi::call<void>(0x03488a84u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          val_11);
                    botw::abi::call<void>(0x03c6fe5cu, detail::addOffset(stack_buf.ptr(), 0x8),
                                          detail::addOffset(arg_p0, 0x178));
                    detail::writeField<f32>(arg_p0, 0x218, 0.0f);
                    botw::abi::call<void>(0x03c6fe5cu, (res_10 + 0x9b8u),
                                          detail::addOffset(arg_p0, 0x1a8));
                    botw::abi::call<void>(0x03c6fe5cu, (res_10 + 0x9b8u),
                                          detail::addOffset(arg_p0, 0x1d8));
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bda998, &action_helper_02bda998);

void action_helper_0325fbec(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486328u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486328u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x1048632cu), 0x0, 0x102996a0u);
    }
    u32 mval_13 = 0u;
    u32 mval_14 = 0u;
    if (val_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        mval_13 = val_3;
        mval_14 = 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x1048632cu);
        u32 mval_11 = 0u;
        u32 mval_12 = 0u;
        if (res_4 != 0x0u) {
            if (!(val_2 == 0x0u)) {
                u32 res_5 = botw::abi::call<u32>(0x03289108u, val_2);
                if (!(res_5 == 0x0u)) {
                    u32 val_6 = detail::readField<u32>(arg_p0, 0x10);
                    if (!(val_6 == 0x0u)) {
                        botw::abi::call<void>(0x0378dce8u, val_6, res_5);
                        detail::vcallAt<void>(detail::globalPtr(val_6), 0x14, 0x54, val_6);
                    }
                }
            }
            u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
            mval_11 = val_9;
            mval_12 = val_2;
        } else {
            u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
            mval_11 = val_10;
            mval_12 = 0x0u;
        }
        mval_13 = mval_11;
        mval_14 = mval_12;
    }
    detail::writeField<f32>(detail::globalPtr(mval_13), 0x274, 1.0f);
    detail::writeField<f32>(detail::globalPtr(mval_13), 0x278, 1.0f);
    detail::writeField<f32>(detail::globalPtr(mval_13), 0x27c, 1.0f);
    u32 val_15 = detail::readField<u32>(arg_p0, 0x14);
    if (!(val_15 == 0x0u)) {
        u8 flag_16 = detail::readField<u8>(detail::globalPtr(val_15), 0x0);
        if (!(static_cast<u32>(flag_16) != 0x0u)) {
            if (!(mval_14 == 0x0u)) {
                u32 res_17 = botw::abi::call<u32>(0x03289108u, mval_14);
                if (!(res_17 == 0x0u)) {
                    u32 val_18 = detail::readField<u32>(arg_p0, 0x14);
                    botw::abi::call<void>(0x0379888cu, res_17, val_18, 0x0u);
                    u32 val_20 = detail::readField<u32>(arg_p0, 0x14);
                    botw::abi::call<void>(0x0379888cu, res_17, (val_20 + 0x74u), 0x0u);
                }
            }
        }
    }
}
BOTW_EXPORT(0x0325fbec, &action_helper_0325fbec);

u32 action_helper_0222f4e8(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_u1 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x7c);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x4);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_6 - fval_8));
        detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_7 - fval_9));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_4), 0x8);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_10);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_12);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_11 - fval_5));
        u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_15);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(arg_p0, 0x20, fval_13);
        detail::writeField<f32>(arg_p0, 0x24, fval_16);
        detail::writeField<f32>(arg_p0, 0x1c, fval_14);
        f32 fmv_21 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                               static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_21 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                      static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))));
        } else {
            f32 fval_17 = detail::readField<f32>(arg_p0, 0x1c);
            f32 fval_18 = detail::readField<f32>(arg_p0, 0x20);
            f32 fval_19 = detail::readField<f32>(arg_p0, 0x24);
            detail::writeField<f32>(
                arg_p0, 0x1c,
                static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_13 * fval_13))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_13 * fval_13))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                arg_p0, 0x20,
                static_cast<f32>(
                    fval_18 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_13 * fval_13))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_13 * fval_13))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                arg_p0, 0x24,
                static_cast<f32>(
                    fval_19 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_13 * fval_13))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_13 * fval_13))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            0.5f))));
            fmv_21 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                 static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_13 * fval_13))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(fval_13 * fval_13)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(fval_13 * fval_13))))))))))) *
                        0.5f)));
        }
        u32 val_22 = detail::readField<u32>(arg_p0, 0x78);
        f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_22), 0x0);
        if (!(static_cast<f64>(fmv_21) > static_cast<f64>(fval_23))) {
            f32 fval_24 = detail::readField<f32>(detail::globalPtr(arg_u1), 0x34);
            detail::writeField<f32>(arg_p0, 0x1c, fval_24);
            f32 fval_25 = detail::readField<f32>(detail::globalPtr(arg_u1), 0x38);
            detail::writeField<f32>(arg_p0, 0x20, fval_25);
            f32 fval_26 = detail::readField<f32>(detail::globalPtr(arg_u1), 0x3c);
            detail::writeField<f32>(arg_p0, 0x24, fval_26);
        }
        f32 fres_27 = botw::abi::call<f32>(0x0344a2c0u, arg_u1);
        botw::abi::call<void>(0x0222abf0u, arg_p0, fres_27);
        return 0x1u;
    }
}
BOTW_EXPORT(0x0222f4e8, &action_helper_0222f4e8);

u32 action_helper_022950a0(void* arg_p0) {
    u32 mval_24 = 0u;
    if (arg_p0 != nullptr) {
        u32 gval_1 = detail::readGlobal<u32>(0x10485d38u);
        if (!(gval_1 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485d38u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6b1c, 0x7fc00000u);
        }
        f32 gfval_2 = detail::readGlobal<f32>(0x10486b1cu);
        if (arg_p0 != nullptr) {
            if (arg_p0 != nullptr) {
                detail::writeField<f32>(arg_p0, 0x4, gfval_2);
                detail::writeField<f32>(arg_p0, 0x0, gfval_2);
                detail::writeField<f32>(arg_p0, 0x8, gfval_2);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x4, gfval_2);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x0, gfval_2);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x8, gfval_2);
                }
            }
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_4 == 0x0u)) {
                if (res_4 != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr(res_4), 0x4, gfval_2);
                    detail::writeField<f32>(detail::globalPtr(res_4), 0x0, gfval_2);
                    detail::writeField<f32>(detail::globalPtr(res_4), 0x8, gfval_2);
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_5 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_5), 0x4, gfval_2);
                        detail::writeField<f32>(detail::globalPtr(res_5), 0x0, gfval_2);
                        detail::writeField<f32>(detail::globalPtr(res_5), 0x8, gfval_2);
                    }
                }
            }
        }
        detail::writeField<f32>(arg_p0, 0xc, -1.0f);
        u32 gval_6 = detail::readGlobal<u32>(0x10549dd0u);
        detail::writeField<u32>(arg_p0, 0x10, gval_6);
        u32 gval_7 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(arg_p0, 0x14, gval_7);
        u32 gval_8 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(arg_p0, 0x18, gval_8);
        u32 gval_9 = detail::readGlobal<u32>(0x10549ddcu);
        detail::writeField<u32>(arg_p0, 0x1c, gval_9);
        u32 gval_10 = detail::readGlobal<u32>(0x10549de0u);
        detail::writeField<u32>(arg_p0, 0x20, gval_10);
        u32 gval_11 = detail::readGlobal<u32>(0x10549de4u);
        detail::writeField<f32>(arg_p0, 0x28, -1.0f);
        detail::writeField<u32>(arg_p0, 0x24, gval_11);
        detail::writeField<u8>(arg_p0, 0x30, static_cast<u8>(0xffffffffu));
        detail::writeField<f32>(arg_p0, 0x2c, 3.5f);
        mval_24 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0x34u);
        if (!(res_12 == 0x0u)) {
            u32 gval_13 = detail::readGlobal<u32>(0x10485d38u);
            if (!(gval_13 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485d38u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6b1c, 0x7fc00000u);
            }
            f32 gfval_14 = detail::readGlobal<f32>(0x10486b1cu);
            if (res_12 != 0x0u) {
                if (res_12 != 0x0u) {
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x4, gfval_14);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x0, gfval_14);
                    detail::writeField<f32>(detail::globalPtr(res_12), 0x8, gfval_14);
                } else {
                    u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!(res_15 == 0x0u)) {
                        detail::writeField<f32>(detail::globalPtr(res_15), 0x4, gfval_14);
                        detail::writeField<f32>(detail::globalPtr(res_15), 0x0, gfval_14);
                        detail::writeField<f32>(detail::globalPtr(res_15), 0x8, gfval_14);
                    }
                }
            } else {
                u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_16 == 0x0u)) {
                    if (res_16 != 0x0u) {
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x4, gfval_14);
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x0, gfval_14);
                        detail::writeField<f32>(detail::globalPtr(res_16), 0x8, gfval_14);
                    } else {
                        u32 res_17 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!(res_17 == 0x0u)) {
                            detail::writeField<f32>(detail::globalPtr(res_17), 0x4, gfval_14);
                            detail::writeField<f32>(detail::globalPtr(res_17), 0x0, gfval_14);
                            detail::writeField<f32>(detail::globalPtr(res_17), 0x8, gfval_14);
                        }
                    }
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_12), 0xc, -1.0f);
            u32 gval_18 = detail::readGlobal<u32>(0x10549dd0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x10, gval_18);
            u32 gval_19 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x14, gval_19);
            u32 gval_20 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x18, gval_20);
            u32 gval_21 = detail::readGlobal<u32>(0x10549ddcu);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x1c, gval_21);
            u32 gval_22 = detail::readGlobal<u32>(0x10549de0u);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x20, gval_22);
            u32 gval_23 = detail::readGlobal<u32>(0x10549de4u);
            detail::writeField<f32>(detail::globalPtr(res_12), 0x28, -1.0f);
            detail::writeField<u32>(detail::globalPtr(res_12), 0x24, gval_23);
            detail::writeField<u8>(detail::globalPtr(res_12), 0x30, static_cast<u8>(0xffffffffu));
            detail::writeField<f32>(detail::globalPtr(res_12), 0x2c, 3.5f);
        }
        mval_24 = res_12;
    }
    return mval_24;
}
BOTW_EXPORT(0x022950a0, &action_helper_022950a0);

void action_helper_0237b8c8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_3) == static_cast<u32>(gflag_2)) {
    } else {
        u8 flag_4 = detail::readField<u8>(arg_p0, 0x34);
        if (static_cast<u32>(flag_4) == 0x0u) {
        } else {
            u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x394);
            if (val_6 == 0x0u) {
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715f50u);
                f32 fres_7 = botw::abi::call<f32>(0x03712cfcu, val_6, 0x0u, 0x0u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x37162d8u);
                f32 fres_8 = botw::abi::call<f32>(0x03712cfcu, val_6, 0x0u, 0x0u,
                                                  detail::addOffset(stack_buf.ptr(), 0x10));
                f32 fmv_12 = 0.0f;
                (void)fmv_12;
                if (!(static_cast<f64>(fres_7) > static_cast<f64>(0.0f))) {
                    fmv_12 = 1.0f;
                } else {
                    f32 fmv_11 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(fres_8 / fres_7)) <
                          static_cast<f64>(0.0f))) {
                        f32 fmv_9 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(fres_8 / fres_7)) >
                              static_cast<f64>(1.0f))) {
                            fmv_9 = static_cast<f32>(fres_8 / fres_7);
                        } else {
                            fmv_9 = 1.0f;
                        }
                        fmv_11 = static_cast<f32>(1.0f - fmv_9);
                    } else {
                        fmv_11 = static_cast<f32>(1.0f - 0.0f);
                    }
                    fmv_12 = fmv_11;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0237b8c8, &action_helper_0237b8c8);

void action_helper_023e8348(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallAt<void>(arg_p0, 0xc, 0x104, detail::addOffset(stack_buf.ptr(), 0x14));
    f32 fval_2 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    if (!(!(static_cast<f64>(static_cast<f32>(std::fma(
                static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))) > static_cast<f64>(0.0f)))) {
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x1c,
            static_cast<f32>(
                fval_4 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x14,
            static_cast<f32>(
                fval_5 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x18,
            static_cast<f32>(
                fval_6 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                     static_cast<f64>(static_cast<f32>(fval_2 * fval_2))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                                       static_cast<f64>(static_cast<f32>(fval_2 * fval_2)))))))) *
                        0.5f))));
    }
    u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_7), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_10);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    if (!(static_cast<f64>(static_cast<f32>(std::fma(
              static_cast<f64>(fval_8), static_cast<f64>(fval_8),
              static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))) > static_cast<f64>(0.0f))) {
    } else {
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_11 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                       static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_12 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                       static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                     static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                       static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                       static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) *
                        0.5f))));
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x24),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x14), 0x10549de8u);
    u32 val_15 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x394);
    if (!(val_16 == 0x0u)) {
        (void)detail::readField<f32>(stack_buf.ptr(), 0x20);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x28);
        botw::abi::call<void>(0x03713060u, val_16, 0x9u);
    }
}
BOTW_EXPORT(0x023e8348, &action_helper_023e8348);

void action_helper_0235f4d0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u8 flag_3 = detail::readField<u8>(arg_p0, 0x80);
    if (static_cast<u32>(flag_3) == 0x0u) {
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x34);
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x2c);
        detail::writeField<f32>(arg_p0, 0x30, 0.0f);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                             static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_6 = detail::readField<f32>(arg_p0, 0x34);
            f32 fval_7 = detail::readField<f32>(arg_p0, 0x2c);
            f32 fval_8 = detail::readField<f32>(arg_p0, 0x30);
            detail::writeField<f32>(
                arg_p0, 0x34,
                static_cast<f32>(
                    fval_6 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                        static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                arg_p0, 0x2c,
                static_cast<f32>(
                    fval_7 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                        static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                arg_p0, 0x30,
                static_cast<f32>(
                    fval_8 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                        static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            0.5f))));
        }
        u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_9), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_14);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_16), static_cast<f64>(fval_16),
                           static_cast<f64>(static_cast<f32>(fval_15 * fval_15))))) >
              static_cast<f64>(0.0f))) {
        } else {
        }
        if (!(res_2 == 0x0u)) {
            botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
            botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2ccu, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x0235f4d0, &action_helper_0235f4d0);

void action_helper_02423628(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_5);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_7);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_9);
        u32 res_10 = botw::abi::call<u32>(0x0294e940u, val_3);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_10), 0x0);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(res_10), 0x4);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_11 - fval_13));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_12 - fval_14));
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        f32 fval_18 = detail::readField<f32>(detail::globalPtr(res_10), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_17);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_16);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_18 - fval_15));
        u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_21);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                 static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_23 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_19 * fval_19))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_19 * fval_19))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_24 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_19 * fval_19))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_19 * fval_19))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_25 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_19 * fval_19))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_19 * fval_19))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_22), static_cast<f64>(fval_22),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_19 * fval_19))))))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x037d02b4u, detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u, 0x10549dd0u);
        botw::abi::call<void>(0x0344b1dcu, res_2, detail::addOffset(stack_buf.ptr(), 0x38));
    }
}
BOTW_EXPORT(0x02423628, &action_helper_02423628);

void action_helper_02431db8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u8 flag_3 = detail::readField<u8>(arg_p0, 0x84);
    if (static_cast<u32>(flag_3) == 0x0u) {
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x34);
        f32 fval_5 = detail::readField<f32>(arg_p0, 0x2c);
        detail::writeField<f32>(arg_p0, 0x30, 0.0f);
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                             static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_6 = detail::readField<f32>(arg_p0, 0x34);
            f32 fval_7 = detail::readField<f32>(arg_p0, 0x2c);
            f32 fval_8 = detail::readField<f32>(arg_p0, 0x30);
            detail::writeField<f32>(
                arg_p0, 0x34,
                static_cast<f32>(
                    fval_6 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                        static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                arg_p0, 0x2c,
                static_cast<f32>(
                    fval_7 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                        static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                arg_p0, 0x30,
                static_cast<f32>(
                    fval_8 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                        static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                         static_cast<f64>(static_cast<f32>(fval_4 * fval_4))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_5), static_cast<f64>(fval_5),
                                     static_cast<f64>(static_cast<f32>(fval_4 * fval_4)))))))) *
                            0.5f))));
        }
        u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x210);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_11);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_9), 0x220);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_14);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
        if (!(res_2 == 0x0u)) {
            botw::abi::call<void>(0x03448b44u, res_2, 0.0f);
            botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2ccu, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x02431db8, &action_helper_02431db8);

u32 action_helper_02bd5618(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
        u32 gval_3 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
        u32 gval_4 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_3);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_4);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_1), 0x798);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_5);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_1), 0x7a8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_1), 0x7b8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_7);
        f32 fres_8 = botw::abi::call<f32>(0x03c6fcc8u, detail::addOffset(arg_p0, 0x28),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
        if (static_cast<f64>(4.0f) < static_cast<f64>(fres_8)) {
            return 0x1u;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1u);
            u32 res_9 = botw::abi::call<u32>(0x02de207cu, detail::addOffset(stack_buf.ptr(), 0x1c));
            if (res_9 == 0x0u) {
                u32 gval_10 = detail::readGlobal<u32>(0x10549db0u);
                u32 gval_11 = detail::readGlobal<u32>(0x10549db4u);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_10);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, gval_11);
                botw::abi::call<void>(0x02e58d1cu, detail::addOffset(stack_buf.ptr(), 0x14));
                f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                if (static_cast<f64>(fval_12) != static_cast<f64>(0.0f)) {
                    return 0x1u;
                } else {
                    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                    if (static_cast<f64>(fval_13) == static_cast<f64>(0.0f)) {
                        return 0x0u;
                    } else {
                        return 0x1u;
                    }
                }
            } else {
                u32 val_14 = detail::readField<u32>(arg_p0, 0x34);
                u32 val_15 = detail::readField<u32>(detail::globalPtr(res_9), 0x0);
                if ((val_14 & val_15) != 0x0u) {
                    return 0x1u;
                } else {
                    f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_9), 0x118);
                    if (static_cast<f64>(fval_16) != static_cast<f64>(0.0f)) {
                        return 0x1u;
                    } else {
                        f32 fval_17 = detail::readField<f32>(detail::globalPtr(res_9), 0x11c);
                        if (static_cast<f64>(fval_17) != static_cast<f64>(0.0f)) {
                            return 0x1u;
                        } else {
                            u32 gval_18 = detail::readGlobal<u32>(0x10549db0u);
                            u32 gval_19 = detail::readGlobal<u32>(0x10549db4u);
                            detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_18);
                            detail::writeField<u32>(stack_buf.ptr(), 0x18, gval_19);
                            botw::abi::call<void>(0x02e58d1cu,
                                                  detail::addOffset(stack_buf.ptr(), 0x14));
                            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                            if (static_cast<f64>(fval_20) != static_cast<f64>(0.0f)) {
                                return 0x1u;
                            } else {
                                f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                                if (static_cast<f64>(fval_21) == static_cast<f64>(0.0f)) {
                                    return 0x0u;
                                } else {
                                    return 0x1u;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bd5618, &action_helper_02bd5618);

} // namespace uking::action
