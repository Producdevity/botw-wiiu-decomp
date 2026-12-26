// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void action_ForkLodTimer_calc__022115e0(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0221da14u, self);
    f32 fval_2 = detail::readField<f32>(self, 0x20);
    if (!(!(static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)))) {
        botw::abi::call<void>(0x03125264u, detail::addOffset(self, 0x1c));
        f32 fval_4 = detail::readField<f32>(self, 0x20);
        if (!(static_cast<f64>(fval_4) > static_cast<f64>(1.1920929e-07f))) {
            botw::abi::call<void>(0x0221da90u, self);
        }
    }
}
BOTW_EXPORT(0x022115e0, &action_ForkLodTimer_calc__022115e0);

void action_ForkNeckRotateDynPosBasic_calc__02214e84(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(self, 0x14);
    if (static_cast<u32>(flag_2) == 0x0u) {
        botw::abi::call<void>(0x029505e4u, val_3, val_4);
        return;
    } else {
        botw::abi::call<void>(0x02950718u, val_3, val_4);
        return;
    }
}
BOTW_EXPORT(0x02214e84, &action_ForkNeckRotateDynPosBasic_calc__02214e84);

void action_ForkNoWeaponAttack_calc__022168e8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x022177acu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(self, 0x5c);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x10263910u);
    u32 val_4 = detail::readField<u32>(self, 0x58);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10263a00u);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    u32 res_7 = botw::abi::call<u32>(0x02953430u, val_2, detail::addOffset(stack_buf.ptr(), 0x20),
                                     val_6, val_5);
    if (!(res_7 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x9u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
        u8 gflag_9 = detail::readGlobal<u8>(0x10263a00u);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u8>(detail::globalPtr(val_10), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_9)));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10056cd8u);
        botw::abi::call<void>(0x0294ccf8u, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x20));
        botw::abi::call<void>(0x0221799cu, self, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_13 = detail::readField<u32>(self, 0x0);
    u32 val_14 = detail::readField<u32>(self, 0x5c);
    u32 val_15 = detail::readField<u32>(self, 0x58);
    u32 val_16 = detail::readField<u32>(detail::globalPtr(val_14), 0x0);
    u32 val_17 = detail::readField<u32>(detail::globalPtr(val_15), 0x0);
    u32 res_18 = botw::abi::call<u32>(0x02953484u, val_13, 0x0u, val_17, val_16);
    if (!(res_18 == 0x0u)) {
        botw::abi::call<void>(0x02217c54u, self);
    }
}
BOTW_EXPORT(0x022168e8, &action_ForkNoWeaponAttack_calc__022168e8);

void action_ForkSetComebackPosition_calc__0221ce24(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x68u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 res_1 = botw::abi::call<u32>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x437);
        if (!(static_cast<u32>(flag_3) == 0x0u)) {
            u32 res_4 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
            f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_4), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_5);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_4), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_6);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_4), 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_7);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_2), 0x200);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_8);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x210);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_9);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_2), 0x220);
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_11);
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_10);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_12);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x2c);
            (void)detail::readField<f32>(stack_buf.ptr(), 0x30);
            (void)detail::readGlobal<f32>(0x10549df4u);
            (void)detail::readGlobal<f32>(0x10549df8u);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            (void)detail::readGlobal<f32>(0x10549dfcu);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_17);
            const f32 dot_21 = detail::dotProduct(detail::globalPtr(0x10549df4u),
                                                  detail::addOffset(stack_buf.ptr(), 0x2c));
            botw::abi::call<void>(0x03c6fc8cu, 0x10549df4u,
                                  detail::addOffset(stack_buf.ptr(), 0x2c),
                                  detail::addOffset(stack_buf.ptr(), 0x38));
            f32 res_21 =
                botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x38));
            f32 fres_22 = botw::abi::call<f32>(0x04210e90u, res_21, dot_21);
            botw::abi::call<void>(0x03c6fc8cu, 0x10549df4u,
                                  detail::addOffset(stack_buf.ptr(), 0x2c),
                                  detail::addOffset(stack_buf.ptr(), 0x44));
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x48);
            f32 fmv_24 = 0.0f;
            if (!(static_cast<f64>(fval_23) < static_cast<f64>(0.0f))) {
                fmv_24 = fres_22;
            } else {
                fmv_24 = (-(fres_22));
            }
            botw::abi::call<void>(0x02d3c0e0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x14),
                                  static_cast<f32>(fmv_24 * 57.2957764f));
        }
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
}
BOTW_EXPORT(0x0221ce24, &action_ForkSetComebackPosition_calc__0221ce24);

void action_ForkSlipAndStop_calc__0221ff94(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x029534d8u, val_1, 0x2fu, 0x0u, 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x18);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x0221fedcu, self, fval_4);
        u32 val_5 = detail::readField<u32>(self, 0x1c);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x02b746c0u, val_6, fval_7);
    } else {
        u32 val_8 = detail::readField<u32>(self, 0x10);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
        botw::abi::call<void>(0x0221fedcu, self, fval_9);
        u32 val_10 = detail::readField<u32>(self, 0x14);
        u32 val_11 = detail::readField<u32>(self, 0x0);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
        botw::abi::call<void>(0x02b746c0u, val_11, fval_12);
    }
}
BOTW_EXPORT(0x0221ff94, &action_ForkSlipAndStop_calc__0221ff94);

void action_ForkStalEnemyHeadShot_calc__02221e04(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x30);
    if (!(static_cast<s32>(val_1) <= static_cast<s32>(0x0u))) {
        detail::writeField<u32>(self, 0x30, (val_1 - 0x1u));
        if (!((val_1 - 0x1u) != 0x0u)) {
            u32 val_2 = detail::readField<u32>(self, 0x0);
            u32 res_3 = botw::abi::call<u32>(0x02b5bb34u, val_2);
            botw::abi::call<void>(0x02b5dab8u, res_3);
        }
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x02221e04, &action_ForkStalEnemyHeadShot_calc__02221e04);

void action_ForkStalPartApplyDamageImpulse_calc__022227fc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0221da14u, self);
    botw::abi::call<void>(0x022222fcu, self);
    u8 flag_3 = detail::readField<u8>(self, 0x54);
    if (!(static_cast<u32>(flag_3) == 0x0u)) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x70), val_4);
        u32 val_5 = detail::readField<u32>(self, 0x48);
        u32 val_6 = detail::readField<u32>(self, 0x3c);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
        u32 val_9 = detail::readField<u32>(self, 0x44);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        botw::abi::call<void>(0x037942c0u, detail::addOffset(self, 0x64), val_6, fval_10,
                              static_cast<f32>(fval_8 * fval_7));
        botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x64));
        u32 val_12 = detail::readField<u32>(self, 0x0);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x204);
        f32 fval_14 = detail::readField<f32>(self, 0x60);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_13);
        f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_12), 0x214);
        u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_15);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_12), 0x224);
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_17);
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_16);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_19);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_18);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_23 = detail::readField<f32>(self, 0x58);
        f32 fval_24 = detail::readField<f32>(self, 0x5c);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_14 - fval_20));
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_25);
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_23 - fval_21));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_24 - fval_22));
        u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_27);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                           static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_29 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_30 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))) *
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
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_26 * fval_26)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(fval_26 * fval_26))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_26 * fval_26)))))))) *
                            0.5f))));
        }
        f32 fval_35 = detail::readField<f32>(self, 0x64);
        u32 val_36 = detail::readField<u32>(self, 0x4c);
        f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
        botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x70),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u, 0x0u, fval_37,
                              fval_35, static_cast<f32>(fval_35 / 10.0f));
        u32 val_39 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b81574u, detail::addOffset(self, 0x70), val_39);
    }
}
BOTW_EXPORT(0x022227fc, &action_ForkStalPartApplyDamageImpulse_calc__022227fc);

void action_ForkStalPartBlownOff_calc__02223340(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x28);
    if (!(static_cast<s32>(val_1) <= static_cast<s32>(0x0u))) {
        detail::writeField<u32>(self, 0x28, (val_1 - 0x1u));
        if (!((val_1 - 0x1u) != 0x0u)) {
            u32 val_2 = detail::readField<u32>(self, 0x0);
            u32 res_3 = botw::abi::call<u32>(0x02b5bb34u, val_2);
            botw::abi::call<void>(0x02b5dab8u, res_3);
        }
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x02223340, &action_ForkStalPartBlownOff_calc__02223340);

void action_ForkStopWithNavCheck_calc__02223a24(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fres_4 = botw::abi::call<f32>(0x02958cc0u, val_2);
    f32 gfval_5 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_7 = detail::readGlobal<f32>(0x10549df0u);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_6)));
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_7)));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_5)));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_9);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_10);
    botw::abi::call<void>(
        0x02b74230u, val_8,
        static_cast<f32>(((static_cast<f64>(static_cast<f32>(fres_4 - fval_3))) >= 0.0
                              ? (static_cast<f64>(fval_3))
                              : (static_cast<f64>(fres_4)))));
    u32 val_12 = detail::readField<u32>(self, 0x14);
    u32 val_13 = detail::readField<u32>(self, 0x0);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_12), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_13, fval_14);
}
BOTW_EXPORT(0x02223a24, &action_ForkStopWithNavCheck_calc__02223a24);

void action_ForkWeaponShockWave_calc__02229bf4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x24);
    if (!(static_cast<u32>(flag_1) != 0x0u)) {
        u32 res_2 =
            botw::abi::call<u32>(0x022297b0u, self, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_2 == 0x0u)) {
            detail::writeField<u8>(self, 0x24, static_cast<u8>(0x1u));
            botw::abi::call<void>(0x02229b00u, self, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
}
BOTW_EXPORT(0x02229bf4, &action_ForkWeaponShockWave_calc__02229bf4);

void action_FreeMoveToNearGround_calc__0222ea24(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0222f274u, self);
    u32 res_2 = botw::abi::call<u32>(0x0222e754u, self, detail::addOffset(stack_buf.ptr(), 0x8));
    if (res_2 == 0x0u) {
        detail::writeField<f32>(self, 0x94, 45.0f);
        detail::writeField<f32>(self, 0x9c, -1.0f);
        detail::writeField<f32>(self, 0x98, 45.0f);
        return;
    } else {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x94));
        f32 fval_4 = detail::readField<f32>(self, 0x94);
        if (static_cast<f64>(fval_4) > static_cast<f64>(1.1920929e-07f)) {
            if (!(static_cast<f64>(fval_4) < static_cast<f64>(30.0f))) {
                return;
            } else {
                f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(self, 0x24, fval_5);
                f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                detail::writeField<f32>(self, 0x20, fval_6);
                detail::writeField<f32>(self, 0x1c, fval_7);
                return;
            }
        } else {
            detail::setFailed(self);
            return;
        }
    }
}
BOTW_EXPORT(0x0222ea24, &action_FreeMoveToNearGround_calc__0222ea24);

void action_FreeMoveToTarget_calc__0222f274(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x80));
    u32 res_1 = botw::abi::call<u32>(0x0379253cu, detail::addOffset(self, 0x80), 0.0f);
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
        if (!(res_3 == 0x0u)) {
            detail::vcallAt<void>(self, 0xc, 0x104, res_3);
        }
        u32 val_5 = detail::readField<u32>(self, 0x74);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_6 ^ 0x80000000u));
        f64 dval_7 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(
            self, 0x80, static_cast<f32>(static_cast<f32>((dval_7 - 4503601774854144.0)) + 0.5f));
        detail::writeField<f32>(
            self, 0x84, static_cast<f32>(static_cast<f32>((dval_7 - 4503601774854144.0)) + 0.5f));
        detail::writeField<f32>(self, 0x88, -1.0f);
    }
    botw::abi::call<void>(0x0222a9b8u, self);
}
BOTW_EXPORT(0x0222f274, &action_FreeMoveToTarget_calc__0222f274);

void action_Freeze_calc__02232060(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023fe96cu, self);
    u8 flag_2 = detail::readField<u8>(self, 0x18);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 mval_15 = 0u;
    if (static_cast<u32>(flag_2) == 0x0u) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485ce0u);
        if (!(gval_4 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x1005d14cu);
        }
        if (!(val_3 == 0x0u)) {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10485ce4u);
            if (!(res_5 == 0x0u)) {
                if (!(val_3 == 0x0u)) {
                    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x550);
                    if (!(val_6 == 0x0u)) {
                        botw::abi::call<void>(0x02b0cb98u, val_6);
                    }
                }
            }
        }
        u32 gval_8 = detail::readGlobal<u32>(0x10486330u);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        if (!(gval_8 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486330u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486334u), 0x0, 0x1005d15cu);
        }
        mval_15 = val_9;
    } else {
        botw::abi::call<void>(0x02b741a4u, val_3, 0.0f);
        u32 val_10 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b746c0u, val_10, 0.0f);
        detail::writeField<u8>(self, 0x18, static_cast<u8>(0x0u));
        u32 gval_12 = detail::readGlobal<u32>(0x10486330u);
        u32 val_13 = detail::readField<u32>(self, 0x0);
        if (!(gval_12 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486330u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486334u), 0x0, 0x1005d15cu);
        }
        mval_15 = val_13;
    }
    if (!(mval_15 == 0x0u)) {
        u32 res_16 = detail::vcallAt<u32>(detail::globalPtr(mval_15), 0xe8, 0xc, 0x10486334u);
        if (!(res_16 == 0x0u)) {
            if (!(mval_15 == 0x0u)) {
                u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(mval_15), 0xe8, 0x4bc, 0x3u);
                if (!(res_17 != 0x0u)) {
                    detail::setFinished(self);
                }
            }
        }
    }
}
BOTW_EXPORT(0x02232060, &action_Freeze_calc__02232060);

void action_GanonThrowTornado_calc__0224a868(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x029534d8u, val_1, 0x29u, 0x0u, 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x0344afc8u, res_4, 0x10549dd0u);
        }
        u32 val_6 = detail::readField<u32>(self, 0x0);
        u32 res_7 = botw::abi::call<u32>(0x02953498u, val_6, 0x47u, 0x0u, 0x0u, 0x0u);
        if (!(res_7 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(self, 0x34);
            botw::abi::call<void>(0x0224a360u, self, val_8);
            u32 val_10 = detail::readField<u32>(self, 0x34);
            detail::writeField<u32>(self, 0x34, (val_10 + 0x1u));
        }
    } else {
        u32 val_11 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x38), val_11);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_12), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_13);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_12), 0x214);
        u32 val_15 = detail::readField<u32>(self, 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_14);
        f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_12), 0x224);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_16);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_15), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_17);
        u32 val_18 = detail::readField<u32>(detail::globalPtr(val_15), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_18);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_15), 0x8);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_19);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_22 - fval_16));
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_23 - fval_20));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_24 - fval_21));
        u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_25);
        f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_26);
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                           static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_29 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_30 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) *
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
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_27 * fval_27)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                         static_cast<f64>(static_cast<f32>(fval_27 * fval_27))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_28), static_cast<f64>(fval_28),
                                    static_cast<f64>(static_cast<f32>(fval_27 * fval_27)))))))) *
                            0.5f))));
        }
        botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u, 0x1u,
                              0.0799999982f, 6.28318548f, 0.0f);
        u32 val_34 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b81574u, detail::addOffset(self, 0x38), val_34);
        u32 val_36 = detail::readField<u32>(self, 0x0);
        u32 res_37 = botw::abi::call<u32>(0x02953498u, val_36, 0x47u, 0x0u, 0x0u, 0x0u);
        if (!(res_37 == 0x0u)) {
            u32 val_38 = detail::readField<u32>(self, 0x34);
            botw::abi::call<void>(0x0224a360u, self, val_38);
            u32 val_40 = detail::readField<u32>(self, 0x34);
            detail::writeField<u32>(self, 0x34, (val_40 + 0x1u));
        }
    }
    u32 res_41 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_41 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x0224a868, &action_GanonThrowTornado_calc__0224a868);

void action_GearStop_calc__0224e920(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x18), fval_2);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x18));
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
    if (!(val_5 == 0x0u)) {
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_6);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x210);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_7);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_3), 0x220);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_9);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_8);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_10);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_13);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fmv_34 = 0.0f;
        f32 fmv_35 = 0.0f;
        f32 fmv_36 = 0.0f;
        f32 fmv_37 = 0.0f;
        if (static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                      static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))) >
            static_cast<f64>(0.0f)) {
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            u32 val_18 = detail::readField<u32>(self, 0x10);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_15 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_16 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f))));
            u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
            f32 fval_20 = detail::readField<f32>(self, 0x18);
            f32 fmv_21 = 0.0f;
            f32 fmv_22 = 0.0f;
            f32 fmv_23 = 0.0f;
            if (val_19 != 0x0u) {
                fmv_21 = static_cast<f32>(
                    fval_15 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f)));
                fmv_22 = static_cast<f32>(
                    fval_16 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f)));
                fmv_23 = static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f)));
            } else {
                fmv_21 = static_cast<f32>(
                    static_cast<f32>(
                        fval_15 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                0.5f))) *
                    -1.0f);
                fmv_22 = static_cast<f32>(
                    static_cast<f32>(
                        fval_16 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_12),
                                                          static_cast<f64>(fval_12),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_11 * fval_11))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                        static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                0.5f))) *
                    -1.0f);
                fmv_23 = (-(static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_11 * fval_11))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_11 * fval_11))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_11 * fval_11)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_11 * fval_11))))))))))) *
                            0.5f)))));
            }
            fmv_34 = fmv_21;
            fmv_35 = fmv_22;
            fmv_36 = fmv_23;
            fmv_37 = fval_20;
        } else {
            u32 val_24 = detail::readField<u32>(self, 0x10);
            u32 val_25 = detail::readField<u32>(detail::globalPtr(val_24), 0x0);
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_28 = detail::readField<f32>(self, 0x18);
            f32 fmv_29 = 0.0f;
            f32 fmv_30 = 0.0f;
            f32 fmv_31 = 0.0f;
            if (val_25 != 0x0u) {
                fmv_29 = fval_26;
                fmv_30 = fval_27;
                fmv_31 = fval_14;
            } else {
                fmv_29 = static_cast<f32>(fval_26 * -1.0f);
                fmv_30 = static_cast<f32>(fval_27 * -1.0f);
                fmv_31 = (-(fval_14));
            }
            fmv_34 = fmv_29;
            fmv_35 = fmv_30;
            fmv_36 = fmv_31;
            fmv_37 = fval_28;
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fmv_34 * fmv_37));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fmv_35 * fmv_37));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fmv_36 * fmv_37));
        botw::abi::call<void>(0x03489868u, val_5, detail::addOffset(stack_buf.ptr(), 0x8),
                              1.1920929e-07f);
    }
}
BOTW_EXPORT(0x0224e920, &action_GearStop_calc__0224e920);

void action_GelEnemySystemHideChase_calc__0224fc08(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0241a71cu, self);
    u32 gval_2 = detail::readGlobal<u32>(0x10486b28u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486b28u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486b24u), 0x0, 0x10061a48u);
    }
    if (!(val_3 == 0x0u)) {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10486b24u);
        if (!(res_4 == 0x0u)) {
            if (!(val_3 == 0x0u)) {
                botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, (val_3 + 0xec4u));
            }
        }
    }
}
BOTW_EXPORT(0x0224fc08, &action_GelEnemySystemHideChase_calc__0224fc08);

void action_GetUpMoveAnmDriven_calc__022571d4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0225450cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (val_3 == 0x0u) {
        detail::setFailed(self);
        return;
    } else {
        if (res_4 != 0x0u) {
            botw::abi::call<void>(0x033099e0u, val_3, res_4, 1.0f);
            return;
        } else {
            detail::setFailed(self);
            return;
        }
    }
}
BOTW_EXPORT(0x022571d4, &action_GetUpMoveAnmDriven_calc__022571d4);

void action_GolemRepairParts_calc__0226354c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234565cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    if (!(val_3 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
        u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x45u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x022633e0u, self);
        }
    }
    u32 res_6 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_6 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x0226354c, &action_GolemRepairParts_calc__0226354c);

void action_GraveAttack_calc__0226a7c4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x20);
    if (val_1 < 0x1u) {
        botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x1c), -1.0f);
        u32 val_2 = detail::readField<u32>(self, 0x14);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_3 ^ 0x80000000u));
        f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        f32 fval_5 = detail::readField<f32>(self, 0x1c);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(detail::globalPtr(val_6), 0x274, 1.0f);
        detail::writeField<f32>(
            detail::globalPtr(val_6), 0x278,
            static_cast<f32>(
                static_cast<f32>(static_cast<f32>((dval_4 - 4503601774854144.0)) - fval_5) /
                static_cast<f32>((dval_4 - 4503601774854144.0))));
        detail::writeField<f32>(detail::globalPtr(val_6), 0x27c, 1.0f);
        f32 fval_7 = detail::readField<f32>(self, 0x1c);
        if (!(static_cast<f64>(fval_7) > static_cast<f64>(0.0f))) {
            u32 val_8 = detail::readField<u32>(self, 0x0);
            f32 gfval_9 = detail::readGlobal<f32>(0x10549e00u);
            detail::writeField<f32>(detail::globalPtr(val_8), 0x274, gfval_9);
            f32 gfval_10 = detail::readGlobal<f32>(0x10549e04u);
            detail::writeField<f32>(detail::globalPtr(val_8), 0x278, gfval_10);
            f32 gfval_11 = detail::readGlobal<f32>(0x10549e08u);
            detail::writeField<f32>(detail::globalPtr(val_8), 0x27c, gfval_11);
            u32 val_12 = detail::readField<u32>(self, 0x18);
            u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_13 ^ 0x80000000u));
            f64 dval_14 = detail::readField<f64>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(self, 0x20, 0x1u);
            detail::writeField<f32>(self, 0x1c, static_cast<f32>((dval_14 - 4503601774854144.0)));
        }
        return;
    } else {
        if (val_1 == 0x1u) {
            botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x1c), -1.0f);
            f32 fval_16 = detail::readField<f32>(self, 0x1c);
            if (!(static_cast<f64>(fval_16) > static_cast<f64>(0.0f))) {
                detail::setFinished(self);
                detail::writeField<u32>(self, 0x20, 0x2u);
            }
            return;
        } else {
            return;
        }
    }
}
BOTW_EXPORT(0x0226a7c4, &action_GraveAttack_calc__0226a7c4);

void action_GuardianAimBeam_calc__0226cff0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(self, 0xb8);
    f32 fval_2 = detail::readField<f32>(self, 0xd4);
    if (static_cast<f64>(fval_2) > static_cast<f64>(fval_1)) {
        u32 val_3 = detail::readField<u32>(self, 0x30);
        botw::abi::call<void>(0x02b125f4u, detail::addOffset(self, 0x34), val_3);
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10067d3cu);
        botw::abi::call<void>(0x02b12fe8u, detail::addOffset(self, 0x34),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x0226cff0, &action_GuardianAimBeam_calc__0226cff0);

void action_GuardianMiniFinalBeamMove_calc__0226fefc(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0226dd24u, self);
    botw::abi::call<void>(0x0226fb44u, self);
}
BOTW_EXPORT(0x0226fefc, &action_GuardianMiniFinalBeamMove_calc__0226fefc);

void action_HoldArrow_calc__0227bda0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x023fe96cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227bda0, &action_HoldArrow_calc__0227bda0);

void action_HoldArrowBackWalk_calc__0227c30c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x0230b260u, self);
    u32 val_2 = detail::readField<u32>(self, 0x88);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227c30c, &action_HoldArrowBackWalk_calc__0227c30c);

void action_HoldArrowTurn_calc__0227c968(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x024384e0u, self);
    u32 val_2 = detail::readField<u32>(self, 0x60);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227c968, &action_HoldArrowTurn_calc__0227c968);

void action_HoldArrowWalk_calc__0227cf9c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x022f90a4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x90);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0227cf9c, &action_HoldArrowWalk_calc__0227cf9c);

void action_HorseRideArrowReload_calc__022959c8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    botw::abi::call<void>(0x02296ad8u, self);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_3, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
    botw::abi::call<void>(0x02296854u, self, detail::readField<u32>(self, 0x28));
    u32 res_10 = botw::abi::call<u32>(0x02296aa0u, self);
    if (!(res_10 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x022959c8, &action_HorseRideArrowReload_calc__022959c8);

void action_HorseRideLookWait_calc__02298a48(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02296ad8u, self);
    botw::abi::call<void>(0x02296854u, self, detail::readField<u32>(self, 0x24));
}
BOTW_EXPORT(0x02298a48, &action_HorseRideLookWait_calc__02298a48);

void action_HorseRideOneTimeViewASPlay_calc__0229a5fc(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0229cc40u, self);
    u32 res_2 = botw::abi::call<u32>(0x02296aa0u, self);
    if (!(res_2 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x0229a5fc, &action_HorseRideOneTimeViewASPlay_calc__0229a5fc);

void action_HorseVanish_calc__0229e808(ksys::act::ai::ActionBase* self) {
    u32 gval_1 = detail::readGlobal<u32>(0x1048688cu);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x1048688cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104868f0u), 0x0, 0x1006fbd8u);
    }
    u32 mval_6 = 0u;
    if (val_2 == 0x0u) {
        mval_6 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104868f0u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = val_2;
        } else {
            mval_4 = 0x0u;
        }
        mval_6 = mval_4;
    }
    if (!(mval_6 == 0x0u)) {
        u16 hval_7 = detail::readField<u16>(detail::globalPtr(mval_6), 0x7b4);
        detail::writeField<u16>(detail::globalPtr(mval_6), 0x7b4,
                                static_cast<u16>((static_cast<u32>(hval_7) | 0x20u)));
    }
}
BOTW_EXPORT(0x0229e808, &action_HorseVanish_calc__0229e808);

void action_IgniteGrabAndShoot_calc__022a35a8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x50);
    if (val_1 != 0x1u) {
        detail::vcallWithThis<void>(self, 0x38, 0x4c, detail::addOffset(self, 0x30));
        u32 val_3 = detail::readField<u32>(self, 0x44);
        if (val_3 != 0x3u) {
        } else {
            detail::vcallWithThis<void>(self, 0x38, 0x54, detail::addOffset(self, 0x30));
            detail::writeField<u8>(self, 0x18, static_cast<u8>(0x0u));
            detail::vcallWithThis<void>(self, 0x1c, 0x44, detail::addOffset(self, 0x14), 0x0u);
            detail::writeField<u32>(self, 0x50, 0x1u);
        }
        u32 res_7 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (!(res_7 == 0x0u)) {
            detail::setFinished(self);
        }
    } else {
        detail::vcallWithThis<void>(self, 0x1c, 0x4c, detail::addOffset(self, 0x14));
        u32 res_9 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (!(res_9 == 0x0u)) {
            detail::setFinished(self);
        }
    }
    u32 val_10 = detail::readField<u32>(self, 0x0);
    u32 res_11 = botw::abi::call<u32>(0x037966a8u, val_10);
    if (!(res_11 == 0x0u)) {
        u32 val_12 = detail::readField<u32>(self, 0x0);
        u32 res_13 = botw::abi::call<u32>(0x029534d8u, val_12, 0x29u, 0x0u, 0x0u, 0x0u);
        if (res_13 == 0x0u) {
            botw::abi::call<void>(0x02b744a0u, res_11, 0.75f);
            f32 gfval_14 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_15 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_16 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x38, (-(gfval_14)));
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x38);
            detail::writeField<f32>(stack_buf.ptr(), 0x3c, (-(gfval_15)));
            u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
            detail::writeField<u32>(stack_buf.ptr(), 0x68, val_17);
            detail::writeField<f32>(stack_buf.ptr(), 0x40, (-(gfval_16)));
            u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_18);
            detail::writeField<u32>(stack_buf.ptr(), 0x70, val_19);
            botw::abi::call<void>(0x02b73c60u, res_11, detail::addOffset(stack_buf.ptr(), 0x68),
                                  0.75f);
        } else {
            u32 val_20 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x54), val_20);
            u32 val_22 = detail::readField<u32>(detail::globalPtr(res_11), 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_22);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            u32 val_24 = detail::readField<u32>(detail::globalPtr(res_11), 0x44);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_24);
            f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            u32 val_26 = detail::readField<u32>(detail::globalPtr(res_11), 0x48);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, (-(fval_23)));
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_26);
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(stack_buf.ptr(), 0x30, (-(fval_25)));
            u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x30);
            u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
            detail::writeField<f32>(stack_buf.ptr(), 0x34, (-(fval_27)));
            u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x34);
            detail::writeField<u32>(stack_buf.ptr(), 0x48, val_28);
            f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x48);
            detail::writeField<u32>(stack_buf.ptr(), 0x44, val_29);
            f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x44);
            detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_30);
            f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_32);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_31);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_33);
            f32 fmv_37 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                   static_cast<f64>(static_cast<f32>(fval_31 * fval_31)))))))) >
                  static_cast<f64>(0.0f))) {
                fmv_37 = static_cast<f32>(
                    std::fma(static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                 static_cast<f64>(static_cast<f32>(fval_31 * fval_31)))))));
            } else {
                f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_34 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_32),
                                                          static_cast<f64>(fval_32),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_31 * fval_31))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_32),
                                                          static_cast<f64>(fval_32),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_31 * fval_31))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                        static_cast<f64>(static_cast<f32>(fval_31 * fval_31)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_31 * fval_31))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_35 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_32),
                                                          static_cast<f64>(fval_32),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_31 * fval_31))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_32),
                                                          static_cast<f64>(fval_32),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_31 * fval_31))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                        static_cast<f64>(static_cast<f32>(fval_31 * fval_31)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_31 * fval_31))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_36 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_32),
                                                          static_cast<f64>(fval_32),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_31 * fval_31))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_32),
                                                          static_cast<f64>(fval_32),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_31 * fval_31))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                        static_cast<f64>(static_cast<f32>(fval_31 * fval_31)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_31 * fval_31))))))))))) *
                                0.5f))));
                fmv_37 = static_cast<f32>(
                    static_cast<f32>(
                        std::fma(static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                     static_cast<f64>(static_cast<f32>(fval_31 * fval_31))))))) *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_31 * fval_31))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_31 * fval_31))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                    static_cast<f64>(static_cast<f32>(fval_31 * fval_31)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_33), static_cast<f64>(fval_33),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_32), static_cast<f64>(fval_32),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_31 * fval_31))))))))))) *
                            0.5f)));
            }
            u32 val_38 = detail::readField<u32>(self, 0x2c);
            if (!(!(static_cast<f64>(fmv_37) < static_cast<f64>(1.1920929e-07f)))) {
                f32 gfval_39 = detail::readGlobal<f32>(0x10549de8u);
                f32 gfval_40 = detail::readGlobal<f32>(0x10549decu);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_39);
                f32 gfval_41 = detail::readGlobal<f32>(0x10549df0u);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_40);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_41);
            }
            u32 val_42 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0x60, val_42);
            u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_43);
            detail::writeField<u32>(stack_buf.ptr(), 0x64, val_44);
            u32 val_45 = detail::readField<u32>(detail::globalPtr(val_38), 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_45);
            u32 val_46 = detail::readField<u32>(detail::globalPtr(val_38), 0x4);
            u32 val_47 = detail::readField<u32>(self, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_46);
            u32 val_48 = detail::readField<u32>(detail::globalPtr(val_38), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_48);
            f32 fval_49 = detail::readField<f32>(detail::globalPtr(val_47), 0x204);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_49);
            f32 fval_50 = detail::readField<f32>(detail::globalPtr(val_47), 0x214);
            f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_50);
            f32 fval_53 = detail::readField<f32>(detail::globalPtr(val_47), 0x224);
            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_53);
            u32 val_55 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            u32 val_56 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            detail::writeField<u32>(stack_buf.ptr(), 0x58, val_55);
            f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x58);
            detail::writeField<u32>(stack_buf.ptr(), 0x54, val_57);
            detail::writeField<u32>(stack_buf.ptr(), 0x50, val_56);
            f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x50);
            f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x54);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_54 - fval_58));
            detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_51 - fval_59));
            detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_52 - fval_60));
            botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x5c));
            f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                   static_cast<f64>(static_cast<f32>(fval_61 * fval_61)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x1c,
                    static_cast<f32>(
                        fval_64 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_62),
                                                          static_cast<f64>(fval_62),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_61 * fval_61))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_62),
                                                          static_cast<f64>(fval_62),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_61 * fval_61))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                        static_cast<f64>(static_cast<f32>(fval_61 * fval_61)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_61 * fval_61))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x14,
                    static_cast<f32>(
                        fval_65 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_62),
                                                          static_cast<f64>(fval_62),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_61 * fval_61))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_62),
                                                          static_cast<f64>(fval_62),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_61 * fval_61))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                        static_cast<f64>(static_cast<f32>(fval_61 * fval_61)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_61 * fval_61))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x18,
                    static_cast<f32>(
                        fval_66 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_62),
                                                          static_cast<f64>(fval_62),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_61 * fval_61))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_62),
                                                          static_cast<f64>(fval_62),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_61 * fval_61))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                        static_cast<f64>(static_cast<f32>(fval_61 * fval_61)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_63), static_cast<f64>(fval_63),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_62), static_cast<f64>(fval_62),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_61 * fval_61))))))))))) *
                                0.5f))));
            }
            u32 val_68 = detail::readField<u32>(self, 0x10);
            f32 fval_69 = detail::readField<f32>(detail::globalPtr(val_68), 0x0);
            botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x54),
                                  detail::addOffset(stack_buf.ptr(), 0x14),
                                  detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u, 0.0799999982f,
                                  fval_69, static_cast<f32>(fval_69 * 0.100000001f));
            botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x54), res_11);
            f32 gfval_71 = detail::readGlobal<f32>(0x10549decu);
            f32 gfval_72 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_73 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0x3c, (-(gfval_71)));
            u32 val_74 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
            detail::writeField<f32>(stack_buf.ptr(), 0x38, (-(gfval_72)));
            u32 val_75 = detail::readField<u32>(stack_buf.ptr(), 0x38);
            detail::writeField<f32>(stack_buf.ptr(), 0x40, (-(gfval_73)));
            u32 val_76 = detail::readField<u32>(stack_buf.ptr(), 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0x68, val_75);
            detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_74);
            detail::writeField<u32>(stack_buf.ptr(), 0x70, val_76);
            botw::abi::call<void>(0x02b73c60u, res_11, detail::addOffset(stack_buf.ptr(), 0x68),
                                  0.75f);
        }
    }
}
BOTW_EXPORT(0x022a35a8, &action_IgniteGrabAndShoot_calc__022a35a8);

void action_IgniteThreeActorAttack_calc__022a4308(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234498cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    if (!(val_3 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
        u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x022a3decu, self);
            u8 flag_5 = detail::readField<u8>(self, 0x48);
            detail::writeField<u8>(self, 0x48, static_cast<u8>((static_cast<u32>(flag_5) + 0x1u)));
        }
    }
}
BOTW_EXPORT(0x022a4308, &action_IgniteThreeActorAttack_calc__022a4308);

void action_IgniteToTarget_calc__022a54c0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234498cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x47u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 res_5 = detail::vcallAt<u32>(self, 0xc, 0x104);
        botw::abi::call<void>(0x022a4ff8u, self, res_5);
    }
}
BOTW_EXPORT(0x022a54c0, &action_IgniteToTarget_calc__022a54c0);

void action_JumpMove_calc__022be958(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xc0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 res_3 = botw::abi::call<u32>(0x0344a570u, res_2);
        if (res_3 == 0x0u) {
            detail::writeField<u8>(detail::addOffset(self, 0x5d), 0x0, static_cast<u8>(0x1u));
        } else {
            u8 flag_4 = detail::readField<u8>(self, 0x5d);
            if (static_cast<u32>(flag_4) == 0x0u) {
                u8 flag_5 = detail::readField<u8>(self, 0x5c);
                if (!(static_cast<u32>(flag_5) == 0x0u)) {
                    u32 val_6 = detail::readField<u32>(self, 0x58);
                    detail::writeField<u32>(self, 0x58, (val_6 + 0x1u));
                    if (!(static_cast<s32>((val_6 + 0x1u)) <= static_cast<s32>(0x5u))) {
                        detail::writeField<u8>(self, 0x5c, static_cast<u8>(0x0u));
                        detail::writeField<u8>(detail::addOffset(self, 0x5d), 0x0,
                                               static_cast<u8>(0x1u));
                    }
                }
            } else {
                detail::writeField<u8>(self, 0x5e, static_cast<u8>(0x1u));
            }
        }
        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x2c));
        u32 res_7 = botw::abi::call<u32>(0x0379253cu, detail::addOffset(self, 0x2c), 0.0f);
        if (!(res_7 == 0x0u)) {
            f32 fval_8 = detail::readField<f32>(self, 0x54);
            if (!(!(static_cast<f64>(fval_8) > static_cast<f64>(0.0f)))) {
                f32 fval_9 = detail::readField<f32>(self, 0x50);
                botw::abi::call<void>(0x03448b44u, res_2, fval_9);
                f32 fval_10 = detail::readField<f32>(self, 0x54);
                botw::abi::call<void>(0x0344e840u, res_2, fval_10);
                botw::abi::call<void>(0x0344a3e8u, res_2, 0x1u);
                detail::writeField<u32>(self, 0x58, 0x0u);
                detail::writeField<u8>(self, 0x5c, static_cast<u8>(0x1u));
            }
        }
        u32 val_13 = detail::readField<u32>(detail::globalPtr(res_2), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_13);
        u32 val_14 = detail::readField<u32>(detail::globalPtr(res_2), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_14);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(res_2), 0x3c);
        f32 fval_16 = detail::readField<f32>(self, 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_15);
        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_17);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_18);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_16);
        f32 fval_19 = detail::readField<f32>(self, 0x4c);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_19);
        f32 fmv_24 = 0.0f;
        f32 fmv_25 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                           static_cast<f64>(static_cast<f32>(fval_17 * fval_17))))) >
              static_cast<f64>(0.0f))) {
            fmv_24 = fval_16;
            fmv_25 = fval_19;
        } else {
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_20 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                         static_cast<f64>(static_cast<f32>(fval_17 * fval_17))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                    static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_21 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17)))))))) *
                                static_cast<f32>(
                                    (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_17 * fval_17)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                         static_cast<f64>(static_cast<f32>(fval_17 * fval_17))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_18), static_cast<f64>(fval_18),
                                    static_cast<f64>(static_cast<f32>(fval_17 * fval_17)))))))) *
                            0.5f))));
            fmv_24 = fval_23;
            fmv_25 = fval_22;
        }
        if (!(!(static_cast<f64>(static_cast<f32>(
                    std::fma(static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                             static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25))))) >
                static_cast<f64>(0.0f)))) {
            f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_26 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                         static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                        static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                         static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                     static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25)))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x20,
                static_cast<f32>(
                    fval_27 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                         static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25)))))))) *
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                        static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25)))))))))),
                            static_cast<f64>(static_cast<f32>(
                                std::fma(static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                         static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fmv_24), static_cast<f64>(fmv_24),
                                     static_cast<f64>(static_cast<f32>(fmv_25 * fmv_25)))))))) *
                            0.5f))));
        }
        f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        const f32 dot_39 = detail::dotProduct(detail::addOffset(stack_buf.ptr(), 0x8),
                                              detail::addOffset(self, 0x44));
        botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(self, 0x44),
                              detail::addOffset(stack_buf.ptr(), 0x54));
        f32 res_39 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x54));
        f32 fres_40 = botw::abi::call<f32>(0x04210e90u, res_39, dot_39);
        if (!(static_cast<f64>(fres_40) > static_cast<f64>(0.261799395f))) {
            f32 fval_41 = detail::readField<f32>(self, 0x48);
            f32 fval_42 = detail::readField<f32>(self, 0x44);
            f32 fval_43 = detail::readField<f32>(self, 0x4c);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_43);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_42);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_41);
            if (!(static_cast<f64>(static_cast<f32>(
                      std::fma(static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                               static_cast<f64>(static_cast<f32>(std::fma(
                                   static_cast<f64>(fval_42), static_cast<f64>(fval_42),
                                   static_cast<f64>(static_cast<f32>(fval_41 * fval_41)))))))) >
                  static_cast<f64>(0.0f))) {
            } else {
                f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x10,
                    static_cast<f32>(
                        fval_44 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_42),
                                                          static_cast<f64>(fval_42),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_41 * fval_41))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_42),
                                                          static_cast<f64>(fval_42),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_41 * fval_41))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_42), static_cast<f64>(fval_42),
                                        static_cast<f64>(static_cast<f32>(fval_41 * fval_41)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_42), static_cast<f64>(fval_42),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_41 * fval_41))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0x8,
                    static_cast<f32>(
                        fval_45 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_42),
                                                          static_cast<f64>(fval_42),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_41 * fval_41))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_42),
                                                          static_cast<f64>(fval_42),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_41 * fval_41))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_42), static_cast<f64>(fval_42),
                                        static_cast<f64>(static_cast<f32>(fval_41 * fval_41)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_42), static_cast<f64>(fval_42),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_41 * fval_41))))))))))) *
                                0.5f))));
                detail::writeField<f32>(
                    stack_buf.ptr(), 0xc,
                    static_cast<f32>(
                        fval_46 *
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_42),
                                                          static_cast<f64>(fval_42),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_41 * fval_41))))))))))) *
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_42),
                                                          static_cast<f64>(fval_42),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_41 * fval_41))))))))))))),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_42), static_cast<f64>(fval_42),
                                        static_cast<f64>(static_cast<f32>(fval_41 * fval_41)))))))),
                                -static_cast<f64>(3.0f))) *
                            static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_43), static_cast<f64>(fval_43),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_42), static_cast<f64>(fval_42),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_41 * fval_41))))))))))) *
                                0.5f))));
            }
            botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x0344b2bcu, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        } else {
            detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x2c, 0.0f);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x28,
                static_cast<f32>(
                    0.261799395f *
                    static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(std::fma(
                             static_cast<f64>(fval_32), static_cast<f64>(fval_33),
                             -static_cast<f64>(static_cast<f32>(fval_28 * fval_29)))))) >= 0.0
                             ? (static_cast<f64>(1.0f))
                             : (static_cast<f64>(-1.0f))))));
            botw::abi::call<void>(0x020344ecu, detail::addOffset(stack_buf.ptr(), 0x30),
                                  detail::addOffset(stack_buf.ptr(), 0x24));
            f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x40);
            f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
            f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
            f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x38);
            f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x48);
            f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x44);
            f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x50);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_58), static_cast<f64>(fval_59),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_53), static_cast<f64>(fval_56),
                                 static_cast<f64>(static_cast<f32>(fval_51 * fval_52))))))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_61), static_cast<f64>(fval_59),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_57), static_cast<f64>(fval_56),
                                 static_cast<f64>(static_cast<f32>(fval_54 * fval_52))))))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_62), static_cast<f64>(fval_59),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_60), static_cast<f64>(fval_56),
                                 static_cast<f64>(static_cast<f32>(fval_55 * fval_52))))))));
            botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x0344b2bcu, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        }
    }
}
BOTW_EXPORT(0x022be958, &action_JumpMove_calc__022be958);

void action_KeepStandingPosture_calc__022c2de8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    botw::abi::call<void>(0x03488a30u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, 0.0f);
    botw::abi::call<void>(0x0348bea8u, val_2, detail::addOffset(stack_buf.ptr(), 0x38),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x03489868u, val_2, detail::addOffset(stack_buf.ptr(), 0x38),
                          1.1920929e-07f);
}
BOTW_EXPORT(0x022c2de8, &action_KeepStandingPosture_calc__022c2de8);

void action_LargeDamage_calc__022cde70(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x38);
    if (val_1 < 0x1u) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
        if (res_3 == 0x0u) {
            return;
        } else {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x14));
            f32 fval_4 = detail::readField<f32>(self, 0x14);
            if (static_cast<f64>(fval_4) > static_cast<f64>(1.1920929e-07f)) {
                botw::abi::call<void>(0x02b744a0u, res_3, 0.850000024f);
                botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x20), 0.899999976f);
                botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x20));
                botw::abi::call<void>(0x02b63230u, res_3, detail::addOffset(self, 0x2c));
                f32 fval_7 = detail::readField<f32>(self, 0x20);
                botw::abi::call<void>(0x03448b44u, res_3, static_cast<f32>(fval_7 * 30.0f));
                return;
            } else {
                botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x20), 0.0f);
                botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x20));
                botw::abi::call<void>(0x037946f0u, self, 0x10076d84u, 0x0u, 0x0u, 0x0u, -1.0f);
                botw::abi::call<void>(0x0344a3e8u, res_3, 0x1u);
                botw::abi::call<void>(0x02b744a0u, res_3, 0.0f);
                u32 val_11 = detail::readField<u32>(self, 0x38);
                detail::writeField<u32>(self, 0x38, (val_11 + 0x1u));
                botw::abi::call<void>(0x02b63230u, res_3, detail::addOffset(self, 0x2c));
                f32 fval_12 = detail::readField<f32>(self, 0x20);
                botw::abi::call<void>(0x03448b44u, res_3, static_cast<f32>(fval_12 * 30.0f));
                return;
            }
        }
    } else {
        if (val_1 == 0x1u) {
            u32 res_13 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
            if (!(res_13 == 0x0u)) {
                detail::setFinished(self);
            }
            return;
        } else {
            return;
        }
    }
}
BOTW_EXPORT(0x022cde70, &action_LargeDamage_calc__022cde70);

void action_LastBossThunderAppear_calc__022e04c4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c19940u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10078b88u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
        botw::abi::call<void>(0x02c19c50u, val_3, detail::addOffset(stack_buf.ptr(), 0xc));
    }
    botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x24));
    f32 fval_6 = detail::readField<f32>(self, 0x24);
    if (!(static_cast<f64>(fval_6) > static_cast<f64>(1.1920929e-07f))) {
        u32 val_7 = detail::readField<u32>(self, 0x0);
        u32 res_8 = botw::abi::call<u32>(0x0378af6cu, val_7);
        u32 gval_9 = detail::readGlobal<u32>(0x10485cd8u);
        if (!(gval_9 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10078b60u);
        }
        u32 mval_12 = 0u;
        if (res_8 == 0x0u) {
            mval_12 = 0x0u;
        } else {
            u32 res_10 = detail::vcallAt<u32>(detail::globalPtr(res_8), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_11 = 0u;
            if (res_10 != 0x0u) {
                mval_11 = res_8;
            } else {
                mval_11 = 0x0u;
            }
            mval_12 = mval_11;
        }
        if (!(mval_12 == 0x0u)) {
            u32 res_13 = detail::vcallAt<u32>(detail::globalPtr(mval_12), 0xe8, 0x404);
            if (!(res_13 == 0x0u)) {
                u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(res_13), 0x0, 0x1c);
                if (!(res_14 != 0x0u)) {
                    u32 val_15 = detail::readField<u32>(self, 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8000004u);
                    u32 val_16 = detail::readField<u32>(detail::globalPtr(mval_12), 0x3d8);
                    botw::abi::call<void>(0x03799f3cu, val_15, val_16,
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x1u);
                }
            }
            u32 val_18 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x0378b1f0u, val_18, 0x0u);
        }
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x022e04c4, &action_LastBossThunderAppear_calc__022e04c4);

void action_LynelBreathMove_calc__022ec14c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b460c8u, detail::addOffset(self, 0x1c),
                          detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_9 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339e0c0u, val_9, detail::addOffset(self, 0x10));
    detail::writeField<u8>(self, 0xc4, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x022ec14c, &action_LynelBreathMove_calc__022ec14c);

void action_LynelNavMeshMove_calc__022ede00(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x032ca9bcu, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x16c);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
        u32 val_5 = detail::readField<u32>(self, 0x40);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_4);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_7);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_10);
        f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_5), 0x4);
        f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_13 - fval_11));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_14 - fval_12));
        f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_5), 0x8);
        u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_16 - fval_15));
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_18);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_17);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
        u32 mval_22 = 0u;
        f32 fmv_23 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                           static_cast<f64>(static_cast<f32>(fval_19 * fval_19))))) >
              static_cast<f64>(0.0f))) {
            mval_22 = val_3;
            fmv_23 =
                static_cast<f32>(std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                          static_cast<f64>(static_cast<f32>(fval_19 * fval_19))));
        } else {
            u32 val_21 = detail::readField<u32>(self, 0x0);
            mval_22 = val_21;
            fmv_23 = static_cast<f32>(
                static_cast<f32>(std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                          static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>((
                                1.0 /
                                std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(fval_19 * fval_19)))))))) *
                            static_cast<f32>(
                                (1.0 /
                                 std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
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
                        0.5f)));
        }
        botw::abi::call<void>(0x02b3bb08u, detail::addOffset(self, 0x44), mval_22, (res_2 + 0x1fcu),
                              fmv_23);
    }
}
BOTW_EXPORT(0x022ede00, &action_LynelNavMeshMove_calc__022ede00);

void action_MagneGearGrabbed_calc__022f35c4(ksys::act::ai::ActionBase* self) {
    f32 fval_1 = detail::readField<f32>(self, 0x18);
    if (!(static_cast<f64>(fval_1) > static_cast<f64>(1.1920929e-07f))) {
        botw::abi::call<void>(0x022f3014u, self);
        botw::abi::call<void>(0x022f3314u, self);
    } else {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
        f32 fval_4 = detail::readField<f32>(self, 0x18);
        if (!(static_cast<f64>(fval_4) > static_cast<f64>(1.1920929e-07f))) {
            botw::abi::call<void>(0x022f3014u, self);
            botw::abi::call<void>(0x022f3314u, self);
        }
    }
}
BOTW_EXPORT(0x022f35c4, &action_MagneGearGrabbed_calc__022f35c4);

void action_MoveByAnimeDrivenToTarget_calc__022fbc88(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x120u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_4);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (detail::addOffset(self, 0x34) == nullptr) {
        return;
    } else {
        if (val_5 == 0x0u) {
            return;
        } else {
            u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_1);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
            if (res_6 == 0x0u) {
                if (!(val_7 == 0x0u)) {
                    botw::abi::call<void>(0x0348961cu, val_7,
                                          detail::addOffset(stack_buf.ptr(), 0x90));
                    u32 res_9 = botw::abi::call<u32>(0x0370eda4u, val_5);
                    u32 val_10 = detail::readField<u32>(detail::globalPtr(res_9), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_10);
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(res_9), 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_11);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(res_9), 0x8);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
                    u32 res_13 = botw::abi::call<u32>(0x0370edecu, val_5);
                    f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x98);
                    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x94);
                    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x90);
                    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
                    u32 val_21 = detail::readField<u32>(detail::globalPtr(res_13), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_21);
                    u32 val_22 = detail::readField<u32>(detail::globalPtr(res_13), 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_22);
                    u32 val_23 = detail::readField<u32>(detail::globalPtr(res_13), 0x8);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x5c,
                        static_cast<f32>(std::fma(
                            static_cast<f64>(fval_20), static_cast<f64>(fval_17),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_19),
                                -static_cast<f64>(static_cast<f32>(fval_14 * fval_15))))))));
                    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_23);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x60,
                        static_cast<f32>(std::fma(
                            static_cast<f64>(fval_20), static_cast<f64>(fval_15),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_17),
                                -static_cast<f64>(static_cast<f32>(fval_18 * fval_19))))))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0xc,
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                -std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_19),
                                          -static_cast<f64>(static_cast<f32>(-std::fma(
                                              static_cast<f64>(fval_16), static_cast<f64>(fval_15),
                                              -static_cast<f64>(
                                                  (-(static_cast<f32>(fval_18 * fval_17)))))))))),
                            static_cast<f64>(fval_16),
                            -static_cast<f64>(static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_15),
                                        -static_cast<f64>(
                                            static_cast<f32>(fval_16 * fval_17)))))))),
                                static_cast<f64>(fval_18),
                                -static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_17),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_19),
                                            -static_cast<f64>(
                                                static_cast<f32>(fval_14 * fval_15)))))))),
                                    static_cast<f64>(fval_14),
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_15),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_14),
                                                         static_cast<f64>(fval_17),
                                                         -static_cast<f64>(static_cast<f32>(
                                                             fval_18 * fval_19))))))) *
                                        fval_20)))))))))));
                    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x40);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x8,
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                -std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_19),
                                          -static_cast<f64>(static_cast<f32>(-std::fma(
                                              static_cast<f64>(fval_16), static_cast<f64>(fval_15),
                                              -static_cast<f64>(
                                                  (-(static_cast<f32>(fval_18 * fval_17)))))))))),
                            static_cast<f64>(fval_18),
                            -static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_20), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_18), static_cast<f64>(fval_15),
                                        -static_cast<f64>(
                                            static_cast<f32>(fval_16 * fval_17)))))))),
                                static_cast<f64>(fval_16),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_17),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_16), static_cast<f64>(fval_19),
                                            -static_cast<f64>(
                                                static_cast<f32>(fval_14 * fval_15)))))))),
                                    static_cast<f64>(fval_20),
                                    -static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_15),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_14),
                                                         static_cast<f64>(fval_17),
                                                         -static_cast<f64>(static_cast<f32>(
                                                             fval_18 * fval_19))))))) *
                                        fval_14)))))))))));
                    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x38);
                    f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x64,
                        static_cast<f32>(std::fma(
                            static_cast<f64>(fval_20), static_cast<f64>(fval_19),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_18), static_cast<f64>(fval_15),
                                -static_cast<f64>(static_cast<f32>(fval_16 * fval_17))))))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x68,
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_19),
                            -static_cast<f64>(static_cast<f32>(-std::fma(
                                static_cast<f64>(fval_16), static_cast<f64>(fval_15),
                                -static_cast<f64>((-(static_cast<f32>(fval_18 * fval_17))))))))));
                    detail::writeField<f32>(stack_buf.ptr(), 0x8,
                                            static_cast<f32>(fval_25 * 30.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                            static_cast<f32>(fval_26 * 30.0f));
                    u32 val_29 = detail::readField<u32>(self, 0x30);
                    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                    detail::writeField<f32>(stack_buf.ptr(), 0x38,
                                            static_cast<f32>(fval_27 * 30.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x3c,
                                            static_cast<f32>(fval_28 * 30.0f));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x10,
                        static_cast<f32>(
                            static_cast<f32>(-std::fma(
                                static_cast<f64>(static_cast<f32>(-std::fma(
                                    static_cast<f64>(fval_14), static_cast<f64>(fval_19),
                                    -static_cast<f64>(static_cast<f32>(-std::fma(
                                        static_cast<f64>(fval_16), static_cast<f64>(fval_15),
                                        -static_cast<f64>(
                                            (-(static_cast<f32>(fval_18 * fval_17)))))))))),
                                static_cast<f64>(fval_14),
                                -static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_19),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_18), static_cast<f64>(fval_15),
                                            -static_cast<f64>(
                                                static_cast<f32>(fval_16 * fval_17)))))))),
                                    static_cast<f64>(fval_20),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_20), static_cast<f64>(fval_15),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_14),
                                                         static_cast<f64>(fval_17),
                                                         -static_cast<f64>(static_cast<f32>(
                                                             fval_18 * fval_19)))))))),
                                        static_cast<f64>(fval_18),
                                        -static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_20),
                                                         static_cast<f64>(fval_17),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_16),
                                                             static_cast<f64>(fval_19),
                                                             -static_cast<f64>(static_cast<f32>(
                                                                 fval_14 * fval_15))))))) *
                                            fval_16)))))))))) *
                            30.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x40,
                                            static_cast<f32>(fval_24 * 30.0f));
                    f32 fval_31 = detail::readField<f32>(detail::globalPtr(val_29), 0x4);
                    detail::writeField<f32>(stack_buf.ptr(), 0x2c, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                            static_cast<f32>(fval_31 - fval_30));
                    f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                    f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                    detail::writeField<f32>(stack_buf.ptr(), 0x34, 0.0f);
                    detail::writeField<f32>(stack_buf.ptr(), 0x2c,
                                            static_cast<f32>(fval_32 * 30.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x30,
                                            static_cast<f32>(fval_33 * 30.0f));
                    f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    detail::writeField<f32>(stack_buf.ptr(), 0x78,
                                            static_cast<f32>(static_cast<f32>(fval_25 * 30.0f) +
                                                             static_cast<f32>(fval_32 * 30.0f)));
                    detail::writeField<f32>(stack_buf.ptr(), 0x7c,
                                            static_cast<f32>(static_cast<f32>(fval_26 * 30.0f) +
                                                             static_cast<f32>(fval_33 * 30.0f)));
                    u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x78);
                    detail::writeField<f32>(stack_buf.ptr(), 0x80, fval_34);
                    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x80);
                    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
                    detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_35);
                    detail::writeField<u32>(stack_buf.ptr(), 0xd4, val_37);
                    detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_36);
                    botw::abi::call<void>(0x03489708u, val_7,
                                          detail::addOffset(stack_buf.ptr(), 0xd0), 1.1920929e-07f);
                    botw::abi::call<void>(0x03489868u, val_7,
                                          detail::addOffset(stack_buf.ptr(), 0x38), 1.1920929e-07f);
                    u32 val_39 = detail::readField<u32>(self, 0x30);
                    f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                    f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_39), 0x0);
                    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_39), 0x4);
                    f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                    f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    detail::writeField<f32>(stack_buf.ptr(), 0x84,
                                            static_cast<f32>(fval_42 - fval_40));
                    detail::writeField<f32>(stack_buf.ptr(), 0x88,
                                            static_cast<f32>(fval_43 - fval_41));
                    f32 fval_47 = detail::readField<f32>(detail::globalPtr(val_39), 0x8);
                    u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x84);
                    u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x88);
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_48);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8c,
                                            static_cast<f32>(fval_47 - fval_44));
                    u32 val_50 = detail::readField<u32>(stack_buf.ptr(), 0x8c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_50);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_49);
                    if (static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_46), static_cast<f64>(fval_46),
                                     static_cast<f64>(static_cast<f32>(fval_45 * fval_45))))) >
                        static_cast<f64>(0.0f)) {
                        f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                        f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                        f32 fval_53 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_53), static_cast<f64>(fval_53),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_52), static_cast<f64>(fval_52),
                                      static_cast<f64>(static_cast<f32>(fval_51 * fval_51)))))))) >
                              static_cast<f64>(0.0f))) {
                        } else {
                            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                            f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                            f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x1c,
                                static_cast<f32>(
                                    fval_54 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_53),
                                                         static_cast<f64>(fval_53),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_52),
                                                             static_cast<f64>(fval_52),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_51 * fval_51)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))) *
                                                static_cast<f32>(
                                                    static_cast<f32>(
                                                        static_cast<f32>(-std::fma(
                                                            static_cast<f64>(static_cast<f32>(
                                                                static_cast<f32>(
                                                                    (1.0 /
                                                                     std::sqrt(static_cast<f64>(
                                                                         static_cast<f32>(std::fma(
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<
                                                                                 f64>(static_cast<
                                                                                      f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))) *
                                                                static_cast<f32>(
                                                                    (1.0 /
                                                                     std::sqrt(static_cast<f64>(
                                                                         static_cast<f32>(std::fma(
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<
                                                                                 f64>(static_cast<
                                                                                      f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))))),
                                                            static_cast<
                                                                f64>(static_cast<f32>(std::fma(
                                                                static_cast<f64>(fval_46),
                                                                static_cast<f64>(fval_46),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_45 * fval_45))))),
                                                            -static_cast<f64>(3.0f))) *
                                                        static_cast<f32>(
                                                            static_cast<f32>(
                                                                (1.0 /
                                                                 std::sqrt(static_cast<f64>(
                                                                     static_cast<f32>(std::fma(
                                                                         static_cast<f64>(fval_46),
                                                                         static_cast<f64>(fval_46),
                                                                         static_cast<f64>(
                                                                             static_cast<f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))) *
                                                            0.5f)) *
                                                    static_cast<f32>(
                                                        std::fma(static_cast<f64>(fval_46),
                                                                 static_cast<f64>(fval_46),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_45 * fval_45)))))) *
                                            0.5f))));
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x14,
                                static_cast<f32>(
                                    fval_55 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_53),
                                                         static_cast<f64>(fval_53),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_52),
                                                             static_cast<f64>(fval_52),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_51 * fval_51)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))) *
                                                static_cast<f32>(
                                                    static_cast<f32>(
                                                        static_cast<f32>(-std::fma(
                                                            static_cast<f64>(static_cast<f32>(
                                                                static_cast<f32>(
                                                                    (1.0 /
                                                                     std::sqrt(static_cast<f64>(
                                                                         static_cast<f32>(std::fma(
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<
                                                                                 f64>(static_cast<
                                                                                      f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))) *
                                                                static_cast<f32>(
                                                                    (1.0 /
                                                                     std::sqrt(static_cast<f64>(
                                                                         static_cast<f32>(std::fma(
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<
                                                                                 f64>(static_cast<
                                                                                      f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))))),
                                                            static_cast<
                                                                f64>(static_cast<f32>(std::fma(
                                                                static_cast<f64>(fval_46),
                                                                static_cast<f64>(fval_46),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_45 * fval_45))))),
                                                            -static_cast<f64>(3.0f))) *
                                                        static_cast<f32>(
                                                            static_cast<f32>(
                                                                (1.0 /
                                                                 std::sqrt(static_cast<f64>(
                                                                     static_cast<f32>(std::fma(
                                                                         static_cast<f64>(fval_46),
                                                                         static_cast<f64>(fval_46),
                                                                         static_cast<f64>(
                                                                             static_cast<f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))) *
                                                            0.5f)) *
                                                    static_cast<f32>(
                                                        std::fma(static_cast<f64>(fval_46),
                                                                 static_cast<f64>(fval_46),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_45 * fval_45)))))) *
                                            0.5f))));
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x18,
                                static_cast<f32>(
                                    fval_56 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_53),
                                                         static_cast<f64>(fval_53),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_52),
                                                             static_cast<f64>(fval_52),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_51 * fval_51)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(fval_53),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(fval_52),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_51 * fval_51))))))))))) *
                                                static_cast<f32>(
                                                    static_cast<f32>(
                                                        static_cast<f32>(-std::fma(
                                                            static_cast<f64>(static_cast<f32>(
                                                                static_cast<f32>(
                                                                    (1.0 /
                                                                     std::sqrt(static_cast<f64>(
                                                                         static_cast<f32>(std::fma(
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<
                                                                                 f64>(static_cast<
                                                                                      f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))) *
                                                                static_cast<f32>(
                                                                    (1.0 /
                                                                     std::sqrt(static_cast<f64>(
                                                                         static_cast<f32>(std::fma(
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<f64>(
                                                                                 fval_46),
                                                                             static_cast<
                                                                                 f64>(static_cast<
                                                                                      f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))))),
                                                            static_cast<
                                                                f64>(static_cast<f32>(std::fma(
                                                                static_cast<f64>(fval_46),
                                                                static_cast<f64>(fval_46),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_45 * fval_45))))),
                                                            -static_cast<f64>(3.0f))) *
                                                        static_cast<f32>(
                                                            static_cast<f32>(
                                                                (1.0 /
                                                                 std::sqrt(static_cast<f64>(
                                                                     static_cast<f32>(std::fma(
                                                                         static_cast<f64>(fval_46),
                                                                         static_cast<f64>(fval_46),
                                                                         static_cast<f64>(
                                                                             static_cast<f32>(
                                                                                 fval_45 *
                                                                                 fval_45)))))))) *
                                                            0.5f)) *
                                                    static_cast<f32>(
                                                        std::fma(static_cast<f64>(fval_46),
                                                                 static_cast<f64>(fval_46),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_45 * fval_45)))))) *
                                            0.5f))));
                        }
                    } else {
                        f32 fval_58 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                        f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                        f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_60), static_cast<f64>(fval_60),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_59), static_cast<f64>(fval_59),
                                      static_cast<f64>(static_cast<f32>(fval_58 * fval_58)))))))) >
                              static_cast<f64>(0.0f))) {
                        } else {
                            f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                            f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                            f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x1c,
                                static_cast<f32>(
                                    fval_61 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_60),
                                                         static_cast<f64>(fval_60),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_59),
                                                             static_cast<f64>(fval_59),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_58 * fval_58)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))) *
                                                static_cast<f32>(
                                                    0.0f * static_cast<f32>(std::fma(
                                                               static_cast<f64>(fval_46),
                                                               static_cast<f64>(fval_46),
                                                               static_cast<f64>(static_cast<f32>(
                                                                   fval_45 * fval_45)))))) *
                                            0.5f))));
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x14,
                                static_cast<f32>(
                                    fval_62 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_60),
                                                         static_cast<f64>(fval_60),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_59),
                                                             static_cast<f64>(fval_59),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_58 * fval_58)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))) *
                                                static_cast<f32>(
                                                    0.0f * static_cast<f32>(std::fma(
                                                               static_cast<f64>(fval_46),
                                                               static_cast<f64>(fval_46),
                                                               static_cast<f64>(static_cast<f32>(
                                                                   fval_45 * fval_45)))))) *
                                            0.5f))));
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x18,
                                static_cast<f32>(
                                    fval_63 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_60),
                                                         static_cast<f64>(fval_60),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_59),
                                                             static_cast<f64>(fval_59),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_58 * fval_58)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(fval_60),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(fval_59),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_58 * fval_58))))))))))) *
                                                static_cast<f32>(
                                                    0.0f * static_cast<f32>(std::fma(
                                                               static_cast<f64>(fval_46),
                                                               static_cast<f64>(fval_46),
                                                               static_cast<f64>(static_cast<f32>(
                                                                   fval_45 * fval_45)))))) *
                                            0.5f))));
                        }
                    }
                    detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10263a00u);
                    detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0xffffu);
                    detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x3716640u);
                    u32 res_67 = botw::abi::call<u32>(
                        0x0370f4fcu, val_5, 0x18u, detail::addOffset(stack_buf.ptr(), 0xa8),
                        detail::addOffset(stack_buf.ptr(), 0xa0), 0x1u);
                    if (!(res_67 != 0x0u)) {
                        f32 fval_68 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
                        detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_68);
                        f32 fval_69 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
                        u32 val_70 = detail::readField<u32>(self, 0x2c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_69);
                        f32 fval_71 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
                        u32 val_72 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                        detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_71);
                        u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_72);
                        u32 val_74 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                        detail::writeField<u32>(stack_buf.ptr(), 0xe4, val_73);
                        detail::writeField<u32>(stack_buf.ptr(), 0xdc, val_74);
                        f32 fval_75 = detail::readField<f32>(detail::globalPtr(val_70), 0x0);
                        botw::abi::call<void>(0x02000db0u, detail::addOffset(self, 0x34), val_5,
                                              detail::addOffset(stack_buf.ptr(), 0x14),
                                              detail::addOffset(stack_buf.ptr(), 0xdc), fval_75);
                    }
                }
                return;
            } else {
                botw::abi::call<void>(0x0330970cu, val_5, res_6, 1.0f);
                u32 res_76 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x16c);
                if (res_76 == 0x0u) {
                    u32 val_77 = detail::readField<u32>(self, 0x30);
                    f32 fval_78 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_79 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                    f32 fval_80 = detail::readField<f32>(detail::globalPtr(val_77), 0x0);
                    f32 fval_81 = detail::readField<f32>(detail::globalPtr(val_77), 0x4);
                    u32 val_82 = detail::readField<u32>(self, 0x2c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x6c,
                                            static_cast<f32>(fval_80 - fval_78));
                    detail::writeField<f32>(stack_buf.ptr(), 0x70,
                                            static_cast<f32>(fval_81 - fval_79));
                    f32 fval_83 = detail::readField<f32>(detail::globalPtr(val_77), 0x8);
                    u32 val_84 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
                    u32 val_85 = detail::readField<u32>(stack_buf.ptr(), 0x70);
                    detail::writeField<u32>(stack_buf.ptr(), 0xb8, val_84);
                    detail::writeField<f32>(stack_buf.ptr(), 0x74,
                                            static_cast<f32>(fval_83 - fval_4));
                    u32 val_86 = detail::readField<u32>(stack_buf.ptr(), 0x74);
                    detail::writeField<u32>(stack_buf.ptr(), 0xbc, val_85);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc0, val_86);
                    f32 fval_87 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
                    detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_87);
                    f32 fval_88 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
                    u32 val_89 = detail::readField<u32>(stack_buf.ptr(), 0x44);
                    detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_88);
                    f32 fval_90 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
                    u32 val_91 = detail::readField<u32>(stack_buf.ptr(), 0x48);
                    detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_90);
                    u32 val_92 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc4, val_89);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc8, val_91);
                    detail::writeField<u32>(stack_buf.ptr(), 0xcc, val_92);
                    f32 fval_93 = detail::readField<f32>(detail::globalPtr(val_82), 0x0);
                    botw::abi::call<void>(0x02000db0u, detail::addOffset(self, 0x34), val_5,
                                          detail::addOffset(stack_buf.ptr(), 0xb8),
                                          detail::addOffset(stack_buf.ptr(), 0xc4), fval_93);
                    return;
                } else {
                    u32 val_94 = detail::readField<u32>(self, 0x2c);
                    f32 fval_95 = detail::readField<f32>(detail::globalPtr(val_94), 0x0);
                    botw::abi::call<void>(0x0200108cu, detail::addOffset(self, 0x34), val_5, res_76,
                                          res_6, fval_95);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x022fbc88, &action_MoveByAnimeDrivenToTarget_calc__022fbc88);

void action_MoveKeyFramed_calc__022fd280(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x14);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x4);
        u32 val_6 = detail::readField<u32>(self, 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_3), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_9);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_6), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_6), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                           static_cast<f64>(static_cast<f32>(
                               std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                        static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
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
                                            static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_7 * fval_7))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x8,
                static_cast<f32>(
                    fval_15 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_7 * fval_7))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_16 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_7 * fval_7))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_7 * fval_7))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_11), static_cast<f64>(fval_11),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))) *
                            0.5f))));
        }
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                               static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_21 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_18 * fval_18))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_18 * fval_18))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_22 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_18 * fval_18))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_18 * fval_18))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_23 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_18 * fval_18))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_18 * fval_18))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                    static_cast<f64>(static_cast<f32>(fval_18 * fval_18)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_20), static_cast<f64>(fval_20),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_19), static_cast<f64>(fval_19),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_18 * fval_18))))))))))) *
                            0.5f))));
        }
        u32 val_27 = detail::readField<u32>(self, 0x10);
        f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_27), 0x0);
        f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_27), 0x4);
        f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_27), 0x8);
        botw::abi::call<void>(0x03c7006cu, detail::addOffset(stack_buf.ptr(), 0x20), fval_28,
                              fval_29, fval_30);
        botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x5c));
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x60);
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_32);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_33);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x64);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_36);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_34);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_38);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_35);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_37);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_39);
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_40);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_41);
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_43);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_42);
        botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x20),
                              1.1920929e-07f);
    }
}
BOTW_EXPORT(0x022fd280, &action_MoveKeyFramed_calc__022fd280);

void action_MoveToHomeMtx_calc__022ff370(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x10);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
        if (static_cast<u32>(flag_4) == 0x0u) {
            botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                                  1.1920929e-07f);
        } else {
            botw::abi::call<void>(0x03c6fe5cu, (val_1 + 0x22cu),
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                                  1.1920929e-07f);
        }
    }
    u32 val_8 = detail::readField<u32>(self, 0x18);
    u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
    if (!(static_cast<u32>(flag_9) == 0x0u)) {
        botw::abi::call<void>(0x037b2d64u, val_1, 0x1u);
    }
    u32 val_11 = detail::readField<u32>(self, 0x14);
    u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_11), 0x0);
    if (!(static_cast<u32>(flag_12) == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x022ff370, &action_MoveToHomeMtx_calc__022ff370);

void action_NPCArmorProcessing_calc__0230d16c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(gfval_3)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(gfval_2)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 res_9 = botw::abi::call<u32>(0x02b746c0u, val_8, 0.0f);
    u8 flag_10 = detail::readField<u8>(self, 0x15);
    if (static_cast<u32>(flag_10) == 0x0u) {
        u32 val_11 = detail::readField<u32>(self, 0x10);
        u32 mval_13 = 0u;
        if (val_11 == 0x0u) {
            mval_13 = 0x2u;
        } else {
            u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x0);
            mval_13 = val_12;
        }
        u32 res_14 = botw::abi::call<u32>(0x03075e90u, res_9);
        if (res_14 == 0x0u) {
            botw::abi::call<void>(0x03075e6cu, mval_13);
            detail::writeField<u8>(self, 0x15, static_cast<u8>(0x1u));
        } else {
            botw::abi::call<void>(0x03075c08u, res_14);
            detail::writeField<u8>(self, 0x15, static_cast<u8>(0x1u));
        }
        return;
    } else {
        u32 res_15 = botw::abi::call<u32>(0x03075e90u, res_9);
        if (res_15 != 0x0u) {
            u32 res_16 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
            if (res_16 == 0x0u) {
                return;
            } else {
                botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                u32 res_18 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
                botw::abi::call<void>(0x02e1a9ccu, res_18, 0x0u);
                botw::abi::call<void>(0x02e1aafcu, detail::addOffset(stack_buf.ptr(), 0x10), 0x0u);
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_21);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                botw::abi::call<void>(0x02e1a490u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_23);
                botw::abi::call<void>(0x02e1ab1cu, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
                detail::setFinished(self);
                return;
            }
        } else {
            detail::setFinished(self);
            return;
        }
    }
}
BOTW_EXPORT(0x0230d16c, &action_NPCArmorProcessing_calc__0230d16c);

void action_NPCCloseHorseCustom_calc__0230ffa8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 res_9 = botw::abi::call<u32>(0x02b746c0u, val_8, 0.0f);
    u32 res_10 = botw::abi::call<u32>(0x03076c80u, res_9);
    if (!(res_10 != 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x0230ffa8, &action_NPCCloseHorseCustom_calc__0230ffa8);

void action_NPCDyeShopReception_calc__0231149c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u8 flag_10 = detail::readField<u8>(self, 0x10);
    if (static_cast<u32>(flag_10) != 0x0u) {
        u32 val_11 = detail::readField<u32>(self, 0x14);
        if (static_cast<s32>(val_11) <= static_cast<s32>(0x1u)) {
            detail::writeField<u32>(self, 0x14, (val_11 + 0x1u));
            return;
        } else {
            u32 res_12 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
            u32 mval_15 = 0u;
            if (res_12 == 0x0u) {
                mval_15 = res_12;
            } else {
                botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                u32 res_14 = botw::abi::call<u32>(0x02e1a9ecu, 0x0u, 0x0u);
                mval_15 = res_14;
            }
            u32 res_16 = botw::abi::call<u32>(0x03075f0cu, mval_15);
            if (res_16 != 0x0u) {
                return;
            } else {
                detail::setFinished(self);
                return;
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0231149c, &action_NPCDyeShopReception_calc__0231149c);

void action_NPCDyeShopSelectMaterial_calc__02311aa4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 gfval_1 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549df0u);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_1)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
    botw::abi::call<void>(0x02b74230u, val_4, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u32 val_10 = detail::readField<u32>(self, 0x10);
    if (static_cast<s32>(val_10) <= static_cast<s32>(0x1u)) {
        detail::writeField<u32>(self, 0x10, (val_10 + 0x1u));
        return;
    } else {
        u32 res_11 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
        u32 res_12 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
        u32 res_13 = botw::abi::call<u32>(0x03075f54u, res_12);
        if (res_13 == 0x0u) {
            if (!(res_12 == 0x0u)) {
                botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
            }
            detail::setFinished(self);
            return;
        } else {
            if (res_12 == 0x0u) {
                return;
            } else {
                if (res_11 != 0x0u) {
                    return;
                } else {
                    botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                    botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
                    detail::setFinished(self);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02311aa4, &action_NPCDyeShopSelectMaterial_calc__02311aa4);

void action_NPCHorseCustomReception_calc__02315d6c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u8 flag_10 = detail::readField<u8>(self, 0x14);
    if (static_cast<u32>(flag_10) != 0x0u) {
        u32 val_11 = detail::readField<u32>(self, 0x18);
        if (static_cast<s32>(val_11) <= static_cast<s32>(0x1u)) {
            detail::writeField<u32>(self, 0x18, (val_11 + 0x1u));
            return;
        } else {
            u32 res_12 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
            if (res_12 != 0x0u) {
                botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                u32 res_14 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
                botw::abi::call<void>(0x02e1a9ccu, res_14, 0x0u);
                botw::abi::call<void>(0x02e1aafcu, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
                u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_17);
                botw::abi::call<void>(0x02e1ab1cu, detail::addOffset(stack_buf.ptr(), 0x18), 0x0u);
                botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
                detail::setFinished(self);
                return;
            } else {
                u32 res_20 = botw::abi::call<u32>(0x03076c80u, res_12);
                if (res_20 == 0x0u) {
                    detail::setFinished(self);
                    return;
                } else {
                    return;
                }
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x02315d6c, &action_NPCHorseCustomReception_calc__02315d6c);

void action_NPCMakeArtifact_calc__023198d0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    f32 gfval_1 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549decu);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(gfval_1)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
    botw::abi::call<void>(0x02b74230u, val_3, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 res_9 = botw::abi::call<u32>(0x02b746c0u, val_8, 0.0f);
    u8 flag_10 = detail::readField<u8>(self, 0x20);
    if (static_cast<u32>(flag_10) != 0x0u) {
        u8 flag_11 = detail::readField<u8>(self, 0x21);
        if (static_cast<u32>(flag_11) == 0x0u) {
            u32 res_12 = botw::abi::call<u32>(0x03075e44u, res_9);
            if (res_12 == 0x0u) {
                botw::abi::call<void>(0x03075e20u, detail::addOffset(self, 0x10));
                detail::writeField<u8>(self, 0x21, static_cast<u8>(0x1u));
            } else {
                botw::abi::call<void>(0x03075c08u, res_12);
                detail::writeField<u8>(self, 0x21, static_cast<u8>(0x1u));
            }
            return;
        } else {
            u32 res_13 = botw::abi::call<u32>(0x03075e44u, res_9);
            if (res_13 != 0x0u) {
                u32 res_14 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
                if (res_14 == 0x0u) {
                    return;
                } else {
                    botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                    u32 res_16 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
                    botw::abi::call<void>(0x02e1a9ccu, res_16, 0x0u);
                    botw::abi::call<void>(0x02e1aafcu, detail::addOffset(stack_buf.ptr(), 0x10),
                                          0x0u);
                    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_19);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    botw::abi::call<void>(0x02e1a490u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_21);
                    botw::abi::call<void>(0x02e1ab1cu, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
                    detail::setFinished(self);
                    return;
                }
            } else {
                detail::setFinished(self);
                return;
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x023198d0, &action_NPCMakeArtifact_calc__023198d0);

void action_NPCMakeItem_calc__0231a078(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 gfval_1 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_1)));
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_2)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_3)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_5, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    detail::setFailed(self);
}
BOTW_EXPORT(0x0231a078, &action_NPCMakeItem_calc__0231a078);

void action_NPCPurchase_calc__0231b9ec(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    detail::setFailed(self);
}
BOTW_EXPORT(0x0231b9ec, &action_NPCPurchase_calc__0231b9ec);

void action_NPCPurchaseEnemyMaterial_calc__0231bf5c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u32 val_10 = detail::readField<u32>(self, 0x10);
    if (static_cast<s32>(val_10) <= static_cast<s32>(0x1u)) {
        detail::writeField<u32>(self, 0x10, (val_10 + 0x1u));
        return;
    } else {
        u32 res_11 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
        if (res_11 == 0x0u) {
            u32 res_12 = botw::abi::call<u32>(0x03075dd8u, res_11);
            if (res_12 != 0x0u) {
                return;
            } else {
                detail::setFinished(self);
                return;
            }
        } else {
            botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
            u32 res_14 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
            botw::abi::call<void>(0x02e1a9ccu, res_14, 0x0u);
            botw::abi::call<void>(0x02e1aafcu, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_17);
            botw::abi::call<void>(0x02e1ab1cu, detail::addOffset(stack_buf.ptr(), 0x18), 0x0u);
            botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
            detail::setFinished(self);
            return;
        }
    }
}
BOTW_EXPORT(0x0231bf5c, &action_NPCPurchaseEnemyMaterial_calc__0231bf5c);

void action_NPCSale_calc__0231e390(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    detail::setFailed(self);
}
BOTW_EXPORT(0x0231e390, &action_NPCSale_calc__0231e390);

void action_NPCSaleCollectedItem_calc__0231f104(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_5);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u8 flag_10 = detail::readField<u8>(self, 0x18);
    if (static_cast<u32>(flag_10) != 0x0u) {
        u32 val_11 = detail::readField<u32>(self, 0x1c);
        if (static_cast<s32>(val_11) <= static_cast<s32>(0x1u)) {
            detail::writeField<u32>(self, 0x1c, (val_11 + 0x1u));
            return;
        } else {
            u32 res_12 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
            if (!(res_12 == 0x0u)) {
                botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                u32 res_14 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
                botw::abi::call<void>(0x02e1a9ccu, res_14, 0x0u);
                botw::abi::call<void>(0x02e1aafcu, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
                u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_17);
                botw::abi::call<void>(0x02e1ab1cu, detail::addOffset(stack_buf.ptr(), 0x18), 0x0u);
                botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
                detail::setFinished(self);
            }
            u32 res_20 = botw::abi::call<u32>(0x03075dacu);
            if (res_20 != 0x0u) {
                return;
            } else {
                u32 gval_21 = detail::readGlobal<u32>(0x104868f4u);
                u32 val_22 = detail::readField<u32>(self, 0x0);
                if (!(gval_21 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x10085750u);
                }
                if (!(val_22 == 0x0u)) {
                    u32 res_23 =
                        detail::vcallAt<u32>(detail::globalPtr(val_22), 0xe8, 0xc, 0x104868f8u);
                    if (!(res_23 == 0x0u)) {
                        if (!(val_22 == 0x0u)) {
                            if (!((val_22 + 0xafcu) == 0x0u)) {
                                u32 val_24 = detail::readField<u32>(self, 0x0);
                                botw::abi::call<void>(0x02e4c8e8u, (val_22 + 0xafcu),
                                                      (val_24 + 0x4u));
                            }
                        }
                    }
                }
                detail::setFinished(self);
                return;
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0231f104, &action_NPCSaleCollectedItem_calc__0231f104);

void action_NPCSalePictureReception_calc__0231fbd0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u8 flag_10 = detail::readField<u8>(self, 0x18);
    if (static_cast<u32>(flag_10) != 0x0u) {
        u32 val_11 = detail::readField<u32>(self, 0x1c);
        if (static_cast<s32>(val_11) <= static_cast<s32>(0x1u)) {
            detail::writeField<u32>(self, 0x1c, (val_11 + 0x1u));
            return;
        } else {
            u32 res_12 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
            if (!(res_12 == 0x0u)) {
                botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                u32 res_14 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
                botw::abi::call<void>(0x02e1a9ccu, res_14, 0x0u);
                botw::abi::call<void>(0x02e1aafcu, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
                u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_17);
                botw::abi::call<void>(0x02e1ab1cu, detail::addOffset(stack_buf.ptr(), 0x18), 0x0u);
                botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
                detail::setFinished(self);
            }
            u32 res_20 = botw::abi::call<u32>(0x03075d04u);
            if (res_20 != 0x0u) {
                return;
            } else {
                u32 gval_21 = detail::readGlobal<u32>(0x104868f4u);
                u32 val_22 = detail::readField<u32>(self, 0x0);
                if (!(gval_21 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100858d0u);
                }
                if (!(val_22 == 0x0u)) {
                    u32 res_23 =
                        detail::vcallAt<u32>(detail::globalPtr(val_22), 0xe8, 0xc, 0x104868f8u);
                    if (!(res_23 == 0x0u)) {
                        if (!(val_22 == 0x0u)) {
                            if (!((val_22 + 0xafcu) == 0x0u)) {
                                u32 val_24 = detail::readField<u32>(self, 0x0);
                                botw::abi::call<void>(0x02e4c8e8u, (val_22 + 0xafcu),
                                                      (val_24 + 0x4u));
                            }
                        }
                    }
                }
                detail::setFinished(self);
                return;
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0231fbd0, &action_NPCSalePictureReception_calc__0231fbd0);

void action_NPCSaleReception_calc__023206b0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_7);
    botw::abi::call<void>(0x02b74230u, val_1, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
    u8 flag_10 = detail::readField<u8>(self, 0x18);
    if (static_cast<u32>(flag_10) != 0x0u) {
        u32 val_11 = detail::readField<u32>(self, 0x1c);
        if (static_cast<s32>(val_11) <= static_cast<s32>(0x1u)) {
            detail::writeField<u32>(self, 0x1c, (val_11 + 0x1u));
            return;
        } else {
            u32 res_12 = botw::abi::call<u32>(0x02e1a9dcu, 0x0u);
            if (!(res_12 == 0x0u)) {
                botw::abi::call<void>(0x02e1aa0cu, 0x1u, 0x0u);
                u32 res_14 = botw::abi::call<u32>(0x02e1aa3cu, 0x0u);
                botw::abi::call<void>(0x02e1a9ccu, res_14, 0x0u);
                botw::abi::call<void>(0x02e1aafcu, detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
                u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_17);
                botw::abi::call<void>(0x02e1ab1cu, detail::addOffset(stack_buf.ptr(), 0x18), 0x0u);
                botw::abi::call<void>(0x02e1a9ecu, 0x0u, 0x0u);
                detail::setFinished(self);
            }
            u32 res_20 = botw::abi::call<u32>(0x03075d04u);
            if (res_20 != 0x0u) {
                return;
            } else {
                u32 gval_21 = detail::readGlobal<u32>(0x104868f4u);
                u32 val_22 = detail::readField<u32>(self, 0x0);
                if (!(gval_21 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x10085a50u);
                }
                if (!(val_22 == 0x0u)) {
                    u32 res_23 =
                        detail::vcallAt<u32>(detail::globalPtr(val_22), 0xe8, 0xc, 0x104868f8u);
                    if (!(res_23 == 0x0u)) {
                        if (!(val_22 == 0x0u)) {
                            if (!((val_22 + 0xafcu) == 0x0u)) {
                                u32 val_24 = detail::readField<u32>(self, 0x0);
                                botw::abi::call<void>(0x02e4c8e8u, (val_22 + 0xafcu),
                                                      (val_24 + 0x4u));
                            }
                        }
                    }
                }
                detail::setFinished(self);
                return;
            }
        }
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x023206b0, &action_NPCSaleReception_calc__023206b0);

void action_NPCTravelerRest_calc__02334490(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 gfval_1 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_1)));
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_5 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_2)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_3)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_5, 0.0f);
    u32 val_8 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_8, 0.0f);
}
BOTW_EXPORT(0x02334490, &action_NPCTravelerRest_calc__02334490);

void action_NPCTurnToPosition_calc__02339dbc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xb8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        u8 flag_3 = detail::readField<u8>(self, 0x28);
        if (static_cast<u32>(flag_3) == 0x0u) {
            u8 flag_4 = detail::readField<u8>(self, 0x38);
            if (static_cast<u32>(flag_4) != 0x0u) {
                botw::abi::call<void>(0x03793ad8u, detail::addOffset(self, 0x54));
                f32 fval_6 = detail::readField<f32>(self, 0x3c);
                f32 fval_7 = detail::readField<f32>(self, 0x40);
                f32 fval_8 = detail::readField<f32>(self, 0x6c);
                f32 fval_9 = detail::readField<f32>(self, 0x70);
                f32 fval_10 = detail::readField<f32>(self, 0x74);
                f32 fval_11 = detail::readField<f32>(self, 0x44);
                detail::writeField<f32>(self, 0x3c, static_cast<f32>(fval_6 + fval_8));
                detail::writeField<f32>(self, 0x40, static_cast<f32>(fval_7 + fval_9));
                u32 val_12 = detail::readField<u32>(self, 0x3c);
                detail::writeField<f32>(self, 0x44, static_cast<f32>(fval_11 + fval_10));
                u32 val_13 = detail::readField<u32>(self, 0x44);
                detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
                f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                detail::writeField<u32>(stack_buf.ptr(), 0x20, val_12);
                f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
                if (!(!(static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                     static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))) >
                        static_cast<f64>(0.0f)))) {
                    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x28,
                        static_cast<f32>(
                            fval_16 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_15),
                                                                static_cast<f64>(fval_15),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_14 * fval_14)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_15),
                                                                static_cast<f64>(fval_15),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_14 * fval_14)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14)))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x20,
                        static_cast<f32>(
                            fval_17 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_15),
                                                                static_cast<f64>(fval_15),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_14 * fval_14)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_15),
                                                                static_cast<f64>(fval_15),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_14 * fval_14)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14)))))))) *
                                    0.5f))));
                    detail::writeField<f32>(
                        stack_buf.ptr(), 0x24,
                        static_cast<f32>(
                            fval_18 *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_15),
                                                                static_cast<f64>(fval_15),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_14 * fval_14)))))))) *
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_15),
                                                                static_cast<f64>(fval_15),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_14 * fval_14)))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                        static_cast<f64>(static_cast<f32>(fval_14 * fval_14))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_15), static_cast<f64>(fval_15),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_14 * fval_14)))))))) *
                                    0.5f))));
                }
                botw::abi::call<void>(0x0344b2bcu, res_2, detail::addOffset(stack_buf.ptr(), 0x20));
                botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x48));
                f32 fval_20 = detail::readField<f32>(self, 0x48);
                if (!(static_cast<f64>(fval_20) > static_cast<f64>(1.1920929e-07f))) {
                    botw::abi::call<void>(0x03448b44u, res_2, 0.0f);
                    botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
                    detail::setFinished(self);
                }
                botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
                return;
            } else {
                u8 flag_23 = detail::readField<u8>(self, 0x29);
                if (static_cast<u32>(flag_23) == 0x0u) {
                    u32 val_24 = detail::readField<u32>(self, 0x0);
                    f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x200);
                    detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_25);
                    f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_24), 0x210);
                    detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_26);
                    f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_24), 0x220);
                    detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_27);
                    u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x40);
                    u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x38);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_28);
                    f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_29);
                    f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
                    u32 mval_36 = 0u;
                    if (!(static_cast<f64>(static_cast<f32>(
                              std::fma(static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                       static_cast<f64>(static_cast<f32>(fval_30 * fval_30))))) >
                          static_cast<f64>(0.0f))) {
                        mval_36 = val_24;
                    } else {
                        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
                        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                        u32 val_35 = detail::readField<u32>(self, 0x0);
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x1c,
                            static_cast<f32>(
                                fval_32 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_31),
                                                              static_cast<f64>(fval_31),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_30 * fval_30)))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_31),
                                                              static_cast<f64>(fval_31),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_30 * fval_30)))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_30 * fval_30))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_31),
                                                                static_cast<f64>(fval_31),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_30 * fval_30)))))))) *
                                        0.5f))));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x14,
                            static_cast<f32>(
                                fval_33 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_31),
                                                              static_cast<f64>(fval_31),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_30 * fval_30)))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_31),
                                                              static_cast<f64>(fval_31),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_30 * fval_30)))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_30 * fval_30))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_31),
                                                                static_cast<f64>(fval_31),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_30 * fval_30)))))))) *
                                        0.5f))));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x18,
                            static_cast<f32>(
                                fval_34 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_31),
                                                              static_cast<f64>(fval_31),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_30 * fval_30)))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_31),
                                                              static_cast<f64>(fval_31),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_30 * fval_30)))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_31), static_cast<f64>(fval_31),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_30 * fval_30))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(
                                                       std::fma(static_cast<f64>(fval_31),
                                                                static_cast<f64>(fval_31),
                                                                static_cast<f64>(static_cast<f32>(
                                                                    fval_30 * fval_30)))))))) *
                                        0.5f))));
                        mval_36 = val_35;
                    }
                    u32 val_39 = detail::readField<u32>(detail::globalPtr(mval_36), 0x394);
                    if (val_39 != 0x0u) {
                        u32 val_40 = detail::readField<u32>(detail::globalPtr(mval_36), 0x394);
                        u32 res_41 = botw::abi::call<u32>(0x0370edecu, val_40);
                        f32 fval_42 = detail::readField<f32>(detail::globalPtr(res_41), 0x0);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_42);
                        f32 fval_43 = detail::readField<f32>(detail::globalPtr(res_41), 0x4);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_43);
                        f32 fval_44 = detail::readField<f32>(detail::globalPtr(res_41), 0x8);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_44);
                        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x60),
                                              detail::addOffset(stack_buf.ptr(), 0x44),
                                              detail::addOffset(stack_buf.ptr(), 0x14),
                                              detail::addOffset(self, 0x1c), 0x10549de8u);
                        f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x44);
                        if (!(static_cast<f64>(fval_46) < static_cast<f64>(std::fabs(fval_43)))) {
                            u32 res_47 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
                            if (res_47 == 0x0u) {
                                f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                                detail::writeField<f32>(stack_buf.ptr(), 0x54,
                                                        static_cast<f32>(fval_48 * 30.0f));
                                detail::writeField<f32>(stack_buf.ptr(), 0x58,
                                                        static_cast<f32>(fval_49 * 30.0f));
                                u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                                u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                                detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_51);
                                detail::writeField<f32>(stack_buf.ptr(), 0x5c,
                                                        static_cast<f32>(fval_50 * 30.0f));
                                u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
                                detail::writeField<u32>(stack_buf.ptr(), 0x70, val_52);
                                detail::writeField<u32>(stack_buf.ptr(), 0x74, val_53);
                                botw::abi::call<void>(0x0344afc8u, res_2,
                                                      detail::addOffset(stack_buf.ptr(), 0x6c));
                                botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
                            } else {
                                detail::writeField<u8>(self, 0x29, static_cast<u8>(0x1u));
                                botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
                            }
                        } else {
                            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x64);
                            detail::writeField<f32>(stack_buf.ptr(), 0x50, 0.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
                            u32 val_55 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                            detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                    static_cast<f32>(fval_46 * fval_54));
                            f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                            f32 fval_57 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                            detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0x48,
                                                    static_cast<f32>(fval_56 * 30.0f));
                            detail::writeField<f32>(stack_buf.ptr(), 0x4c,
                                                    static_cast<f32>(fval_57 * 30.0f));
                            u32 val_58 = detail::readField<u32>(stack_buf.ptr(), 0x48);
                            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_58);
                            u32 val_59 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
                            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_55);
                            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_59);
                            botw::abi::call<void>(0x0344afc8u, res_2,
                                                  detail::addOffset(stack_buf.ptr(), 0x2c));
                            detail::writeField<u8>(self, 0x29, static_cast<u8>(0x1u));
                            botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
                        }
                    } else {
                        f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x60),
                                              detail::addOffset(stack_buf.ptr(), 0x44),
                                              detail::addOffset(stack_buf.ptr(), 0x14),
                                              detail::addOffset(self, 0x1c), 0x10549de8u);
                        f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x44);
                        if (!(static_cast<f64>(fval_62) < static_cast<f64>(std::fabs(fval_60)))) {
                            u32 res_63 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
                            if (res_63 == 0x0u) {
                                f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                                f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                                f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                                detail::writeField<f32>(stack_buf.ptr(), 0x54,
                                                        static_cast<f32>(fval_64 * 30.0f));
                                detail::writeField<f32>(stack_buf.ptr(), 0x58,
                                                        static_cast<f32>(fval_65 * 30.0f));
                                u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x54);
                                u32 val_68 = detail::readField<u32>(stack_buf.ptr(), 0x58);
                                detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_67);
                                detail::writeField<f32>(stack_buf.ptr(), 0x5c,
                                                        static_cast<f32>(fval_66 * 30.0f));
                                u32 val_69 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
                                detail::writeField<u32>(stack_buf.ptr(), 0x70, val_68);
                                detail::writeField<u32>(stack_buf.ptr(), 0x74, val_69);
                                botw::abi::call<void>(0x0344afc8u, res_2,
                                                      detail::addOffset(stack_buf.ptr(), 0x6c));
                                botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
                            } else {
                                detail::writeField<u8>(self, 0x29, static_cast<u8>(0x1u));
                                botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
                            }
                        } else {
                            f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0x64);
                            detail::writeField<f32>(stack_buf.ptr(), 0x50, 0.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
                            u32 val_71 = detail::readField<u32>(stack_buf.ptr(), 0x50);
                            detail::writeField<f32>(stack_buf.ptr(), 0xc,
                                                    static_cast<f32>(fval_62 * fval_70));
                            f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                            f32 fval_73 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                            detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
                            detail::writeField<f32>(stack_buf.ptr(), 0x48,
                                                    static_cast<f32>(fval_72 * 30.0f));
                            detail::writeField<f32>(stack_buf.ptr(), 0x4c,
                                                    static_cast<f32>(fval_73 * 30.0f));
                            u32 val_74 = detail::readField<u32>(stack_buf.ptr(), 0x48);
                            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_74);
                            u32 val_75 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
                            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_71);
                            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_75);
                            botw::abi::call<void>(0x0344afc8u, res_2,
                                                  detail::addOffset(stack_buf.ptr(), 0x2c));
                            detail::writeField<u8>(self, 0x29, static_cast<u8>(0x1u));
                            botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
                        }
                    }
                    return;
                } else {
                    botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
                    detail::setFinished(self);
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x0344a2b8u, res_2, 0.0f);
            botw::abi::call<void>(0x0344afc8u, res_2, 0x10549dd0u);
            return;
        }
    }
}
BOTW_EXPORT(0x02339dbc, &action_NPCTurnToPosition_calc__02339dbc);

void action_NullASPlay_calc__0233c8b4(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(self, 0x14);
    const u32 slot = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    const u32 seq_bank = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
    if (!(res_5 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x0233c8b4, &action_NullASPlay_calc__0233c8b4);

void action_Off_calc__023403b0(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x14);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    const u32 slot = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    const u32 seq_bank = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
    if (!(res_5 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x023403b0, &action_Off_calc__023403b0);

void action_On_calc__02340c3c(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x14);
    u32 val_2 = detail::readField<u32>(self, 0x18);
    const u32 slot = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    const u32 seq_bank = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
    if (!(res_5 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x02340c3c, &action_On_calc__02340c3c);

void action_OnEnterSwapDropTableActor_calc__023436f4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023432dcu, self);
    u32 val_2 = detail::readField<u32>(self, 0x60);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<s32>(val_3) < static_cast<s32>(0x0u))) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0x43c);
        if (!(res_5 == 0x0u)) {
            u32 val_6 = detail::readField<u32>(self, 0x60);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
            u32 res_8 = botw::abi::call<u32>(0x0295a97cu, val_7);
            detail::writeField<u32>(detail::globalPtr(res_5), 0x4, res_8);
        }
    }
    u32 val_9 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294ba9cu, val_9, 0x0u);
}
BOTW_EXPORT(0x023436f4, &action_OnEnterSwapDropTableActor_calc__023436f4);

void action_OnetimeMoveASPlay_calc__0234441c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
    u32 res_2 = botw::abi::call<u32>(0x02953354u, val_1, 0x2fu,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x029534d8u, val_3, 0x2fu, 0x0u, 0x0u, 0x0u);
        if (res_4 == 0x0u) {
            botw::abi::call<void>(0x0234498cu, self);
            return;
        } else {
            botw::abi::call<void>(0x02344374u, self);
            botw::abi::call<void>(0x023443e4u, self);
            return;
        }
    } else {
        f32 fres_6 = botw::abi::call<f32>(0x030b3e30u, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fmv_8 = 0.0f;
        if (!(static_cast<f64>(fval_7) < static_cast<f64>(1.0f))) {
            fmv_8 = fval_7;
        } else {
            fmv_8 = 1.0f;
        }
        detail::writeField<f32>(self, 0x28, static_cast<f32>(fres_6 / fmv_8));
        detail::writeField<f32>(self, 0x2c, static_cast<f32>(fres_6 / fmv_8));
        botw::abi::call<void>(0x02344374u, self);
        botw::abi::call<void>(0x023443e4u, self);
        return;
    }
}
BOTW_EXPORT(0x0234441c, &action_OnetimeMoveASPlay_calc__0234441c);

void action_PlayASForDemo_calc__023587f4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02357cdcu, self);
    if (!(res_1 != 0x0u)) {
        u32 val_2 = detail::readField<u32>(self, 0x0);
        f32 gfval_3 = detail::readGlobal<f32>(0x10549df0u);
        f32 gfval_4 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_5 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_3)));
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_4)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_6);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_5)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_8);
        botw::abi::call<void>(0x02b74230u, val_2, 0.0f);
        u32 val_9 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b746c0u, val_9, 0.0f);
    }
    u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x24);
    if (!(res_11 != 0x0u)) {
        u32 val_12 = detail::readField<u32>(self, 0x0);
        u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x394);
        if (!(val_13 == 0x0u)) {
            u32 res_14 = detail::vcallAt<u32>(self, 0xc, 0x10c);
            if (!(res_14 == 0x0u)) {
                f32 fres_15 = detail::vcallAt<f32>(self, 0xc, 0x104);
                if (static_cast<f64>(fres_15) < static_cast<f64>(0.0f)) {
                } else {
                    u32 val_16 = detail::readField<u32>(self, 0x70);
                    botw::abi::call<void>(0x0370e628u, val_13, val_16, 0x0u, fres_15);
                }
            }
            u32 res_19 = botw::abi::call<u32>(0x02357a90u, self);
            if (res_19 == 0x0u) {
                u32 res_20 = botw::abi::call<u32>(0x02357cdcu, self);
                if (!(res_20 == 0x0u)) {
                    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3716640u);
                    u32 res_21 =
                        botw::abi::call<u32>(0x0370f4fcu, val_13, 0xdu, 0x0u,
                                             detail::addOffset(stack_buf.ptr(), 0x14), 0x1u);
                    if (res_21 == 0x0u) {
                        u32 res_22 = botw::abi::call<u32>(0x02b1702cu, val_12);
                        if (!(res_22 == 0x0u)) {
                            detail::writeField<u8>(self, 0x3d, static_cast<u8>(0x0u));
                            u32 res_23 = botw::abi::call<u32>(
                                0x02b61950u, detail::addOffset(self, 0x34), val_12);
                            botw::abi::call<void>(0x02b616bcu, detail::addOffset(self, 0x34),
                                                  res_23);
                        }
                        botw::abi::call<void>(0x02358160u, self);
                    } else {
                        u8 flag_26 = detail::readField<u8>(self, 0x3d);
                        if (!(static_cast<u32>(flag_26) != 0x0u)) {
                            detail::writeField<u8>(self, 0x3d, static_cast<u8>(0x1u));
                            u32 res_27 = botw::abi::call<u32>(
                                0x02b61950u, detail::addOffset(self, 0x34), val_12);
                            botw::abi::call<void>(0x02b6157cu, detail::addOffset(self, 0x34),
                                                  res_27);
                        }
                        botw::abi::call<void>(0x02b16f58u, val_12);
                        botw::abi::call<void>(0x02358160u, self);
                    }
                }
                const u32 seq_bank = botw::abi::call<u32>(0x023587b8u, self);
                const u32 slot = detail::readField<u32>(self, 0x70);
                u32 res_34 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
                if (!(res_34 == 0x0u)) {
                    detail::setFinished(self);
                }
            } else {
                u32 res_35 = botw::abi::call<u32>(0x02357cdcu, self);
                if (res_35 == 0x0u) {
                    const u32 seq_bank = botw::abi::call<u32>(0x023587b8u, self);
                    const u32 slot = detail::readField<u32>(self, 0x70);
                    u32 res_38 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
                    if (!(res_38 == 0x0u)) {
                        detail::setFinished(self);
                    }
                } else {
                    botw::abi::call<void>(0x02357f60u, self);
                    const u32 seq_bank = botw::abi::call<u32>(0x023587b8u, self);
                    const u32 slot = detail::readField<u32>(self, 0x70);
                    u32 res_42 = botw::abi::call<u32>(0x03794838u, self, slot, seq_bank);
                    if (!(res_42 == 0x0u)) {
                        detail::setFinished(self);
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x023587f4, &action_PlayASForDemo_calc__023587f4);

void action_PlayASForDemoWithSword_calc__0235a490(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023587f4u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x53u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 gval_5 = detail::readGlobal<u32>(0x10486330u);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        if (!(gval_5 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6334, 0x1008ded0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6330, 0x1u);
        }
        if (!(val_6 == 0x0u)) {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0xc, 0x10486334u);
            if (!(res_7 == 0x0u)) {
                if (!(val_6 == 0x0u)) {
                    u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0x314);
                    detail::writeField<u8>(detail::globalPtr(res_8), 0xc, static_cast<u8>(0x0u));
                    u32 res_9 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0x314);
                    u32 res_10 = botw::abi::call<u32>(0x0378da88u, (res_9 + 0x10u));
                    if (!(res_10 == 0x0u)) {
                        u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0x314);
                        detail::writeField<u8>(detail::globalPtr(res_11), 0x1c,
                                               static_cast<u8>(0x0u));
                    }
                }
            }
        }
    }
    u32 val_12 = detail::readField<u32>(self, 0x0);
    u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x37165dcu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
    u32 res_14 = botw::abi::call<u32>(0x0370f324u, val_13, 0x54u, 0x0u, 0x0u, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x10), 0x1u);
    if (res_14 == 0x0u) {
    } else {
        u32 gval_15 = detail::readGlobal<u32>(0x10486330u);
        u32 val_16 = detail::readField<u32>(self, 0x0);
        if (!(gval_15 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6334, 0x1008ded0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6330, 0x1u);
        }
        if (val_16 == 0x0u) {
        } else {
            u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(val_16), 0xe8, 0xc, 0x10486334u);
            if (res_17 == 0x0u) {
            } else {
                u32 mval_23 = 0u;
                (void)mval_23;
                if (val_16 == 0x0u) {
                    mval_23 = res_17;
                } else {
                    u32 res_18 = detail::vcallAt<u32>(detail::globalPtr(val_16), 0xe8, 0x314);
                    detail::writeField<u8>(detail::globalPtr(res_18), 0xc, static_cast<u8>(0x1u));
                    u32 res_19 = detail::vcallAt<u32>(detail::globalPtr(val_16), 0xe8, 0x314);
                    u32 res_20 = botw::abi::call<u32>(0x0378da88u, (res_19 + 0x10u));
                    u32 mval_22 = 0u;
                    if (res_20 == 0x0u) {
                        mval_22 = res_20;
                    } else {
                        u32 res_21 = detail::vcallAt<u32>(detail::globalPtr(val_16), 0xe8, 0x314);
                        detail::writeField<u8>(detail::globalPtr(res_21), 0x1c,
                                               static_cast<u8>(0x1u));
                        mval_22 = res_21;
                    }
                    mval_23 = mval_22;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0235a490, &action_PlayASForDemoWithSword_calc__0235a490);

void action_PlayASForTimelineWithSword_calc__0235bd1c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0235b018u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 res_4 = botw::abi::call<u32>(0x0370f324u, val_3, 0x53u, 0x0u, 0x0u, 0x0u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (!(res_4 == 0x0u)) {
        u32 gval_5 = detail::readGlobal<u32>(0x10486330u);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        if (!(gval_5 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6334, 0x1008e404u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6330, 0x1u);
        }
        if (!(val_6 == 0x0u)) {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0xc, 0x10486334u);
            if (!(res_7 == 0x0u)) {
                if (!(val_6 == 0x0u)) {
                    u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0xe8, 0x314);
                    detail::writeField<u8>(detail::globalPtr(res_8), 0xc, static_cast<u8>(0x0u));
                }
            }
        }
    }
    u32 val_9 = detail::readField<u32>(self, 0x0);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x37165dcu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xffffu);
    u32 res_11 = botw::abi::call<u32>(0x0370f324u, val_10, 0x54u, 0x0u, 0x0u, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x10), 0x1u);
    if (res_11 == 0x0u) {
    } else {
        u32 gval_12 = detail::readGlobal<u32>(0x10486330u);
        u32 val_13 = detail::readField<u32>(self, 0x0);
        if (!(gval_12 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6334, 0x1008e404u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6330, 0x1u);
        }
        if (val_13 == 0x0u) {
        } else {
            u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0xe8, 0xc, 0x10486334u);
            if (res_14 == 0x0u) {
            } else {
                u32 mval_16 = 0u;
                (void)mval_16;
                if (val_13 == 0x0u) {
                    mval_16 = res_14;
                } else {
                    u32 res_15 = detail::vcallAt<u32>(detail::globalPtr(val_13), 0xe8, 0x314);
                    detail::writeField<u8>(detail::globalPtr(res_15), 0xc, static_cast<u8>(0x1u));
                    mval_16 = res_15;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0235bd1c, &action_PlayASForTimelineWithSword_calc__0235bd1c);

void action_PlayerWarpEffectValueSetter_calc__0235ffdc(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(self, 0x18));
            botw::abi::call<void>(0x0235fec8u, self);
            f32 fval_5 = detail::readField<f32>(self, 0x18);
            if (!(static_cast<f64>(fval_5) > static_cast<f64>(1.1920929e-07f))) {
                detail::setFinished(self);
            }
        }
    }
}
BOTW_EXPORT(0x0235ffdc, &action_PlayerWarpEffectValueSetter_calc__0235ffdc);

void action_PreAttack_calc__023612b0(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xa0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, (-(fval_5)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, (-(fval_6)));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_9);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_8);
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, (-(fval_11)));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_13);
        f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_12);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_14);
        f32 fmv_18 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                               static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) >
              static_cast<f64>(0.0f))) {
            fmv_18 = static_cast<f32>(
                std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                      static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))));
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
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_10 * fval_10))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_10 * fval_10))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0xc,
                static_cast<f32>(
                    fval_16 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_10 * fval_10))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_10 * fval_10))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x10,
                static_cast<f32>(
                    fval_17 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_10 * fval_10))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_10 * fval_10))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            0.5f))));
            fmv_18 = static_cast<f32>(
                static_cast<f32>(
                    std::fma(static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                             static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                 static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))) *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_14), static_cast<f64>(fval_14),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f)));
        }
        u32 val_19 = detail::readField<u32>(self, 0x0);
        if (!(!(static_cast<f64>(fmv_18) < static_cast<f64>(1.1920929e-07f)))) {
            f32 gfval_20 = detail::readGlobal<f32>(0x10549de8u);
            f32 gfval_21 = detail::readGlobal<f32>(0x10549decu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_20);
            f32 gfval_22 = detail::readGlobal<f32>(0x10549df0u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_21);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_22);
        }
        u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_24 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_23);
        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_24);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_25);
        f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_19), 0x204);
        u32 val_27 = detail::readField<u32>(self, 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_26);
        f32 fval_28 = detail::readField<f32>(detail::globalPtr(val_19), 0x214);
        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_28);
        f32 fval_30 = detail::readField<f32>(detail::globalPtr(val_19), 0x224);
        u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_30);
        u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_31);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_29);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x50);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x54);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_32);
        f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_27), 0x0);
        f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_27), 0x4);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, static_cast<f32>(fval_35 - fval_33));
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, static_cast<f32>(fval_36 - fval_34));
        f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_27), 0x8);
        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_39);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, static_cast<f32>(fval_38 - fval_37));
        u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_40);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_41);
        botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x5c));
        f32 fval_43 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        if (!(static_cast<f64>(static_cast<f32>(
                  std::fma(static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                           static_cast<f64>(static_cast<f32>(std::fma(
                               static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                               static_cast<f64>(static_cast<f32>(fval_43 * fval_43)))))))) >
              static_cast<f64>(0.0f))) {
        } else {
            f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(
                stack_buf.ptr(), 0x1c,
                static_cast<f32>(
                    fval_46 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_43 * fval_43))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_43 * fval_43))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                    static_cast<f64>(static_cast<f32>(fval_43 * fval_43)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_43 * fval_43))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x14,
                static_cast<f32>(
                    fval_47 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_43 * fval_43))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_43 * fval_43))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                    static_cast<f64>(static_cast<f32>(fval_43 * fval_43)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_43 * fval_43))))))))))) *
                            0.5f))));
            detail::writeField<f32>(
                stack_buf.ptr(), 0x18,
                static_cast<f32>(
                    fval_48 *
                    static_cast<f32>(
                        static_cast<f32>(-std::fma(
                            static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((
                                    1.0 /
                                    std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_43 * fval_43))))))))))) *
                                static_cast<f32>(
                                    (1.0 /
                                     std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                         static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                             static_cast<f64>(
                                                 static_cast<f32>(fval_43 * fval_43))))))))))))),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                    static_cast<f64>(static_cast<f32>(fval_43 * fval_43)))))))),
                            -static_cast<f64>(3.0f))) *
                        static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_45), static_cast<f64>(fval_45),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_44), static_cast<f64>(fval_44),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_43 * fval_43))))))))))) *
                            0.5f))));
        }
        u32 val_50 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x3c), val_50);
        u32 val_51 = detail::readField<u32>(self, 0x10);
        f32 fval_52 = detail::readField<f32>(detail::globalPtr(val_51), 0x0);
        botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x3c),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0x5c), 0x1u, 0.159999996f, fval_52,
                              static_cast<f32>(fval_52 * 0.100000001f));
        botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x3c), res_2);
        u32 val_54 = detail::readField<u32>(self, 0x14);
        f32 fval_55 = detail::readField<f32>(detail::globalPtr(val_54), 0x0);
        botw::abi::call<void>(0x02b73c60u, res_2, (res_2 + 0x4cu), fval_55);
        u32 res_57 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (!(res_57 == 0x0u)) {
            detail::setFinished(self);
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x023612b0, &action_PreAttack_calc__023612b0);

void action_PullOut_calc__02366ed0(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0234565cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x0294d734u, val_2, 0x0u);
    if (!(res_3 != 0x0u)) {
        botw::abi::call<void>(0x02366c10u, self);
    }
    u32 val_5 = detail::readField<u32>(self, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x02953498u, val_5, 0x45u, 0x0u, 0x0u, 0x0u);
    if (!(res_6 == 0x0u)) {
        (void)detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b396a0u, detail::addOffset(self, 0x30), val_5);
        u32 val_9 = detail::readField<u32>(self, 0x1c);
        botw::abi::call<void>(0x02b38a6cu, detail::addOffset(self, 0x20), val_9, 0x1u);
    }
}
BOTW_EXPORT(0x02366ed0, &action_PullOut_calc__02366ed0);

void action_PunchAttack_calc__02367f38(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0234565cu, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
    u32 res_3 = botw::abi::call<u32>(0x02953430u, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                                     0x0u, 0x0u);
    if (res_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 res_5 = botw::abi::call<u32>(0x02953484u, val_4, 0x0u, 0x0u, 0x0u);
        if (!(res_5 == 0x0u)) {
            botw::abi::call<void>(0x02367ebcu, self);
        }
        return;
    } else {
        botw::abi::call<void>(0x02367d4cu, self, detail::addOffset(stack_buf.ptr(), 0x8));
        return;
    }
}
BOTW_EXPORT(0x02367f38, &action_PunchAttack_calc__02367f38);

void action_RandomJump_calc__0236e7bc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            u32 val_3 = detail::readField<u32>(self, 0x0);
            u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_3);
            if (res_4 != 0x0u) {
                u8 flag_5 = detail::readField<u8>(self, 0x48);
                if (static_cast<u32>(flag_5) != 0x0u) {
                    u32 res_6 = botw::abi::call<u32>(0x0236e748u, self);
                    if (res_6 == 0x0u) {
                        botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x30),
                                              0.977999985f);
                        botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x30));
                        f32 fval_8 = detail::readField<f32>(self, 0x30);
                        botw::abi::call<void>(0x03448b44u, res_4, static_cast<f32>(fval_8 * 30.0f));
                        u32 val_10 = detail::readField<u32>(self, 0x24);
                        u8 flag_11 = detail::readField<u8>(detail::globalPtr(val_10), 0x0);
                        if (!(static_cast<u32>(flag_11) == 0x0u)) {
                            u32 res_12 = botw::abi::call<u32>(0x02c1b5c4u, val_3, 0x0u);
                            if (!(res_12 == 0x0u)) {
                                u8 flag_13 = detail::readField<u8>(self, 0x7c);
                                if (!(static_cast<u32>(flag_13) != 0x0u)) {
                                    botw::abi::call<void>(0x02b63230u, res_4,
                                                          detail::addOffset(self, 0x70));
                                }
                            }
                            detail::writeField<u8>(self, 0x7c, static_cast<u8>(res_12));
                        }
                        botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x4c), val_3);
                        u32 val_15 = detail::readField<u32>(detail::globalPtr(res_4), 0x40);
                        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_15);
                        u32 val_16 = detail::readField<u32>(detail::globalPtr(res_4), 0x44);
                        f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_16);
                        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        u32 val_19 = detail::readField<u32>(detail::globalPtr(res_4), 0x48);
                        detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_17)));
                        detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_18)));
                        u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_19);
                        f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_20);
                        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_22);
                        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                        detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_21)));
                        u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_25);
                        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_24);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_26);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_23);
                        f32 fmv_34 = 0.0f;
                        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                  static_cast<f64>(static_cast<f32>(std::fma(
                                      static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                      static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))))) >
                              static_cast<f64>(0.0f))) {
                            fmv_34 = static_cast<f32>(std::fma(
                                static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                    static_cast<f64>(static_cast<f32>(fval_23 * fval_23)))))));
                        } else {
                            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                            f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x8,
                                static_cast<f32>(
                                    fval_27 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_23 * fval_23))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_23 * fval_23))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23))))))))))) *
                                            0.5f))));
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0xc,
                                static_cast<f32>(
                                    fval_28 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_23 * fval_23))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_23 * fval_23))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23))))))))))) *
                                            0.5f))));
                            detail::writeField<f32>(
                                stack_buf.ptr(), 0x10,
                                static_cast<f32>(
                                    fval_29 *
                                    static_cast<f32>(
                                        static_cast<f32>(-std::fma(
                                            static_cast<f64>(static_cast<f32>(
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_23 * fval_23))))))))))) *
                                                static_cast<f32>(
                                                    (1.0 /
                                                     std::sqrt(
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(fval_26),
                                                             static_cast<f64>(static_cast<
                                                                              f32>(std::fma(
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(fval_24),
                                                                 static_cast<f64>(static_cast<f32>(
                                                                     fval_23 * fval_23))))))))))))),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23)))))))),
                                            -static_cast<f64>(3.0f))) *
                                        static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23))))))))))) *
                                            0.5f))));
                            fmv_34 = static_cast<f32>(
                                static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_24), static_cast<f64>(fval_24),
                                        static_cast<f64>(static_cast<f32>(fval_23 * fval_23))))))) *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23))))))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(fval_26),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(fval_24),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_23 * fval_23))))))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_26), static_cast<f64>(fval_26),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_24),
                                                         static_cast<f64>(fval_24),
                                                         static_cast<f64>(static_cast<f32>(
                                                             fval_23 * fval_23)))))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_26),
                                                 static_cast<f64>(fval_26),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_24),
                                                              static_cast<f64>(fval_24),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_23 * fval_23))))))))))) *
                                        0.5f)));
                        }
                        if (!(!(static_cast<f64>(fmv_34) < static_cast<f64>(1.1920929e-07f)))) {
                            f32 gfval_35 = detail::readGlobal<f32>(0x10549de8u);
                            f32 gfval_36 = detail::readGlobal<f32>(0x10549decu);
                            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_35);
                            f32 gfval_37 = detail::readGlobal<f32>(0x10549df0u);
                            detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_36);
                            detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_37);
                        }
                        u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_38);
                        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_39);
                        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_40);
                        botw::abi::call<void>(0x02b7fe28u, detail::addOffset(self, 0x4c),
                                              detail::addOffset(self, 0x70),
                                              detail::addOffset(stack_buf.ptr(), 0x2c), 0x1u, 0.5f,
                                              6.28318548f, 0.0f);
                        botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x4c), res_4);
                        return;
                    } else {
                        botw::abi::call<void>(0x0344ae90u, res_4, 0x10549dd0u);
                        detail::setFinished(self);
                        detail::writeField<u8>(self, 0x48, static_cast<u8>(0x2u));
                        return;
                    }
                } else {
                    u32 res_43 = botw::abi::call<u32>(0x0236e748u, self);
                    if (res_43 != 0x0u) {
                        botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x30),
                                              0.977999985f);
                        botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x30));
                        f32 fval_45 = detail::readField<f32>(self, 0x30);
                        botw::abi::call<void>(0x03448b44u, res_4,
                                              static_cast<f32>(fval_45 * 30.0f));
                        u32 val_47 = detail::readField<u32>(self, 0x24);
                        u8 flag_48 = detail::readField<u8>(detail::globalPtr(val_47), 0x0);
                        if (!(static_cast<u32>(flag_48) == 0x0u)) {
                            u32 res_49 = botw::abi::call<u32>(0x02c1b5c4u, val_3, 0x0u);
                            if (!(res_49 == 0x0u)) {
                                u8 flag_50 = detail::readField<u8>(self, 0x7c);
                                if (!(static_cast<u32>(flag_50) != 0x0u)) {
                                    botw::abi::call<void>(0x02b63230u, res_4,
                                                          detail::addOffset(self, 0x70));
                                }
                            }
                            detail::writeField<u8>(self, 0x7c, static_cast<u8>(res_49));
                        }
                    } else {
                        detail::writeField<u8>(self, 0x48, static_cast<u8>(0x1u));
                        botw::abi::call<void>(0x037940ecu, detail::addOffset(self, 0x30),
                                              0.977999985f);
                        botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x30));
                        f32 fval_53 = detail::readField<f32>(self, 0x30);
                        botw::abi::call<void>(0x03448b44u, res_4,
                                              static_cast<f32>(fval_53 * 30.0f));
                        u32 val_55 = detail::readField<u32>(self, 0x24);
                        u8 flag_56 = detail::readField<u8>(detail::globalPtr(val_55), 0x0);
                        if (!(static_cast<u32>(flag_56) == 0x0u)) {
                            u32 res_57 = botw::abi::call<u32>(0x02c1b5c4u, val_3, 0x0u);
                            if (!(res_57 == 0x0u)) {
                                u8 flag_58 = detail::readField<u8>(self, 0x7c);
                                if (!(static_cast<u32>(flag_58) != 0x0u)) {
                                    botw::abi::call<void>(0x02b63230u, res_4,
                                                          detail::addOffset(self, 0x70));
                                }
                            }
                            detail::writeField<u8>(self, 0x7c, static_cast<u8>(res_57));
                        }
                    }
                    botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(self, 0x4c), val_3);
                    u32 val_60 = detail::readField<u32>(detail::globalPtr(res_4), 0x40);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_60);
                    u32 val_61 = detail::readField<u32>(detail::globalPtr(res_4), 0x44);
                    f32 fval_62 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_61);
                    f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                    u32 val_64 = detail::readField<u32>(detail::globalPtr(res_4), 0x48);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14, (-(fval_62)));
                    detail::writeField<f32>(stack_buf.ptr(), 0x18, (-(fval_63)));
                    u32 val_65 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_64);
                    f32 fval_66 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                    u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_65);
                    f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_67);
                    f32 fval_69 = detail::readField<f32>(stack_buf.ptr(), 0x20);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c, (-(fval_66)));
                    u32 val_70 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_70);
                    f32 fval_71 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_69);
                    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_71);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_68);
                    f32 fmv_79 = 0.0f;
                    if (!(static_cast<f64>(static_cast<f32>(std::fma(
                              static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                              static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                  static_cast<f64>(static_cast<f32>(fval_68 * fval_68)))))))) >
                          static_cast<f64>(0.0f))) {
                        fmv_79 = static_cast<f32>(
                            std::fma(static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                         static_cast<f64>(static_cast<f32>(fval_68 * fval_68)))))));
                    } else {
                        f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                        f32 fval_73 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                        f32 fval_74 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x8,
                            static_cast<f32>(
                                fval_72 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_68 * fval_68))))))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_68 * fval_68))))))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_69),
                                                         static_cast<f64>(fval_69),
                                                         static_cast<f64>(static_cast<f32>(
                                                             fval_68 * fval_68)))))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_69),
                                                              static_cast<f64>(fval_69),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_68 * fval_68))))))))))) *
                                        0.5f))));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0xc,
                            static_cast<f32>(
                                fval_73 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_68 * fval_68))))))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_68 * fval_68))))))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_69),
                                                         static_cast<f64>(fval_69),
                                                         static_cast<f64>(static_cast<f32>(
                                                             fval_68 * fval_68)))))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_69),
                                                              static_cast<f64>(fval_69),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_68 * fval_68))))))))))) *
                                        0.5f))));
                        detail::writeField<f32>(
                            stack_buf.ptr(), 0x10,
                            static_cast<f32>(
                                fval_74 *
                                static_cast<f32>(
                                    static_cast<f32>(-std::fma(
                                        static_cast<f64>(static_cast<f32>(
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_68 * fval_68))))))))))) *
                                            static_cast<f32>(
                                                (1.0 /
                                                 std::sqrt(
                                                     static_cast<f64>(static_cast<f32>(std::fma(
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(fval_71),
                                                         static_cast<f64>(static_cast<f32>(std::fma(
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(fval_69),
                                                             static_cast<f64>(static_cast<f32>(
                                                                 fval_68 * fval_68))))))))))))),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                                            static_cast<f64>(static_cast<f32>(
                                                std::fma(static_cast<f64>(fval_69),
                                                         static_cast<f64>(fval_69),
                                                         static_cast<f64>(static_cast<f32>(
                                                             fval_68 * fval_68)))))))),
                                        -static_cast<f64>(3.0f))) *
                                    static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_69),
                                                              static_cast<f64>(fval_69),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_68 * fval_68))))))))))) *
                                        0.5f))));
                        fmv_79 = static_cast<f32>(
                            static_cast<f32>(std::fma(
                                static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                    static_cast<f64>(static_cast<f32>(fval_68 * fval_68))))))) *
                            static_cast<f32>(
                                static_cast<f32>(-std::fma(
                                    static_cast<f64>(static_cast<f32>(
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_69),
                                                              static_cast<f64>(fval_69),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_68 * fval_68))))))))))) *
                                        static_cast<f32>(
                                            (1.0 /
                                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(fval_71),
                                                 static_cast<f64>(static_cast<f32>(
                                                     std::fma(static_cast<f64>(fval_69),
                                                              static_cast<f64>(fval_69),
                                                              static_cast<f64>(static_cast<f32>(
                                                                  fval_68 * fval_68))))))))))))),
                                    static_cast<f64>(static_cast<f32>(std::fma(
                                        static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                                        static_cast<f64>(static_cast<f32>(std::fma(
                                            static_cast<f64>(fval_69), static_cast<f64>(fval_69),
                                            static_cast<f64>(
                                                static_cast<f32>(fval_68 * fval_68)))))))),
                                    -static_cast<f64>(3.0f))) *
                                static_cast<f32>(
                                    static_cast<f32>(
                                        (1.0 /
                                         std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                             static_cast<f64>(fval_71), static_cast<f64>(fval_71),
                                             static_cast<f64>(static_cast<f32>(
                                                 std::fma(static_cast<f64>(fval_69),
                                                          static_cast<f64>(fval_69),
                                                          static_cast<f64>(static_cast<f32>(
                                                              fval_68 * fval_68))))))))))) *
                                    0.5f)));
                    }
                    if (!(!(static_cast<f64>(fmv_79) < static_cast<f64>(1.1920929e-07f)))) {
                        f32 gfval_80 = detail::readGlobal<f32>(0x10549de8u);
                        f32 gfval_81 = detail::readGlobal<f32>(0x10549decu);
                        detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_80);
                        f32 gfval_82 = detail::readGlobal<f32>(0x10549df0u);
                        detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_81);
                        detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_82);
                    }
                    u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                    u32 val_84 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    u32 val_85 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_83);
                    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_84);
                    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_85);
                    botw::abi::call<void>(
                        0x02b7fe28u, detail::addOffset(self, 0x4c), detail::addOffset(self, 0x70),
                        detail::addOffset(stack_buf.ptr(), 0x2c), 0x1u, 0.5f, 6.28318548f, 0.0f);
                    botw::abi::call<void>(0x02b81480u, detail::addOffset(self, 0x4c), res_4);
                    return;
                }
            } else {
                detail::setFailed(self);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0236e7bc, &action_RandomJump_calc__0236e7bc);

void action_ReloadArrow_calc__02372570(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    botw::abi::call<void>(0x023720b8u, self);
    botw::abi::call<void>(0x02372178u, self);
    u32 val_3 = detail::readField<u32>(self, 0x18);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
    botw::abi::call<void>(0x0294caa0u, val_4, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
    u32 res_9 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
    if (!(res_9 == 0x0u)) {
        detail::setFinished(self);
    }
}
BOTW_EXPORT(0x02372570, &action_ReloadArrow_calc__02372570);

void action_RemainElectricCannonBeamHerald_calc__02374a6c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(self, 0x1c);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_6);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_8);
    if (val_2 == 0x0u) {
    } else {
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_2), 0xc);
        u32 val_10 = detail::readField<u32>(self, 0x20);
        if (!(val_9 != val_10)) {
            detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 1.0f);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 1.0f);
            detail::writeField<f32>(detail::globalPtr(val_2), 0x64, fval_11);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            detail::writeField<f32>(detail::globalPtr(val_2), 0x68, fval_12);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            detail::writeField<f32>(detail::globalPtr(val_2), 0x6c, fval_13);
            f32 fval_14 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            u32 val_15 = detail::readField<u32>(detail::globalPtr(val_2), 0x138);
            detail::writeField<f32>(detail::globalPtr(val_2), 0x70, fval_14);
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(detail::globalPtr(val_2), 0x74, fval_16);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(detail::globalPtr(val_2), 0x138, (val_15 | 0x4u));
            detail::writeField<f32>(detail::globalPtr(val_2), 0x78, fval_17);
        }
    }
    botw::abi::call<void>(0x0379241cu, detail::addOffset(self, 0x18), -1.0f);
    f32 fval_20 = detail::readField<f32>(self, 0x18);
    f32 fmv_28 = 0.0f;
    if (static_cast<f64>(fval_20) > static_cast<f64>(30.0f)) {
        fmv_28 = fval_20;
    } else {
        u8 flag_21 = detail::readField<u8>(self, 0x70);
        f32 fmv_26 = 0.0f;
        if (static_cast<u32>(flag_21) != 0x0u) {
            fmv_26 = fval_20;
        } else {
            u32 val_22 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x02b273a4u, detail::addOffset(self, 0x74), val_22);
            f32 fval_24 = detail::readField<f32>(self, 0x18);
            detail::writeField<u8>(self, 0x70, static_cast<u8>(0x1u));
            fmv_26 = fval_24;
        }
        fmv_28 = fmv_26;
    }
    if (!(static_cast<f64>(fmv_28) > static_cast<f64>(0.0f))) {
        detail::setFinished(self);
    }
    u32 gval_29 = detail::readGlobal<u32>(0x10463f38u);
    if (!(gval_29 == 0x0u)) {
        botw::abi::call<void>(0x02d49f40u, gval_29);
    }
    u32 val_30 = detail::readField<u32>(self, 0x10);
    f32 fval_31 = detail::readField<f32>(self, 0x18);
    f32 fval_32 = detail::readField<f32>(detail::globalPtr(val_30), 0x0);
    u32 val_33 = detail::readField<u32>(self, 0x14);
    f32 fmv_34 = 0.0f;
    if (!(static_cast<f64>(static_cast<f32>(fval_31 / fval_32)) > static_cast<f64>(1.0f))) {
        fmv_34 = static_cast<f32>(fval_31 / fval_32);
    } else {
        fmv_34 = 1.0f;
    }
    detail::writeField<f32>(self, 0x68, fmv_34);
    u8 flag_35 = detail::readField<u8>(detail::globalPtr(val_33), 0x0);
    detail::writeField<u8>(self, 0x6c, static_cast<u8>((static_cast<u32>(flag_35) ^ 0x1u)));
}
BOTW_EXPORT(0x02374a6c, &action_RemainElectricCannonBeamHerald_calc__02374a6c);

void action_RemainsFireTailAttack_calc__0237a19c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x8), val_1);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
        if (!(val_4 == 0x0u)) {
            botw::abi::call<void>(0x02b73b54u, val_4, 0.0f);
            botw::abi::call<void>(0x02b745b4u, val_4, 0.0f);
        }
        u32 res_6 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (!(res_6 == 0x0u)) {
            detail::setFinished(self);
        }
    } else {
        botw::abi::call<void>(0x02b73a54u, res_3, 0.0f);
        botw::abi::call<void>(0x02b744a0u, res_3, 0.0f);
        u32 res_8 = botw::abi::call<u32>(0x03794838u, self, 0u, 0u);
        if (!(res_8 == 0x0u)) {
            detail::setFinished(self);
        }
    }
}
BOTW_EXPORT(0x0237a19c, &action_RemainsFireTailAttack_calc__0237a19c);

void action_RestartStageFromGameOver_calc__02388c64(ksys::act::ai::ActionBase* self) {
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            u32 res_3 = botw::abi::call<u32>(0x02c258ccu, res_2);
            if (!(res_3 == 0x0u)) {
                u32 res_4 = botw::abi::call<u32>(0x03073f28u, res_3);
                if (!(res_4 == 0x0u)) {
                    detail::setFinished(self);
                    u8 flag_5 = detail::readField<u8>(self, 0xb);
                    detail::writeField<u8>(self, 0xb,
                                           static_cast<u8>((static_cast<u32>(flag_5) | 0x4u)));
                }
            }
        }
    }
}
BOTW_EXPORT(0x02388c64, &action_RestartStageFromGameOver_calc__02388c64);

void action_RisingAirOneTime_calc__0238d65c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    botw::abi::call<void>(0x020eb100u, self);
    f32 fval_2 = detail::readField<f32>(self, 0x54);
    if (static_cast<f64>(fval_2) > static_cast<f64>(1.1920929e-07f)) {
    } else {
        detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
        detail::writeField<u8>(stack_buf.ptr(), 0x14, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
        botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 res_4 = botw::abi::call<u32>(0x02d3ee34u, detail::addOffset(stack_buf.ptr(), 0x14));
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14), 0x2u);
        if (res_4 == 0x0u) {
        } else {
            detail::writeField<u8>(stack_buf.ptr(), 0x28, static_cast<u8>(0x0u));
            detail::writeField<u8>(stack_buf.ptr(), 0x20, static_cast<u8>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x0u);
            botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x20));
            u32 res_7 = botw::abi::call<u32>(0x02d3e838u, detail::addOffset(stack_buf.ptr(), 0x20));
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x20), 0x2u);
            if (!(res_7 == 0x0u)) {
                u32 val_9 = detail::readField<u32>(self, 0x4c);
                f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
                detail::writeField<f32>(self, 0x5c, -1.0f);
                detail::writeField<f32>(self, 0x54, fval_10);
                detail::writeField<f32>(self, 0x58, fval_10);
            }
        }
    }
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 res_14 = botw::abi::call<u32>(0x02d3ee34u, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    if (!(res_14 != 0x0u)) {
        f32 fval_16 = detail::readField<f32>(self, 0x54);
        if (!(static_cast<f64>(fval_16) > static_cast<f64>(1.1920929e-07f))) {
            detail::setFinished(self);
        } else {
            botw::abi::call<void>(0x03125264u, detail::addOffset(self, 0x50));
            f32 fval_18 = detail::readField<f32>(self, 0x54);
            if (!(static_cast<f64>(fval_18) > static_cast<f64>(1.1920929e-07f))) {
                detail::setFinished(self);
            }
        }
    }
}
BOTW_EXPORT(0x0238d65c, &action_RisingAirOneTime_calc__0238d65c);

void action_RodMagicPhysBall_calc__0238f480(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 res_1 = botw::abi::call<u32>(0x0238e758u, self, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_1 == 0x0u)) {
        u8 flag_2 = detail::readField<u8>(stack_buf.ptr(), 0x8);
        if (!(static_cast<u32>(flag_2) == 0x0u)) {
            u32 val_3 = detail::readField<u32>(self, 0x84);
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
            if (!(val_4 != 0x0u)) {
                botw::abi::call<void>(0x0238ed84u, self);
            }
        }
        u32 val_6 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x0378a374u, val_6, 0x0u);
    }
    u32 res_8 = botw::abi::call<u32>(0x0238e744u, self);
    if (res_8 != 0x0u) {
        botw::abi::call<void>(0x0238ee88u, self);
    } else {
        u32 res_10 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x8c));
        if (!(res_10 == 0x0u)) {
            botw::abi::call<void>(0x0238ee88u, self);
        }
    }
    botw::abi::call<void>(0x02140554u, self);
    u8 flag_13 = detail::readField<u8>(self, 0xf4);
    if (static_cast<u32>(flag_13) == 0x0u) {
        botw::abi::call<void>(0x0238f3e0u, self);
        return;
    } else {
        u32 val_14 = detail::readField<u32>(self, 0x0);
        u32 res_15 = botw::abi::call<u32>(0x03125ad0u, detail::addOffset(self, 0x98), val_14);
        if (res_15 == 0x0u) {
            u32 val_16 = detail::readField<u32>(self, 0x0);
            botw::abi::call<void>(0x0378a374u, val_16, 0x0u);
            return;
        } else {
            u8 flag_17 = detail::readField<u8>(detail::globalPtr(res_15), 0x54);
            if (static_cast<u32>(flag_17) == 0x1u) {
                return;
            } else {
                u32 val_18 = detail::readField<u32>(self, 0x0);
                botw::abi::call<void>(0x0378a374u, val_18, 0x0u);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0238f480, &action_RodMagicPhysBall_calc__0238f480);

void action_RodMagicPhysBallDivision_calc__023908f8(ksys::act::ai::ActionBase* self) {
    u32 res_1 = botw::abi::call<u32>(0x02390274u, self);
    if (!(res_1 == 0x0u)) {
        botw::abi::call<void>(0x02390380u, self);
    }
    botw::abi::call<void>(0x0238f480u, self);
}
BOTW_EXPORT(0x023908f8, &action_RodMagicPhysBallDivision_calc__023908f8);

void action_RotatedWait_calc__02391884(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x20));
        u32 val_4 = detail::readField<u32>(self, 0x14);
        u32 gval_5 = detail::readGlobal<u32>(0x10549dd0u);
        u32 gval_6 = detail::readGlobal<u32>(0x10549dd4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, gval_5);
        u32 gval_7 = detail::readGlobal<u32>(0x10549dd8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, gval_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, gval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        f32 fval_9 = detail::readField<f32>(self, 0x1c);
        f32 fval_10 = detail::readField<f32>(self, 0x20);
        f32 fval_11 = detail::readField<f32>(self, 0x24);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(fval_9 * static_cast<f32>(fval_8 * 0.0174532924f)));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(fval_10 * static_cast<f32>(fval_8 * 0.0174532924f)));
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_12);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(fval_11 * static_cast<f32>(fval_8 * 0.0174532924f)));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_14);
        botw::abi::call<void>(0x020225b4u, detail::addOffset(stack_buf.ptr(), 0x50),
                              detail::addOffset(stack_buf.ptr(), 0x14));
        botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x20),
                              detail::addOffset(stack_buf.ptr(), 0x50),
                              detail::addOffset(stack_buf.ptr(), 0x20));
        botw::abi::call<void>(0x03489a80u, val_2, detail::addOffset(stack_buf.ptr(), 0x20),
                              1.1920929e-07f);
    }
}
BOTW_EXPORT(0x02391884, &action_RotatedWait_calc__02391884);

void action_SandwormDamageJumpReaction_calc__023941bc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = botw::abi::call<u32>(0x0239409cu, self);
        if (!(res_2 == 0x0u)) {
            detail::setFinished(self);
        }
    }
    u8 flag_3 = detail::readField<u8>(self, 0x34);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    if (!(static_cast<u32>(flag_3) == 0x0u)) {
        detail::writeField<u8>(self, 0x34, static_cast<u8>(0x0u));
    }
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x20), val_4);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_8 * 0.00111111114f));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_10 * 0.00111111114f));
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_11);
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_12 * 0.00111111114f));
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_14);
    u32 res_15 = botw::abi::call<u32>(0x037966a8u, val_4);
    if (!(res_15 == 0x0u)) {
        u32 val_16 = detail::readField<u32>(self, 0x1c);
        f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_16), 0x0);
        botw::abi::call<void>(0x02b73c60u, res_15, detail::addOffset(stack_buf.ptr(), 0x2c),
                              fval_17);
        u32 val_18 = detail::readField<u32>(self, 0x20);
        f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
        botw::abi::call<void>(0x02b744a0u, res_15, fval_19);
    }
}
BOTW_EXPORT(0x023941bc, &action_SandwormDamageJumpReaction_calc__023941bc);

} // namespace uking::action
