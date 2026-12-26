// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
namespace uking::action {

void action_ArrowShootMove_calc__020e45dc(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x10c);
    detail::vcallAt<void>(self, 0xc, 0x10c);
    u32 val_3 = detail::readField<u32>(self, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_3), 0x134);
    detail::vcallAt<void>(self, 0xc, 0x134);
    botw::abi::call<void>(0x020e402cu, self);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_7);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x214);
    u32 gval_9 = detail::readGlobal<u32>(0x1047c318u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_6), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_10);
    u32 res_11 =
        botw::abi::call<u32>(0x037c25f0u, gval_9, detail::addOffset(stack_buf.ptr(), 0xc), 0x0u);
    if (static_cast<s32>(res_11) == 0) {
        return;
    } else {
        u32 val_12 = detail::readField<u32>(self, 0xc);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        u32 gval_13 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_14 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x9, static_cast<u8>(0x0u));
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x4);
        u32 val_16 = detail::readField<u32>(detail::globalPtr(val_14), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_15);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_16);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_13);
        u32 val_17 = detail::readField<u32>(detail::globalPtr(val_12), 0x114);
        u32 res_18 = detail::vcallAt<u32>(
            self, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x48),
            detail::addOffset(stack_buf.ptr(), 0x8), detail::addOffset(stack_buf.ptr(), 0x9),
            detail::addOffset(stack_buf.ptr(), 0x24), val_17, gval_13, val_15);
        if (static_cast<s32>(res_18) == 0) {
            return;
        } else {
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x50);
            f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
            f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x48);
            u8 flag_22 = detail::readField<u8>(stack_buf.ptr(), 0x9);
            detail::writeField<f32>(self, 0xd8, fval_21);
            detail::writeField<f32>(self, 0xdc, fval_20);
            detail::writeField<f32>(self, 0xe0, fval_19);
            if (!((static_cast<s32>(static_cast<u32>(flag_22)) == 0))) {
                botw::abi::call<void>(0x020e4510u, self);
                return;
            } else {
                u32 val_23 = detail::readField<u32>(self, 0x0);
                f32 fval_24 = detail::readField<f32>(detail::globalPtr(val_23), 0x200);
                u32 val_25 = (val_23 + 0x1f8u);
                u32 val_26 = detail::readField<u32>(self, 0xc);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_24);
                f32 fval_27 = detail::readField<f32>(detail::globalPtr(val_25), 0x18);
                u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_27);
                f32 fval_29 = detail::readField<f32>(detail::globalPtr(val_25), 0x28);
                u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_29);
                u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x20);
                detail::writeField<u32>(stack_buf.ptr(), 0x58, val_30);
                detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_31);
                detail::writeField<u32>(stack_buf.ptr(), 0x54, val_28);
                (void)detail::readField<u32>(detail::globalPtr(val_26), 0x104);
                f32 fres_33 = detail::vcallAt<f32>(self, 0xc, 0x104);
                f32 ps0_34 = detail::readField<f32>(stack_buf.ptr(), 0x54);
                f32 ps1_35 = detail::readField<f32>(stack_buf.ptr(), 0x58);
                f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
                f32 ps0_37 = static_cast<f32>(static_cast<f64>(ps0_34) * static_cast<f64>(fres_33));
                f32 ps1_38 = static_cast<f32>(static_cast<f64>(ps1_35) * static_cast<f64>(fres_33));
                detail::writeField<f32>(stack_buf.ptr(), 0x30, ps0_37);
                detail::writeField<f32>(stack_buf.ptr(), 0x34, ps1_38);
                u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x30);
                f32 fval_40 =
                    static_cast<f32>(static_cast<f64>(fval_36) * static_cast<f64>(fres_33));
                u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x34);
                f32 fval_42 = detail::readField<f32>(self, 0xe0);
                detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_40);
                u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x38);
                detail::writeField<u32>(stack_buf.ptr(), 0x60, val_39);
                detail::writeField<u32>(stack_buf.ptr(), 0x68, val_43);
                f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x68);
                f32 ps0_45 = detail::readField<f32>(self, 0xd8);
                f32 ps1_46 = detail::readField<f32>(self, 0xdc);
                f32 fval_47 =
                    static_cast<f32>(static_cast<f64>(fval_42) - static_cast<f64>(fval_44));
                detail::writeField<u32>(stack_buf.ptr(), 0x64, val_41);
                f32 ps0_48 = detail::readField<f32>(stack_buf.ptr(), 0x60);
                f32 ps1_49 = detail::readField<f32>(stack_buf.ptr(), 0x64);
                u8 flag_50 = detail::readField<u8>(stack_buf.ptr(), 0x8);
                f32 ps0_51 = static_cast<f32>(static_cast<f64>(ps0_45) - static_cast<f64>(ps0_48));
                f32 ps1_52 = static_cast<f32>(static_cast<f64>(ps1_46) - static_cast<f64>(ps1_49));
                detail::writeField<f32>(self, 0xe0, fval_47);
                detail::writeField<f32>(self, 0xd8, ps0_51);
                detail::writeField<f32>(self, 0xdc, ps1_52);
                if (!((static_cast<s32>(static_cast<u32>(flag_50)) == 0))) {
                    u32 val_75 = detail::readField<u32>(self, 0xc);
                    (void)detail::readField<u32>(detail::globalPtr(val_75), 0x104);
                    f32 fres_77 = detail::vcallAt<f32>(self, 0xc, 0x104, fres_33);
                    f32 ps0_78 =
                        static_cast<f32>(static_cast<f64>(ps0_34) * static_cast<f64>(fres_77));
                    f32 ps1_79 =
                        static_cast<f32>(static_cast<f64>(ps1_35) * static_cast<f64>(fres_77));
                    f32 fval_80 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x3c, ps0_78);
                    detail::writeField<f32>(stack_buf.ptr(), 0x40, ps1_79);
                    u32 val_81 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
                    f32 fval_82 =
                        static_cast<f32>(static_cast<f64>(fval_80) * static_cast<f64>(fres_77));
                    u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x40);
                    detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_81);
                    detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_82);
                    u32 val_84 = detail::readField<u32>(stack_buf.ptr(), 0x44);
                    f32 fval_85 = detail::readField<f32>(self, 0xe0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x74, val_84);
                    f32 fval_86 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                    detail::writeField<u32>(stack_buf.ptr(), 0x70, val_83);
                    f32 ps0_87 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                    f32 ps1_88 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                    f32 fval_89 =
                        static_cast<f32>(static_cast<f64>(fval_85) - static_cast<f64>(fval_86));
                    f32 ps0_90 = detail::readField<f32>(self, 0xd8);
                    f32 ps1_91 = detail::readField<f32>(self, 0xdc);
                    f32 ps0_92 =
                        static_cast<f32>(static_cast<f64>(ps0_90) - static_cast<f64>(ps0_87));
                    f32 ps1_93 =
                        static_cast<f32>(static_cast<f64>(ps1_91) - static_cast<f64>(ps1_88));
                    detail::writeField<f32>(self, 0xe0, fval_89);
                    detail::writeField<f32>(self, 0xd8, ps0_92);
                    detail::writeField<f32>(self, 0xdc, ps1_93);
                } else {
                    u8 flag_94 = detail::readField<u8>(self, 0xf0);
                    if (!((static_cast<s32>(static_cast<u32>(flag_94)) == 0))) {
                        u32 val_98 = detail::readField<u32>(self, 0xc);
                        (void)detail::readField<u32>(detail::globalPtr(val_98), 0x104);
                        f32 fres_100 = detail::vcallAt<f32>(self, 0xc, 0x104, fres_33);
                        f32 ps0_101 =
                            static_cast<f32>(static_cast<f64>(ps0_34) * static_cast<f64>(fres_100));
                        f32 ps1_102 =
                            static_cast<f32>(static_cast<f64>(ps1_35) * static_cast<f64>(fres_100));
                        f32 fval_103 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
                        detail::writeField<f32>(stack_buf.ptr(), 0x3c, ps0_101);
                        detail::writeField<f32>(stack_buf.ptr(), 0x40, ps1_102);
                        u32 val_104 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
                        f32 fval_105 = static_cast<f32>(static_cast<f64>(fval_103) *
                                                        static_cast<f64>(fres_100));
                        u32 val_106 = detail::readField<u32>(stack_buf.ptr(), 0x40);
                        detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_104);
                        detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_105);
                        u32 val_107 = detail::readField<u32>(stack_buf.ptr(), 0x44);
                        f32 fval_108 = detail::readField<f32>(self, 0xe0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x74, val_107);
                        f32 fval_109 = detail::readField<f32>(stack_buf.ptr(), 0x74);
                        detail::writeField<u32>(stack_buf.ptr(), 0x70, val_106);
                        f32 ps0_110 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
                        f32 ps1_111 = detail::readField<f32>(stack_buf.ptr(), 0x70);
                        f32 fval_112 = static_cast<f32>(static_cast<f64>(fval_108) -
                                                        static_cast<f64>(fval_109));
                        f32 ps0_113 = detail::readField<f32>(self, 0xd8);
                        f32 ps1_114 = detail::readField<f32>(self, 0xdc);
                        f32 ps0_115 =
                            static_cast<f32>(static_cast<f64>(ps0_113) - static_cast<f64>(ps0_110));
                        f32 ps1_116 =
                            static_cast<f32>(static_cast<f64>(ps1_114) - static_cast<f64>(ps1_111));
                        detail::writeField<f32>(self, 0xe0, fval_112);
                        detail::writeField<f32>(self, 0xd8, ps0_115);
                        detail::writeField<f32>(self, 0xdc, ps1_116);
                    }
                }
                botw::abi::call<void>(0x020e4428u, self, detail::addOffset(stack_buf.ptr(), 0x24));
                u32 val_117 = detail::readField<u32>(self, 0xc);
                (void)detail::readField<u32>(detail::globalPtr(val_117), 0x154);
                detail::vcallAt<void>(self, 0xc, 0x154);
                f32 fval_120 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                if (!((static_cast<f64>(fval_120) == static_cast<f64>(0.0f)))) {
                    return;
                } else {
                    f32 fval_121 = detail::readField<f32>(stack_buf.ptr(), 0x28);
                    if (!((static_cast<f64>(fval_121) == static_cast<f64>(0.0f)))) {
                        return;
                    } else {
                        f32 fval_122 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
                        if (!((static_cast<f64>(fval_122) == static_cast<f64>(0.0f)))) {
                            return;
                        } else {
                            detail::setFinished(self);
                            return;
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x020e45dc, &action_ArrowShootMove_calc__020e45dc);

void action_DragonFollow_calc__0216a7a8(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0206803cu, self);
    u32 res_1 = botw::abi::call<u32>(0x0216a65cu, self);
    u32 val_2 = (res_1 & 0x1u);
    botw::abi::call<void>(0x0216a66cu, self);
    u32 val_4 = detail::readField<u32>(self, 0x908);
    if (!((static_cast<s32>(val_4) == 0))) {
        if (static_cast<s32>(val_4) == 2) {
            botw::abi::call<void>(0x02068608u, self, 0x0u);
            return;
        } else {
            if (static_cast<s32>(val_2) == 0) {
                botw::abi::call<void>(0x02068608u, self, 0x0u);
                return;
            } else {
                u8 flag_5 = detail::readField<u8>(self, 0x2a8);
                if (static_cast<s32>(static_cast<u32>(flag_5)) == 0) {
                    botw::abi::call<void>(0x02068608u, self, 0x1u);
                    u32 res_6 = botw::abi::call<u32>(0x020698c4u, self);
                    if (static_cast<s32>(res_6) == 0) {
                        u8 gflag_7 = detail::readGlobal<u8>(0x1046303eu);
                        if (!(!((static_cast<s32>(static_cast<u32>(gflag_7)) == 0)))) {
                            u32 val_9 = detail::readField<u32>(self, 0xc);
                            (void)detail::readField<u32>(detail::globalPtr(val_9), 0x104);
                            u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x104);
                            if (!((static_cast<s32>(res_11) == 0))) {
                                detail::writeField<u32>(self, 0x908, 0x2u);
                            }
                        }
                        botw::abi::call<void>(0x02068c34u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x02068608u, self, 0x0u);
                        detail::writeField<u8>(self, 0x2a8, static_cast<u8>(0x1u));
                        botw::abi::call<void>(0x020683a0u, self);
                        botw::abi::call<void>(0x020684a4u, self);
                        botw::abi::call<void>(0x02068c34u, self);
                        return;
                    }
                } else {
                    u32 val_12 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0378a374u, val_12, 0x0u);
                    botw::abi::call<void>(0x02068c34u, self);
                    return;
                }
            }
        }
    } else {
        u32 res_13 = botw::abi::call<u32>(0x0216a684u, self);
        if (static_cast<s32>(res_13) == 0) {
            botw::abi::call<void>(0x02068608u, self, 0x0u);
            return;
        } else {
            u32 val_14 = (val_2 & 0x1u);
            detail::writeField<u32>(self, 0x908, 0x1u);
            if (!((static_cast<s32>(val_14) == 0))) {
                u8 flag_15 = detail::readField<u8>(self, 0x2a8);
                if (static_cast<s32>(static_cast<u32>(flag_15)) == 0) {
                    botw::abi::call<void>(0x02068608u, self, 0x1u);
                    u32 res_16 = botw::abi::call<u32>(0x020698c4u, self);
                    if (static_cast<s32>(res_16) == 0) {
                        u8 gflag_17 = detail::readGlobal<u8>(0x1046303eu);
                        if (!(!((static_cast<s32>(static_cast<u32>(gflag_17)) == 0)))) {
                            u32 val_19 = detail::readField<u32>(self, 0xc);
                            (void)detail::readField<u32>(detail::globalPtr(val_19), 0x104);
                            u32 res_21 = detail::vcallAt<u32>(self, 0xc, 0x104);
                            if (!((static_cast<s32>(res_21) == 0))) {
                                detail::writeField<u32>(self, 0x908, 0x2u);
                            }
                        }
                        botw::abi::call<void>(0x02068c34u, self);
                        return;
                    } else {
                        botw::abi::call<void>(0x02068608u, self, 0x0u);
                        detail::writeField<u8>(self, 0x2a8, static_cast<u8>(0x1u));
                        botw::abi::call<void>(0x020683a0u, self);
                        botw::abi::call<void>(0x020684a4u, self);
                        botw::abi::call<void>(0x02068c34u, self);
                        return;
                    }
                } else {
                    u32 val_22 = detail::readField<u32>(self, 0x0);
                    botw::abi::call<void>(0x0378a374u, val_22, 0x0u);
                    botw::abi::call<void>(0x02068c34u, self);
                    return;
                }
            } else {
                botw::abi::call<void>(0x02068608u, self, 0x0u);
                return;
            }
        }
    }
}
BOTW_EXPORT(0x0216a7a8, &action_DragonFollow_calc__0216a7a8);

void action_ItemAmiiboSelectDropTable_calc__022b70f8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0xf0u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x2c);
    u32 res_3 = detail::vcallAt<u32>(self, 0xc, 0x2c);
    if (!(!((static_cast<s32>(res_3) == 0)))) {
        u32 val_4 = detail::readField<u32>(self, 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_4), 0x24);
        u32 res_6 = detail::vcallAt<u32>(self, 0xc, 0x24);
        if (!(!((static_cast<s32>(res_6) == 0)))) {
            u32 val_7 = detail::readField<u32>(self, 0xf0);
            u32 val_8 = detail::readField<u32>(self, 0xf4);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
            botw::abi::call<void>(0x022b5e44u, self, detail::addOffset(stack_buf.ptr(), 0x10),
                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0xc));
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x0u);
            detail::writeField<u32>(stack_buf.ptr(), 0xe8, 0x10073400u);
            botw::abi::call<void>(0x031f9818u, detail::addOffset(stack_buf.ptr(), 0x24));
            u32 val_9 = (0x10260000u + 0x3910u);
            u32 gval_10 = detail::readGlobal<u32>(0x104634acu);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10073478u);
            u32 val_11 = (gval_10 + 0x58u);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
            botw::abi::call<void>(0x031f9870u, detail::addOffset(stack_buf.ptr(), 0x24), val_11,
                                  detail::addOffset(stack_buf.ptr(), 0x18), 0xcu, 0x4u);
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            (void)detail::readField<u32>(detail::globalPtr(val_12), 0x1c);
            detail::vcallWithThis<void>(stack_buf.ptr(), 0x14, 0x1c,
                                        detail::addOffset(stack_buf.ptr(), 0x10));
            u32 gval_15 = detail::readGlobal<u32>(0x1047c2b8u);
            u32 gval_16 = detail::readGlobal<u32>(0x10463f6cu);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            u32 val_18 = detail::readField<u32>(detail::globalPtr(gval_16), 0x10);
            botw::abi::call<void>(0x037b5e8cu, gval_15, val_17, val_18, 0x0u,
                                  detail::addOffset(stack_buf.ptr(), 0x20), 0x0u, 0x2u);
            detail::setFinished(self);
        }
    }
    return;
}
BOTW_EXPORT(0x022b70f8, &action_ItemAmiiboSelectDropTable_calc__022b70f8);

void action_LynelMove_calc__022ed5d8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x020c5b00u, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    u32 val_6 = detail::readField<u32>(self, 0xc);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_5);
    u32 val_8 = (val_6 + 0x100u);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_9);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_4);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x4);
    u32 res_11 = botw::abi::call<u32>(val_10, self);
    f32 ps0_12 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 ps1_13 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    f32 ps0_14 = detail::readField<f32>(detail::globalPtr(res_11), 0x0);
    f32 ps1_15 = detail::readField<f32>(detail::globalPtr(res_11), 0x4);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 ps0_17 = static_cast<f32>(static_cast<f64>(ps0_14) - static_cast<f64>(ps0_12));
    f32 ps1_18 = static_cast<f32>(static_cast<f64>(ps1_15) - static_cast<f64>(ps1_13));
    detail::writeField<f32>(stack_buf.ptr(), 0x20, ps0_17);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, ps1_18);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(res_11), 0x8);
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_19) - static_cast<f64>(fval_16));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_20);
    f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_21);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_23);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_25 = static_cast<f32>(static_cast<f64>(fval_24) * static_cast<f64>(fval_24));
    u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    f32 fval_27 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_22), static_cast<f64>(fval_22), static_cast<f64>(fval_25)));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_26);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    f32 fmv_28 = fval_27;
    if (!(!((static_cast<f64>(fval_27) > static_cast<f64>(0.0f))))) {
        f64 dval_32 = (1.0 / std::sqrt(static_cast<f64>(fval_27)));
        f32 fval_33 = static_cast<f32>(dval_32 * dval_32);
        f32 fval_34 = static_cast<f32>(dval_32 * static_cast<f64>(0.5f));
        f32 fval_35 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_33), static_cast<f64>(fval_27), -(static_cast<f64>(3.0f))));
        f32 fval_36 = static_cast<f32>(static_cast<f64>(fval_35) * static_cast<f64>(fval_34));
        f32 ps0_37 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_40 = static_cast<f32>(static_cast<f64>(ps0_37) * static_cast<f64>(fval_36));
        f32 ps1_41 = static_cast<f32>(static_cast<f64>(ps1_38) * static_cast<f64>(fval_36));
        f32 fval_42 = static_cast<f32>(static_cast<f64>(fval_39) * static_cast<f64>(fval_36));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_40);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_41);
        f32 fval_43 = static_cast<f32>(static_cast<f64>(fval_27) * static_cast<f64>(fval_36));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_42);
        fmv_28 = fval_43;
    }
    u32 val_44 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b3bb08u, detail::addOffset(self, 0x44), val_44,
                          detail::addOffset(stack_buf.ptr(), 0x8), fmv_28);
    return;
}
BOTW_EXPORT(0x022ed5d8, &action_LynelMove_calc__022ed5d8);

void action_TeleportForceApperPosition_calc__0242266c(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(self, 0x6c);
    if (!(!((static_cast<s32>(static_cast<u32>(flag_1)) == 0)))) {
        botw::abi::call<void>(0x0242169cu, self);
    }
    u32 val_3 = detail::readField<u32>(self, 0x50);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    if (!((static_cast<s32>(static_cast<u32>(flag_4)) == 0))) {
        u8 flag_5 = detail::readField<u8>(self, 0xb);
        u32 val_6 = (static_cast<u32>(flag_5) & 0x1u);
        if (!((static_cast<s32>(val_6) == 0))) {
            u32 val_7 = detail::readField<u32>(self, 0x0);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x204);
            u32 val_9 = detail::readField<u32>(self, 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_7), 0x214);
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_10);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_7), 0x224);
            u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_14 = (val_9 + 0x108u);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_12);
            u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_13);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_15);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_14), 0x4);
            u32 res_17 = botw::abi::call<u32>(val_16, self);
            f32 fval_18 = detail::readField<f32>(detail::globalPtr(res_17), 0x8);
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 fval_20 = detail::readField<f32>(detail::globalPtr(res_17), 0x0);
            f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_18) - static_cast<f64>(fval_19));
            f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_23 = static_cast<f32>(static_cast<f64>(fval_20) - static_cast<f64>(fval_22));
            f32 fval_24 = static_cast<f32>(static_cast<f64>(fval_21) * static_cast<f64>(fval_21));
            f32 fval_25 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_23), static_cast<f64>(fval_23), static_cast<f64>(fval_24)));
            f32 fmv_27 = 0.0f;
            if (!(!((static_cast<f64>(fval_25) > static_cast<f64>(0.0f))))) {
                f64 dval_29 = (1.0 / std::sqrt(static_cast<f64>(fval_25)));
                f32 fval_30 = static_cast<f32>(dval_29 * dval_29);
                f32 fval_31 = static_cast<f32>(dval_29 * static_cast<f64>(0.5f));
                f32 fval_32 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_30), static_cast<f64>(fval_25),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_33 =
                    static_cast<f32>(static_cast<f64>(fval_32) * static_cast<f64>(fval_31));
                fmv_27 = fval_33;
            }
            f32 fval_34 = static_cast<f32>(static_cast<f64>(fmv_27) * static_cast<f64>(fval_25));
            f32 fres_35 = botw::abi::call<f32>(0x037924b4u, detail::addOffset(self, 0x60));
            f32 fval_36 = detail::readField<f32>(self, 0x60);
            if (!((static_cast<f64>(fval_36) > static_cast<f64>(1.1920929e-07f)))) {
                u32 val_37 = detail::readField<u32>(self, 0xc);
                (void)detail::readField<u32>(detail::globalPtr(val_37), 0x12c);
                detail::vcallAt<void>(self, 0xc, 0x12c, fres_35);
                detail::writeField<u8>(self, 0x6c, static_cast<u8>(0x0u));
            } else {
                u32 val_39 = detail::readField<u32>(self, 0x4c);
                f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_39), 0x0);
                if (static_cast<f64>(fval_34) < static_cast<f64>(fval_40)) {
                    u32 val_41 = detail::readField<u32>(self, 0xc);
                    (void)detail::readField<u32>(detail::globalPtr(val_41), 0x12c);
                    detail::vcallAt<void>(self, 0xc, 0x12c, fres_35);
                    detail::writeField<u8>(self, 0x6c, static_cast<u8>(0x0u));
                } else {
                    u32 val_43 = detail::readField<u32>(self, 0xc);
                    (void)detail::readField<u32>(detail::globalPtr(val_43), 0x10c);
                    u32 res_45 = detail::vcallAt<u32>(self, 0xc, 0x10c, fres_35);
                    (void)detail::readField<u32>(detail::globalPtr(val_43), 0x114);
                    u32 res_47 = detail::vcallAt<u32>(self, 0xc, 0x114);
                    botw::abi::call<void>(0x024212d0u, self, res_45, res_47);
                    detail::writeField<u8>(self, 0x6c, static_cast<u8>(0x1u));
                }
            }
        }
    }
    return;
}
BOTW_EXPORT(0x0242266c, &action_TeleportForceApperPosition_calc__0242266c);

void action_WaterSurfaceMove_calc__02460690(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_4);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(self, 0x18));
    u32 val_5 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x037985e0u, val_5, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_6 = detail::readField<u32>(self, 0x14);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    f32 ps0_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    f32 ps1_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x4);
    f32 ps0_10 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_7), 0xf4);
    f32 ps0_13 = static_cast<f32>(static_cast<f64>(ps0_8) - static_cast<f64>(ps0_10));
    f32 ps1_14 = static_cast<f32>(static_cast<f64>(ps1_9) - static_cast<f64>(ps1_11));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, ps0_13);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, ps1_14);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_6), 0x8);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    f32 fval_18 = static_cast<f32>(static_cast<f64>(fval_15) - static_cast<f64>(fval_16));
    u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_17);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_18);
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_19);
    detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_20);
    f32 fres_21 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x54));
    f32 fval_22 = detail::readField<f32>(self, 0x20);
    u32 val_23 = detail::readField<u32>(self, 0x14);
    if (static_cast<f64>(fres_21) > static_cast<f64>(fval_22)) {
        u32 gval_24 = detail::readGlobal<u32>(0x1047c258u);
        u32 res_25 = botw::abi::call<u32>(0x04005070u, fres_21);
        u32 val_26 = (res_25 << 2u);
        u32 val_27 = (0x10550000u + 0xffffaba0u);
        u32 val_28 = detail::readGuest<u32>((val_26 + val_27));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_28);
        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        u32 val_30 = (gval_24 + 0xc0u);
        u32 mval_31 = val_30;
        if (!(!((val_29 < 0x3u)))) {
            u32 val_32 = (val_29 << 2u);
            u32 val_33 = (val_30 + val_32);
            mval_31 = val_33;
        }
        u32 val_34 = detail::readField<u32>(detail::globalPtr(mval_31), 0x0);
        f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_34), 0x0);
        f32 fval_36 = static_cast<f32>(static_cast<f64>(fval_22) * static_cast<f64>(fval_35));
        botw::abi::call<void>(0x020077e4u, detail::addOffset(stack_buf.ptr(), 0x8), val_23,
                              fval_36);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_37);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_38);
        detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_39);
        if (!((static_cast<s32>(val_12) == 0))) {
            botw::abi::call<void>(0x03489a80u, val_12, detail::addOffset(stack_buf.ptr(), 0x24),
                                  1.1920929e-07f);
        }
        return;
    } else {
        f32 fval_40 = detail::readField<f32>(detail::globalPtr(val_23), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_40);
        f32 fval_41 = detail::readField<f32>(detail::globalPtr(val_23), 0x4);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_41);
        f32 fval_42 = detail::readField<f32>(detail::globalPtr(val_23), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x50, fval_42);
        if (!((static_cast<s32>(val_12) == 0))) {
            botw::abi::call<void>(0x03486cd4u, val_12, detail::addOffset(stack_buf.ptr(), 0x24),
                                  0x1u);
            botw::abi::call<void>(0x03489708u, val_12, 0x10549dd0u, 1.1920929e-07f);
        }
        detail::setFinished(self);
        return;
    }
}
BOTW_EXPORT(0x02460690, &action_WaterSurfaceMove_calc__02460690);

void action_PlayerDamage_calc__02c773a4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d8e888u, val_1);
    if (!(!((static_cast<s32>(res_2) == 0)))) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02ddfcbcu, val_3);
    }
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x12b8);
    u32 val_6 = (val_4 + 0x1ae4u);
    botw::abi::call<void>(0x037945e8u, val_6, detail::addOffset(stack_buf.ptr(), 0x8), fval_5);
    u32 val_7 = detail::readField<u32>(self, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_7), 0x104);
    detail::vcallAt<void>(self, 0xc, 0x104);
    u32 val_9 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_9);
    return;
}
BOTW_EXPORT(0x02c773a4, &action_PlayerDamage_calc__02c773a4);

void action_PlayerMiddleDamage_calc__02cb2204(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d8e888u, val_1);
    if (!(!((static_cast<s32>(res_2) == 0)))) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02ddfcbcu, val_3);
    }
    u32 val_4 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x12b8);
    u32 val_6 = (val_4 + 0x1ae4u);
    botw::abi::call<void>(0x037945e8u, val_6, detail::addOffset(stack_buf.ptr(), 0x8), fval_5);
    u32 val_7 = detail::readField<u32>(self, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_7), 0x104);
    detail::vcallAt<void>(self, 0xc, 0x104);
    u32 val_9 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02d6b514u, val_9);
    return;
}
BOTW_EXPORT(0x02cb2204, &action_PlayerMiddleDamage_calc__02cb2204);

void action_HorseKickBackAction_calc__032c86c4(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xe8);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x424);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_5 = botw::abi::call<u32>(val_3, val_1);
    u8 flag_6 = detail::readField<u8>(self, 0x1c);
    u32 val_7 = (static_cast<u32>(flag_6) & 0x3u);
    if (!((static_cast<s32>(val_7) == 3))) {
        u32 res_8 = botw::abi::call<u32>(0x0370e3bcu, val_4, 0x0u, 0x0u);
        if (!((static_cast<s32>(res_8) == 0))) {
            if (!((static_cast<s32>(res_5) == 0))) {
                u32 val_9 = detail::readField<u32>(self, 0x10);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
                if (!((static_cast<s32>(val_10) < 0))) {
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_10);
                    botw::abi::call<void>(0x032e1190u, res_5,
                                          detail::addOffset(stack_buf.ptr(), 0xc),
                                          detail::addOffset(stack_buf.ptr(), 0x10));
                    u32 val_11 = detail::readField<u32>(self, 0x10);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_11), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
                    u32 val_13 = (val_12 ^ 0x80000000u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
                    (void)detail::readField<f64>(stack_buf.ptr(), 0x18);
                    botw::abi::call<void>(0x03713060u, val_4, 0xau,
                                          static_cast<f32>(static_cast<s32>(val_12)), 0x0u);
                }
            }
            botw::abi::call<void>(0x0370d910u, val_4, 0x0u, 0x0u, 0x1u);
            detail::setFinished(self);
        }
    }
    u32 gval_18 = detail::readGlobal<u32>(0x102a7d20u);
    u32 val_19 = (0x102a0000u + 0x7d20u);
    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_18);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_20);
    u32 res_21 = botw::abi::call<u32>(0x0370f324u, val_4, 0x47u, 0x0u, 0x0u, 0x0u,
                                      detail::addOffset(stack_buf.ptr(), 0x20), 0x1u);
    if (!((static_cast<s32>(res_21) == 0))) {
        detail::setFinished(self);
    }
    u32 val_22 = detail::readField<u32>(self, 0x0);
    u32 res_23 = botw::abi::call<u32>(0x037966a8u, val_22);
    if (!((static_cast<s32>(res_23) == 0))) {
        botw::abi::call<void>(0x03309c1cu, res_5, val_4, res_23);
    }
    u8 flag_24 = detail::readField<u8>(self, 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_26 = (static_cast<u32>(flag_24) & ~(0x1u));
    detail::writeField<u8>(self, 0x1c, static_cast<u8>(val_26));
    return;
}
BOTW_EXPORT(0x032c86c4, &action_HorseKickBackAction_calc__032c86c4);

void action_HorseWaitThrowOffAction_calc__032d58d8(ksys::act::ai::ActionBase* self) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xe8);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x424);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_5 = botw::abi::call<u32>(val_3, val_1);
    botw::abi::call<void>(0x03713060u, val_4, 0x1u, 0.0f, 0x0u);
    botw::abi::call<void>(0x03713060u, val_4, 0x2u, 0.0f, 0x0u);
    botw::abi::call<void>(0x03713060u, val_4, 0x9u, 0.0f, 0x0u);
    u32 res_6 = botw::abi::call<u32>(0x0370e3bcu, val_4, 0x0u, 0x0u);
    if (!((static_cast<s32>(res_6) == 0))) {
        if (!((static_cast<s32>(res_5) == 0))) {
            u32 val_7 = detail::readField<u32>(self, 0x10);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
            if (!((static_cast<s32>(val_8) < 0))) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, val_8);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
                botw::abi::call<void>(0x032e1190u, res_5, detail::addOffset(stack_buf.ptr(), 0x8),
                                      detail::addOffset(stack_buf.ptr(), 0xc));
                u32 val_9 = detail::readField<u32>(self, 0x10);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x0);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x43300000u);
                u32 val_11 = (val_10 ^ 0x80000000u);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
                (void)detail::readField<f64>(stack_buf.ptr(), 0x10);
                botw::abi::call<void>(0x03713060u, val_4, 0xau,
                                      static_cast<f32>(static_cast<s32>(val_10)), 0x0u);
            }
        }
        botw::abi::call<void>(0x0370d910u, val_4, 0x0u, 0x0u, 0x1u);
        detail::setFinished(self);
    }
    u32 val_16 = detail::readField<u32>(self, 0x0);
    u32 res_17 = botw::abi::call<u32>(0x037966a8u, val_16);
    if (!((static_cast<s32>(res_17) == 0))) {
        botw::abi::call<void>(0x03309c1cu, res_5, val_4, res_17);
    }
    return;
}
BOTW_EXPORT(0x032d58d8, &action_HorseWaitThrowOffAction_calc__032d58d8);

void action_AlertNearbyEnemies_enter__020befb8(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023572e8u, self, params);
    botw::abi::call<void>(0x020bef98u, self);
    return;
}
BOTW_EXPORT(0x020befb8, &action_AlertNearbyEnemies_enter__020befb8);

void action_AnimalPlayASAndKeepOnGround_enter__020c83e8(ksys::act::ai::ActionBase* self,
                                                        ksys::act::ai::InlineParamPack* params) {
    u32 val_1 = detail::readField<u32>(self, 0x3c);
    detail::writeField<u8>(detail::globalPtr(val_1), 0x0, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x023572e8u, self, params);
    detail::writeField<f32>(self, 0x48, -1.0f);
    detail::writeField<f32>(self, 0x40, 15.0f);
    detail::writeField<f32>(self, 0x44, 15.0f);
    return;
}
BOTW_EXPORT(0x020c83e8, &action_AnimalPlayASAndKeepOnGround_enter__020c83e8);

void action_AnmBlownOff_enter__020cd678(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<detail::LocalStorage<0x48u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x40);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!((static_cast<u32>(flag_3) == static_cast<u32>(gflag_2)))) {
        u32 val_5 = detail::readField<u32>(self, 0x44);
        (void)detail::readField<u32>(detail::globalPtr(val_5), 0x1c);
        detail::vcallWithThis<void>(self, 0x44, 0x1c, detail::addOffset(self, 0x40), params);
        u32 val_7 = detail::readField<u32>(self, 0x40);
        botw::abi::call<void>(0x037946f0u, self, val_7, 0x0u, 0x0u, 0x0u, -1.0f);
    }
    u32 val_9 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    u32 res_10 = botw::abi::call<u32>(0x02b62bc8u, val_9);
    if (static_cast<s32>(res_10) == 0) {
        u32 val_34 = detail::readField<u32>(self, 0x0);
        detail::writeField<u8>(self, 0x58, static_cast<u8>(0x0u));
        u32 res_35 = botw::abi::call<u32>(0x037966a8u, val_34);
        if (!((static_cast<s32>(res_35) == 0))) {
            botw::abi::call<void>(0x0344a3e8u, res_35, 0x1u);
            u32 val_36 = detail::readField<u32>(self, 0x18);
            f32 fval_37 = detail::readField<f32>(detail::globalPtr(val_36), 0x0);
            botw::abi::call<void>(0x0344e840u, res_35, fval_37);
            botw::abi::call<void>(0x02b63230u, res_35, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_38 = detail::readField<u32>(self, 0x14);
            f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_38), 0x0);
            f32 fval_40 = static_cast<f32>(static_cast<f64>(fval_39) * static_cast<f64>(1.0f));
            botw::abi::call<void>(0x02b738c0u, res_35, fval_40);
            u32 res_41 = botw::abi::call<u32>(0x0344a570u, res_35);
            if (!((static_cast<s32>(res_41) == 0))) {
                detail::writeField<u8>(self, 0x58, static_cast<u8>(0x1u));
                detail::writeField<f32>(self, 0x54, 2.0f);
            }
        }
    } else {
        f32 fres_42 = botw::abi::call<f32>(0x02ae7a74u, res_10);
        u32 val_43 = detail::readField<u32>(self, 0x3c);
        u8 flag_44 = detail::readField<u8>(detail::globalPtr(val_43), 0x0);
        u32 val_45 = detail::readField<u32>(detail::globalPtr(res_10), 0x1c);
        if (static_cast<s32>(static_cast<u32>(flag_44)) == 0) {
            (void)detail::readField<u32>(detail::globalPtr(val_45), 0xec);
            detail::vcallWithThis<void>(detail::globalPtr(res_10), 0x1c, 0xec, res_10,
                                        detail::addOffset(stack_buf.ptr(), 0x8), fres_42);
            u32 val_71 = detail::readField<u32>(self, 0x0);
            detail::writeField<u8>(self, 0x58, static_cast<u8>(0x0u));
            u32 res_72 = botw::abi::call<u32>(0x037966a8u, val_71);
            if (!((static_cast<s32>(res_72) == 0))) {
                botw::abi::call<void>(0x0344a3e8u, res_72, 0x1u);
                u32 val_73 = detail::readField<u32>(self, 0x18);
                f32 fval_74 = detail::readField<f32>(detail::globalPtr(val_73), 0x0);
                botw::abi::call<void>(0x0344e840u, res_72, fval_74);
                botw::abi::call<void>(0x02b63230u, res_72, detail::addOffset(stack_buf.ptr(), 0x8));
                u32 val_75 = detail::readField<u32>(self, 0x14);
                f32 fval_76 = detail::readField<f32>(detail::globalPtr(val_75), 0x0);
                f32 fval_77 =
                    static_cast<f32>(static_cast<f64>(fval_76) * static_cast<f64>(fres_42));
                botw::abi::call<void>(0x02b738c0u, res_72, fval_77);
                u32 res_78 = botw::abi::call<u32>(0x0344a570u, res_72);
                if (!((static_cast<s32>(res_78) == 0))) {
                    detail::writeField<u8>(self, 0x58, static_cast<u8>(0x1u));
                    detail::writeField<f32>(self, 0x54, 2.0f);
                }
            }
        } else {
            (void)detail::readField<u32>(detail::globalPtr(val_45), 0xf4);
            detail::vcallWithThis<void>(detail::globalPtr(res_10), 0x1c, 0xf4, res_10,
                                        detail::addOffset(stack_buf.ptr(), 0x8), fres_42);
            u32 val_80 = detail::readField<u32>(self, 0x0);
            detail::writeField<u8>(self, 0x58, static_cast<u8>(0x0u));
            u32 res_81 = botw::abi::call<u32>(0x037966a8u, val_80);
            if (!((static_cast<s32>(res_81) == 0))) {
                botw::abi::call<void>(0x0344a3e8u, res_81, 0x1u);
                u32 val_82 = detail::readField<u32>(self, 0x18);
                f32 fval_83 = detail::readField<f32>(detail::globalPtr(val_82), 0x0);
                botw::abi::call<void>(0x0344e840u, res_81, fval_83);
                botw::abi::call<void>(0x02b63230u, res_81, detail::addOffset(stack_buf.ptr(), 0x8));
                u32 val_84 = detail::readField<u32>(self, 0x14);
                f32 fval_85 = detail::readField<f32>(detail::globalPtr(val_84), 0x0);
                f32 fval_86 =
                    static_cast<f32>(static_cast<f64>(fval_85) * static_cast<f64>(fres_42));
                botw::abi::call<void>(0x02b738c0u, res_81, fval_86);
                u32 res_87 = botw::abi::call<u32>(0x0344a570u, res_81);
                if (!((static_cast<s32>(res_87) == 0))) {
                    detail::writeField<u8>(self, 0x58, static_cast<u8>(0x1u));
                    detail::writeField<f32>(self, 0x54, 2.0f);
                }
            }
        }
    }
    botw::abi::call<void>(0x020cd59cu, self);
    u32 val_88 = detail::readField<u32>(self, 0x10);
    u32 val_89 = detail::readField<u32>(detail::globalPtr(val_88), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
    u32 val_90 = (val_89 ^ 0x80000000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_90);
    f64 dval_91 = detail::readField<f64>(stack_buf.ptr(), 0x18);
    f64 dval_92 = (dval_91 - 4503601774854144.0);
    f32 fval_93 = static_cast<f32>(dval_92);
    detail::writeField<f32>(self, 0x48, fval_93);
    detail::writeField<f32>(self, 0x4c, fval_93);
    detail::writeField<f32>(self, 0x50, -1.0f);
    return;
}
BOTW_EXPORT(0x020cd678, &action_AnmBlownOff_enter__020cd678);

void action_BackSwim_enter__020fdab0(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x78u>> stack_buf{};
    botw::abi::call<void>(0x0245ca10u, self);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!((static_cast<s32>(res_2) == 0))) {
        u32 val_3 = detail::readField<u32>(self, 0x34);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x43300000u);
        u32 val_5 = (val_4 ^ 0x80000000u);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_5);
        f64 dval_6 = detail::readField<f64>(stack_buf.ptr(), 0x38);
        f64 dval_7 = (dval_6 - 4503601774854144.0);
        u32 val_8 = detail::readField<u32>(self, 0x0);
        f32 fval_9 = static_cast<f32>(dval_7);
        detail::writeField<f32>(self, 0x94, fval_9);
        detail::writeField<f32>(self, 0x98, fval_9);
        detail::writeField<f32>(self, 0x9c, -1.0f);
        detail::writeField<f32>(self, 0xa0, 20.0f);
        detail::writeField<f32>(self, 0xa4, 20.0f);
        u32 val_10 = (val_8 + 0x25cu);
        detail::writeField<f32>(self, 0xa8, -1.0f);
        f32 fres_11 = botw::abi::call<f32>(0x03c6fcf0u, val_10);
        detail::writeField<f32>(self, 0x58, fres_11);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x5c, fres_11);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x70), val_12);
        u32 val_13 = detail::readField<u32>(self, 0x0);
        u32 val_14 = (val_13 + 0x268u);
        f32 fres_15 = botw::abi::call<f32>(0x03c6fcf0u, val_14);
        f32 fval_16 = detail::readField<f32>(self, 0x58);
        f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_16) * static_cast<f64>(fval_16));
        detail::writeField<f32>(self, 0x64, fres_15);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_16);
        f32 fval_18 = static_cast<f32>(static_cast<f64>(fval_17) + static_cast<f64>(fval_17));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_16);
        f32 fval_19 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_16), static_cast<f64>(fval_16), static_cast<f64>(fval_18)));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_16);
        detail::writeField<f32>(self, 0x68, fres_15);
        f32 fmv_21 = fval_19;
        if (!(!((static_cast<f64>(fval_19) > static_cast<f64>(0.0f))))) {
            f64 dval_23 = (1.0 / std::sqrt(static_cast<f64>(fval_19)));
            f32 fval_24 = static_cast<f32>(dval_23 * dval_23);
            f32 fval_25 = static_cast<f32>(dval_23 * static_cast<f64>(0.5f));
            f32 fval_26 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_24), static_cast<f64>(fval_19), -(static_cast<f64>(3.0f))));
            f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_26) * static_cast<f64>(fval_25));
            f32 fval_28 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_28) * static_cast<f64>(fval_27));
            f32 fval_30 = static_cast<f32>(static_cast<f64>(fval_19) * static_cast<f64>(fval_27));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_29);
            fmv_21 = fval_30;
        }
        f32 fval_31 = static_cast<f32>(static_cast<f64>(fmv_21) * static_cast<f64>(30.0f));
        botw::abi::call<void>(0x03448b44u, res_2, fval_31);
        u32 val_32 = detail::readField<u32>(self, 0x0);
        f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_32), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_33);
        f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_32), 0x210);
        u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_34);
        f32 fval_36 = detail::readField<f32>(detail::globalPtr(val_32), 0x220);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_35);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        f32 fval_39 = (-(fval_37));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_36);
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_38);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_40);
        f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        f32 fval_43 = (-(fval_41));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_39);
        u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        f32 fval_45 = (-(fval_42));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_43);
        u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_45);
        u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_44);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_46);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_47);
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x4c), val_46,
                              val_40, val_47, val_32);
        u8 flag_49 = detail::readField<u8>(self, 0xb);
        u32 val_50 = detail::readField<u32>(self, 0x0);
        u32 val_51 = (static_cast<u32>(flag_49) | 0x4u);
        detail::writeField<u8>(self, 0xb, static_cast<u8>(val_51));
        u32 val_52 = detail::readField<u32>(detail::globalPtr(val_50), 0x394);
        u32 mval_54 = 0x0u;
        if (!((static_cast<s32>(val_52) == 0))) {
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x10020a0cu);
            u32 val_55 = (0x10260000u + 0x3910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_55);
            u32 res_56 = botw::abi::call<u32>(0x0370d704u, val_52,
                                              detail::addOffset(stack_buf.ptr(), 0x2c), val_50);
            u32 mval_57 = 0x0u;
            if (!((static_cast<s32>(res_56) == 0))) {
                mval_57 = 0x1u;
            }
            mval_54 = mval_57;
        }
        if (!((static_cast<s32>(mval_54) == 0))) {
            botw::abi::call<void>(0x037946f0u, self, 0x10020a0cu, 0x1u, 0x0u, 0x0u, -1.0f);
        }
    }
    return;
}
BOTW_EXPORT(0x020fdab0, &action_BackSwim_enter__020fdab0);

void action_BeginObservation_enter__021150c8(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!((static_cast<u32>(flag_3) == static_cast<u32>(gflag_2)))) {
        u32 val_4 = detail::readField<u32>(self, 0x18);
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        if (!((static_cast<u32>(flag_5) == static_cast<u32>(gflag_2)))) {
            return;
        }
    }
    detail::setFailed(self);
    return;
}
BOTW_EXPORT(0x021150c8, &action_BeginObservation_enter__021150c8);

void action_DemoFindPlayer_enter__02157520(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0242a618u, self);
    u32 res_1 = botw::abi::call<u32>(0x02b62ba8u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294e1d0u, val_2, res_1, 0x0u, 0x0u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x364);
    u32 val_5 = (val_4 | 0x2000000u);
    detail::writeField<u32>(detail::globalPtr(val_3), 0x364, val_5);
    return;
}
BOTW_EXPORT(0x02157520, &action_DemoFindPlayer_enter__02157520);

void action_DownSwingAttack_enter__021669e0(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x25c);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x260);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x264);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_4);
    f32 fval_6 = static_cast<f32>(static_cast<f64>(fval_5) * static_cast<f64>(fval_5));
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_9 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7), static_cast<f64>(fval_6)));
    f32 fval_10 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8), static_cast<f64>(fval_9)));
    f32 fmv_11 = fval_10;
    if (!(!((static_cast<f64>(fval_10) > static_cast<f64>(0.0f))))) {
        f64 dval_13 = (1.0 / std::sqrt(static_cast<f64>(fval_10)));
        f32 fval_14 = static_cast<f32>(dval_13 * dval_13);
        f32 fval_15 = static_cast<f32>(dval_13 * static_cast<f64>(0.5f));
        f32 fval_16 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_14), static_cast<f64>(fval_10), -(static_cast<f64>(3.0f))));
        f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_16) * static_cast<f64>(fval_15));
        f32 fval_18 = static_cast<f32>(static_cast<f64>(fval_10) * static_cast<f64>(fval_17));
        fmv_11 = fval_18;
    }
    u32 val_19 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x7c, fmv_11);
    u32 val_20 = (val_19 + 0x268u);
    detail::writeField<f32>(self, 0x80, fmv_11);
    f32 fres_21 = botw::abi::call<f32>(0x03c6fcf0u, val_20);
    u32 val_22 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x88, fres_21);
    detail::writeField<f32>(self, 0x8c, fres_21);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x58), val_22);
    botw::abi::call<void>(0x021669a4u, self);
    u32 val_23 = detail::readField<u32>(self, 0x0);
    detail::writeField<u8>(self, 0xa2, static_cast<u8>(0x0u));
    detail::writeField<u8>(self, 0xa0, static_cast<u8>(0x1u));
    detail::writeField<u8>(self, 0xa1, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0294f720u, val_23, 0x4u, detail::addOffset(self, 0x40));
    return;
}
BOTW_EXPORT(0x021669e0, &action_DownSwingAttack_enter__021669e0);

void action_ForkAlwaysRotate_enter__021e5a78(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = (val_1 + 0x268u);
    f32 fres_3 = botw::abi::call<f32>(0x03c6fcf0u, val_2);
    u8 flag_4 = detail::readField<u8>(self, 0xb);
    detail::writeField<f32>(self, 0x1c, fres_3);
    u32 val_5 = (static_cast<u32>(flag_4) | 0x4u);
    detail::writeField<f32>(self, 0x20, fres_3);
    detail::writeField<u8>(self, 0xb, static_cast<u8>(val_5));
    return;
}
BOTW_EXPORT(0x021e5a78, &action_ForkAlwaysRotate_enter__021e5a78);

void action_ForkAlwaysTargetVerticalRotate_enter__021e6818(ksys::act::ai::ActionBase* self,
                                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = (val_1 + 0x268u);
    f32 fres_3 = botw::abi::call<f32>(0x03c6fcf0u, val_2);
    u32 val_4 = detail::readField<u32>(self, 0x24);
    detail::writeField<f32>(self, 0x28, fres_3);
    detail::writeField<f32>(self, 0x2c, fres_3);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    u8 flag_6 = detail::readField<u8>(self, 0xb);
    detail::writeField<u32>(self, 0x34, val_5);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_4), 0x4);
    u32 val_8 = (static_cast<u32>(flag_6) | 0x4u);
    detail::writeField<u32>(self, 0x38, val_7);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_4), 0x8);
    detail::writeField<u8>(self, 0xb, static_cast<u8>(val_8));
    detail::writeField<u32>(self, 0x3c, val_9);
    return;
}
BOTW_EXPORT(0x021e6818, &action_ForkAlwaysTargetVerticalRotate_enter__021e6818);

void action_ForkFollowGround_enter__02205364(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!((static_cast<s32>(res_2) == 0))) {
        u32 res_3 = botw::abi::call<u32>(0x0344a538u, res_2, detail::addOffset(self, 0x24));
        if (!(!((static_cast<s32>(res_3) == 0)))) {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_5);
            f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_8 = (-(fval_6));
            u32 val_9 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
            f32 fval_10 = (-(fval_7));
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_9);
            f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_8);
            f32 fval_12 = (-(fval_11));
            detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_10);
            u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_12);
            u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0x30, val_13);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x30);
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_15) * static_cast<f64>(fval_15));
            detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_16);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
            detail::writeField<u32>(stack_buf.ptr(), 0x34, val_14);
            f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x34);
            f32 fval_20 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_18), static_cast<f64>(fval_18), static_cast<f64>(fval_17)));
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_18);
            f32 fval_21 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_19), static_cast<f64>(fval_19), static_cast<f64>(fval_20)));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_15);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_19);
            f32 fmv_22 = fval_21;
            if (!(!((static_cast<f64>(fval_21) > static_cast<f64>(0.0f))))) {
                f64 dval_23 = (1.0 / std::sqrt(static_cast<f64>(fval_21)));
                f32 fval_24 = static_cast<f32>(dval_23 * dval_23);
                f32 fval_25 = static_cast<f32>(dval_23 * static_cast<f64>(0.5f));
                f32 fval_26 =
                    static_cast<f32>(-std::fma(static_cast<f64>(fval_24), static_cast<f64>(fval_21),
                                               -(static_cast<f64>(3.0f))));
                f32 fval_27 =
                    static_cast<f32>(static_cast<f64>(fval_26) * static_cast<f64>(fval_25));
                f32 ps0_28 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_29 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 ps0_31 = static_cast<f32>(static_cast<f64>(ps0_28) * static_cast<f64>(fval_27));
                f32 ps1_32 = static_cast<f32>(static_cast<f64>(ps1_29) * static_cast<f64>(fval_27));
                f32 fval_33 =
                    static_cast<f32>(static_cast<f64>(fval_30) * static_cast<f64>(fval_27));
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_31);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_32);
                f32 fval_34 =
                    static_cast<f32>(static_cast<f64>(fval_21) * static_cast<f64>(fval_27));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_33);
                fmv_22 = fval_34;
            }
            if (!(!((static_cast<f64>(fmv_22) < static_cast<f64>(1.1920929e-07f))))) {
                f32 gfval_36 = detail::readGlobal<f32>(0x10549de8u);
                u32 val_37 = (0x10550000u + 0xffff9de8u);
                f32 fval_38 = detail::readField<f32>(detail::globalPtr(val_37), 0x4);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_36);
                f32 fval_39 = detail::readField<f32>(detail::globalPtr(val_37), 0x8);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_38);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_39);
            }
            u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, val_40);
            f32 fval_42 = detail::readField<f32>(stack_buf.ptr(), 0x24);
            u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, val_41);
            f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x20);
            detail::writeField<u32>(stack_buf.ptr(), 0x28, val_43);
            f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x28);
            detail::writeField<f32>(self, 0x24, fval_44);
            detail::writeField<f32>(self, 0x2c, fval_45);
            detail::writeField<f32>(self, 0x28, fval_42);
        }
        u32 val_46 = detail::readField<u32>(self, 0x0);
        f32 fval_47 = detail::readField<f32>(detail::globalPtr(val_46), 0x204);
        detail::writeField<f32>(self, 0x30, fval_47);
        f32 fval_48 = detail::readField<f32>(detail::globalPtr(val_46), 0x214);
        detail::writeField<f32>(self, 0x34, fval_48);
        f32 fval_49 = detail::readField<f32>(detail::globalPtr(val_46), 0x224);
        detail::writeField<f32>(self, 0x38, fval_49);
        botw::abi::call<void>(0x022052f0u, self);
        u32 val_50 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b816e8u, detail::addOffset(self, 0x48), val_50);
        u32 val_51 = detail::readField<u32>(self, 0x0);
        u32 val_52 = (val_51 + 0x268u);
        f32 fres_53 = botw::abi::call<f32>(0x03c6fcf0u, val_52);
        u32 val_54 = detail::readField<u32>(self, 0x14);
        f32 fval_55 = detail::readField<f32>(detail::globalPtr(val_54), 0x0);
        u8 flag_56 = detail::readField<u8>(self, 0xb);
        f32 fmv_57 = fres_53;
        if (!(!((static_cast<f64>(fres_53) > static_cast<f64>(fval_55))))) {
            fmv_57 = fval_55;
        }
        detail::writeField<f32>(self, 0x6c, fmv_57);
        u32 val_58 = (static_cast<u32>(flag_56) | 0x4u);
        detail::writeField<u8>(self, 0xb, static_cast<u8>(val_58));
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x02205364, &action_ForkFollowGround_enter__02205364);

void action_ForkKeepRotateTurn_enter__0221018c(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = (val_1 + 0x268u);
    f32 fres_3 = botw::abi::call<f32>(0x03c6fcf0u, val_2);
    detail::writeField<f32>(self, 0x40, fres_3);
    detail::writeField<f32>(self, 0x44, fres_3);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x1c), val_1);
    u8 flag_4 = detail::readField<u8>(self, 0xb);
    u32 val_5 = (static_cast<u32>(flag_4) | 0x4u);
    detail::writeField<u8>(self, 0xb, static_cast<u8>(val_5));
    return;
}
BOTW_EXPORT(0x0221018c, &action_ForkKeepRotateTurn_enter__0221018c);

void action_FreeMove_enter__0222a860(ksys::act::ai::ActionBase* self,
                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!((static_cast<s32>(res_2) == 0))) {
        u32 res_3 = botw::abi::call<u32>(0x0344a464u, res_2);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, res_3);
        u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, res_3);
        detail::writeField<u32>(self, 0x70, val_4);
        u32 res_5 = botw::abi::call<u32>(0x0344a464u, res_2);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, res_5);
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, res_5);
        if (!((static_cast<s32>(val_6) == 3))) {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3u);
            botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0xc));
        }
        u32 val_8 = detail::readField<u32>(self, 0x0);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x204);
        u32 val_10 = detail::readField<u32>(self, 0xc);
        detail::writeField<f32>(self, 0x10, fval_9);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_8), 0x214);
        detail::writeField<f32>(self, 0x14, fval_11);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x224);
        detail::writeField<f32>(self, 0x1c, 0.0f);
        detail::writeField<f32>(self, 0x18, fval_12);
        detail::writeField<f32>(self, 0x20, 0.0f);
        detail::writeField<f32>(self, 0x24, 1.0f);
        (void)detail::readField<u32>(detail::globalPtr(val_10), 0x104);
        u32 res_14 = detail::vcallAt<u32>(self, 0xc, 0x104, res_2);
        if (static_cast<s32>(res_14) == 0) {
            detail::setFailed(self);
            detail::writeField<u32>(self, 0x34, 0x0u);
        } else {
            u32 val_15 = detail::readField<u32>(self, 0x6c);
            (void)detail::readField<u32>(detail::globalPtr(val_15), 0x1c);
            detail::vcallWithThis<void>(self, 0x6c, 0x1c, detail::addOffset(self, 0x68));
            u32 val_17 = detail::readField<u32>(self, 0x60);
            u32 val_18 = detail::readField<u32>(self, 0x68);
            u8 flag_19 = detail::readField<u8>(detail::globalPtr(val_17), 0x0);
            botw::abi::call<void>(0x037946f0u, self, val_18, static_cast<u32>(flag_19), 0x0u, 0x0u,
                                  -1.0f);
            detail::writeField<u32>(self, 0x34, 0x0u);
        }
        return;
    } else {
        detail::setFailed(self);
        return;
    }
}
BOTW_EXPORT(0x0222a860, &action_FreeMove_enter__0222a860);

void action_GrabAndShoot_enter__0226752c(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!((static_cast<s32>(res_2) == 0))) {
        botw::abi::call<void>(0x037946f0u, self, 0x1006673cu, 0x0u, 0x0u, 0x0u, -1.0f);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x25c);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x260);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_4), 0x264);
        f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_7) * static_cast<f64>(fval_7));
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
        f32 fval_11 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_10), static_cast<f64>(fval_10), static_cast<f64>(fval_9)));
        f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 fval_13 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_12), static_cast<f64>(fval_12), static_cast<f64>(fval_11)));
        f32 fmv_14 = fval_13;
        if (!(!((static_cast<f64>(fval_13) > static_cast<f64>(0.0f))))) {
            f64 dval_16 = (1.0 / std::sqrt(static_cast<f64>(fval_13)));
            f32 fval_17 = static_cast<f32>(dval_16 * dval_16);
            f32 fval_18 = static_cast<f32>(dval_16 * static_cast<f64>(0.5f));
            f32 fval_19 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_17), static_cast<f64>(fval_13), -(static_cast<f64>(3.0f))));
            f32 fval_20 = static_cast<f32>(static_cast<f64>(fval_19) * static_cast<f64>(fval_18));
            f32 ps0_21 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 ps1_22 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            f32 ps0_24 = static_cast<f32>(static_cast<f64>(ps0_21) * static_cast<f64>(fval_20));
            f32 ps1_25 = static_cast<f32>(static_cast<f64>(ps1_22) * static_cast<f64>(fval_20));
            f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_23) * static_cast<f64>(fval_20));
            detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_24);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_25);
            f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_13) * static_cast<f64>(fval_20));
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_26);
            fmv_14 = fval_27;
        }
        detail::writeField<f32>(self, 0x4c, fmv_14);
        detail::writeField<f32>(self, 0x50, fmv_14);
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_29 = detail::readField<u32>(self, 0x0);
        u32 val_30 = detail::readField<u32>(detail::globalPtr(val_29), 0x268);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_30);
        u32 val_31 = detail::readField<u32>(detail::globalPtr(val_29), 0x26c);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_31);
        u32 val_32 = detail::readField<u32>(detail::globalPtr(val_29), 0x270);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_32);
        u32 val_33 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_33);
        u32 val_34 = detail::readField<u32>(detail::globalPtr(res_2), 0x44);
        f32 fval_35 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_34);
        u32 val_36 = detail::readField<u32>(detail::globalPtr(res_2), 0x48);
        f32 fval_37 = (-(fval_35));
        f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_36);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_40 = (-(fval_38));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_37);
        u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        f32 fval_42 = (-(fval_39));
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_40);
        u32 val_43 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_42);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_43);
        f32 fval_44 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_41);
        f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_46 = static_cast<f32>(static_cast<f64>(fval_44) * static_cast<f64>(fval_44));
        u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_47);
        f32 fval_48 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_45), static_cast<f64>(fval_45), static_cast<f64>(fval_46)));
        f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_44);
        f32 fval_50 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_49), static_cast<f64>(fval_49), static_cast<f64>(fval_48)));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_45);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_49);
        f32 fmv_51 = fval_50;
        if (!(!((static_cast<f64>(fval_50) > static_cast<f64>(0.0f))))) {
            f64 dval_53 = (1.0 / std::sqrt(static_cast<f64>(fval_50)));
            f32 fval_54 = static_cast<f32>(dval_53 * dval_53);
            f32 fval_55 = static_cast<f32>(dval_53 * static_cast<f64>(0.5f));
            f32 fval_56 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_54), static_cast<f64>(fval_50), -(static_cast<f64>(3.0f))));
            f32 fval_57 = static_cast<f32>(static_cast<f64>(fval_56) * static_cast<f64>(fval_55));
            f32 ps0_58 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_59 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_61 = static_cast<f32>(static_cast<f64>(ps0_58) * static_cast<f64>(fval_57));
            f32 ps1_62 = static_cast<f32>(static_cast<f64>(ps1_59) * static_cast<f64>(fval_57));
            f32 fval_63 = static_cast<f32>(static_cast<f64>(fval_60) * static_cast<f64>(fval_57));
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_61);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_62);
            f32 fval_64 = static_cast<f32>(static_cast<f64>(fval_50) * static_cast<f64>(fval_57));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_63);
            fmv_51 = fval_64;
        }
        if (!(!((static_cast<f64>(fmv_51) < static_cast<f64>(1.1920929e-07f))))) {
            f32 gfval_67 = detail::readGlobal<f32>(0x10549de8u);
            u32 val_68 = (0x10550000u + 0xffff9de8u);
            f32 fval_69 = detail::readField<f32>(detail::globalPtr(val_68), 0x4);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_67);
            f32 fval_70 = detail::readField<f32>(detail::globalPtr(val_68), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_69);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_70);
        }
        u32 val_71 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        u32 val_72 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_71);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, val_72);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, val_73);
        botw::abi::call<void>(0x037cfc78u, detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x44));
        botw::abi::call<void>(0x0344afc8u, res_2, detail::addOffset(stack_buf.ptr(), 0x38));
        u32 val_74 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x28), val_74);
        detail::writeField<u32>(self, 0x58, 0x0u);
    }
    return;
}
BOTW_EXPORT(0x0226752c, &action_GrabAndShoot_enter__0226752c);

void action_GuardianMiniFinalBeamMove_enter__0226fb10(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0226dd20u, self, params);
    detail::writeField<u8>(self, 0x4c, static_cast<u8>(0x0u));
    return;
}
BOTW_EXPORT(0x0226fb10, &action_GuardianMiniFinalBeamMove_enter__0226fb10);

void action_HoverNoticeTurn_enter__022a0690(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0230babcu, self, params);
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x02b61a68u, detail::addOffset(self, 0x50), val_1);
    return;
}
BOTW_EXPORT(0x022a0690, &action_HoverNoticeTurn_enter__022a0690);

void action_NpcTebaFly_enter__02332688(ksys::act::ai::ActionBase* self,
                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = (0x10080000u + 0x74acu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_1);
    u32 res_2 = botw::abi::call<u32>(0x02e1cc84u, detail::addOffset(stack_buf.ptr(), 0xc), 0x0u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    if (static_cast<s32>(res_2) == 0) {
        botw::abi::call<void>(0x0339a0c4u, val_3);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        u32 res_5 = botw::abi::call<u32>(0x037966a8u, val_4);
        if (!((static_cast<s32>(res_5) == 0))) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
            botw::abi::call<void>(0x0344a898u, res_5, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x02332594u, detail::addOffset(stack_buf.ptr(), 0x14), self);
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            u32 val_7 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(self, 0x44, fval_6);
            f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(self, 0x70, 0.0f);
            detail::writeField<f32>(self, 0x48, fval_8);
            detail::writeField<f32>(self, 0x80, 0.0f);
            f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(self, 0x6c, 0.0f);
            detail::writeField<f32>(self, 0x4c, fval_9);
            detail::writeField<f32>(self, 0x7c, 0.0f);
            botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x88), val_7);
            detail::writeField<f32>(self, 0x60, -1.0f);
            detail::writeField<f32>(self, 0x5c, -1.0f);
            detail::writeField<f32>(self, 0x64, -1.0f);
            botw::abi::call<void>(0x037946f0u, self, 0x100874c0u, 0x1u, 0x0u, 0x0u, -1.0f);
            return;
        } else {
            detail::setFailed(self);
            return;
        }
    } else {
        botw::abi::call<void>(0x0339a080u, val_3);
        u32 val_11 = detail::readField<u32>(self, 0x0);
        u32 res_12 = botw::abi::call<u32>(0x037966a8u, val_11);
        if (static_cast<s32>(res_12) == 0) {
            detail::setFailed(self);
            return;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
            botw::abi::call<void>(0x0344a898u, res_12, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x02332594u, detail::addOffset(stack_buf.ptr(), 0x14), self);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            u32 val_14 = detail::readField<u32>(self, 0x0);
            detail::writeField<f32>(self, 0x44, fval_13);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            detail::writeField<f32>(self, 0x70, 0.0f);
            detail::writeField<f32>(self, 0x48, fval_15);
            detail::writeField<f32>(self, 0x80, 0.0f);
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(self, 0x6c, 0.0f);
            detail::writeField<f32>(self, 0x4c, fval_16);
            detail::writeField<f32>(self, 0x7c, 0.0f);
            botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x88), val_14);
            detail::writeField<f32>(self, 0x60, -1.0f);
            detail::writeField<f32>(self, 0x5c, -1.0f);
            detail::writeField<f32>(self, 0x64, -1.0f);
            botw::abi::call<void>(0x037946f0u, self, 0x100874c0u, 0x1u, 0x0u, 0x0u, -1.0f);
            return;
        }
    }
}
BOTW_EXPORT(0x02332688, &action_NpcTebaFly_enter__02332688);

void action_SiteBossSpearAttackBase_enter__023d6b94(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x80u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10549decu);
    u32 gval_3 = detail::readGlobal<u32>(0x10549de8u);
    u32 gval_4 = detail::readGlobal<u32>(0x10549df0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, gval_4);
    u32 val_5 = (val_1 + 0x268u);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, gval_2);
    f32 fres_6 = botw::abi::call<f32>(0x03c6fcf0u, val_5);
    detail::writeField<f32>(self, 0x64, fres_6);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x60, fres_6);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x6c), val_7);
    u32 val_8 = detail::readField<u32>(self, 0x5c);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_9);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x4);
    u32 val_11 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_10);
    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_8), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_13);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_11), 0x214);
    f32 ps0_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_14);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_11), 0x224);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_17);
    f32 fval_19 = static_cast<f32>(static_cast<f64>(fval_18) - static_cast<f64>(fval_17));
    f32 ps0_20 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps1_21 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_19);
    f32 ps0_22 = static_cast<f32>(static_cast<f64>(ps0_15) - static_cast<f64>(ps0_20));
    f32 ps1_23 = static_cast<f32>(static_cast<f64>(ps1_16) - static_cast<f64>(ps1_21));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_22);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_23);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x30));
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(fval_25));
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_28 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_27), static_cast<f64>(fval_27), static_cast<f64>(fval_26)));
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_30 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_29), static_cast<f64>(fval_29), static_cast<f64>(fval_28)));
    if (!(!((static_cast<f64>(fval_30) > static_cast<f64>(0.0f))))) {
        f64 dval_31 = (1.0 / std::sqrt(static_cast<f64>(fval_30)));
        f32 fval_32 = static_cast<f32>(dval_31 * dval_31);
        f32 fval_33 = static_cast<f32>(dval_31 * static_cast<f64>(0.5f));
        f32 fval_34 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_32), static_cast<f64>(fval_30), -(static_cast<f64>(3.0f))));
        f32 fval_35 = static_cast<f32>(static_cast<f64>(fval_34) * static_cast<f64>(fval_33));
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_37 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_39 = static_cast<f32>(static_cast<f64>(fval_36) * static_cast<f64>(fval_35));
        f32 ps0_40 = static_cast<f32>(static_cast<f64>(ps0_37) * static_cast<f64>(fval_35));
        f32 ps1_41 = static_cast<f32>(static_cast<f64>(ps1_38) * static_cast<f64>(fval_35));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_39);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_40);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_41);
    }
    u32 val_42 = detail::readField<u32>(self, 0x0);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_42), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_43);
    f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_42), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_44);
    f32 fval_45 = detail::readField<f32>(detail::globalPtr(val_42), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_45);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x30));
    f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_48 = static_cast<f32>(static_cast<f64>(fval_47) * static_cast<f64>(fval_47));
    f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_50 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_49), static_cast<f64>(fval_49), static_cast<f64>(fval_48)));
    f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_52 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_51), static_cast<f64>(fval_51), static_cast<f64>(fval_50)));
    if (!(!((static_cast<f64>(fval_52) > static_cast<f64>(0.0f))))) {
        f64 dval_55 = (1.0 / std::sqrt(static_cast<f64>(fval_52)));
        f32 fval_56 = static_cast<f32>(dval_55 * dval_55);
        f32 fval_57 = static_cast<f32>(dval_55 * static_cast<f64>(0.5f));
        f32 fval_58 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_56), static_cast<f64>(fval_52), -(static_cast<f64>(3.0f))));
        f32 fval_59 = static_cast<f32>(static_cast<f64>(fval_58) * static_cast<f64>(fval_57));
        f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 ps0_61 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 ps1_62 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_63 = static_cast<f32>(static_cast<f64>(fval_60) * static_cast<f64>(fval_59));
        f32 ps0_64 = static_cast<f32>(static_cast<f64>(ps0_61) * static_cast<f64>(fval_59));
        f32 ps1_65 = static_cast<f32>(static_cast<f64>(ps1_62) * static_cast<f64>(fval_59));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_63);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_64);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_65);
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x3c),
                          detail::addOffset(stack_buf.ptr(), 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
    u32 val_69 = detail::readField<u32>(self, 0x0);
    u32 val_71 = detail::readField<u32>(detail::globalPtr(val_69), 0x394);
    botw::abi::call<void>(0x03713060u, val_71, 0x9u,
                          (detail::readField<f32>(stack_buf.ptr(), 0x2c) * 57.295776f) *
                              detail::readField<f32>(stack_buf.ptr(), 0x40));
    u32 val_72 = detail::readField<u32>(self, 0x58);
    (void)detail::readField<u32>(detail::globalPtr(val_72), 0x1c);
    detail::vcallWithThis<void>(self, 0x58, 0x1c, detail::addOffset(self, 0x54));
    u32 val_74 = detail::readField<u32>(self, 0x54);
    botw::abi::call<void>(0x037946f0u, self, val_74, 0x0u, 0x0u, 0x0u, -1.0f);
    u8 flag_75 = detail::readField<u8>(self, 0xb);
    u32 val_76 = (static_cast<u32>(flag_75) | 0x4u);
    detail::writeField<u8>(self, 0xb, static_cast<u8>(val_76));
    return;
}
BOTW_EXPORT(0x023d6b94, &action_SiteBossSpearAttackBase_enter__023d6b94);

void action_SiteBossSwordAttackBase_enter__023dab4c(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x78u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 gval_2 = detail::readGlobal<u32>(0x10549decu);
    u32 gval_3 = detail::readGlobal<u32>(0x10549de8u);
    u32 gval_4 = detail::readGlobal<u32>(0x10549df0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, gval_4);
    u32 val_5 = (val_1 + 0x268u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, gval_2);
    f32 fres_6 = botw::abi::call<f32>(0x03c6fcf0u, val_5);
    detail::writeField<f32>(self, 0x54, fres_6);
    u32 val_7 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x50, fres_6);
    botw::abi::call<void>(0x02b7f998u, detail::addOffset(self, 0x5c), val_7);
    u32 val_8 = detail::readField<u32>(self, 0x4c);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_9);
    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x4);
    u32 val_11 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_10);
    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_8), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x204);
    detail::writeField<f32>(self, 0x80, fval_13);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_11), 0x214);
    f32 ps0_15 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(self, 0x84, fval_14);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_11), 0x224);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 ps0_19 = detail::readField<f32>(self, 0x80);
    f32 ps1_20 = detail::readField<f32>(self, 0x84);
    f32 fval_21 = static_cast<f32>(static_cast<f64>(fval_18) - static_cast<f64>(fval_17));
    detail::writeField<f32>(self, 0x88, fval_17);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_21);
    f32 ps0_22 = static_cast<f32>(static_cast<f64>(ps0_15) - static_cast<f64>(ps0_19));
    f32 ps1_23 = static_cast<f32>(static_cast<f64>(ps1_16) - static_cast<f64>(ps1_20));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_22);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_23);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x24));
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(fval_25));
    f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_28 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_27), static_cast<f64>(fval_27), static_cast<f64>(fval_26)));
    f32 fval_29 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_30 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_29), static_cast<f64>(fval_29), static_cast<f64>(fval_28)));
    if (!(!((static_cast<f64>(fval_30) > static_cast<f64>(0.0f))))) {
        f64 dval_31 = (1.0 / std::sqrt(static_cast<f64>(fval_30)));
        f32 fval_32 = static_cast<f32>(dval_31 * dval_31);
        f32 fval_33 = static_cast<f32>(dval_31 * static_cast<f64>(0.5f));
        f32 fval_34 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_32), static_cast<f64>(fval_30), -(static_cast<f64>(3.0f))));
        f32 fval_35 = static_cast<f32>(static_cast<f64>(fval_34) * static_cast<f64>(fval_33));
        f32 fval_36 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_37 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_38 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_39 = static_cast<f32>(static_cast<f64>(fval_36) * static_cast<f64>(fval_35));
        f32 ps0_40 = static_cast<f32>(static_cast<f64>(ps0_37) * static_cast<f64>(fval_35));
        f32 ps1_41 = static_cast<f32>(static_cast<f64>(ps1_38) * static_cast<f64>(fval_35));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_39);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_40);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_41);
    }
    u32 val_42 = detail::readField<u32>(self, 0x0);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_42), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_43);
    f32 fval_44 = detail::readField<f32>(detail::globalPtr(val_42), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_44);
    f32 fval_45 = detail::readField<f32>(detail::globalPtr(val_42), 0x220);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_45);
    botw::abi::call<void>(0x037cfcc4u, detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x24));
    f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_48 = static_cast<f32>(static_cast<f64>(fval_47) * static_cast<f64>(fval_47));
    f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_50 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_49), static_cast<f64>(fval_49), static_cast<f64>(fval_48)));
    f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_52 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_51), static_cast<f64>(fval_51), static_cast<f64>(fval_50)));
    if (!(!((static_cast<f64>(fval_52) > static_cast<f64>(0.0f))))) {
        f64 dval_55 = (1.0 / std::sqrt(static_cast<f64>(fval_52)));
        f32 fval_56 = static_cast<f32>(dval_55 * dval_55);
        f32 fval_57 = static_cast<f32>(dval_55 * static_cast<f64>(0.5f));
        f32 fval_58 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_56), static_cast<f64>(fval_52), -(static_cast<f64>(3.0f))));
        f32 fval_59 = static_cast<f32>(static_cast<f64>(fval_58) * static_cast<f64>(fval_57));
        f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        f32 ps0_61 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 ps1_62 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        f32 fval_63 = static_cast<f32>(static_cast<f64>(fval_60) * static_cast<f64>(fval_59));
        f32 ps0_64 = static_cast<f32>(static_cast<f64>(ps0_61) * static_cast<f64>(fval_59));
        f32 ps1_65 = static_cast<f32>(static_cast<f64>(ps1_62) * static_cast<f64>(fval_59));
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_63);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_64);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_65);
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x30),
                          detail::addOffset(stack_buf.ptr(), 0x20),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8), 0x10549de8u);
    u32 val_69 = detail::readField<u32>(self, 0x0);
    u32 val_71 = detail::readField<u32>(detail::globalPtr(val_69), 0x394);
    botw::abi::call<void>(0x03713060u, val_71, 0x9u,
                          (detail::readField<f32>(stack_buf.ptr(), 0x20) * 57.295776f) *
                              detail::readField<f32>(stack_buf.ptr(), 0x34));
    u32 val_72 = detail::readField<u32>(self, 0x48);
    (void)detail::readField<u32>(detail::globalPtr(val_72), 0x1c);
    detail::vcallWithThis<void>(self, 0x48, 0x1c, detail::addOffset(self, 0x44));
    u32 val_74 = detail::readField<u32>(self, 0x44);
    botw::abi::call<void>(0x037946f0u, self, val_74, 0x0u, 0x0u, 0x0u, -1.0f);
    return;
}
BOTW_EXPORT(0x023dab4c, &action_SiteBossSwordAttackBase_enter__023dab4c);

void action_Tumble_enter__02430068(ksys::act::ai::ActionBase* self,
                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0294f720u, val_1, 0x0u, detail::addOffset(self, 0x58));
    u32 val_2 = detail::readField<u32>(self, 0x0);
    f32 ps0_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x1f8);
    f32 ps1_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x1fc);
    detail::writeField<f32>(self, 0x78, ps0_3);
    detail::writeField<f32>(self, 0x7c, ps1_4);
    f32 ps0_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x208);
    f32 ps1_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x20c);
    detail::writeField<f32>(self, 0x84, ps0_5);
    detail::writeField<f32>(self, 0x88, ps1_6);
    f32 ps0_7 = detail::readField<f32>(detail::globalPtr(val_2), 0x218);
    f32 ps1_8 = detail::readField<f32>(detail::globalPtr(val_2), 0x21c);
    detail::writeField<f32>(self, 0x90, ps0_7);
    detail::writeField<f32>(self, 0x94, ps1_8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_2), 0x200);
    detail::writeField<f32>(self, 0x80, fval_9);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_2), 0x210);
    detail::writeField<f32>(self, 0x8c, fval_10);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_2), 0x220);
    detail::writeField<f32>(self, 0x98, fval_11);
    u32 res_12 = botw::abi::call<u32>(0x0242ffbcu, self);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_12), 0x0);
    detail::writeField<f32>(self, 0x9c, fval_13);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(res_12), 0x4);
    u32 val_15 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0xa0, fval_14);
    f32 fval_16 = detail::readField<f32>(detail::globalPtr(res_12), 0x8);
    detail::writeField<f32>(self, 0xa4, fval_16);
    f32 fval_17 = detail::readField<f32>(detail::globalPtr(val_15), 0x200);
    u32 val_18 = detail::readField<u32>(self, 0xc8);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_17);
    f32 fval_19 = detail::readField<f32>(detail::globalPtr(val_15), 0x210);
    u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_19);
    f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_15), 0x220);
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_21);
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_22);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_23);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_20);
    f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_18), 0x0);
    f32 ps0_26 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_27 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_28 = static_cast<f32>(static_cast<f64>(fval_24) * static_cast<f64>(fval_25));
    f32 ps0_29 = static_cast<f32>(static_cast<f64>(ps0_26) * static_cast<f64>(fval_25));
    f32 ps1_30 = static_cast<f32>(static_cast<f64>(ps1_27) * static_cast<f64>(fval_25));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_28);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_29);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_30);
    f32 fres_31 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_32 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x10, fres_31);
    detail::writeField<f32>(self, 0x14, fres_31);
    f32 fval_33 = detail::readField<f32>(detail::globalPtr(val_32), 0x1f8);
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_33);
    f32 fval_34 = detail::readField<f32>(detail::globalPtr(val_32), 0x208);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_34);
    f32 fval_35 = detail::readField<f32>(detail::globalPtr(val_32), 0x218);
    u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_35);
    u32 val_37 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_36);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_37);
    f32 fval_38 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    f32 fval_40 = static_cast<f32>(static_cast<f64>(fval_38) * static_cast<f64>(0.1f));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_39);
    f32 ps0_41 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 ps1_42 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(self, 0x30, fval_40);
    f32 ps0_43 = static_cast<f32>(static_cast<f64>(ps0_41) * static_cast<f64>(0.1f));
    f32 ps1_44 = static_cast<f32>(static_cast<f64>(ps1_42) * static_cast<f64>(0.1f));
    f32 fval_45 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, ps0_43);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, ps1_44);
    f32 fval_46 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(self, 0x2c, fval_46);
    detail::writeField<f32>(self, 0x20, fval_46);
    f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(self, 0xd0, fval_48);
    detail::writeField<f32>(self, 0x6c, fval_49);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_40);
    detail::writeField<u32>(self, 0xcc, 0x0u);
    detail::writeField<f32>(self, 0x24, fval_40);
    f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(self, 0x1c, fval_47);
    detail::writeField<f32>(self, 0x70, fval_50);
    detail::writeField<f32>(self, 0x74, fval_45);
    detail::writeField<f32>(self, 0x28, fval_47);
    f32 fval_51 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_52 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(self, 0xd4, fval_51);
    detail::writeField<f32>(self, 0xd8, fval_52);
    botw::abi::call<void>(0x02430008u, self);
    return;
}
BOTW_EXPORT(0x02430068, &action_Tumble_enter__02430068);

void action_WillBallBase_enter__0246648c(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(self, 0x38, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(self, 0x3c, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(self, 0x40, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x260);
    u32 mval_6 = 0xffffffffu;
    if (!(!((static_cast<f64>(fval_5) > static_cast<f64>(0.0f))))) {
        mval_6 = 0x1u;
    }
    detail::writeField<u8>(self, 0x58, static_cast<u8>(mval_6));
    detail::writeField<f32>(self, 0x44, 0.01f);
    detail::writeField<f32>(self, 0x48, 0.01f);
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!((static_cast<s32>(val_7) == 0))) {
        f32 fres_22 = botw::abi::call<f32>(0x0348d008u, val_7);
        u32 val_23 = detail::readField<u32>(self, 0x30);
        detail::writeField<f32>(self, 0x50, fres_22);
        u8 flag_24 = detail::readField<u8>(detail::globalPtr(val_23), 0x0);
        f32 mfv_31 = 0.0f;
        if (static_cast<s32>(static_cast<u32>(flag_24)) == 0) {
            botw::abi::call<void>(0x0348cfa4u, val_7, 0.0f);
            u32 val_41 = detail::readField<u32>(self, 0x2c);
            u8 flag_42 = detail::readField<u8>(detail::globalPtr(val_41), 0x0);
            f32 mfv_49 = 0.0f;
            if (static_cast<s32>(static_cast<u32>(flag_42)) == 0) {
                detail::writeField<f32>(self, 0x54, 0.0f);
                mfv_49 = 0.0f;
            } else {
                detail::writeField<f32>(stack_buf.ptr(), 0x20, -3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, -3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, 3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, -3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 3.4028235e+38f);
                botw::abi::call<void>(0x0348c6c4u, val_7, detail::addOffset(stack_buf.ptr(), 0x14));
                f32 fval_59 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                f32 fval_61 =
                    static_cast<f32>(static_cast<f64>(fval_60) - static_cast<f64>(fval_59));
                f32 fval_62 = static_cast<f32>(std::fma(
                    static_cast<f64>(fval_61), static_cast<f64>(0.5f), static_cast<f64>(0.1f)));
                detail::writeField<f32>(self, 0x54, fval_62);
                mfv_49 = fval_62;
            }
            mfv_31 = mfv_49;
        } else {
            botw::abi::call<void>(0x0348cfa4u, val_7, 1.0f);
            u32 val_64 = detail::readField<u32>(self, 0x2c);
            u8 flag_65 = detail::readField<u8>(detail::globalPtr(val_64), 0x0);
            f32 mfv_72 = 0.0f;
            if (!((static_cast<s32>(static_cast<u32>(flag_65)) == 0))) {
                detail::writeField<f32>(stack_buf.ptr(), 0x20, -3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, 3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x28, -3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, 3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x24, -3.4028235e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, 3.4028235e+38f);
                botw::abi::call<void>(0x0348c6c4u, val_7, detail::addOffset(stack_buf.ptr(), 0x14));
                f32 fval_82 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_83 = detail::readField<f32>(stack_buf.ptr(), 0x24);
                f32 fval_84 =
                    static_cast<f32>(static_cast<f64>(fval_83) - static_cast<f64>(fval_82));
                f32 fval_85 = static_cast<f32>(std::fma(
                    static_cast<f64>(fval_84), static_cast<f64>(0.5f), static_cast<f64>(0.1f)));
                detail::writeField<f32>(self, 0x54, fval_85);
                mfv_72 = fval_85;
            } else {
                detail::writeField<f32>(self, 0x54, 0.0f);
                mfv_72 = 0.0f;
            }
            mfv_31 = mfv_72;
        }
        u32 val_86 = detail::readField<u32>(self, 0x34);
        u32 val_87 = detail::readField<u32>(detail::globalPtr(val_86), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_87);
        u32 val_88 = detail::readField<u32>(detail::globalPtr(val_86), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_88);
        f32 fval_89 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        u32 val_90 = detail::readField<u32>(detail::globalPtr(val_86), 0x8);
        f32 fval_91 = static_cast<f32>(static_cast<f64>(fval_89) + static_cast<f64>(mfv_31));
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_90);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_91);
    } else {
        u32 val_92 = detail::readField<u32>(self, 0x34);
        u32 val_93 = detail::readField<u32>(detail::globalPtr(val_92), 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, val_93);
        u32 val_94 = detail::readField<u32>(detail::globalPtr(val_92), 0x4);
        f32 fval_95 = detail::readField<f32>(self, 0x54);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_94);
        f32 fval_96 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        u32 val_97 = detail::readField<u32>(detail::globalPtr(val_92), 0x8);
        f32 fval_98 = static_cast<f32>(static_cast<f64>(fval_96) + static_cast<f64>(fval_95));
        detail::writeField<u32>(stack_buf.ptr(), 0x40, val_97);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_98);
    }
    u32 val_99 = detail::readField<u32>(self, 0x0);
    f32 fval_100 = detail::readField<f32>(detail::globalPtr(val_99), 0x204);
    f32 fval_101 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_100);
    f32 fval_102 = detail::readField<f32>(detail::globalPtr(val_99), 0x214);
    f32 ps0_103 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 ps1_104 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_102);
    f32 fval_105 = detail::readField<f32>(detail::globalPtr(val_99), 0x224);
    f32 ps0_106 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 ps1_107 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_108 = static_cast<f32>(static_cast<f64>(fval_105) - static_cast<f64>(fval_101));
    f32 ps0_109 = static_cast<f32>(static_cast<f64>(ps0_106) - static_cast<f64>(ps0_103));
    f32 ps1_110 = static_cast<f32>(static_cast<f64>(ps1_107) - static_cast<f64>(ps1_104));
    u32 val_111 = detail::readField<u32>(self, 0x30);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_109);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_110);
    f32 fval_112 = (-(fval_108));
    f32 fval_113 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_114 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_115 = (-(fval_113));
    detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_112);
    u32 val_116 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    f32 fval_117 = (-(fval_114));
    detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_115);
    u32 val_118 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_117);
    u32 val_119 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_118);
    f32 fval_120 = detail::readField<f32>(stack_buf.ptr(), 0x50);
    detail::writeField<u32>(stack_buf.ptr(), 0x58, val_116);
    f32 fval_121 = detail::readField<f32>(stack_buf.ptr(), 0x58);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_120);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_121);
    detail::writeField<u32>(stack_buf.ptr(), 0x54, val_119);
    u8 flag_122 = detail::readField<u8>(detail::globalPtr(val_111), 0x0);
    f32 fval_123 = detail::readField<f32>(stack_buf.ptr(), 0x54);
    f32 mfv_124 = 0.0f;
    if (!((static_cast<s32>(static_cast<u32>(flag_122)) == 0))) {
        f32 fval_128 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(0.0f));
        f32 fval_129 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_120), static_cast<f64>(fval_120), static_cast<f64>(fval_128)));
        f32 fval_130 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_121), static_cast<f64>(fval_121), static_cast<f64>(fval_129)));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        f32 fmv_131 = fval_121;
        if (!(!((static_cast<f64>(fval_130) > static_cast<f64>(0.0f))))) {
            f64 dval_135 = (1.0 / std::sqrt(static_cast<f64>(fval_130)));
            f32 fval_136 = static_cast<f32>(dval_135 * dval_135);
            f32 fval_137 = static_cast<f32>(dval_135 * static_cast<f64>(0.5f));
            f32 fval_138 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_136), static_cast<f64>(fval_130), -(static_cast<f64>(3.0f))));
            f32 fval_139 =
                static_cast<f32>(static_cast<f64>(fval_138) * static_cast<f64>(fval_137));
            f32 fval_140 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_141 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_142 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_143 =
                static_cast<f32>(static_cast<f64>(fval_140) * static_cast<f64>(fval_139));
            f32 ps0_144 = static_cast<f32>(static_cast<f64>(ps0_141) * static_cast<f64>(fval_139));
            f32 ps1_145 = static_cast<f32>(static_cast<f64>(ps1_142) * static_cast<f64>(fval_139));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_143);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_144);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_145);
            fmv_131 = fval_143;
        }
        mfv_124 = fmv_131;
    } else {
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_123);
        f32 fval_146 = static_cast<f32>(static_cast<f64>(fval_123) * static_cast<f64>(fval_123));
        f32 fval_147 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_120), static_cast<f64>(fval_120), static_cast<f64>(fval_146)));
        f32 fval_148 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_121), static_cast<f64>(fval_121), static_cast<f64>(fval_147)));
        f32 fmv_149 = fval_121;
        if (!(!((static_cast<f64>(fval_148) > static_cast<f64>(0.0f))))) {
            f64 dval_153 = (1.0 / std::sqrt(static_cast<f64>(fval_148)));
            f32 fval_154 = static_cast<f32>(dval_153 * dval_153);
            f32 fval_155 = static_cast<f32>(dval_153 * static_cast<f64>(0.5f));
            f32 fval_156 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_154), static_cast<f64>(fval_148), -(static_cast<f64>(3.0f))));
            f32 fval_157 =
                static_cast<f32>(static_cast<f64>(fval_156) * static_cast<f64>(fval_155));
            f32 fval_158 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 ps0_159 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_160 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_161 =
                static_cast<f32>(static_cast<f64>(fval_158) * static_cast<f64>(fval_157));
            f32 ps0_162 = static_cast<f32>(static_cast<f64>(ps0_159) * static_cast<f64>(fval_157));
            f32 ps1_163 = static_cast<f32>(static_cast<f64>(ps1_160) * static_cast<f64>(fval_157));
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_161);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_162);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_163);
            fmv_149 = fval_161;
        }
        mfv_124 = fmv_149;
    }
    if (!((static_cast<s32>(val_7) == 0))) {
        f32 fval_164 = detail::readField<f32>(self, 0x44);
        f32 ps0_165 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_166 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 ps0_167 = static_cast<f32>(static_cast<f64>(ps0_165) * static_cast<f64>(fval_164));
        f32 ps1_168 = static_cast<f32>(static_cast<f64>(ps1_166) * static_cast<f64>(fval_164));
        detail::writeField<f32>(stack_buf.ptr(), 0x44, ps0_167);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, ps1_168);
        u32 val_169 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        f32 fval_170 = static_cast<f32>(static_cast<f64>(mfv_124) * static_cast<f64>(fval_164));
        u32 val_171 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_169);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_170);
        u32 val_172 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_171);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_172);
        botw::abi::call<void>(0x0339ef7cu, val_7, detail::addOffset(stack_buf.ptr(), 0x5c));
    }
    detail::writeField<u8>(self, 0x59, static_cast<u8>(0x1u));
    return;
}
BOTW_EXPORT(0x0246648c, &action_WillBallBase_enter__0246648c);

void action_NPCTurnAction_enter__033282cc(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x88u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x43300000u);
    u32 val_3 = (val_2 ^ 0x80000000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_3);
    f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x40);
    f64 dval_5 = (dval_4 - 4503601774854144.0);
    u32 val_6 = detail::readField<u32>(self, 0x0);
    f32 fval_7 = static_cast<f32>(dval_5);
    detail::writeField<f32>(self, 0x24, fval_7);
    detail::writeField<f32>(self, 0x28, fval_7);
    detail::writeField<f32>(self, 0x2c, -1.0f);
    u32 res_8 = botw::abi::call<u32>(0x037966a8u, val_6);
    if (!((static_cast<s32>(res_8) == 0))) {
        botw::abi::call<void>(0x03448b44u, res_8, 0.0f);
    }
    u32 val_10 = detail::readField<u32>(self, 0x0);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_11);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x210);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_12);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_10), 0x220);
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_13);
    u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_14);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_15);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_18 = static_cast<f32>(static_cast<f64>(fval_16) * static_cast<f64>(fval_16));
    f32 fval_19 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_17), static_cast<f64>(fval_18)));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    u32 mval_20 = val_10;
    if (!(!((static_cast<f64>(fval_19) > static_cast<f64>(0.0f))))) {
        f64 dval_21 = (1.0 / std::sqrt(static_cast<f64>(fval_19)));
        f32 fval_22 = static_cast<f32>(dval_21 * dval_21);
        f32 fval_23 = static_cast<f32>(dval_21 * static_cast<f64>(0.5f));
        f32 fval_24 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_22), static_cast<f64>(fval_19), -(static_cast<f64>(3.0f))));
        f32 fval_25 = static_cast<f32>(static_cast<f64>(fval_24) * static_cast<f64>(fval_23));
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 ps0_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 ps1_28 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_26) * static_cast<f64>(fval_25));
        u32 val_30 = detail::readField<u32>(self, 0x0);
        f32 ps0_31 = static_cast<f32>(static_cast<f64>(ps0_27) * static_cast<f64>(fval_25));
        f32 ps1_32 = static_cast<f32>(static_cast<f64>(ps1_28) * static_cast<f64>(fval_25));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_29);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_31);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_32);
        mval_20 = val_30;
    }
    f32 fval_33 = detail::readField<f32>(detail::globalPtr(mval_20), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_33);
    f32 fval_34 = detail::readField<f32>(detail::globalPtr(mval_20), 0x214);
    u32 val_35 = detail::readField<u32>(self, 0x20);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, fval_34);
    f32 fval_36 = detail::readField<f32>(detail::globalPtr(mval_20), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_36);
    f32 ps0_37 = detail::readField<f32>(detail::globalPtr(val_35), 0x0);
    f32 ps1_38 = detail::readField<f32>(detail::globalPtr(val_35), 0x4);
    f32 ps0_39 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 ps1_40 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 ps0_41 = static_cast<f32>(static_cast<f64>(ps0_37) - static_cast<f64>(ps0_39));
    f32 ps1_42 = static_cast<f32>(static_cast<f64>(ps1_38) - static_cast<f64>(ps1_40));
    detail::writeField<f32>(stack_buf.ptr(), 0x30, ps0_41);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, ps1_42);
    f32 fval_43 = detail::readField<f32>(detail::globalPtr(val_35), 0x8);
    u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x30);
    f32 fval_45 = static_cast<f32>(static_cast<f64>(fval_43) - static_cast<f64>(fval_36));
    u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x34);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_44);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_45);
    u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x38);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_46);
    detail::writeField<u32>(stack_buf.ptr(), 0x50, val_47);
    f32 fval_48 = detail::readField<f32>(stack_buf.ptr(), 0x50);
    f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    f32 fval_50 = static_cast<f32>(static_cast<f64>(fval_48) * static_cast<f64>(fval_48));
    detail::writeField<f32>(self, 0x38, fval_48);
    f32 fval_51 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_49), static_cast<f64>(fval_49), static_cast<f64>(fval_50)));
    detail::writeField<f32>(self, 0x34, 0.0f);
    detail::writeField<f32>(self, 0x30, fval_49);
    if (!(!((static_cast<f64>(fval_51) > static_cast<f64>(0.0f))))) {
        f64 dval_54 = (1.0 / std::sqrt(static_cast<f64>(fval_51)));
        f32 fval_55 = static_cast<f32>(dval_54 * dval_54);
        f32 fval_56 = static_cast<f32>(dval_54 * static_cast<f64>(0.5f));
        f32 fval_57 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_55), static_cast<f64>(fval_51), -(static_cast<f64>(3.0f))));
        f32 fval_58 = static_cast<f32>(static_cast<f64>(fval_57) * static_cast<f64>(fval_56));
        f32 fval_59 = detail::readField<f32>(self, 0x38);
        f32 ps0_60 = detail::readField<f32>(self, 0x30);
        f32 ps1_61 = detail::readField<f32>(self, 0x34);
        f32 fval_62 = static_cast<f32>(static_cast<f64>(fval_59) * static_cast<f64>(fval_58));
        f32 ps0_63 = static_cast<f32>(static_cast<f64>(ps0_60) * static_cast<f64>(fval_58));
        f32 ps1_64 = static_cast<f32>(static_cast<f64>(ps1_61) * static_cast<f64>(fval_58));
        detail::writeField<f32>(self, 0x38, fval_62);
        detail::writeField<f32>(self, 0x30, ps0_63);
        detail::writeField<f32>(self, 0x34, ps1_64);
    }
    botw::abi::call<void>(0x037cd9b8u, detail::addOffset(stack_buf.ptr(), 0x54),
                          detail::addOffset(stack_buf.ptr(), 0x2c),
                          detail::addOffset(stack_buf.ptr(), 0x8), detail::addOffset(self, 0x30),
                          0x10549de8u);
    f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_66 = detail::readField<f32>(self, 0x24);
    f32 fval_67 = static_cast<f32>(static_cast<f64>(fval_65) / static_cast<f64>(fval_66));
    f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x58);
    detail::writeField<f32>(self, 0x3c, fval_68);
    u32 val_69 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x40, fval_67);
    u32 val_72 = detail::readField<u32>(detail::globalPtr(val_69), 0x394);
    botw::abi::call<void>(0x03713060u, val_72, 0x9u, (fval_65 * 57.295776f) * fval_68);
    u32 val_73 = detail::readField<u32>(self, 0x1c);
    (void)detail::readField<u32>(detail::globalPtr(val_73), 0x1c);
    detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
    u32 val_75 = detail::readField<u32>(self, 0x14);
    u32 val_76 = detail::readField<u32>(self, 0x18);
    u8 flag_77 = detail::readField<u8>(detail::globalPtr(val_75), 0x0);
    botw::abi::call<void>(0x037946f0u, self, val_76, static_cast<u32>(flag_77), 0x0u, 0x0u, -1.0f);
    return;
}
BOTW_EXPORT(0x033282cc, &action_NPCTurnAction_enter__033282cc);

void action_NPCWaitAction_enter__03328eb8(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    u32 val_1 = detail::readField<u32>(self, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x104);
    u32 res_3 = detail::vcallAt<u32>(self, 0xc, 0x104, params);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x0);
    u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    if (!((static_cast<u32>(flag_6) == static_cast<u32>(gflag_5)))) {
        u32 val_9 = detail::readField<u32>(self, 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_9), 0x104);
        u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x104);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(res_11), 0x4);
        (void)detail::readField<u32>(detail::globalPtr(val_12), 0x1c);
        detail::vcallWithThis<void>(detail::globalPtr(res_11), 0x4, 0x1c, res_11);
        u32 val_14 = detail::readField<u32>(self, 0x10);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(res_11), 0x0);
        u8 flag_16 = detail::readField<u8>(detail::globalPtr(val_14), 0x0);
        botw::abi::call<void>(0x037946f0u, self, val_15, static_cast<u32>(flag_16), 0x0u, 0x0u,
                              -1.0f);
    }
    u32 val_18 = detail::readField<u32>(self, 0x0);
    u32 res_19 = botw::abi::call<u32>(0x037966a8u, val_18);
    if (!((static_cast<s32>(res_19) == 0))) {
        botw::abi::call<void>(0x03448b44u, res_19, 0.0f);
    }
    u32 val_21 = detail::readField<u32>(self, 0x0);
    u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0xe8);
    u32 val_23 = detail::readField<u32>(detail::globalPtr(val_22), 0x16c);
    u32 res_24 = botw::abi::call<u32>(val_23, val_21);
    if (!((static_cast<s32>(res_24) == 0))) {
        botw::abi::call<void>(0x03467dbcu, res_24);
    }
    u8 flag_25 = detail::readField<u8>(self, 0xb);
    u32 val_26 = (static_cast<u32>(flag_25) | 0x4u);
    detail::writeField<u8>(self, 0xb, static_cast<u8>(val_26));
    return;
}
BOTW_EXPORT(0x03328eb8, &action_NPCWaitAction_enter__03328eb8);

bool action_AreaActorObserveByActorTag_init__020dc9b8(ksys::act::ai::ActionBase* self,
                                                      sead::Heap* heap) {
    botw::abi::call<void>(0x020dc93cu, self);
    return botw::abi::call<bool>(0x03280028u, self, heap);
}
BOTW_EXPORT(0x020dc9b8, &action_AreaActorObserveByActorTag_init__020dc9b8);

bool action_BeamNeckSpin_init__02112494(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x02309a80u, self, heap);
    if (!((static_cast<s32>(res_1) == 0))) {
        u32 val_2 = detail::readField<u32>(self, 0x60);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        u32 val_4 = detail::readField<u32>(self, 0xc);
        (void)detail::readField<u32>(detail::globalPtr(val_4), 0x114);
        u32 val_6 = (val_4 + 0x118u);
        f32 fmv_8 = fval_3;
        if (!((static_cast<f64>(fval_3) > static_cast<f64>(0.0f)))) {
            u32 val_9 = detail::readField<u32>(self, 0x3c);
            f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
            fmv_8 = fval_10;
        }
        u32 res_11 = detail::vcallAt<u32>(self, 0xc, 0x114);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_6), 0x4);
        u32 res_13 = botw::abi::call<u32>(val_12, self);
        (void)detail::readField<u32>(detail::globalPtr(val_4), 0x124);
        u32 res_15 = detail::vcallAt<u32>(self, 0xc, 0x124);
        u32 val_16 = detail::readField<u32>(self, 0x5c);
        u32 val_17 = detail::readField<u32>(self, 0x58);
        botw::abi::call<void>(0x02b13ac8u, detail::addOffset(self, 0x64), heap, res_11, res_13,
                              detail::addOffset(self, 0x40), val_17, val_16, res_15, fmv_8, 1.0f);
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x02112494, &action_BeamNeckSpin_init__02112494);

bool action_ControlBombEffect_init__02148a7c(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 mval_1 = detail::guestAddrOf(heap);
    if (!(!((static_cast<s32>(detail::guestAddrOf(heap)) == 0)))) {
        u32 gval_2 = detail::readGlobal<u32>(0x1046c8b0u);
        u32 res_3 = botw::abi::call<u32>(0x030aa1acu, gval_2);
        mval_1 = res_3;
    }
    u32 val_4 = detail::readField<u32>(detail::globalPtr(mval_1), 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_4), 0x34);
    u32 res_6 =
        detail::vcallWithThis<u32>(detail::globalPtr(mval_1), 0xc, 0x34, mval_1, 0x8u, 0x4u);
    if (static_cast<s32>(res_6) == 0) {
        u32 val_7 = detail::readField<u32>(self, 0x20);
        if (static_cast<s32>(val_7) == 0) {
            return false;
        } else {
            detail::writeField<u32>(detail::globalPtr(val_7), 0x0, 0x20u);
            return true;
        }
    } else {
        if (!((static_cast<s32>(res_6) == 0))) {
            detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x38u);
            detail::writeField<u8>(detail::globalPtr(res_6), 0x4, static_cast<u8>(0x0u));
        }
        if (!((static_cast<s32>(res_6) == 0))) {
            detail::writeField<u32>(self, 0x20, res_6);
            detail::writeField<u32>(self, 0x1c, 0x1u);
            if (!((static_cast<s32>(res_6) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x20u);
                return true;
            } else {
                return false;
            }
        } else {
            u32 val_8 = detail::readField<u32>(self, 0x20);
            if (static_cast<s32>(val_8) == 0) {
                return false;
            } else {
                detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x20u);
                return true;
            }
        }
    }
}
BOTW_EXPORT(0x02148a7c, &action_ControlBombEffect_init__02148a7c);

bool action_Explode_init__021ccac8(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0308e5a0u, 0x44u, heap, 0x4u);
    u32 mval_2 = res_1;
    if (!((static_cast<s32>(res_1) == 0))) {
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c14e70u, res_1, val_3);
        mval_2 = res_4;
    }
    detail::writeField<u32>(self, 0x30, mval_2);
    return mval_2 != 0;
}
BOTW_EXPORT(0x021ccac8, &action_Explode_init__021ccac8);

void action_CreateObjectsOfOwnedHorse_leave__0214dbb8(ksys::act::ai::ActionBase* self) {
    (void)self;
    u32 gval_1 = detail::readGlobal<u32>(0x1046d780u);
    if (static_cast<s32>(gval_1) == 0) {
        return;
    }
    botw::abi::call<void>(0x03317058u, gval_1);
    return;
}
BOTW_EXPORT(0x0214dbb8, &action_CreateObjectsOfOwnedHorse_leave__0214dbb8);

void action_ForkGanonBeastBeamShoot_leave__022083b8(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0xcc);
    if (static_cast<s32>(static_cast<u32>(flag_1)) == 0) {
        return;
    }
    detail::writeField<u8>(self, 0xcc, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x02b14274u, detail::addOffset(self, 0x34), 0x0u);
    return;
}
BOTW_EXPORT(0x022083b8, &action_ForkGanonBeastBeamShoot_leave__022083b8);

void action_SiteBossLswordAtkWithChemical_leave__023c5efc(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x023c72d8u, self);
    u32 res_1 = botw::abi::call<u32>(0x02b628fcu);
    if (!((static_cast<s32>(res_1) == 0))) {
        botw::abi::call<void>(0x023c536cu, self);
    } else {
        u8 flag_2 = detail::readField<u8>(self, 0xdd);
        if (!((static_cast<s32>(static_cast<u32>(flag_2)) == 0))) {
            botw::abi::call<void>(0x023c536cu, self);
        }
    }
    return;
}
BOTW_EXPORT(0x023c5efc, &action_SiteBossLswordAtkWithChemical_leave__023c5efc);

void action_SiteBossSwordAfterImageMove_leave__023da5e4(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x41);
    if (static_cast<s32>(static_cast<u32>(flag_1)) == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x364);
    u32 val_4 = (val_3 & 0xffffffdfu);
    detail::writeField<u32>(detail::globalPtr(val_2), 0x364, val_4);
    return;
}
BOTW_EXPORT(0x023da5e4, &action_SiteBossSwordAfterImageMove_leave__023da5e4);

void action_AscendingCurrentShieldable_updateForPreDelete__0206b62c(
    ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x036703fcu, detail::addOffset(self, 0x14));
    return;
}
BOTW_EXPORT(0x0206b62c, &action_AscendingCurrentShieldable_updateForPreDelete__0206b62c);

void action_CameraVibrate_CameraVibrate__0206c864(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x38);
        detail::writeField<u32>(self, 0xc, 0x1000b510u);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, val_1, param_u1);
            detail::writeField<u32>(self, 0x38, 0x0u);
        }
        f32 fres_3 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_3);
        }
    }
    return;
}
BOTW_EXPORT(0x0206c864, &action_CameraVibrate_CameraVibrate__0206c864);

ksys::act::ai::ActionBase*
action_MotorcycleRiddenByPlayer_MotorcycleRiddenByPlayer__02083b84(ksys::act::ai::ActionBase* self,
                                                                   u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x10010000u + 0xfffffbd8u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x28, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x30, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x44, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x3c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x38, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x40, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x34, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x24, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x2c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
        } else {
            u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x48u);
            if (!((static_cast<s32>(res_26) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_26), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x44, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x3c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x38, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x40, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x34, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_26), 0x10, 0x0u);
            }
        }
        u32 val_27 = detail::readField<u32>(self, 0x0);
        detail::writeField<f32>(self, 0x5c, -1.0f);
        detail::writeField<f32>(self, 0x58, 0.0f);
        detail::writeField<f32>(self, 0x60, 0.0f);
        u32 val_28 = (detail::guestAddrOf(self) + 0x68u);
        detail::writeField<f32>(self, 0x64, 0.0f);
        if (!((static_cast<s32>(val_28) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_28), 0x0, 0x0u);
            u32 val_52 = (val_28 + 0x4u);
            u32 val_53 = (0x10010000u + 0xfffff900u);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x84, val_53);
            if (!((static_cast<s32>(val_52) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_52), 0x4, val_27);
                u32 val_72 = (0x10010000u + 0xfffff950u);
                u32 val_73 = (val_52 + 0x8u);
                detail::writeField<u32>(detail::globalPtr(val_52), 0x0, val_72);
                if (!((static_cast<s32>(val_73) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(val_73), 0x0, static_cast<u8>(0x0u));
                } else {
                    u32 res_96 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                    if (!((static_cast<s32>(res_96) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(res_96), 0x0,
                                               static_cast<u8>(0x0u));
                    }
                }
                u32 val_97 = (val_52 + 0xcu);
                botw::abi::call<void>(0x031764d8u, val_97, val_27);
            } else {
                u32 res_99 = botw::abi::call<u32>(0x0308e578u, 0x58u);
                if (!((static_cast<s32>(res_99) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_99), 0x4, val_27);
                    u32 val_100 = (0x10010000u + 0xfffff950u);
                    u32 val_101 = (res_99 + 0x8u);
                    detail::writeField<u32>(detail::globalPtr(res_99), 0x0, val_100);
                    if (!((static_cast<s32>(val_101) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(val_101), 0x0,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_124 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                        if (!((static_cast<s32>(res_124) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(res_124), 0x0,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_125 = (res_99 + 0xcu);
                    botw::abi::call<void>(0x031764d8u, val_125, val_27);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_28), 0x5c, 0x0u);
            u32 gval_127 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_128 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x60, gval_127);
            u32 val_129 = detail::readField<u32>(detail::globalPtr(val_128), 0x4);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x64, val_129);
            u32 val_130 = detail::readField<u32>(detail::globalPtr(val_128), 0x8);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x68, val_130);
            u32 val_131 = detail::readField<u32>(detail::globalPtr(val_128), 0x0);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x6c, val_131);
            u32 val_132 = detail::readField<u32>(detail::globalPtr(val_128), 0x4);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x70, val_132);
            u32 val_133 = detail::readField<u32>(detail::globalPtr(val_128), 0x8);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x7c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x74, val_133);
            u32 val_134 = (val_28 + 0x80u);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x78, 0x0u);
            if (!((static_cast<s32>(val_134) == 0))) {
                detail::writeField<u8>(detail::globalPtr(val_134), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_158 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!((static_cast<s32>(res_158) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(res_158), 0x0, static_cast<u8>(0x0u));
                }
            }
        } else {
            u32 res_159 = botw::abi::call<u32>(0x0308e578u, 0x88u);
            if (!((static_cast<s32>(res_159) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_159), 0x0, 0x0u);
                u32 val_160 = (res_159 + 0x4u);
                u32 val_161 = (0x10010000u + 0xfffff900u);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x84, val_161);
                if (!((static_cast<s32>(val_160) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_160), 0x4, val_27);
                    u32 val_180 = (0x10010000u + 0xfffff950u);
                    u32 val_181 = (val_160 + 0x8u);
                    detail::writeField<u32>(detail::globalPtr(val_160), 0x0, val_180);
                    if (!((static_cast<s32>(val_181) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(val_181), 0x0,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_204 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                        if (!((static_cast<s32>(res_204) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(res_204), 0x0,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_205 = (val_160 + 0xcu);
                    botw::abi::call<void>(0x031764d8u, val_205, val_27);
                } else {
                    u32 res_207 = botw::abi::call<u32>(0x0308e578u, 0x58u);
                    if (!((static_cast<s32>(res_207) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_207), 0x4, val_27);
                        u32 val_208 = (0x10010000u + 0xfffff950u);
                        u32 val_209 = (res_207 + 0x8u);
                        detail::writeField<u32>(detail::globalPtr(res_207), 0x0, val_208);
                        if (!((static_cast<s32>(val_209) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(val_209), 0x0,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_232 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                            if (!((static_cast<s32>(res_232) == 0))) {
                                detail::writeField<u8>(detail::globalPtr(res_232), 0x0,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        u32 val_233 = (res_207 + 0xcu);
                        botw::abi::call<void>(0x031764d8u, val_233, val_27);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_159), 0x5c, 0x0u);
                u32 gval_235 = detail::readGlobal<u32>(0x10549dd0u);
                u32 val_236 = (0x10550000u + 0xffff9dd0u);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x60, gval_235);
                u32 val_237 = detail::readField<u32>(detail::globalPtr(val_236), 0x4);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x64, val_237);
                u32 val_238 = detail::readField<u32>(detail::globalPtr(val_236), 0x8);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x68, val_238);
                u32 val_239 = detail::readField<u32>(detail::globalPtr(val_236), 0x0);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x6c, val_239);
                u32 val_240 = detail::readField<u32>(detail::globalPtr(val_236), 0x4);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x70, val_240);
                u32 val_241 = detail::readField<u32>(detail::globalPtr(val_236), 0x8);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x7c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x74, val_241);
                u32 val_242 = (res_159 + 0x80u);
                detail::writeField<u32>(detail::globalPtr(res_159), 0x78, 0x0u);
                if (!((static_cast<s32>(val_242) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(val_242), 0x0, static_cast<u8>(0x0u));
                } else {
                    u32 res_266 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                    if (!((static_cast<s32>(res_266) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(res_266), 0x0,
                                               static_cast<u8>(0x0u));
                    }
                }
            }
        }
        detail::writeField<u8>(self, 0xfc, static_cast<u8>(0x0u));
        detail::writeField<u16>(self, 0xf6, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(self, 0xf4, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(self, 0xf8, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(self, 0xf0, static_cast<u16>(0xffffffffu));
        detail::writeField<u16>(self, 0xf2, static_cast<u16>(0xffffffffu));
        u32 val_267 = (detail::guestAddrOf(self) + 0xfeu);
        detail::writeField<u16>(self, 0xfa, static_cast<u16>(0xffffffffu));
        if (!((static_cast<s32>(val_267) == 0))) {
            if (!((static_cast<s32>(val_267) == 0))) {
                detail::writeField<u16>(detail::globalPtr(val_267), 0x0, static_cast<u16>(0x0u));
            } else {
                u32 res_268 = botw::abi::call<u32>(0x0308e578u, 0x2u);
                if (!((static_cast<s32>(res_268) == 0))) {
                    detail::writeField<u16>(detail::globalPtr(res_268), 0x0,
                                            static_cast<u16>(0x0u));
                }
            }
        } else {
            u32 res_269 = botw::abi::call<u32>(0x0308e578u, 0x2u);
            if (!((static_cast<s32>(res_269) == 0))) {
                if (!((static_cast<s32>(res_269) == 0))) {
                    detail::writeField<u16>(detail::globalPtr(res_269), 0x0,
                                            static_cast<u16>(0x0u));
                } else {
                    u32 res_270 = botw::abi::call<u32>(0x0308e578u, 0x2u);
                    if (!((static_cast<s32>(res_270) == 0))) {
                        detail::writeField<u16>(detail::globalPtr(res_270), 0x0,
                                                static_cast<u16>(0x0u));
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_271 = botw::abi::call<u32>(0x0308e578u, 0x100u);
        if (!((static_cast<s32>(res_271) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_271, param_u1);
            u32 val_273 = (res_271 + 0x10u);
            u32 val_274 = (0x10010000u + 0xfffffbd8u);
            detail::writeField<u32>(detail::globalPtr(res_271), 0xc, val_274);
            if (!((static_cast<s32>(val_273) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_273), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x44, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x3c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x38, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x40, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x34, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_273), 0x10, 0x0u);
            } else {
                u32 res_296 = botw::abi::call<u32>(0x0308e578u, 0x48u);
                if (!((static_cast<s32>(res_296) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x30, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x44, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x3c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x38, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x40, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x34, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x2c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_296), 0x10, 0x0u);
                }
            }
            u32 val_297 = detail::readField<u32>(detail::globalPtr(res_271), 0x0);
            detail::writeField<f32>(detail::globalPtr(res_271), 0x5c, -1.0f);
            detail::writeField<f32>(detail::globalPtr(res_271), 0x58, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_271), 0x60, 0.0f);
            u32 val_298 = (res_271 + 0x68u);
            detail::writeField<f32>(detail::globalPtr(res_271), 0x64, 0.0f);
            if (!((static_cast<s32>(val_298) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_298), 0x0, 0x0u);
                u32 val_322 = (val_298 + 0x4u);
                u32 val_323 = (0x10010000u + 0xfffff900u);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x84, val_323);
                if (!((static_cast<s32>(val_322) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_322), 0x4, val_297);
                    u32 val_342 = (0x10010000u + 0xfffff950u);
                    u32 val_343 = (val_322 + 0x8u);
                    detail::writeField<u32>(detail::globalPtr(val_322), 0x0, val_342);
                    if (!((static_cast<s32>(val_343) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(val_343), 0x0,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_366 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                        if (!((static_cast<s32>(res_366) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(res_366), 0x0,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                    u32 val_367 = (val_322 + 0xcu);
                    botw::abi::call<void>(0x031764d8u, val_367, val_297);
                } else {
                    u32 res_369 = botw::abi::call<u32>(0x0308e578u, 0x58u);
                    if (!((static_cast<s32>(res_369) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_369), 0x4, val_297);
                        u32 val_370 = (0x10010000u + 0xfffff950u);
                        u32 val_371 = (res_369 + 0x8u);
                        detail::writeField<u32>(detail::globalPtr(res_369), 0x0, val_370);
                        if (!((static_cast<s32>(val_371) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(val_371), 0x0,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_394 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                            if (!((static_cast<s32>(res_394) == 0))) {
                                detail::writeField<u8>(detail::globalPtr(res_394), 0x0,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        u32 val_395 = (res_369 + 0xcu);
                        botw::abi::call<void>(0x031764d8u, val_395, val_297);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_298), 0x5c, 0x0u);
                u32 gval_397 = detail::readGlobal<u32>(0x10549dd0u);
                u32 val_398 = (0x10550000u + 0xffff9dd0u);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x60, gval_397);
                u32 val_399 = detail::readField<u32>(detail::globalPtr(val_398), 0x4);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x64, val_399);
                u32 val_400 = detail::readField<u32>(detail::globalPtr(val_398), 0x8);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x68, val_400);
                u32 val_401 = detail::readField<u32>(detail::globalPtr(val_398), 0x0);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x6c, val_401);
                u32 val_402 = detail::readField<u32>(detail::globalPtr(val_398), 0x4);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x70, val_402);
                u32 val_403 = detail::readField<u32>(detail::globalPtr(val_398), 0x8);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x7c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x74, val_403);
                u32 val_404 = (val_298 + 0x80u);
                detail::writeField<u32>(detail::globalPtr(val_298), 0x78, 0x0u);
                if (!((static_cast<s32>(val_404) == 0))) {
                    detail::writeField<u8>(detail::globalPtr(val_404), 0x0, static_cast<u8>(0x0u));
                } else {
                    u32 res_428 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                    if (!((static_cast<s32>(res_428) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(res_428), 0x0,
                                               static_cast<u8>(0x0u));
                    }
                }
            } else {
                u32 res_429 = botw::abi::call<u32>(0x0308e578u, 0x88u);
                if (!((static_cast<s32>(res_429) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x0, 0x0u);
                    u32 val_430 = (res_429 + 0x4u);
                    u32 val_431 = (0x10010000u + 0xfffff900u);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x84, val_431);
                    if (!((static_cast<s32>(val_430) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_430), 0x4, val_297);
                        u32 val_450 = (0x10010000u + 0xfffff950u);
                        u32 val_451 = (val_430 + 0x8u);
                        detail::writeField<u32>(detail::globalPtr(val_430), 0x0, val_450);
                        if (!((static_cast<s32>(val_451) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(val_451), 0x0,
                                                   static_cast<u8>(0x0u));
                        } else {
                            u32 res_474 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                            if (!((static_cast<s32>(res_474) == 0))) {
                                detail::writeField<u8>(detail::globalPtr(res_474), 0x0,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        u32 val_475 = (val_430 + 0xcu);
                        botw::abi::call<void>(0x031764d8u, val_475, val_297);
                    } else {
                        u32 res_477 = botw::abi::call<u32>(0x0308e578u, 0x58u);
                        if (!((static_cast<s32>(res_477) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_477), 0x4, val_297);
                            u32 val_478 = (0x10010000u + 0xfffff950u);
                            u32 val_479 = (res_477 + 0x8u);
                            detail::writeField<u32>(detail::globalPtr(res_477), 0x0, val_478);
                            if (!((static_cast<s32>(val_479) == 0))) {
                                detail::writeField<u8>(detail::globalPtr(val_479), 0x0,
                                                       static_cast<u8>(0x0u));
                            } else {
                                u32 res_502 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!((static_cast<s32>(res_502) == 0))) {
                                    detail::writeField<u8>(detail::globalPtr(res_502), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            u32 val_503 = (res_477 + 0xcu);
                            botw::abi::call<void>(0x031764d8u, val_503, val_297);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x5c, 0x0u);
                    u32 gval_505 = detail::readGlobal<u32>(0x10549dd0u);
                    u32 val_506 = (0x10550000u + 0xffff9dd0u);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x60, gval_505);
                    u32 val_507 = detail::readField<u32>(detail::globalPtr(val_506), 0x4);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x64, val_507);
                    u32 val_508 = detail::readField<u32>(detail::globalPtr(val_506), 0x8);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x68, val_508);
                    u32 val_509 = detail::readField<u32>(detail::globalPtr(val_506), 0x0);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x6c, val_509);
                    u32 val_510 = detail::readField<u32>(detail::globalPtr(val_506), 0x4);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x70, val_510);
                    u32 val_511 = detail::readField<u32>(detail::globalPtr(val_506), 0x8);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x7c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x74, val_511);
                    u32 val_512 = (res_429 + 0x80u);
                    detail::writeField<u32>(detail::globalPtr(res_429), 0x78, 0x0u);
                    if (!((static_cast<s32>(val_512) == 0))) {
                        detail::writeField<u8>(detail::globalPtr(val_512), 0x0,
                                               static_cast<u8>(0x0u));
                    } else {
                        u32 res_536 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                        if (!((static_cast<s32>(res_536) == 0))) {
                            detail::writeField<u8>(detail::globalPtr(res_536), 0x0,
                                                   static_cast<u8>(0x0u));
                        }
                    }
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_271), 0xfc, static_cast<u8>(0x0u));
            detail::writeField<u16>(detail::globalPtr(res_271), 0xf6,
                                    static_cast<u16>(0xffffffffu));
            detail::writeField<u16>(detail::globalPtr(res_271), 0xf4,
                                    static_cast<u16>(0xffffffffu));
            detail::writeField<u16>(detail::globalPtr(res_271), 0xf8,
                                    static_cast<u16>(0xffffffffu));
            detail::writeField<u16>(detail::globalPtr(res_271), 0xf0,
                                    static_cast<u16>(0xffffffffu));
            detail::writeField<u16>(detail::globalPtr(res_271), 0xf2,
                                    static_cast<u16>(0xffffffffu));
            u32 val_537 = (res_271 + 0xfeu);
            detail::writeField<u16>(detail::globalPtr(res_271), 0xfa,
                                    static_cast<u16>(0xffffffffu));
            if (!((static_cast<s32>(val_537) == 0))) {
                if (!((static_cast<s32>(val_537) == 0))) {
                    detail::writeField<u16>(detail::globalPtr(val_537), 0x0,
                                            static_cast<u16>(0x0u));
                } else {
                    u32 res_538 = botw::abi::call<u32>(0x0308e578u, 0x2u);
                    if (!((static_cast<s32>(res_538) == 0))) {
                        detail::writeField<u16>(detail::globalPtr(res_538), 0x0,
                                                static_cast<u16>(0x0u));
                    }
                }
            } else {
                u32 res_539 = botw::abi::call<u32>(0x0308e578u, 0x2u);
                if (!((static_cast<s32>(res_539) == 0))) {
                    if (!((static_cast<s32>(res_539) == 0))) {
                        detail::writeField<u16>(detail::globalPtr(res_539), 0x0,
                                                static_cast<u16>(0x0u));
                    } else {
                        u32 res_540 = botw::abi::call<u32>(0x0308e578u, 0x2u);
                        if (!((static_cast<s32>(res_540) == 0))) {
                            detail::writeField<u16>(detail::globalPtr(res_540), 0x0,
                                                    static_cast<u16>(0x0u));
                        }
                    }
                }
            }
        }
        mval_1 = res_271;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02083b84, &action_MotorcycleRiddenByPlayer_MotorcycleRiddenByPlayer__02083b84);

u32 action_MotorcycleRiddenByPlayer_updateForPreDelete__02086304(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x68);
    u32 mval_2 = 0x1u;
    if (!((static_cast<s32>(val_1) == 0))) {
        u32 res_3 = botw::abi::call<u32>(0x03485c18u, val_1);
        u32 mval_4 = 0x1u;
        if (!((static_cast<s32>(res_3) == 0))) {
            mval_4 = 0x0u;
        }
        mval_2 = mval_4;
    }
    u32 val_5 = (mval_2 & 0xffu);
    return val_5;
}
BOTW_EXPORT(0x02086304, &action_MotorcycleRiddenByPlayer_updateForPreDelete__02086304);

void action_WindControlLength_updateForPreDelete__02093fe4(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0362bf54u, detail::addOffset(self, 0xac));
    return;
}
BOTW_EXPORT(0x02093fe4, &action_WindControlLength_updateForPreDelete__02093fe4);

ksys::act::ai::ActionBase*
action_AirOctaWoodBridge_AirOctaWoodBridge__020bc9e8(ksys::act::ai::ActionBase* self,
                                                     u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        u32 val_4 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_5 = (0x10010000u + 0x601cu);
        detail::writeField<u32>(self, 0xc, val_5);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0312a644u, val_4, val_3);
            u32 val_30 = (0x10010000u + 0x5fb0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_30);
            detail::writeField<f32>(detail::globalPtr(val_4), 0x10, 0.0f);
        } else {
            u32 res_31 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!((static_cast<s32>(res_31) == 0))) {
                botw::abi::call<void>(0x0312a644u, res_31, val_3);
                u32 val_33 = (0x10010000u + 0x5fb0u);
                detail::writeField<u32>(detail::globalPtr(res_31), 0x0, val_33);
                detail::writeField<f32>(detail::globalPtr(res_31), 0x10, 0.0f);
            }
        }
        u32 val_34 = (detail::guestAddrOf(self) + 0x24u);
        if (!((static_cast<s32>(val_34) == 0))) {
            if (!((static_cast<s32>(val_34) == 0))) {
                if (!((static_cast<s32>(val_34) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_34), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_34), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_34), 0x8, 0x0u);
                } else {
                    u32 res_77 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_77) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_77), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_77), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_77), 0x8, 0x0u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_34), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_34), 0xc, 0x0u);
            } else {
                u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_78) == 0))) {
                    if (!((static_cast<s32>(res_78) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_78), 0x8, 0x0u);
                    } else {
                        u32 res_100 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_100) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_100), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_100), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_100), 0x8, 0x0u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_78), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_78), 0xc, 0x0u);
                }
            }
            u32 val_101 = (val_34 + 0x14u);
            detail::writeField<u32>(detail::globalPtr(val_34), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_34), 0x10, val_101);
            u32 val_102 = (val_101 + 0xcu);
            detail::writeField<u32>(detail::globalPtr(val_34), 0xc, val_101);
            detail::writeField<u32>(detail::globalPtr(val_34), 0x14, val_102);
            botw::abi::call<void>(0x0308ea24u, val_34, 0x2u, (val_34 + 0x2cu));
        } else {
            u32 res_104 = botw::abi::call<u32>(0x0308e578u, 0x34u);
            if (!((static_cast<s32>(res_104) == 0))) {
                if (!((static_cast<s32>(res_104) == 0))) {
                    if (!((static_cast<s32>(res_104) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_104), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_104), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_104), 0x8, 0x0u);
                    } else {
                        u32 res_147 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_147) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_147), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_147), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_147), 0x8, 0x0u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_104), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_104), 0xc, 0x0u);
                } else {
                    u32 res_148 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_148) == 0))) {
                        if (!((static_cast<s32>(res_148) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_148), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_148), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_148), 0x8, 0x0u);
                        } else {
                            u32 res_170 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_170) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_170), 0x4, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_170), 0x0, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_170), 0x8, 0x0u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_148), 0x10, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_148), 0xc, 0x0u);
                    }
                }
                u32 val_171 = (res_104 + 0x14u);
                detail::writeField<u32>(detail::globalPtr(res_104), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_104), 0x10, val_171);
                u32 val_172 = (val_171 + 0xcu);
                detail::writeField<u32>(detail::globalPtr(res_104), 0xc, val_171);
                detail::writeField<u32>(detail::globalPtr(res_104), 0x14, val_172);
                botw::abi::call<void>(0x0308ea24u, res_104, 0x2u, (res_104 + 0x2cu));
            }
        }
        f32 gfval_174 = detail::readGlobal<f32>(0x10462ff8u);
        detail::writeField<u8>(self, 0x5c, static_cast<u8>(0x0u));
        detail::writeField<f32>(self, 0x58, gfval_174);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_175 = botw::abi::call<u32>(0x0308e578u, 0x60u);
        if (!((static_cast<s32>(res_175) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_175, param_u1);
            u32 val_177 = detail::readField<u32>(detail::globalPtr(res_175), 0x0);
            u32 val_178 = (res_175 + 0x10u);
            u32 val_179 = (0x10010000u + 0x601cu);
            detail::writeField<u32>(detail::globalPtr(res_175), 0xc, val_179);
            if (!((static_cast<s32>(val_178) == 0))) {
                botw::abi::call<void>(0x0312a644u, val_178, val_177);
                u32 val_204 = (0x10010000u + 0x5fb0u);
                detail::writeField<u32>(detail::globalPtr(val_178), 0x0, val_204);
                detail::writeField<f32>(detail::globalPtr(val_178), 0x10, 0.0f);
            } else {
                u32 res_205 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_205) == 0))) {
                    botw::abi::call<void>(0x0312a644u, res_205, val_177);
                    u32 val_207 = (0x10010000u + 0x5fb0u);
                    detail::writeField<u32>(detail::globalPtr(res_205), 0x0, val_207);
                    detail::writeField<f32>(detail::globalPtr(res_205), 0x10, 0.0f);
                }
            }
            u32 val_208 = (res_175 + 0x24u);
            if (!((static_cast<s32>(val_208) == 0))) {
                if (!((static_cast<s32>(val_208) == 0))) {
                    if (!((static_cast<s32>(val_208) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_208), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(val_208), 0x0, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(val_208), 0x8, 0x0u);
                    } else {
                        u32 res_251 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_251) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_251), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_251), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_251), 0x8, 0x0u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_208), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_208), 0xc, 0x0u);
                } else {
                    u32 res_252 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_252) == 0))) {
                        if (!((static_cast<s32>(res_252) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_252), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_252), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_252), 0x8, 0x0u);
                        } else {
                            u32 res_274 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_274) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_274), 0x4, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_274), 0x0, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_274), 0x8, 0x0u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_252), 0x10, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_252), 0xc, 0x0u);
                    }
                }
                u32 val_275 = (val_208 + 0x14u);
                detail::writeField<u32>(detail::globalPtr(val_208), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_208), 0x10, val_275);
                u32 val_276 = (val_275 + 0xcu);
                detail::writeField<u32>(detail::globalPtr(val_208), 0xc, val_275);
                detail::writeField<u32>(detail::globalPtr(val_208), 0x14, val_276);
                botw::abi::call<void>(0x0308ea24u, val_208, 0x2u, (val_208 + 0x2cu));
            } else {
                u32 res_278 = botw::abi::call<u32>(0x0308e578u, 0x34u);
                if (!((static_cast<s32>(res_278) == 0))) {
                    if (!((static_cast<s32>(res_278) == 0))) {
                        if (!((static_cast<s32>(res_278) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_278), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_278), 0x0, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_278), 0x8, 0x0u);
                        } else {
                            u32 res_321 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_321) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_321), 0x4, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_321), 0x0, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_321), 0x8, 0x0u);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_278), 0x10, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_278), 0xc, 0x0u);
                    } else {
                        u32 res_322 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!((static_cast<s32>(res_322) == 0))) {
                            if (!((static_cast<s32>(res_322) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_322), 0x4, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_322), 0x0, 0x0u);
                                detail::writeField<u32>(detail::globalPtr(res_322), 0x8, 0x0u);
                            } else {
                                u32 res_344 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_344) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_344), 0x4, 0x0u);
                                    detail::writeField<u32>(detail::globalPtr(res_344), 0x0, 0x0u);
                                    detail::writeField<u32>(detail::globalPtr(res_344), 0x8, 0x0u);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_322), 0x10, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_322), 0xc, 0x0u);
                        }
                    }
                    u32 val_345 = (res_278 + 0x14u);
                    detail::writeField<u32>(detail::globalPtr(res_278), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_278), 0x10, val_345);
                    u32 val_346 = (val_345 + 0xcu);
                    detail::writeField<u32>(detail::globalPtr(res_278), 0xc, val_345);
                    detail::writeField<u32>(detail::globalPtr(res_278), 0x14, val_346);
                    botw::abi::call<void>(0x0308ea24u, res_278, 0x2u, (res_278 + 0x2cu));
                }
            }
            f32 gfval_348 = detail::readGlobal<f32>(0x10462ff8u);
            detail::writeField<u8>(detail::globalPtr(res_175), 0x5c, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::globalPtr(res_175), 0x58, gfval_348);
        }
        mval_1 = res_175;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x020bc9e8, &action_AirOctaWoodBridge_AirOctaWoodBridge__020bc9e8);

void action_AirOctaWoodBridge_AirOctaWoodBridge__020bcb34(ksys::act::ai::ActionBase* self,
                                                          u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x0);
        u32 val_2 = (0x10010000u + 0x601cu);
        detail::writeField<u32>(self, 0xc, val_2);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
        if (!((static_cast<s32>(val_3) == 0))) {
            u32 val_4 = (val_1 + 0x374u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x60, val_4);
        }
        botw::abi::call<void>(0x0312a6d0u, detail::addOffset(self, 0x10), 0x0u);
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_6 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_6) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x020bcb34, &action_AirOctaWoodBridge_AirOctaWoodBridge__020bcb34);

ksys::act::ai::ActionBase*
action_AlarmLynelTag_AlarmLynelTag__020be884(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(self, 0xc, 0x100165fcu);
        u32 val_4 = (detail::guestAddrOf(self) + 0x14u);
        detail::writeField<u32>(self, 0x10, 0x0u);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                u32 val_28 = (val_3 + 0x3d4u);
                detail::writeField<u8>(detail::globalPtr(val_4), 0x8, static_cast<u8>(0x0u));
                u32 val_29 = (0x10010000u + 0x65a8u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, val_28);
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_29);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x80000acu);
            } else {
                u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_30) == 0))) {
                    u32 val_31 = (val_3 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_30), 0x8, static_cast<u8>(0x0u));
                    u32 val_32 = (0x10010000u + 0x65a8u);
                    detail::writeField<u32>(detail::globalPtr(res_30), 0x0, val_31);
                    detail::writeField<u32>(detail::globalPtr(res_30), 0xc, val_32);
                    detail::writeField<u32>(detail::globalPtr(res_30), 0x4, 0x80000acu);
                }
            }
            u32 val_33 = (val_4 + 0x10u);
            u32 val_34 = (0x10010000u + 0x65d0u);
            u32 val_35 = (val_33 + 0x4u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, val_34);
            if (!((static_cast<s32>(val_35) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_35), 0x0, 0x0u);
            } else {
                u32 res_36 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                if (!((static_cast<s32>(res_36) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_36), 0x0, 0x0u);
                }
            }
        } else {
            u32 res_37 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_37) == 0))) {
                if (!((static_cast<s32>(res_37) == 0))) {
                    u32 val_61 = (val_3 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(res_37), 0x8, static_cast<u8>(0x0u));
                    u32 val_62 = (0x10010000u + 0x65a8u);
                    detail::writeField<u32>(detail::globalPtr(res_37), 0x0, val_61);
                    detail::writeField<u32>(detail::globalPtr(res_37), 0xc, val_62);
                    detail::writeField<u32>(detail::globalPtr(res_37), 0x4, 0x80000acu);
                } else {
                    u32 res_63 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_63) == 0))) {
                        u32 val_64 = (val_3 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_63), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_65 = (0x10010000u + 0x65a8u);
                        detail::writeField<u32>(detail::globalPtr(res_63), 0x0, val_64);
                        detail::writeField<u32>(detail::globalPtr(res_63), 0xc, val_65);
                        detail::writeField<u32>(detail::globalPtr(res_63), 0x4, 0x80000acu);
                    }
                }
                u32 val_66 = (res_37 + 0x10u);
                u32 val_67 = (0x10010000u + 0x65d0u);
                u32 val_68 = (val_66 + 0x4u);
                detail::writeField<u32>(detail::globalPtr(res_37), 0xc, val_67);
                if (!((static_cast<s32>(val_68) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_68), 0x0, 0x0u);
                } else {
                    u32 res_69 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                    if (!((static_cast<s32>(res_69) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_69), 0x0, 0x0u);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_70 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
        if (!((static_cast<s32>(res_70) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_70, param_u1);
            u32 val_72 = detail::readField<u32>(detail::globalPtr(res_70), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_70), 0xc, 0x100165fcu);
            u32 val_73 = (res_70 + 0x14u);
            detail::writeField<u32>(detail::globalPtr(res_70), 0x10, 0x0u);
            if (!((static_cast<s32>(val_73) == 0))) {
                if (!((static_cast<s32>(val_73) == 0))) {
                    u32 val_97 = (val_72 + 0x3d4u);
                    detail::writeField<u8>(detail::globalPtr(val_73), 0x8, static_cast<u8>(0x0u));
                    u32 val_98 = (0x10010000u + 0x65a8u);
                    detail::writeField<u32>(detail::globalPtr(val_73), 0x0, val_97);
                    detail::writeField<u32>(detail::globalPtr(val_73), 0xc, val_98);
                    detail::writeField<u32>(detail::globalPtr(val_73), 0x4, 0x80000acu);
                } else {
                    u32 res_99 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_99) == 0))) {
                        u32 val_100 = (val_72 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_99), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_101 = (0x10010000u + 0x65a8u);
                        detail::writeField<u32>(detail::globalPtr(res_99), 0x0, val_100);
                        detail::writeField<u32>(detail::globalPtr(res_99), 0xc, val_101);
                        detail::writeField<u32>(detail::globalPtr(res_99), 0x4, 0x80000acu);
                    }
                }
                u32 val_102 = (val_73 + 0x10u);
                u32 val_103 = (0x10010000u + 0x65d0u);
                u32 val_104 = (val_102 + 0x4u);
                detail::writeField<u32>(detail::globalPtr(val_73), 0xc, val_103);
                if (!((static_cast<s32>(val_104) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_104), 0x0, 0x0u);
                } else {
                    u32 res_105 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                    if (!((static_cast<s32>(res_105) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_105), 0x0, 0x0u);
                    }
                }
            } else {
                u32 res_106 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_106) == 0))) {
                    if (!((static_cast<s32>(res_106) == 0))) {
                        u32 val_130 = (val_72 + 0x3d4u);
                        detail::writeField<u8>(detail::globalPtr(res_106), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_131 = (0x10010000u + 0x65a8u);
                        detail::writeField<u32>(detail::globalPtr(res_106), 0x0, val_130);
                        detail::writeField<u32>(detail::globalPtr(res_106), 0xc, val_131);
                        detail::writeField<u32>(detail::globalPtr(res_106), 0x4, 0x80000acu);
                    } else {
                        u32 res_132 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_132) == 0))) {
                            u32 val_133 = (val_72 + 0x3d4u);
                            detail::writeField<u8>(detail::globalPtr(res_132), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_134 = (0x10010000u + 0x65a8u);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0x0, val_133);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0xc, val_134);
                            detail::writeField<u32>(detail::globalPtr(res_132), 0x4, 0x80000acu);
                        }
                    }
                    u32 val_135 = (res_106 + 0x10u);
                    u32 val_136 = (0x10010000u + 0x65d0u);
                    u32 val_137 = (val_135 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(res_106), 0xc, val_136);
                    if (!((static_cast<s32>(val_137) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_137), 0x0, 0x0u);
                    } else {
                        u32 res_138 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                        if (!((static_cast<s32>(res_138) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_138), 0x0, 0x0u);
                        }
                    }
                }
            }
        }
        mval_1 = res_70;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x020be884, &action_AlarmLynelTag_AlarmLynelTag__020be884);

void action_AppearMagneForce_AppearMagneForce__020d9a6c(ksys::act::ai::ActionBase* self,
                                                        u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x1cc));
        u32 val_2 = (detail::guestAddrOf(self) + 0xacu);
        if (!((static_cast<s32>(val_2) == 0))) {
            u32 val_5 = detail::readField<u32>(self, 0xb4);
            u32 val_6 = (0x10020000u + 0xffffa8b8u);
            detail::writeField<u32>(self, 0xb8, val_6);
            if (!((static_cast<s32>(val_5) == 0))) {
                botw::abi::call<void>(0x02ae04a4u, val_5, detail::addOffset(self, 0xac));
            }
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_11 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_11) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x020d9a6c, &action_AppearMagneForce_AppearMagneForce__020d9a6c);

ksys::act::ai::ActionBase*
action_ArrowShootHoming_ArrowShootHoming__020e11d4(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x020e26fcu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0xf4u);
        u32 val_4 = (0x10020000u + 0xffffc9c0u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
        } else {
            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!((static_cast<s32>(res_28) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_28), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x0u);
            }
        }
        u32 val_29 = (detail::guestAddrOf(self) + 0x108u);
        if (!((static_cast<s32>(val_29) == 0))) {
            if (!((static_cast<s32>(val_29) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_29), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_29), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_29), 0x4, 0.0f);
            } else {
                u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_76) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_76), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_76), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_76), 0x4, 0.0f);
                }
            }
        } else {
            u32 res_77 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_77) == 0))) {
                if (!((static_cast<s32>(res_77) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_77), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_77), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_77), 0x4, 0.0f);
                } else {
                    u32 res_101 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_101) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_101), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_101), 0x8, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_101), 0x4, 0.0f);
                    }
                }
            }
        }
        u32 val_102 = (detail::guestAddrOf(self) + 0x114u);
        if (!(!((static_cast<s32>(val_102) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0x30u);
        }
        detail::writeField<u32>(self, 0x144, 0x0u);
        detail::writeField<f32>(self, 0x11c, 0.0f);
        detail::writeField<f32>(self, 0x120, 0.0f);
        detail::writeField<f32>(self, 0x13c, 0.0f);
        detail::writeField<f32>(self, 0x140, 0.0f);
        detail::writeField<f32>(self, 0x12c, 0.0f);
        detail::writeField<f32>(self, 0x130, 0.0f);
        detail::writeField<f32>(self, 0x134, 0.0f);
        detail::writeField<f32>(self, 0x138, 0.0f);
        detail::writeField<f32>(self, 0x114, 0.0f);
        detail::writeField<f32>(self, 0x118, 0.0f);
        detail::writeField<f32>(self, 0x124, 0.0f);
        detail::writeField<f32>(self, 0x128, 0.0f);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_103 = botw::abi::call<u32>(0x0308e578u, 0x148u);
        if (!((static_cast<s32>(res_103) == 0))) {
            botw::abi::call<void>(0x020e26fcu, res_103, param_u1);
            u32 val_105 = (res_103 + 0xf4u);
            u32 val_106 = (0x10020000u + 0xffffc9c0u);
            detail::writeField<u32>(detail::globalPtr(res_103), 0xc, val_106);
            if (!((static_cast<s32>(val_105) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_105), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_105), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_105), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_105), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_105), 0x4, 0x0u);
            } else {
                u32 res_130 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_130) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_130), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_130), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_130), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_130), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_130), 0x4, 0x0u);
                }
            }
            u32 val_131 = (res_103 + 0x108u);
            if (!((static_cast<s32>(val_131) == 0))) {
                if (!((static_cast<s32>(val_131) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_131), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_131), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_131), 0x4, 0.0f);
                } else {
                    u32 res_178 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_178) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_178), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_178), 0x8, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_178), 0x4, 0.0f);
                    }
                }
            } else {
                u32 res_179 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_179) == 0))) {
                    if (!((static_cast<s32>(res_179) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_179), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_179), 0x8, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_179), 0x4, 0.0f);
                    } else {
                        u32 res_203 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_203) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_203), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_203), 0x8, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_203), 0x4, 0.0f);
                        }
                    }
                }
            }
            u32 val_204 = (res_103 + 0x114u);
            if (!(!((static_cast<s32>(val_204) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0x30u);
            }
            detail::writeField<u32>(detail::globalPtr(res_103), 0x144, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x11c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x120, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x13c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x140, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x12c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x130, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x134, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x138, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x114, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x118, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x124, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_103), 0x128, 0.0f);
        }
        mval_1 = res_103;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x020e11d4, &action_ArrowShootHoming_ArrowShootHoming__020e11d4);

void action_AscendingCurrent_updateForPreDelete__020eb49c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x036703fcu, detail::addOffset(self, 0x14));
    return;
}
BOTW_EXPORT(0x020eb49c, &action_AscendingCurrent_updateForPreDelete__020eb49c);

void action_AscendingCurrent_updateForPreDelete__020eb790(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x036703fcu, detail::addOffset(self, 0x14));
    return;
}
BOTW_EXPORT(0x020eb790, &action_AscendingCurrent_updateForPreDelete__020eb790);

void action_Attack_Attack__020f2db0(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(detail::addOffset(self, 0x20)) + 0x30u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x58);
            u32 val_3 = (0x10020000u + 0xffffe84cu);
            detail::writeField<u32>(self, 0x60, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x50));
            }
        }
        botw::abi::call<void>(0x024020ccu, self, 0x0u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x020f2db0, &action_Attack_Attack__020f2db0);

void action_BackFlip_BackFlip__020f775c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x60u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x60);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 gval_4 = detail::readGlobal<u32>(0x104877e8u);
                u32 val_5 = (0x10480000u + 0x77e8u);
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
                if (!(!((static_cast<s32>(gval_4) == 0)))) {
                    u32 val_7 = (0x10020000u + 0xfffff87cu);
                    detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x104877e4u, val_7);
                }
                f32 mfv_8 = 0.0f;
                f32 mfv_9 = 0.0f;
                f32 mfv_10 = 0.0f;
                f32 mfv_11 = 0.0f;
                f32 mfv_12 = 0.0f;
                f32 mfv_13 = 0.0f;
                f32 mfv_14 = 0.0f;
                f32 mfv_15 = 0.0f;
                u32 mval_16 = 0u;
                u32 mval_17 = 0u;
                u32 mval_19 = 0u;
                u32 mval_21 = 0u;
                u32 mval_22 = 0u;
                if (static_cast<s32>(val_6) == 0) {
                    mval_17 = val_2;
                    mval_19 = val_5;
                    mval_22 = 0x0u;
                } else {
                    u32 val_31 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
                    (void)detail::readField<u32>(detail::globalPtr(val_31), 0xc);
                    u32 res_33 = detail::vcallWithThis<u32>(detail::globalPtr(val_6), 0x0, 0xc,
                                                            val_6, 0x104877e4u);
                    u32 mval_34 = val_6;
                    if (!(!((static_cast<s32>(res_33) == 0)))) {
                        mval_34 = 0x0u;
                    }
                    mval_22 = mval_34;
                }
                if (!((static_cast<s32>(mval_22) == 0))) {
                    u32 val_57 = detail::readField<u32>(detail::globalPtr(mval_22), 0xac);
                    if (!(!((static_cast<s32>(val_57) > 0)))) {
                        u32 val_80 = (val_57 + 0xffffffffu);
                        detail::writeField<u32>(detail::globalPtr(mval_22), 0xac, val_80);
                        if (!((static_cast<s32>(val_80) > 0))) {
                            u32 val_103 = detail::readField<u32>(self, 0x60);
                            detail::writeField<u32>(detail::globalPtr(val_103), 0x0, 0x0u);
                            u32 val_104 = detail::readField<u32>(detail::globalPtr(mval_22), 0x0);
                            (void)detail::readField<u32>(detail::globalPtr(val_104), 0x1c);
                            detail::vcallWithThis<void>(
                                detail::globalPtr(mval_22), 0x0, 0x1c, mval_22, 0x3u, mval_16,
                                mval_17, val_103, mval_19, val_104, mval_21, mfv_8, mfv_9, mfv_10,
                                mfv_11, mfv_12, mfv_13, mfv_14, mfv_15);
                        }
                    }
                }
                detail::writeField<u32>(self, 0x60, 0x0u);
            }
        }
        botw::abi::call<void>(0x020eba44u, self, 0x0u);
        u32 val_108 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_108) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x020f775c, &action_BackFlip_BackFlip__020f775c);

ksys::act::ai::ActionBase*
action_BackStepAttack_BackStepAttack__020fac5c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x020fc9b8u, self, param_u1);
        u32 val_2 = (0x10020000u + 0x1dcu);
        detail::writeField<u32>(self, 0xc, val_2);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x88),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = (detail::guestAddrOf(self) + 0x94u);
        if (!((static_cast<s32>(val_4) == 0))) {
            if (!((static_cast<s32>(val_4) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x10, 0x100200d8u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x0u);
            } else {
                u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_51) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_51), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x10, 0x100200d8u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x0, 0x0u);
                }
            }
            detail::writeField<u8>(detail::globalPtr(val_4), 0x14, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(val_4), 0x10, 0x101b21bcu);
        } else {
            u32 res_52 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_52) == 0))) {
                if (!((static_cast<s32>(res_52) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_52), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x10, 0x100200d8u);
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_52), 0x0, 0x0u);
                } else {
                    u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_76) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_76), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_76), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_76), 0x10, 0x100200d8u);
                        detail::writeField<u32>(detail::globalPtr(res_76), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_76), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(res_52), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_52), 0x10, 0x101b21bcu);
            }
        }
        u32 val_77 = (detail::guestAddrOf(self) + 0xacu);
        if (!((static_cast<s32>(val_77) == 0))) {
            if (!((static_cast<s32>(val_77) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_77), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_77), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_77), 0x8, 0.0f);
            } else {
                u32 res_124 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_124) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_124), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_124), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_124), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_125 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_125) == 0))) {
                if (!((static_cast<s32>(res_125) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_125), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_125), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_125), 0x8, 0.0f);
                } else {
                    u32 res_149 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_149) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_149), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_149), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_149), 0x8, 0.0f);
                    }
                }
            }
        }
        u32 val_150 = (detail::guestAddrOf(self) + 0xbcu);
        detail::writeField<f32>(self, 0xb8, 0.0f);
        if (!((static_cast<s32>(val_150) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_150), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_150), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_150), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_150), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_150), 0x4, 0x0u);
        } else {
            u32 res_151 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!((static_cast<s32>(res_151) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_151), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_151), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_151), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_151), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_151), 0x4, 0x0u);
            }
        }
        detail::writeField<u32>(self, 0xd0, 0xffffffffu);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_152 = botw::abi::call<u32>(0x0308e578u, 0xd4u);
        if (!((static_cast<s32>(res_152) == 0))) {
            botw::abi::call<void>(0x020fc9b8u, res_152, param_u1);
            u32 val_153 = (0x10020000u + 0x1dcu);
            detail::writeField<u32>(detail::globalPtr(res_152), 0xc, val_153);
            u32 val_154 = (res_152 + 0x88u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_154, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_156 = (res_152 + 0x94u);
            if (!((static_cast<s32>(val_156) == 0))) {
                if (!((static_cast<s32>(val_156) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_156), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_156), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_156), 0x10, 0x100200d8u);
                    detail::writeField<u32>(detail::globalPtr(val_156), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_156), 0x0, 0x0u);
                } else {
                    u32 res_203 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_203) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_203), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_203), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_203), 0x10, 0x100200d8u);
                        detail::writeField<u32>(detail::globalPtr(res_203), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_203), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(val_156), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(val_156), 0x10, 0x101b21bcu);
            } else {
                u32 res_204 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_204) == 0))) {
                    if (!((static_cast<s32>(res_204) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_204), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_204), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_204), 0x10, 0x100200d8u);
                        detail::writeField<u32>(detail::globalPtr(res_204), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_204), 0x0, 0x0u);
                    } else {
                        u32 res_228 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!((static_cast<s32>(res_228) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_228), 0xc, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_228), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_228), 0x10, 0x100200d8u);
                            detail::writeField<u32>(detail::globalPtr(res_228), 0x8, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_228), 0x0, 0x0u);
                        }
                    }
                    detail::writeField<u8>(detail::globalPtr(res_204), 0x14, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_204), 0x10, 0x101b21bcu);
                }
            }
            u32 val_229 = (res_152 + 0xacu);
            if (!((static_cast<s32>(val_229) == 0))) {
                if (!((static_cast<s32>(val_229) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_229), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_229), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_229), 0x8, 0.0f);
                } else {
                    u32 res_276 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_276) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_276), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_276), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_276), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_277 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_277) == 0))) {
                    if (!((static_cast<s32>(res_277) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_277), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_277), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_277), 0x8, 0.0f);
                    } else {
                        u32 res_301 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_301) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_301), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_301), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_301), 0x8, 0.0f);
                        }
                    }
                }
            }
            u32 val_302 = (res_152 + 0xbcu);
            detail::writeField<f32>(detail::globalPtr(res_152), 0xb8, 0.0f);
            if (!((static_cast<s32>(val_302) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_302), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_302), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_302), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_302), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_302), 0x4, 0x0u);
            } else {
                u32 res_303 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_303) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_303), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_303), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_303), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_303), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_303), 0x4, 0x0u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_152), 0xd0, 0xffffffffu);
        }
        mval_1 = res_152;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x020fac5c, &action_BackStepAttack_BackStepAttack__020fac5c);

void action_BackStepToTarget_BackStepToTarget__020fc91c(ksys::act::ai::ActionBase* self,
                                                        u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x54u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x5c);
            u32 val_3 = (0x10020000u + 0x36cu);
            detail::writeField<u32>(self, 0x64, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x54));
            }
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x020fc91c, &action_BackStepToTarget_BackStepToTarget__020fc91c);

u32 action_BackStepToTarget_isChangeable__020fd7d0() { return 0x0u; }
BOTW_EXPORT(0x020fd7d0, &action_BackStepToTarget_isChangeable__020fd7d0);

void action_BalloonBase_BalloonBase__0210187c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (0x10020000u + 0x1540u);
        detail::writeField<u32>(self, 0xc, val_1);
        u32 res_2 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x10));
        if (!((static_cast<s32>(res_2) == 0))) {
            u32 val_3 = detail::readField<u32>(self, 0x14);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
            if (static_cast<s32>(val_3) == -1) {
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            } else {
                u32 val_29 = detail::readField<u32>(self, 0x10);
                u32 res_30 = botw::abi::call<u32>(0x0378d87cu, val_29);
                u32 val_32 = detail::readField<u32>(self, 0x10);
                u32 val_33 = detail::readField<u32>(self, 0x14);
                u32 res_34 =
                    botw::abi::call<u32>(0x0378d8dcu, val_32, val_33,
                                         static_cast<u32>(detail::readField<u8>(self, 0x18)));
                if (!((static_cast<s32>(res_34) == 0))) {
                    u32 gval_35 = detail::readGlobal<u32>(0x10485cd8u);
                    u32 val_36 = (0x10480000u + 0x5cd8u);
                    if (!(!((static_cast<s32>(gval_35) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_36), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10485cdcu, 0x100213f4u);
                    }
                    u32 val_37 = detail::readField<u32>(detail::globalPtr(res_34), 0xe8);
                    (void)detail::readField<u32>(detail::globalPtr(val_37), 0xc);
                    u32 res_39 = detail::vcallWithThis<u32>(detail::globalPtr(res_34), 0xe8, 0xc,
                                                            res_34, 0x10485cdcu);
                    u32 mval_40 = res_34;
                    if (!(!((static_cast<s32>(res_39) == 0)))) {
                        mval_40 = 0x0u;
                    }
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          mval_40);
                }
                if (static_cast<s32>(res_30) == 0) {
                    botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_30);
                    botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                }
            }
        }
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x6c));
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x10));
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_68 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_68) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x0210187c, &action_BalloonBase_BalloonBase__0210187c);

ksys::act::ai::ActionBase* action_BasicSignalBossAwakeSleep_BasicSignalBossAwakeSleep__02104cac(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02106f04u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x14u);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(self, 0xc, 0x10021c5cu);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x100219a8u);
                detail::writeField<u8>(detail::globalPtr(val_3), 0x8, static_cast<u8>(0x0u));
                u32 val_50 = (val_4 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x800007du);
                detail::writeField<u32>(detail::globalPtr(val_3), 0x0, val_50);
            } else {
                u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_51) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_51), 0xc, 0x100219a8u);
                    detail::writeField<u8>(detail::globalPtr(res_51), 0x8, static_cast<u8>(0x0u));
                    u32 val_52 = (val_4 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x4, 0x800007du);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x0, val_52);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x100219d0u);
        } else {
            u32 res_53 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_53) == 0))) {
                if (!((static_cast<s32>(res_53) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_53), 0xc, 0x100219a8u);
                    detail::writeField<u8>(detail::globalPtr(res_53), 0x8, static_cast<u8>(0x0u));
                    u32 val_76 = (val_4 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_53), 0x4, 0x800007du);
                    detail::writeField<u32>(detail::globalPtr(res_53), 0x0, val_76);
                } else {
                    u32 res_77 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_77) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_77), 0xc, 0x100219a8u);
                        detail::writeField<u8>(detail::globalPtr(res_77), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_78 = (val_4 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_77), 0x4, 0x800007du);
                        detail::writeField<u32>(detail::globalPtr(res_77), 0x0, val_78);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_53), 0xc, 0x100219d0u);
            }
        }
        u32 val_79 = (detail::guestAddrOf(self) + 0x24u);
        u32 val_80 = detail::readField<u32>(self, 0x0);
        if (!((static_cast<s32>(val_79) == 0))) {
            if (!((static_cast<s32>(val_79) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_79), 0xc, 0x100219a8u);
                detail::writeField<u8>(detail::globalPtr(val_79), 0x8, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(val_79), 0x4, 0x800007eu);
                u32 val_81 = (val_80 + 0x3d4u);
                detail::writeField<u32>(detail::globalPtr(val_79), 0x0, val_81);
            } else {
                u32 res_82 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_82) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_82), 0xc, 0x100219a8u);
                    detail::writeField<u8>(detail::globalPtr(res_82), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_82), 0x4, 0x800007eu);
                    u32 val_83 = (val_80 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_82), 0x0, val_83);
                }
            }
            u32 val_84 = (0x10020000u + 0x19e8u);
            detail::writeField<u32>(detail::globalPtr(val_79), 0xc, val_84);
        } else {
            u32 res_85 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_85) == 0))) {
                if (!((static_cast<s32>(res_85) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_85), 0xc, 0x100219a8u);
                    detail::writeField<u8>(detail::globalPtr(res_85), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_85), 0x4, 0x800007eu);
                    u32 val_86 = (val_80 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(res_85), 0x0, val_86);
                } else {
                    u32 res_87 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_87) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_87), 0xc, 0x100219a8u);
                        detail::writeField<u8>(detail::globalPtr(res_87), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_87), 0x4, 0x800007eu);
                        u32 val_88 = (val_80 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_87), 0x0, val_88);
                    }
                }
                u32 val_89 = (0x10020000u + 0x19e8u);
                detail::writeField<u32>(detail::globalPtr(res_85), 0xc, val_89);
            }
        }
        detail::writeField<u8>(self, 0x38, static_cast<u8>(0x0u));
        detail::writeField<u32>(self, 0x34, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_90 = botw::abi::call<u32>(0x0308e578u, 0x3cu);
        if (!((static_cast<s32>(res_90) == 0))) {
            botw::abi::call<void>(0x02106f04u, res_90, param_u1);
            u32 val_92 = (res_90 + 0x14u);
            u32 val_93 = detail::readField<u32>(detail::globalPtr(res_90), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_90), 0xc, 0x10021c5cu);
            if (!((static_cast<s32>(val_92) == 0))) {
                if (!((static_cast<s32>(val_92) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_92), 0xc, 0x100219a8u);
                    detail::writeField<u8>(detail::globalPtr(val_92), 0x8, static_cast<u8>(0x0u));
                    u32 val_139 = (val_93 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_92), 0x4, 0x800007du);
                    detail::writeField<u32>(detail::globalPtr(val_92), 0x0, val_139);
                } else {
                    u32 res_140 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_140) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_140), 0xc, 0x100219a8u);
                        detail::writeField<u8>(detail::globalPtr(res_140), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_141 = (val_93 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_140), 0x4, 0x800007du);
                        detail::writeField<u32>(detail::globalPtr(res_140), 0x0, val_141);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_92), 0xc, 0x100219d0u);
            } else {
                u32 res_142 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_142) == 0))) {
                    if (!((static_cast<s32>(res_142) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_142), 0xc, 0x100219a8u);
                        detail::writeField<u8>(detail::globalPtr(res_142), 0x8,
                                               static_cast<u8>(0x0u));
                        u32 val_165 = (val_93 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_142), 0x4, 0x800007du);
                        detail::writeField<u32>(detail::globalPtr(res_142), 0x0, val_165);
                    } else {
                        u32 res_166 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_166) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_166), 0xc, 0x100219a8u);
                            detail::writeField<u8>(detail::globalPtr(res_166), 0x8,
                                                   static_cast<u8>(0x0u));
                            u32 val_167 = (val_93 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_166), 0x4, 0x800007du);
                            detail::writeField<u32>(detail::globalPtr(res_166), 0x0, val_167);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_142), 0xc, 0x100219d0u);
                }
            }
            u32 val_168 = (res_90 + 0x24u);
            u32 val_169 = detail::readField<u32>(detail::globalPtr(res_90), 0x0);
            if (!((static_cast<s32>(val_168) == 0))) {
                if (!((static_cast<s32>(val_168) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_168), 0xc, 0x100219a8u);
                    detail::writeField<u8>(detail::globalPtr(val_168), 0x8, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(val_168), 0x4, 0x800007eu);
                    u32 val_170 = (val_169 + 0x3d4u);
                    detail::writeField<u32>(detail::globalPtr(val_168), 0x0, val_170);
                } else {
                    u32 res_171 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!((static_cast<s32>(res_171) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_171), 0xc, 0x100219a8u);
                        detail::writeField<u8>(detail::globalPtr(res_171), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_171), 0x4, 0x800007eu);
                        u32 val_172 = (val_169 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_171), 0x0, val_172);
                    }
                }
                u32 val_173 = (0x10020000u + 0x19e8u);
                detail::writeField<u32>(detail::globalPtr(val_168), 0xc, val_173);
            } else {
                u32 res_174 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_174) == 0))) {
                    if (!((static_cast<s32>(res_174) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_174), 0xc, 0x100219a8u);
                        detail::writeField<u8>(detail::globalPtr(res_174), 0x8,
                                               static_cast<u8>(0x0u));
                        detail::writeField<u32>(detail::globalPtr(res_174), 0x4, 0x800007eu);
                        u32 val_175 = (val_169 + 0x3d4u);
                        detail::writeField<u32>(detail::globalPtr(res_174), 0x0, val_175);
                    } else {
                        u32 res_176 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                        if (!((static_cast<s32>(res_176) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_176), 0xc, 0x100219a8u);
                            detail::writeField<u8>(detail::globalPtr(res_176), 0x8,
                                                   static_cast<u8>(0x0u));
                            detail::writeField<u32>(detail::globalPtr(res_176), 0x4, 0x800007eu);
                            u32 val_177 = (val_169 + 0x3d4u);
                            detail::writeField<u32>(detail::globalPtr(res_176), 0x0, val_177);
                        }
                    }
                    u32 val_178 = (0x10020000u + 0x19e8u);
                    detail::writeField<u32>(detail::globalPtr(res_174), 0xc, val_178);
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_90), 0x38, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(res_90), 0x34, 0x0u);
        }
        mval_1 = res_90;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02104cac, &action_BasicSignalBossAwakeSleep_BasicSignalBossAwakeSleep__02104cac);

void action_BattleCloseExplosivesAvoidRun_BattleCloseExplosivesAvoidRun__02108130(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x7cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(self, 0x84);
            u32 val_4 = (0x10020000u + 0x25b8u);
            detail::writeField<u32>(self, 0x8c, val_4);
            if (!((static_cast<s32>(val_3) == 0))) {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x1c);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x64);
                botw::abi::call<void>(val_7, val_3, detail::addOffset(self, 0x7c));
            }
        }
        botw::abi::call<void>(0x020f4538u, self, 0x0u);
        u32 val_10 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_10) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x02108130,

            &action_BattleCloseExplosivesAvoidRun_BattleCloseExplosivesAvoidRun__02108130);

ksys::act::ai::ActionBase*
action_BeamosStaticBeam_BeamosStaticBeam__02112b60(ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x023fe510u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x24u);
        u32 val_4 = (0x10020000u + 0x4818u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            u32 val_27 = (val_3 + 0xcu);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            if (!((static_cast<s32>(val_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_27), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(val_27), 0x4, 0x10263910u);
            } else {
                u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_51) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x4, 0x10263910u);
                }
            }
            u32 val_52 = (val_3 + 0x14u);
            if (!((static_cast<s32>(val_52) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_52), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(val_52), 0x4, 0x10263910u);
            } else {
                u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_76) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x4, 0x10263910u);
                }
            }
            u32 val_77 = (val_3 + 0x1cu);
            if (!((static_cast<s32>(val_77) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_77), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(val_77), 0x4, 0x10263910u);
            } else {
                u32 res_100 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_100) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_100), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_100), 0x4, 0x10263910u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_3), 0x28, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x24, 0x0u);
        } else {
            u32 res_101 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
            if (!((static_cast<s32>(res_101) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_101), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_101), 0x4, 0x0u);
                u32 val_102 = (res_101 + 0xcu);
                detail::writeField<u32>(detail::globalPtr(res_101), 0x8, 0x0u);
                if (!((static_cast<s32>(val_102) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_102), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_102), 0x4, 0x10263910u);
                } else {
                    u32 res_126 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_126) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_126), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_126), 0x4, 0x10263910u);
                    }
                }
                u32 val_127 = (res_101 + 0x14u);
                if (!((static_cast<s32>(val_127) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_127), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_127), 0x4, 0x10263910u);
                } else {
                    u32 res_151 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_151) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_151), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_151), 0x4, 0x10263910u);
                    }
                }
                u32 val_152 = (res_101 + 0x1cu);
                if (!((static_cast<s32>(val_152) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_152), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_152), 0x4, 0x10263910u);
                } else {
                    u32 res_175 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_175) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_175), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_175), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_101), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_101), 0x24, 0x0u);
            }
        }
        u32 val_176 = detail::readField<u32>(self, 0x0);
        detail::writeField<u32>(self, 0x50, 0x0u);
        botw::abi::call<void>(0x02b13314u, detail::addOffset(self, 0x54), val_176);
        detail::writeField<u8>(self, 0xec, static_cast<u8>(0x0u));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_177 = botw::abi::call<u32>(0x0308e578u, 0xf0u);
        if (!((static_cast<s32>(res_177) == 0))) {
            botw::abi::call<void>(0x023fe510u, res_177, param_u1);
            u32 val_179 = (res_177 + 0x24u);
            u32 val_180 = (0x10020000u + 0x4818u);
            detail::writeField<u32>(detail::globalPtr(res_177), 0xc, val_180);
            if (!((static_cast<s32>(val_179) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_179), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_179), 0x4, 0x0u);
                u32 val_203 = (val_179 + 0xcu);
                detail::writeField<u32>(detail::globalPtr(val_179), 0x8, 0x0u);
                if (!((static_cast<s32>(val_203) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_203), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_203), 0x4, 0x10263910u);
                } else {
                    u32 res_227 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_227) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_227), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_227), 0x4, 0x10263910u);
                    }
                }
                u32 val_228 = (val_179 + 0x14u);
                if (!((static_cast<s32>(val_228) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_228), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_228), 0x4, 0x10263910u);
                } else {
                    u32 res_252 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_252) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_252), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_252), 0x4, 0x10263910u);
                    }
                }
                u32 val_253 = (val_179 + 0x1cu);
                if (!((static_cast<s32>(val_253) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_253), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_253), 0x4, 0x10263910u);
                } else {
                    u32 res_276 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_276) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_276), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_276), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_179), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_179), 0x24, 0x0u);
            } else {
                u32 res_277 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_277) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x4, 0x0u);
                    u32 val_278 = (res_277 + 0xcu);
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x8, 0x0u);
                    if (!((static_cast<s32>(val_278) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_278), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(val_278), 0x4, 0x10263910u);
                    } else {
                        u32 res_302 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_302) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_302), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_302), 0x4, 0x10263910u);
                        }
                    }
                    u32 val_303 = (res_277 + 0x14u);
                    if (!((static_cast<s32>(val_303) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_303), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(val_303), 0x4, 0x10263910u);
                    } else {
                        u32 res_327 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_327) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_327), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_327), 0x4, 0x10263910u);
                        }
                    }
                    u32 val_328 = (res_277 + 0x1cu);
                    if (!((static_cast<s32>(val_328) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_328), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(val_328), 0x4, 0x10263910u);
                    } else {
                        u32 res_351 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_351) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_351), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_351), 0x4, 0x10263910u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x24, 0x0u);
                }
            }
            u32 val_352 = detail::readField<u32>(detail::globalPtr(res_177), 0x0);
            u32 val_353 = (res_177 + 0x54u);
            detail::writeField<u32>(detail::globalPtr(res_177), 0x50, 0x0u);
            botw::abi::call<void>(0x02b13314u, val_353, val_352);
            detail::writeField<u8>(detail::globalPtr(res_177), 0xec, static_cast<u8>(0x0u));
        }
        mval_1 = res_177;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02112b60, &action_BeamosStaticBeam_BeamosStaticBeam__02112b60);

ksys::act::ai::ActionBase* action_BirdEscape_BirdEscape__02119550(ksys::act::ai::ActionBase* self,
                                                                  u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x10020000u + 0x64acu);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x30, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x24, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x2c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x28, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
        } else {
            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x34u);
            if (!((static_cast<s32>(res_28) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_28), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0xc, 0x0u);
            }
        }
        botw::abi::call<void>(0x02b614e0u, detail::addOffset(self, 0x44));
        u32 val_30 = (detail::guestAddrOf(self) + 0x4cu);
        if (!(!((static_cast<s32>(val_30) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        u32 val_35 = (detail::guestAddrOf(self) + 0x58u);
        if (!(!((static_cast<s32>(val_35) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        u32 val_40 = (detail::guestAddrOf(self) + 0x64u);
        if (!(!((static_cast<s32>(val_40) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        u32 val_45 = (detail::guestAddrOf(self) + 0x70u);
        if (!(!((static_cast<s32>(val_45) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        detail::writeField<f32>(self, 0x80, 0.0f);
        detail::writeField<f32>(self, 0x7c, 0.0f);
        detail::writeField<f32>(self, 0x84, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x88),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(self, 0x94));
        u32 val_51 = (detail::guestAddrOf(self) + 0xa0u);
        if (!((static_cast<s32>(val_51) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_51), 0x4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_51), 0x0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_51), 0x8, 0.0f);
        } else {
            u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_75) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_75), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_75), 0x8, 0.0f);
            }
        }
        u32 val_76 = (detail::guestAddrOf(self) + 0xacu);
        if (!((static_cast<s32>(val_76) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_76), 0x4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_76), 0x0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_76), 0x8, 0.0f);
        } else {
            u32 res_77 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_77) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_77), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_77), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_77), 0x8, 0.0f);
            }
        }
        detail::writeField<f32>(self, 0xbc, 0.0f);
        detail::writeField<f32>(self, 0xb8, 1.0f);
        detail::writeField<u8>(self, 0xc0, static_cast<u8>(0x0u));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_78 = botw::abi::call<u32>(0x0308e578u, 0xc4u);
        if (!((static_cast<s32>(res_78) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_78, param_u1);
            u32 val_80 = (res_78 + 0x10u);
            u32 val_81 = (0x10020000u + 0x64acu);
            detail::writeField<u32>(detail::globalPtr(res_78), 0xc, val_81);
            if (!((static_cast<s32>(val_80) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_80), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x30, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x24, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_80), 0xc, 0x0u);
            } else {
                u32 res_105 = botw::abi::call<u32>(0x0308e578u, 0x34u);
                if (!((static_cast<s32>(res_105) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x30, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x24, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x2c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_105), 0xc, 0x0u);
                }
            }
            u32 val_106 = (res_78 + 0x44u);
            botw::abi::call<void>(0x02b614e0u, val_106);
            u32 val_108 = (res_78 + 0x4cu);
            if (!(!((static_cast<s32>(val_108) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            u32 val_113 = (res_78 + 0x58u);
            if (!(!((static_cast<s32>(val_113) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            u32 val_118 = (res_78 + 0x64u);
            if (!(!((static_cast<s32>(val_118) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            u32 val_123 = (res_78 + 0x70u);
            if (!(!((static_cast<s32>(val_123) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            detail::writeField<f32>(detail::globalPtr(res_78), 0x80, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_78), 0x7c, 0.0f);
            u32 val_128 = (res_78 + 0x88u);
            detail::writeField<f32>(detail::globalPtr(res_78), 0x84, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_128, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_129 = (res_78 + 0x94u);
            botw::abi::call<void>(0x03793f2cu, val_129);
            u32 val_131 = (res_78 + 0xa0u);
            if (!((static_cast<s32>(val_131) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_131), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_131), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_131), 0x8, 0.0f);
            } else {
                u32 res_155 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_155) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_155), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_155), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_155), 0x8, 0.0f);
                }
            }
            u32 val_156 = (res_78 + 0xacu);
            if (!((static_cast<s32>(val_156) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_156), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_156), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_156), 0x8, 0.0f);
            } else {
                u32 res_157 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_157) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_157), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_157), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_157), 0x8, 0.0f);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_78), 0xbc, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_78), 0xb8, 1.0f);
            detail::writeField<u8>(detail::globalPtr(res_78), 0xc0, static_cast<u8>(0x0u));
        }
        mval_1 = res_78;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02119550, &action_BirdEscape_BirdEscape__02119550);

ksys::act::ai::ActionBase* action_Carried_Carried__021328a0(ksys::act::ai::ActionBase* self,
                                                            u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x10030000u + 0xffff9498u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            u32 val_28 = (val_3 + 0x1cu);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            if (!((static_cast<s32>(val_28) == 0))) {
                u32 val_52 = (0x10260000u + 0x3a00u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x0, val_52);
            } else {
                u32 res_53 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_53) == 0))) {
                    u32 val_54 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(res_53), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_53), 0x0, val_54);
                }
            }
        } else {
            u32 res_55 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!((static_cast<s32>(res_55) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_55), 0xc, 0x0u);
                u32 val_56 = (res_55 + 0x1cu);
                detail::writeField<u32>(detail::globalPtr(res_55), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_55), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_55), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_55), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_55), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_55), 0x8, 0x0u);
                if (!((static_cast<s32>(val_56) == 0))) {
                    u32 val_80 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(val_56), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_56), 0x0, val_80);
                } else {
                    u32 res_81 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_81) == 0))) {
                        u32 val_82 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_81), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_81), 0x0, val_82);
                    }
                }
            }
        }
        detail::writeField<u32>(self, 0x34, 0x0u);
        botw::abi::call<void>(0x0312534cu, detail::addOffset(self, 0x38));
        u32 val_83 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b1af68u, detail::addOffset(self, 0xa8), val_83);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_84 = botw::abi::call<u32>(0x0308e578u, 0xf4u);
        if (!((static_cast<s32>(res_84) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_84, param_u1);
            u32 val_86 = (res_84 + 0x10u);
            u32 val_87 = (0x10030000u + 0xffff9498u);
            detail::writeField<u32>(detail::globalPtr(res_84), 0xc, val_87);
            if (!((static_cast<s32>(val_86) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_86), 0xc, 0x0u);
                u32 val_111 = (val_86 + 0x1cu);
                detail::writeField<u32>(detail::globalPtr(val_86), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_86), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_86), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_86), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_86), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_86), 0x8, 0x0u);
                if (!((static_cast<s32>(val_111) == 0))) {
                    u32 val_135 = (0x10260000u + 0x3a00u);
                    detail::writeField<u32>(detail::globalPtr(val_111), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(val_111), 0x0, val_135);
                } else {
                    u32 res_136 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_136) == 0))) {
                        u32 val_137 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(res_136), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_136), 0x0, val_137);
                    }
                }
            } else {
                u32 res_138 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!((static_cast<s32>(res_138) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_138), 0xc, 0x0u);
                    u32 val_139 = (res_138 + 0x1cu);
                    detail::writeField<u32>(detail::globalPtr(res_138), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_138), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_138), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_138), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_138), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_138), 0x8, 0x0u);
                    if (!((static_cast<s32>(val_139) == 0))) {
                        u32 val_163 = (0x10260000u + 0x3a00u);
                        detail::writeField<u32>(detail::globalPtr(val_139), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(val_139), 0x0, val_163);
                    } else {
                        u32 res_164 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_164) == 0))) {
                            u32 val_165 = (0x10260000u + 0x3a00u);
                            detail::writeField<u32>(detail::globalPtr(res_164), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_164), 0x0, val_165);
                        }
                    }
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_84), 0x34, 0x0u);
            u32 val_166 = (res_84 + 0x38u);
            botw::abi::call<void>(0x0312534cu, val_166);
            u32 val_167 = detail::readField<u32>(detail::globalPtr(res_84), 0x0);
            u32 val_168 = (res_84 + 0xa8u);
            botw::abi::call<void>(0x02b1af68u, val_168, val_167);
        }
        mval_1 = res_84;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x021328a0, &action_Carried_Carried__021328a0);

void action_Carried_updateForPreDelete__02133d0c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02b1b9f0u, detail::addOffset(self, 0xa8));
    return;
}
BOTW_EXPORT(0x02133d0c, &action_Carried_updateForPreDelete__02133d0c);

void action_CarriedNoHit_updateForPreDelete__02133fe0(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x02b1b9f0u, detail::addOffset(self, 0xa8));
    return;
}
BOTW_EXPORT(0x02133fe0, &action_CarriedNoHit_updateForPreDelete__02133fe0);

void action_CreateAndReplaceAssassin_onPreDelete__0214b4b0(ksys::act::ai::ActionBase* self) {
    u8 flag_1 = detail::readField<u8>(self, 0x18);
    if (!((static_cast<s32>(static_cast<u32>(flag_1)) == 0))) {
        return;
    }
    u32 val_2 = detail::readField<u32>(self, 0x14);
    if (static_cast<s32>(val_2) == 0) {
        return;
    }
    botw::abi::call<void>(0x0378a374u, val_2, 0x0u);
    return;
}
BOTW_EXPORT(0x0214b4b0, &action_CreateAndReplaceAssassin_onPreDelete__0214b4b0);

void action_CreateEpona_CreateEpona__0214bf68(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x140);
        detail::writeField<u32>(self, 0xc, 0x1002df0cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x140));
        } else {
            u8 flag_25 = detail::readField<u8>(self, 0x144);
            if (!((static_cast<s32>(static_cast<u32>(flag_25)) == 0))) {
                botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x140));
            }
        }
        u32 val_27 = detail::readField<u32>(self, 0x148);
        if (!((static_cast<s32>(val_27) == 0))) {
            u32 gval_51 = detail::readGlobal<u32>(0x1046fe50u);
            botw::abi::call<void>(0x03479bc8u, gval_51, val_27);
        }
        botw::abi::call<void>(0x0378c734u, detail::addOffset(self, 0x140));
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_54 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_54) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x0214bf68, &action_CreateEpona_CreateEpona__0214bf68);

void action_CreateGanonChemicalPillar_CreateGanonChemicalPillar__0214cf78(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x30);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u32>(self, 0xc, 0x1002e0d8u);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        if (static_cast<s32>(val_1) == -1) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x2c));
        } else {
            u32 val_26 = detail::readField<u32>(self, 0x2c);
            u32 res_27 = botw::abi::call<u32>(0x0378d87cu, val_26);
            u32 val_29 = detail::readField<u32>(self, 0x2c);
            u32 val_30 = detail::readField<u32>(self, 0x30);
            u32 res_31 = botw::abi::call<u32>(0x0378d8dcu, val_29, val_30,
                                              static_cast<u32>(detail::readField<u8>(self, 0x34)));
            if (!((static_cast<s32>(res_31) == 0))) {
                u32 gval_32 = detail::readGlobal<u32>(0x10485cd8u);
                u32 val_33 = (0x10480000u + 0x5cd8u);
                if (!(!((static_cast<s32>(gval_32) == 0)))) {
                    detail::writeField<u32>(detail::globalPtr(val_33), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10485cdcu, 0x1002e02cu);
                }
                u32 val_34 = detail::readField<u32>(detail::globalPtr(res_31), 0xe8);
                (void)detail::readField<u32>(detail::globalPtr(val_34), 0xc);
                u32 res_36 = detail::vcallWithThis<u32>(detail::globalPtr(res_31), 0xe8, 0xc,
                                                        res_31, 0x10485cdcu);
                u32 mval_37 = res_31;
                if (!(!((static_cast<s32>(res_36) == 0)))) {
                    mval_37 = 0x0u;
                }
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                      mval_37);
            }
            if (static_cast<s32>(res_27) == 0) {
                botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x2c));
            } else {
                botw::abi::call<void>(0x030bb69cu, res_27);
                botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x2c));
            }
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_64 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_64) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x0214cf78, &action_CreateGanonChemicalPillar_CreateGanonChemicalPillar__0214cf78);

ksys::act::ai::ActionBase*
action_DownSwingAttack_DownSwingAttack__0216649c(ksys::act::ai::ActionBase* self, u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x02aa9b78u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, 0x1003393cu);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x2c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x28, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x18, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x24, 0x0u);
        } else {
            u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x30u);
            if (!((static_cast<s32>(res_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_27), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x24, 0x0u);
            }
        }
        u32 val_28 = (detail::guestAddrOf(self) + 0x40u);
        if (!((static_cast<s32>(val_28) == 0))) {
            if (!((static_cast<s32>(val_28) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_28), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x10, 0x10033760u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x0, 0x0u);
            } else {
                u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!((static_cast<s32>(res_75) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_75), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x10, 0x10033760u);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_75), 0x0, 0x0u);
                }
            }
            detail::writeField<u8>(detail::globalPtr(val_28), 0x14, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(val_28), 0x10, 0x101b21bcu);
        } else {
            u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_76) == 0))) {
                if (!((static_cast<s32>(res_76) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_76), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x10, 0x10033760u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x0, 0x0u);
                } else {
                    u32 res_100 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_100) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_100), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_100), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_100), 0x10, 0x10033760u);
                        detail::writeField<u32>(detail::globalPtr(res_100), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_100), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(res_76), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(res_76), 0x10, 0x101b21bcu);
            }
        }
        u32 val_101 = (detail::guestAddrOf(self) + 0x58u);
        if (!(!((static_cast<s32>(val_101) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x7c),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x88),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        u32 val_125 = (detail::guestAddrOf(self) + 0x94u);
        if (!((static_cast<s32>(val_125) == 0))) {
            detail::writeField<f32>(detail::globalPtr(val_125), 0x4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_125), 0x0, 0.0f);
            detail::writeField<f32>(detail::globalPtr(val_125), 0x8, -1.0f);
        } else {
            u32 res_149 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_149) == 0))) {
                detail::writeField<f32>(detail::globalPtr(res_149), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_149), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_149), 0x8, -1.0f);
            }
        }
        detail::writeField<u8>(self, 0xa1, static_cast<u8>(0x0u));
        u32 val_150 = (detail::guestAddrOf(self) + 0xa4u);
        detail::writeField<u8>(self, 0xa2, static_cast<u8>(0x0u));
        detail::writeField<u8>(self, 0xa0, static_cast<u8>(0x0u));
        if (!((static_cast<s32>(val_150) == 0))) {
            if (!((static_cast<s32>(val_150) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_150), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_150), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_150), 0x8, 0.0f);
            } else {
                u32 res_151 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_151) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_151), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_151), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_151), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_152 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_152) == 0))) {
                if (!((static_cast<s32>(res_152) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_152), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_152), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_152), 0x8, 0.0f);
                } else {
                    u32 res_153 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_153) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_153), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_153), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_153), 0x8, 0.0f);
                    }
                }
            }
        }
        detail::writeField<u32>(self, 0xb0, 0xffffffffu);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_154 = botw::abi::call<u32>(0x0308e578u, 0xb4u);
        if (!((static_cast<s32>(res_154) == 0))) {
            botw::abi::call<void>(0x02aa9b78u, res_154, param_u1);
            u32 val_156 = (res_154 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_154), 0xc, 0x1003393cu);
            if (!((static_cast<s32>(val_156) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_156), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x2c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x28, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_156), 0x24, 0x0u);
            } else {
                u32 res_180 = botw::abi::call<u32>(0x0308e578u, 0x30u);
                if (!((static_cast<s32>(res_180) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x2c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x28, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_180), 0x24, 0x0u);
                }
            }
            u32 val_181 = (res_154 + 0x40u);
            if (!((static_cast<s32>(val_181) == 0))) {
                if (!((static_cast<s32>(val_181) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_181), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_181), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_181), 0x10, 0x10033760u);
                    detail::writeField<u32>(detail::globalPtr(val_181), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(val_181), 0x0, 0x0u);
                } else {
                    u32 res_228 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                    if (!((static_cast<s32>(res_228) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_228), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_228), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_228), 0x10, 0x10033760u);
                        detail::writeField<u32>(detail::globalPtr(res_228), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_228), 0x0, 0x0u);
                    }
                }
                detail::writeField<u8>(detail::globalPtr(val_181), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u32>(detail::globalPtr(val_181), 0x10, 0x101b21bcu);
            } else {
                u32 res_229 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_229) == 0))) {
                    if (!((static_cast<s32>(res_229) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_229), 0xc, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_229), 0x4, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_229), 0x10, 0x10033760u);
                        detail::writeField<u32>(detail::globalPtr(res_229), 0x8, 0x0u);
                        detail::writeField<u32>(detail::globalPtr(res_229), 0x0, 0x0u);
                    } else {
                        u32 res_253 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                        if (!((static_cast<s32>(res_253) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_253), 0xc, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_253), 0x4, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_253), 0x10, 0x10033760u);
                            detail::writeField<u32>(detail::globalPtr(res_253), 0x8, 0x0u);
                            detail::writeField<u32>(detail::globalPtr(res_253), 0x0, 0x0u);
                        }
                    }
                    detail::writeField<u8>(detail::globalPtr(res_229), 0x14, static_cast<u8>(0x0u));
                    detail::writeField<u32>(detail::globalPtr(res_229), 0x10, 0x101b21bcu);
                }
            }
            u32 val_254 = (res_154 + 0x58u);
            if (!(!((static_cast<s32>(val_254) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            u32 val_277 = (res_154 + 0x7cu);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_277, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_278 = (res_154 + 0x88u);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_278, detail::addOffset(stack_buf.ptr(), 0xc));
            u32 val_280 = (res_154 + 0x94u);
            if (!((static_cast<s32>(val_280) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_280), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_280), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_280), 0x8, -1.0f);
            } else {
                u32 res_304 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_304) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_304), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_304), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_304), 0x8, -1.0f);
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_154), 0xa1, static_cast<u8>(0x0u));
            u32 val_305 = (res_154 + 0xa4u);
            detail::writeField<u8>(detail::globalPtr(res_154), 0xa2, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::globalPtr(res_154), 0xa0, static_cast<u8>(0x0u));
            if (!((static_cast<s32>(val_305) == 0))) {
                if (!((static_cast<s32>(val_305) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_305), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_305), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_305), 0x8, 0.0f);
                } else {
                    u32 res_306 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_306) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_306), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_306), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_306), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_307 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_307) == 0))) {
                    if (!((static_cast<s32>(res_307) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_307), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_307), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_307), 0x8, 0.0f);
                    } else {
                        u32 res_308 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_308) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_308), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_308), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_308), 0x8, 0.0f);
                        }
                    }
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_154), 0xb0, 0xffffffffu);
        }
        mval_1 = res_154;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0216649c, &action_DownSwingAttack_DownSwingAttack__0216649c);

void action_DownSwingAttack_DownSwingAttack__02168130(ksys::act::ai::ActionBase* self,
                                                      u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x40u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x48);
            u32 val_3 = (0x10030000u + 0x3760u);
            detail::writeField<u32>(self, 0x50, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x40));
            }
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x02168130, &action_DownSwingAttack_DownSwingAttack__02168130);

void action_DungeonMove_DungeonMove__02172674(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x5c);
        detail::writeField<u32>(self, 0xc, 0x100358f8u);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, val_1, param_u1);
            detail::writeField<u32>(self, 0x5c, 0x0u);
        }
        f32 fres_3 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_3);
        }
    }
    return;
}
BOTW_EXPORT(0x02172674, &action_DungeonMove_DungeonMove__02172674);

void action_DungeonRotateGyro_DungeonRotateGyro__02178134(ksys::act::ai::ActionBase* self,
                                                          u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0xdc);
        detail::writeField<u32>(self, 0xc, 0x100366b0u);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, val_1, param_u1);
            detail::writeField<u32>(self, 0xdc, 0x0u);
        }
        f32 fres_3 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_3);
        }
    }
    return;
}
BOTW_EXPORT(0x02178134, &action_DungeonRotateGyro_DungeonRotateGyro__02178134);

void action_DungeonRotateSymmetry_DungeonRotateSymmetry__0217a818(ksys::act::ai::ActionBase* self,
                                                                  u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x54);
        detail::writeField<u32>(self, 0xc, 0x10036bf0u);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, val_1, param_u1);
            detail::writeField<u32>(self, 0x54, 0x0u);
        }
        f32 fres_3 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_3);
        }
    }
    return;
}
BOTW_EXPORT(0x0217a818, &action_DungeonRotateSymmetry_DungeonRotateSymmetry__0217a818);

u32 action_BlownOff_isChangeable__02180aac(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x8c);
    u32 val_2 = (val_1 ^ 0x1u);
    u32 val_3 = detail::countLeadingZeros(val_2);
    u32 val_4 = (val_3 >> 5u);
    return val_4;
}
BOTW_EXPORT(0x02180aac, &action_BlownOff_isChangeable__02180aac);

void action_EmitElectricWaterBall_EmitElectricWaterBall__02182648(ksys::act::ai::ActionBase* self,
                                                                  u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        detail::writeField<u32>(self, 0xc, 0x10038734u);
        u32 res_1 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x18));
        if (!((static_cast<s32>(res_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
            if (static_cast<s32>(val_2) == -1) {
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                u32 val_26 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                if (!((static_cast<s32>(val_26) == 0))) {
                    u32 res_30 =
                        botw::abi::call<u32>(0x030e0f04u, detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!((static_cast<s32>(res_30) == 0))) {
                        botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8),
                                              0x0u);
                    }
                }
            } else {
                u32 val_32 = detail::readField<u32>(self, 0x18);
                u32 res_33 = botw::abi::call<u32>(0x0378d87cu, val_32);
                u32 val_35 = detail::readField<u32>(self, 0x18);
                u32 val_36 = detail::readField<u32>(self, 0x1c);
                u32 res_37 =
                    botw::abi::call<u32>(0x0378d8dcu, val_35, val_36,
                                         static_cast<u32>(detail::readField<u8>(self, 0x20)));
                if (!((static_cast<s32>(res_37) == 0))) {
                    u32 gval_38 = detail::readGlobal<u32>(0x10485cd8u);
                    u32 val_39 = (0x10480000u + 0x5cd8u);
                    if (!(!((static_cast<s32>(gval_38) == 0)))) {
                        u32 val_40 = (0x10040000u + 0xffff8690u);
                        detail::writeField<u32>(detail::globalPtr(val_39), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10485cdcu, val_40);
                    }
                    u32 val_41 = detail::readField<u32>(detail::globalPtr(res_37), 0xe8);
                    u32 val_42 = detail::readField<u32>(detail::globalPtr(val_41), 0xc);
                    u32 res_43 = detail::vcallWithThis<u32>(detail::globalPtr(res_37), 0xe8, 0xc,
                                                            res_37, 0x10485cdcu, val_42);
                    u32 mval_44 = res_37;
                    if (!(!((static_cast<s32>(res_43) == 0)))) {
                        mval_44 = 0x0u;
                    }
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          mval_44);
                }
                if (static_cast<s32>(res_33) == 0) {
                    u32 val_68 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    if (!((static_cast<s32>(val_68) == 0))) {
                        u32 res_70 = botw::abi::call<u32>(0x030e0f04u,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        if (!((static_cast<s32>(res_70) == 0))) {
                            botw::abi::call<void>(0x030e0984u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                        }
                    }
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_33);
                    u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                    if (!((static_cast<s32>(val_73) == 0))) {
                        u32 res_77 = botw::abi::call<u32>(0x030e0f04u,
                                                          detail::addOffset(stack_buf.ptr(), 0x8));
                        if (!((static_cast<s32>(res_77) == 0))) {
                            botw::abi::call<void>(0x030e0984u,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                        }
                    }
                }
            }
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        }
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x18));
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_81 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_81) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x02182648, &action_EmitElectricWaterBall_EmitElectricWaterBall__02182648);

void action_EnemyAreaInOutSendMessage_EnemyAreaInOutSendMessage__021832cc(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x40);
        detail::writeField<u32>(self, 0xc, 0x10038a0cu);
        detail::writeField<u32>(self, 0x18, 0x10038b44u);
        if (!((static_cast<s32>(val_1) == 0))) {
            (void)detail::readField<u32>(self, 0x3c);
            u32 gval_5 = detail::readGlobal<u32>(0x1046c8b0u);
            u32 res_6 = botw::abi::call<u32>(0x030a9eb8u, gval_5, val_1);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(res_6), 0xc);
            (void)detail::readField<u32>(detail::globalPtr(val_7), 0x3c);
            u32 val_9 = detail::readField<u32>(self, 0x40);
            detail::vcallWithThis<void>(detail::globalPtr(res_6), 0xc, 0x3c, res_6, val_9);
            detail::writeField<u32>(self, 0x3c, 0x0u);
            detail::writeField<u32>(self, 0x40, 0x0u);
        }
        botw::abi::call<void>(0x020de238u, self, 0x0u);
        u32 val_12 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_12) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021832cc, &action_EnemyAreaInOutSendMessage_EnemyAreaInOutSendMessage__021832cc);

void action_EnemyRushAttack_EnemyRushAttack__0218bc38(ksys::act::ai::ActionBase* self,
                                                      u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x44u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x4c);
            u32 val_3 = (0x10040000u + 0xffff9ef4u);
            detail::writeField<u32>(self, 0x54, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x44));
            }
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x0218bc38, &action_EnemyRushAttack_EnemyRushAttack__0218bc38);

void action_EquipHornUseBase_onPreDelete__02195960(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0339a0c4u, val_1);
    return;
}
BOTW_EXPORT(0x02195960, &action_EquipHornUseBase_onPreDelete__02195960);

void action_EventDisableContactIdle_EventDisableContactIdle__021a13e4(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x14);
        detail::writeField<u32>(self, 0xc, 0x1003d41cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x034ced48u, val_1);
            detail::writeField<u32>(self, 0x14, 0x0u);
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021a13e4, &action_EventDisableContactIdle_EventDisableContactIdle__021a13e4);

ksys::act::ai::ActionBase*
action_EventSendCatchWeaponMsgToPlayer_EventSendCatchWeaponMsgToPlayer__021b92f0(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 val_3 = (0x10040000u + 0x191cu);
        detail::writeField<u32>(self, 0xc, val_3);
        botw::abi::call<void>(0x02b38fa4u, detail::addOffset(self, 0x10), val_2);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x30u);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_4, param_u1);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u32 val_6 = (0x10040000u + 0x191cu);
            u32 val_7 = (res_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, val_6);
            botw::abi::call<void>(0x02b38fa4u, val_7, val_5);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x021b92f0,

            &action_EventSendCatchWeaponMsgToPlayer_EventSendCatchWeaponMsgToPlayer__021b92f0);

void action_Explode_Explode__021cca40(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x30);
        detail::writeField<u32>(self, 0xc, 0x1004554cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x54);
            botw::abi::call<void>(val_4, val_1, 0x3u);
            detail::writeField<u32>(self, 0x30, 0x0u);
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_7 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_7) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021cca40, &action_Explode_Explode__021cca40);

void action_FallAttack_FallAttack__021cf834(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x30u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(self, 0x38);
            u32 val_4 = (0x10040000u + 0x5df8u);
            detail::writeField<u32>(self, 0x40, val_4);
            if (!((static_cast<s32>(val_3) == 0))) {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x1c);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x64);
                botw::abi::call<void>(val_7, val_3, detail::addOffset(self, 0x30));
            }
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_10 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_10) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021cf834, &action_FallAttack_FallAttack__021cf834);

void action_FixedMagneStick_FixedMagneStick__021d2430(ksys::act::ai::ActionBase* self,
                                                      u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x1c);
        detail::writeField<u32>(self, 0xc, 0x100468d4u);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x03458948u, val_1);
            detail::writeField<u32>(self, 0x1c, 0x0u);
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021d2430, &action_FixedMagneStick_FixedMagneStick__021d2430);

void action_Flint_Flint__021d3b94(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(self) + 0x1cu);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_3 = detail::readField<u32>(self, 0x24);
            u32 val_4 = (0x10040000u + 0x6b7cu);
            detail::writeField<u32>(self, 0x2c, val_4);
            if (!((static_cast<s32>(val_3) == 0))) {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x1c);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x64);
                botw::abi::call<void>(val_7, val_3, detail::addOffset(self, 0x1c));
            }
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_10 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_10) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021d3b94, &action_Flint_Flint__021d3b94);

void action_FollowAttack_FollowAttack__021db9a4(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (detail::guestAddrOf(detail::addOffset(self, 0x4c)) + 0x30u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 val_2 = detail::readField<u32>(self, 0x84);
            u32 val_3 = (0x10050000u + 0xffff8db0u);
            detail::writeField<u32>(self, 0x8c, val_3);
            if (!((static_cast<s32>(val_2) == 0))) {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x1c);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x64);
                botw::abi::call<void>(val_5, val_2, detail::addOffset(self, 0x7c));
            }
        }
        botw::abi::call<void>(0x020eba44u, self, 0x0u);
        u32 val_8 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_8) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021db9a4, &action_FollowAttack_FollowAttack__021db9a4);

void action_ForkAlwaysForceGetUp_ForkAlwaysForceGetUp__021e4268(ksys::act::ai::ActionBase* self,
                                                                u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x54);
        detail::writeField<u32>(self, 0xc, 0x1004b4b0u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 gval_3 = detail::readGlobal<u32>(0x10487b54u);
            u32 val_4 = (0x10480000u + 0x7b54u);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
            if (!(!((static_cast<s32>(gval_3) == 0)))) {
                u32 val_6 = (0x10050000u + 0xffffb430u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10488774u, val_6);
            }
            f32 mfv_7 = 0.0f;
            f32 mfv_8 = 0.0f;
            f32 mfv_9 = 0.0f;
            f32 mfv_10 = 0.0f;
            f32 mfv_11 = 0.0f;
            f32 mfv_12 = 0.0f;
            f32 mfv_13 = 0.0f;
            f32 mfv_14 = 0.0f;
            u32 mval_15 = 0u;
            u32 mval_16 = 0u;
            u32 mval_17 = 0u;
            u32 mval_19 = 0u;
            u32 mval_21 = 0u;
            if (static_cast<s32>(val_5) == 0) {
                mval_16 = 0x1004b4b0u;
                mval_17 = gval_3;
                mval_19 = val_4;
                mval_21 = 0x0u;
            } else {
                u32 val_30 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
                (void)detail::readField<u32>(detail::globalPtr(val_30), 0xc);
                u32 res_32 = detail::vcallWithThis<u32>(detail::globalPtr(val_5), 0x0, 0xc, val_5,
                                                        0x10488774u);
                u32 mval_33 = val_5;
                if (!(!((static_cast<s32>(res_32) == 0)))) {
                    mval_33 = 0x0u;
                }
                mval_21 = mval_33;
            }
            if (!((static_cast<s32>(mval_21) == 0))) {
                u32 val_56 = detail::readField<u32>(detail::globalPtr(mval_21), 0x80);
                if (!(!((static_cast<s32>(val_56) > 0)))) {
                    u32 val_79 = (val_56 + 0xffffffffu);
                    detail::writeField<u32>(detail::globalPtr(mval_21), 0x80, val_79);
                    if (!((static_cast<s32>(val_79) > 0))) {
                        u32 val_102 = detail::readField<u32>(self, 0x54);
                        detail::writeField<u32>(detail::globalPtr(val_102), 0x0, 0x0u);
                        u32 val_103 = detail::readField<u32>(detail::globalPtr(mval_21), 0x0);
                        (void)detail::readField<u32>(detail::globalPtr(val_103), 0x1c);
                        detail::vcallWithThis<void>(detail::globalPtr(mval_21), 0x0, 0x1c, mval_21,
                                                    0x3u, mval_15, mval_16, mval_17, val_102,
                                                    mval_19, val_103, mfv_7, mfv_8, mfv_9, mfv_10,
                                                    mfv_11, mfv_12, mfv_13, mfv_14);
                    }
                }
            }
            detail::writeField<u32>(self, 0x54, 0x0u);
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_107 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_107) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021e4268, &action_ForkAlwaysForceGetUp_ForkAlwaysForceGetUp__021e4268);

ksys::act::ai::ActionBase*
action_ForkASTrgStepMove_ForkASTrgStepMove__021f31f8(ksys::act::ai::ActionBase* self,
                                                     u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (0x10050000u + 0xffffea60u);
        u32 val_4 = (detail::guestAddrOf(self) + 0x10u);
        detail::writeField<u32>(self, 0xc, val_3);
        if (!((static_cast<s32>(val_4) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_4), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x10, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x8, 0x0u);
        } else {
            u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x8, 0x0u);
            }
        }
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03793f74u, detail::addOffset(self, 0x28),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_29 = (detail::guestAddrOf(self) + 0x38u);
        detail::writeField<f32>(self, 0x34, 0.0f);
        if (!(!((static_cast<s32>(val_29) == 0)))) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        u32 val_33 = (detail::guestAddrOf(self) + 0x5cu);
        if (!((static_cast<s32>(val_33) == 0))) {
            if (!((static_cast<s32>(val_33) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_33), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_33), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_33), 0x8, 0.0f);
            } else {
                u32 res_34 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_34) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_34), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_34), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_34), 0x8, 0.0f);
                }
            }
        } else {
            u32 res_35 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_35) == 0))) {
                if (!((static_cast<s32>(res_35) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_35), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_35), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_35), 0x8, 0.0f);
                } else {
                    u32 res_36 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_36) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_36), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_36), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_36), 0x8, 0.0f);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_37 = botw::abi::call<u32>(0x0308e578u, 0x68u);
        if (!((static_cast<s32>(res_37) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_37, param_u1);
            u32 val_39 = (0x10050000u + 0xffffea60u);
            u32 val_40 = (res_37 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_37), 0xc, val_39);
            if (!((static_cast<s32>(val_40) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_40), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_40), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_40), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_40), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_40), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_40), 0x8, 0x0u);
            } else {
                u32 res_63 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_63) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_63), 0x8, 0x0u);
                }
            }
            u32 val_64 = (res_37 + 0x28u);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03793f74u, val_64, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_66 = (res_37 + 0x38u);
            detail::writeField<f32>(detail::globalPtr(res_37), 0x34, 0.0f);
            if (!(!((static_cast<s32>(val_66) == 0)))) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            u32 val_70 = (res_37 + 0x5cu);
            if (!((static_cast<s32>(val_70) == 0))) {
                if (!((static_cast<s32>(val_70) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_70), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_70), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_70), 0x8, 0.0f);
                } else {
                    u32 res_71 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_71) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_71), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_71), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_71), 0x8, 0.0f);
                    }
                }
            } else {
                u32 res_72 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_72) == 0))) {
                    if (!((static_cast<s32>(res_72) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_72), 0x4, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_72), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_72), 0x8, 0.0f);
                    } else {
                        u32 res_73 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_73) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_73), 0x4, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_73), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_73), 0x8, 0.0f);
                        }
                    }
                }
            }
        }
        mval_1 = res_37;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x021f31f8, &action_ForkASTrgStepMove_ForkASTrgStepMove__021f31f8);

void action_ForkASTrgTurnGround_ForkASTrgTurnGround__021f4198(ksys::act::ai::ActionBase* self,
                                                              u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x2c);
        detail::writeField<u32>(self, 0xc, 0x1004ec94u);
        if (!((static_cast<s32>(val_1) == 0))) {
            u32 gval_3 = detail::readGlobal<u32>(0x10487b54u);
            u32 val_4 = (0x10480000u + 0x7b54u);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
            if (!(!((static_cast<s32>(gval_3) == 0)))) {
                u32 val_6 = (0x10050000u + 0xffffebe8u);
                detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10488774u, val_6);
            }
            f32 mfv_7 = 0.0f;
            f32 mfv_8 = 0.0f;
            f32 mfv_9 = 0.0f;
            f32 mfv_10 = 0.0f;
            f32 mfv_11 = 0.0f;
            f32 mfv_12 = 0.0f;
            f32 mfv_13 = 0.0f;
            f32 mfv_14 = 0.0f;
            u32 mval_15 = 0u;
            u32 mval_16 = 0u;
            u32 mval_17 = 0u;
            u32 mval_19 = 0u;
            u32 mval_21 = 0u;
            if (static_cast<s32>(val_5) == 0) {
                mval_16 = 0x1004ec94u;
                mval_17 = gval_3;
                mval_19 = val_4;
                mval_21 = 0x0u;
            } else {
                u32 val_30 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
                (void)detail::readField<u32>(detail::globalPtr(val_30), 0xc);
                u32 res_32 = detail::vcallWithThis<u32>(detail::globalPtr(val_5), 0x0, 0xc, val_5,
                                                        0x10488774u);
                u32 mval_33 = val_5;
                if (!(!((static_cast<s32>(res_32) == 0)))) {
                    mval_33 = 0x0u;
                }
                mval_21 = mval_33;
            }
            if (!((static_cast<s32>(mval_21) == 0))) {
                u32 val_56 = detail::readField<u32>(detail::globalPtr(mval_21), 0x80);
                if (!(!((static_cast<s32>(val_56) > 0)))) {
                    u32 val_79 = (val_56 + 0xffffffffu);
                    detail::writeField<u32>(detail::globalPtr(mval_21), 0x80, val_79);
                    if (!((static_cast<s32>(val_79) > 0))) {
                        u32 val_102 = detail::readField<u32>(self, 0x2c);
                        detail::writeField<u32>(detail::globalPtr(val_102), 0x0, 0x0u);
                        u32 val_103 = detail::readField<u32>(detail::globalPtr(mval_21), 0x0);
                        (void)detail::readField<u32>(detail::globalPtr(val_103), 0x1c);
                        detail::vcallWithThis<void>(detail::globalPtr(mval_21), 0x0, 0x1c, mval_21,
                                                    0x3u, mval_15, mval_16, mval_17, val_102,
                                                    mval_19, val_103, mfv_7, mfv_8, mfv_9, mfv_10,
                                                    mfv_11, mfv_12, mfv_13, mfv_14);
                    }
                }
            }
            detail::writeField<u32>(self, 0x2c, 0x0u);
        }
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_107 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_107) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x021f4198, &action_ForkASTrgTurnGround_ForkASTrgTurnGround__021f4198);

void action_ForkCapsuleWindFollow_updateForPreDelete__021f8b0c(ksys::act::ai::ActionBase* self) {
    botw::abi::call<void>(0x0362bf54u, detail::addOffset(self, 0x20));
    return;
}
BOTW_EXPORT(0x021f8b0c, &action_ForkCapsuleWindFollow_updateForPreDelete__021f8b0c);

void action_ForkEmitShockWave_ForkEmitShockWave__022012c0(ksys::act::ai::ActionBase* self,
                                                          u32 param_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = (0x10050000u + 0x1c44u);
        detail::writeField<u32>(self, 0xc, val_1);
        u32 gval_2 = detail::readGlobal<u32>(0x104867bcu);
        u32 val_3 = (0x10480000u + 0x67bcu);
        u32 val_4 = detail::readField<u32>(self, 0x0);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x1u);
            detail::writeGuest<u32>(0x104867b8u, 0x10051ad0u);
        }
        if (!((static_cast<s32>(val_4) == 0))) {
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_4), 0xe8);
            u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0xc);
            u32 res_10 = botw::abi::call<u32>(val_9, val_4, 0x104867b8u, val_3);
            if (!((static_cast<s32>(res_10) == 0))) {
                if (!((static_cast<s32>(val_4) == 0))) {
                    u32 val_11 = (val_4 + 0xbf0u);
                    botw::abi::call<void>(0x03126cb0u, val_11, detail::addOffset(self, 0x40));
                }
            }
        }
        u32 res_13 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(self, 0x4c));
        if (!((static_cast<s32>(res_13) == 0))) {
            u32 val_14 = detail::readField<u32>(self, 0x50);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
            detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
            detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
            if (static_cast<s32>(val_14) == -1) {
                botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            } else {
                u32 val_40 = detail::readField<u32>(self, 0x4c);
                u32 res_41 = botw::abi::call<u32>(0x0378d87cu, val_40);
                u32 val_43 = detail::readField<u32>(self, 0x4c);
                u32 val_44 = detail::readField<u32>(self, 0x50);
                u32 res_45 =
                    botw::abi::call<u32>(0x0378d8dcu, val_43, val_44,
                                         static_cast<u32>(detail::readField<u8>(self, 0x54)));
                if (!((static_cast<s32>(res_45) == 0))) {
                    u32 gval_46 = detail::readGlobal<u32>(0x10485cd8u);
                    u32 val_47 = (0x10480000u + 0x5cd8u);
                    if (!(!((static_cast<s32>(gval_46) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_47), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10485cdcu, 0x10051a80u);
                    }
                    u32 val_48 = detail::readField<u32>(detail::globalPtr(res_45), 0xe8);
                    (void)detail::readField<u32>(detail::globalPtr(val_48), 0xc);
                    u32 res_50 = detail::vcallWithThis<u32>(detail::globalPtr(res_45), 0xe8, 0xc,
                                                            res_45, 0x10485cdcu);
                    u32 mval_51 = res_45;
                    if (!(!((static_cast<s32>(res_50) == 0)))) {
                        mval_51 = 0x0u;
                    }
                    botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          mval_51);
                }
                if (static_cast<s32>(res_41) == 0) {
                    botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                } else {
                    botw::abi::call<void>(0x030bb69cu, res_41);
                    botw::abi::call<void>(0x030e0984u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                }
            }
        }
        botw::abi::call<void>(0x0378da14u, detail::addOffset(self, 0x4c));
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_79 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_79) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}
BOTW_EXPORT(0x022012c0, &action_ForkEmitShockWave_ForkEmitShockWave__022012c0);

ksys::act::ai::ActionBase*
action_ForkGanonBeastBeamShoot_ForkGanonBeastBeamShoot__02208090(ksys::act::ai::ActionBase* self,
                                                                 u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x10u);
        u32 val_4 = (0x10050000u + 0x32c4u);
        detail::writeField<u32>(self, 0xc, val_4);
        if (!((static_cast<s32>(val_3) == 0))) {
            u32 val_27 = (val_3 + 0x4u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            if (!((static_cast<s32>(val_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_27), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(val_27), 0x4, 0x10263910u);
            } else {
                u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_51) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_51), 0x4, 0x10263910u);
                }
            }
            u32 val_52 = (val_3 + 0xcu);
            if (!((static_cast<s32>(val_52) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_52), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(val_52), 0x4, 0x10263910u);
            } else {
                u32 res_76 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_76) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_76), 0x4, 0x10263910u);
                }
            }
            u32 val_77 = (val_3 + 0x14u);
            if (!((static_cast<s32>(val_77) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_77), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(val_77), 0x4, 0x10263910u);
            } else {
                u32 res_100 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_100) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_100), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_100), 0x4, 0x10263910u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(val_3), 0x20, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x1c, 0x0u);
        } else {
            u32 res_101 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!((static_cast<s32>(res_101) == 0))) {
                u32 val_102 = (res_101 + 0x4u);
                detail::writeField<u32>(detail::globalPtr(res_101), 0x0, 0x0u);
                if (!((static_cast<s32>(val_102) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_102), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_102), 0x4, 0x10263910u);
                } else {
                    u32 res_126 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_126) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_126), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_126), 0x4, 0x10263910u);
                    }
                }
                u32 val_127 = (res_101 + 0xcu);
                if (!((static_cast<s32>(val_127) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_127), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_127), 0x4, 0x10263910u);
                } else {
                    u32 res_151 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_151) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_151), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_151), 0x4, 0x10263910u);
                    }
                }
                u32 val_152 = (res_101 + 0x14u);
                if (!((static_cast<s32>(val_152) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_152), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_152), 0x4, 0x10263910u);
                } else {
                    u32 res_175 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_175) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_175), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_175), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_101), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_101), 0x1c, 0x0u);
            }
        }
        u32 val_176 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b13314u, detail::addOffset(self, 0x34), val_176);
        detail::writeField<u8>(self, 0xcc, static_cast<u8>(0x0u));
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_177 = botw::abi::call<u32>(0x0308e578u, 0xd0u);
        if (!((static_cast<s32>(res_177) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_177, param_u1);
            u32 val_179 = (res_177 + 0x10u);
            u32 val_180 = (0x10050000u + 0x32c4u);
            detail::writeField<u32>(detail::globalPtr(res_177), 0xc, val_180);
            if (!((static_cast<s32>(val_179) == 0))) {
                u32 val_203 = (val_179 + 0x4u);
                detail::writeField<u32>(detail::globalPtr(val_179), 0x0, 0x0u);
                if (!((static_cast<s32>(val_203) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_203), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_203), 0x4, 0x10263910u);
                } else {
                    u32 res_227 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_227) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_227), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_227), 0x4, 0x10263910u);
                    }
                }
                u32 val_228 = (val_179 + 0xcu);
                if (!((static_cast<s32>(val_228) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_228), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_228), 0x4, 0x10263910u);
                } else {
                    u32 res_252 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_252) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_252), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_252), 0x4, 0x10263910u);
                    }
                }
                u32 val_253 = (val_179 + 0x14u);
                if (!((static_cast<s32>(val_253) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(val_253), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(val_253), 0x4, 0x10263910u);
                } else {
                    u32 res_276 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!((static_cast<s32>(res_276) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(res_276), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(res_276), 0x4, 0x10263910u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(val_179), 0x20, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_179), 0x1c, 0x0u);
            } else {
                u32 res_277 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!((static_cast<s32>(res_277) == 0))) {
                    u32 val_278 = (res_277 + 0x4u);
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x0, 0x0u);
                    if (!((static_cast<s32>(val_278) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_278), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(val_278), 0x4, 0x10263910u);
                    } else {
                        u32 res_302 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_302) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_302), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_302), 0x4, 0x10263910u);
                        }
                    }
                    u32 val_303 = (res_277 + 0xcu);
                    if (!((static_cast<s32>(val_303) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_303), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(val_303), 0x4, 0x10263910u);
                    } else {
                        u32 res_327 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_327) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_327), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_327), 0x4, 0x10263910u);
                        }
                    }
                    u32 val_328 = (res_277 + 0x14u);
                    if (!((static_cast<s32>(val_328) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_328), 0x0, 0x10263a00u);
                        detail::writeField<u32>(detail::globalPtr(val_328), 0x4, 0x10263910u);
                    } else {
                        u32 res_351 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_351) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_351), 0x0, 0x10263a00u);
                            detail::writeField<u32>(detail::globalPtr(res_351), 0x4, 0x10263910u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x20, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_277), 0x1c, 0x0u);
                }
            }
            u32 val_352 = detail::readField<u32>(detail::globalPtr(res_177), 0x0);
            u32 val_353 = (res_177 + 0x34u);
            botw::abi::call<void>(0x02b13314u, val_353, val_352);
            detail::writeField<u8>(detail::globalPtr(res_177), 0xcc, static_cast<u8>(0x0u));
        }
        mval_1 = res_177;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02208090, &action_ForkGanonBeastBeamShoot_ForkGanonBeastBeamShoot__02208090);

ksys::act::ai::ActionBase*
action_ForkSeqNoWeaponAttack_ForkSeqNoWeaponAttack__0221c534(ksys::act::ai::ActionBase* self,
                                                             u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x021f5de0u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x28u);
        detail::writeField<u32>(self, 0xc, 0x100589fcu);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x0u);
            u32 val_26 = (val_3 + 0x8u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x0u);
            botw::abi::call<void>(0x0420cbd8u, val_26, 0x2u, 0x8u, 0x221c99cu);
        } else {
            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!((static_cast<s32>(res_28) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_28), 0x0, 0x0u);
                u32 val_30 = (res_28 + 0x8u);
                detail::writeField<u32>(detail::globalPtr(res_28), 0x4, 0x0u);
                botw::abi::call<void>(0x0420cbd8u, val_30, 0x2u, 0x8u, 0x221c99cu);
            }
        }
        u32 val_32 = detail::readField<u32>(self, 0x0);
        botw::abi::call<void>(0x02b550ecu, detail::addOffset(self, 0x40), val_32);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_33 = botw::abi::call<u32>(0x0308e578u, 0x70u);
        if (!((static_cast<s32>(res_33) == 0))) {
            botw::abi::call<void>(0x021f5de0u, res_33, param_u1);
            u32 val_35 = (res_33 + 0x28u);
            detail::writeField<u32>(detail::globalPtr(res_33), 0xc, 0x100589fcu);
            if (!((static_cast<s32>(val_35) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_35), 0x0, 0x0u);
                u32 val_58 = (val_35 + 0x8u);
                detail::writeField<u32>(detail::globalPtr(val_35), 0x4, 0x0u);
                botw::abi::call<void>(0x0420cbd8u, val_58, 0x2u, 0x8u, 0x221c99cu);
            } else {
                u32 res_60 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!((static_cast<s32>(res_60) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_60), 0x0, 0x0u);
                    u32 val_62 = (res_60 + 0x8u);
                    detail::writeField<u32>(detail::globalPtr(res_60), 0x4, 0x0u);
                    botw::abi::call<void>(0x0420cbd8u, val_62, 0x2u, 0x8u, 0x221c99cu);
                }
            }
            u32 val_64 = detail::readField<u32>(detail::globalPtr(res_33), 0x0);
            u32 val_65 = (res_33 + 0x40u);
            botw::abi::call<void>(0x02b550ecu, val_65, val_64);
        }
        mval_1 = res_33;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0221c534, &action_ForkSeqNoWeaponAttack_ForkSeqNoWeaponAttack__0221c534);

ksys::act::ai::ActionBase*
action_ForkVacuumShootToTarget_ForkVacuumShootToTarget__02227b18(ksys::act::ai::ActionBase* self,
                                                                 u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0379468cu, self, param_u1);
        u32 val_2 = detail::readField<u32>(self, 0x0);
        u32 val_3 = (0x10060000u + 0xffffb4a4u);
        detail::writeField<u32>(self, 0xc, val_3);
        botw::abi::call<void>(0x02b7dfe0u, detail::addOffset(self, 0x10), val_2);
        detail::writeField<u32>(self, 0x64, 0x0u);
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x68u);
        if (!((static_cast<s32>(res_4) == 0))) {
            botw::abi::call<void>(0x0379468cu, res_4, param_u1);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
            u32 val_6 = (0x10060000u + 0xffffb4a4u);
            u32 val_7 = (res_4 + 0x10u);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, val_6);
            botw::abi::call<void>(0x02b7dfe0u, val_7, val_5);
            detail::writeField<u32>(detail::globalPtr(res_4), 0x64, 0x0u);
        }
        mval_1 = res_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02227b18, &action_ForkVacuumShootToTarget_ForkVacuumShootToTarget__02227b18);

u32 action_FreeMove_isChangeable__0222e4bc(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x5c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x0222e4bc, &action_FreeMove_isChangeable__0222e4bc);

u32 action_FreeMove_isChangeable__0222f950(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x5c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x0222f950, &action_FreeMove_isChangeable__0222f950);

ksys::act::ai::ActionBase*
action_FreeMoveToTargetInWataer_FreeMoveToTargetInWataer__0222fa6c(ksys::act::ai::ActionBase* self,
                                                                   u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x0222f0ecu, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x8cu);
        detail::writeField<u32>(self, 0xc, 0x1005cc88u);
        if (!((static_cast<s32>(val_3) == 0))) {
            if (!((static_cast<s32>(val_3) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_3), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
                detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
            } else {
                u32 res_50 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_50) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_50), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_50), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_50), 0x4, 0.0f);
                }
            }
        } else {
            u32 res_51 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_51) == 0))) {
                if (!((static_cast<s32>(res_51) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_51), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_51), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_51), 0x4, 0.0f);
                } else {
                    u32 res_75 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_75) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_75), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_75), 0x8, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_75), 0x4, 0.0f);
                    }
                }
            }
        }
        u32 val_76 = (detail::guestAddrOf(self) + 0x98u);
        if (!((static_cast<s32>(val_76) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_76), 0xc, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_76), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_76), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(val_76), 0x4, 0x0u);
        } else {
            u32 res_98 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!((static_cast<s32>(res_98) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_98), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_98), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_98), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_98), 0x4, 0x0u);
            }
        }
        u32 gval_99 = detail::readGlobal<u32>(0x10485d38u);
        u32 val_100 = (0x10480000u + 0x5d38u);
        if (!(!((static_cast<s32>(gval_99) == 0)))) {
            detail::writeField<u32>(detail::globalPtr(val_100), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10486b1cu, 0x7fc00000u);
        }
        u32 val_101 = (detail::guestAddrOf(self) + 0xa8u);
        f32 gfval_102 = detail::readGlobal<f32>(0x10486b1cu);
        if (!((static_cast<s32>(val_101) == 0))) {
            if (!((static_cast<s32>(val_101) == 0))) {
                detail::writeField<f32>(detail::globalPtr(val_101), 0x4, gfval_102);
                detail::writeField<f32>(detail::globalPtr(val_101), 0x0, gfval_102);
                detail::writeField<f32>(detail::globalPtr(val_101), 0x8, gfval_102);
            } else {
                u32 res_103 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_103) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_103), 0x4, gfval_102);
                    detail::writeField<f32>(detail::globalPtr(res_103), 0x0, gfval_102);
                    detail::writeField<f32>(detail::globalPtr(res_103), 0x8, gfval_102);
                }
            }
        } else {
            u32 res_104 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!((static_cast<s32>(res_104) == 0))) {
                if (!((static_cast<s32>(res_104) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(res_104), 0x4, gfval_102);
                    detail::writeField<f32>(detail::globalPtr(res_104), 0x0, gfval_102);
                    detail::writeField<f32>(detail::globalPtr(res_104), 0x8, gfval_102);
                } else {
                    u32 res_105 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_105) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_105), 0x4, gfval_102);
                        detail::writeField<f32>(detail::globalPtr(res_105), 0x0, gfval_102);
                        detail::writeField<f32>(detail::globalPtr(res_105), 0x8, gfval_102);
                    }
                }
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_106 = botw::abi::call<u32>(0x0308e578u, 0xb4u);
        if (!((static_cast<s32>(res_106) == 0))) {
            botw::abi::call<void>(0x0222f0ecu, res_106, param_u1);
            u32 val_108 = (res_106 + 0x8cu);
            detail::writeField<u32>(detail::globalPtr(res_106), 0xc, 0x1005cc88u);
            if (!((static_cast<s32>(val_108) == 0))) {
                if (!((static_cast<s32>(val_108) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_108), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_108), 0x8, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(val_108), 0x4, 0.0f);
                } else {
                    u32 res_155 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_155) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_155), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_155), 0x8, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_155), 0x4, 0.0f);
                    }
                }
            } else {
                u32 res_156 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_156) == 0))) {
                    if (!((static_cast<s32>(res_156) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_156), 0x0, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_156), 0x8, 0.0f);
                        detail::writeField<f32>(detail::globalPtr(res_156), 0x4, 0.0f);
                    } else {
                        u32 res_180 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_180) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_180), 0x0, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_180), 0x8, 0.0f);
                            detail::writeField<f32>(detail::globalPtr(res_180), 0x4, 0.0f);
                        }
                    }
                }
            }
            u32 val_181 = (res_106 + 0x98u);
            if (!((static_cast<s32>(val_181) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_181), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_181), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_181), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(val_181), 0x4, 0x0u);
            } else {
                u32 res_203 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!((static_cast<s32>(res_203) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_203), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_203), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_203), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_203), 0x4, 0x0u);
                }
            }
            u32 gval_204 = detail::readGlobal<u32>(0x10485d38u);
            u32 val_205 = (0x10480000u + 0x5d38u);
            if (!(!((static_cast<s32>(gval_204) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_205), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486b1cu, 0x7fc00000u);
            }
            u32 val_206 = (res_106 + 0xa8u);
            f32 gfval_207 = detail::readGlobal<f32>(0x10486b1cu);
            if (!((static_cast<s32>(val_206) == 0))) {
                if (!((static_cast<s32>(val_206) == 0))) {
                    detail::writeField<f32>(detail::globalPtr(val_206), 0x4, gfval_207);
                    detail::writeField<f32>(detail::globalPtr(val_206), 0x0, gfval_207);
                    detail::writeField<f32>(detail::globalPtr(val_206), 0x8, gfval_207);
                } else {
                    u32 res_208 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_208) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_208), 0x4, gfval_207);
                        detail::writeField<f32>(detail::globalPtr(res_208), 0x0, gfval_207);
                        detail::writeField<f32>(detail::globalPtr(res_208), 0x8, gfval_207);
                    }
                }
            } else {
                u32 res_209 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!((static_cast<s32>(res_209) == 0))) {
                    if (!((static_cast<s32>(res_209) == 0))) {
                        detail::writeField<f32>(detail::globalPtr(res_209), 0x4, gfval_207);
                        detail::writeField<f32>(detail::globalPtr(res_209), 0x0, gfval_207);
                        detail::writeField<f32>(detail::globalPtr(res_209), 0x8, gfval_207);
                    } else {
                        u32 res_210 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_210) == 0))) {
                            detail::writeField<f32>(detail::globalPtr(res_210), 0x4, gfval_207);
                            detail::writeField<f32>(detail::globalPtr(res_210), 0x0, gfval_207);
                            detail::writeField<f32>(detail::globalPtr(res_210), 0x8, gfval_207);
                        }
                    }
                }
            }
        }
        mval_1 = res_106;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0222fa6c, &action_FreeMoveToTargetInWataer_FreeMoveToTargetInWataer__0222fa6c);

u32 action_FreeMove_isChangeable__02230870(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x5c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02230870, &action_FreeMove_isChangeable__02230870);

u32 action_FreeMove_isChangeable__02231518(ksys::act::ai::ActionBase* self) {
    u32 val_1 = detail::readField<u32>(self, 0x5c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02231518, &action_FreeMove_isChangeable__02231518);

ksys::act::ai::ActionBase*
action_GanonBeastASPlayFromActiveWp_GanonBeastASPlayFromActiveWp__0223cf98(
    ksys::act::ai::ActionBase* self, u32 param_u1) {
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        botw::abi::call<void>(0x021ead54u, self, param_u1);
        u32 val_3 = (detail::guestAddrOf(self) + 0x28u);
        detail::writeField<u32>(self, 0xc, 0x1005f0d8u);
        if (!((static_cast<s32>(val_3) == 0))) {
            detail::writeField<u32>(detail::globalPtr(val_3), 0x0, 0x10263a00u);
            detail::writeField<u32>(detail::globalPtr(val_3), 0x4, 0x10263910u);
        } else {
            u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!((static_cast<s32>(res_27) == 0))) {
                detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(res_27), 0x4, 0x10263910u);
            }
        }
        u32 val_28 = (detail::guestAddrOf(self) + 0x34u);
        detail::writeField<u32>(self, 0x30, 0x0u);
        if (!((static_cast<s32>(val_28) == 0))) {
            if (!((static_cast<s32>(val_28) == 0))) {
                if (!((static_cast<s32>(val_28) == 0))) {
                    if (!((static_cast<s32>(val_28) == 0))) {
                        detail::writeField<u32>(detail::globalPtr(val_28), 0x4, 0x10263910u);
                        u32 val_52 = (val_28 + 0xcu);
                        detail::writeField<u32>(detail::globalPtr(val_28), 0x0, val_52);
                    } else {
                        u32 res_53 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!((static_cast<s32>(res_53) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_53), 0x4, 0x10263910u);
                            u32 val_54 = (val_28 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_53), 0x0, val_54);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(val_28), 0x8, 0x20u);
                    detail::writeField<u32>(detail::globalPtr(val_28), 0x4, 0x10263950u);
                    botw::abi::call<void>(0x030b0fbcu, val_28);
                } else {
                    u32 res_55 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                    if (!((static_cast<s32>(res_55) == 0))) {
                        if (!((static_cast<s32>(res_55) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_55), 0x4, 0x10263910u);
                            u32 val_79 = (val_28 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_55), 0x0, val_79);
                        } else {
                            u32 res_80 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_80) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_80), 0x4,
                                                        0x10263910u);
                                u32 val_81 = (val_28 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_80), 0x0, val_81);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_55), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_55), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_55);
                    }
                }
                u32 val_82 = detail::readField<u32>(detail::globalPtr(val_28), 0x0);
                u32 val_83 = (0x10060000u + 0xfffff024u);
                detail::writeField<u32>(detail::globalPtr(val_28), 0x4, val_83);
                u8 gflag_84 = detail::readGlobal<u8>(0x10263a00u);
                detail::writeField<u8>(detail::globalPtr(val_82), 0x0,
                                       static_cast<u8>(static_cast<u32>(gflag_84)));
            } else {
                u32 res_85 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_85) == 0))) {
                    if (!((static_cast<s32>(res_85) == 0))) {
                        if (!((static_cast<s32>(res_85) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_85), 0x4, 0x10263910u);
                            u32 val_109 = (res_85 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_85), 0x0, val_109);
                        } else {
                            u32 res_110 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_110) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_110), 0x4,
                                                        0x10263910u);
                                u32 val_111 = (res_85 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_110), 0x0, val_111);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_85), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_85), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_85);
                    } else {
                        u32 res_112 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_112) == 0))) {
                            if (!((static_cast<s32>(res_112) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_112), 0x4,
                                                        0x10263910u);
                                u32 val_136 = (res_85 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_112), 0x0, val_136);
                            } else {
                                u32 res_137 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_137) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_137), 0x4,
                                                            0x10263910u);
                                    u32 val_138 = (res_85 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_137), 0x0,
                                                            val_138);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_112), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_112), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_112);
                        }
                    }
                    u32 val_139 = detail::readField<u32>(detail::globalPtr(res_85), 0x0);
                    u32 val_140 = (0x10060000u + 0xfffff024u);
                    detail::writeField<u32>(detail::globalPtr(res_85), 0x4, val_140);
                    u8 gflag_141 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_139), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_141)));
                }
            }
            u32 val_142 = (0x10060000u + 0xfffff054u);
            detail::writeField<u32>(detail::globalPtr(val_28), 0x4, val_142);
        } else {
            u32 res_143 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
            if (!((static_cast<s32>(res_143) == 0))) {
                if (!((static_cast<s32>(res_143) == 0))) {
                    if (!((static_cast<s32>(res_143) == 0))) {
                        if (!((static_cast<s32>(res_143) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(res_143), 0x4, 0x10263910u);
                            u32 val_167 = (res_143 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(res_143), 0x0, val_167);
                        } else {
                            u32 res_168 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_168) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_168), 0x4,
                                                        0x10263910u);
                                u32 val_169 = (res_143 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_168), 0x0, val_169);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(res_143), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(res_143), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, res_143);
                    } else {
                        u32 res_170 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_170) == 0))) {
                            if (!((static_cast<s32>(res_170) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_170), 0x4,
                                                        0x10263910u);
                                u32 val_194 = (res_143 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_170), 0x0, val_194);
                            } else {
                                u32 res_195 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_195) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_195), 0x4,
                                                            0x10263910u);
                                    u32 val_196 = (res_143 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_195), 0x0,
                                                            val_196);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_170), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_170), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_170);
                        }
                    }
                    u32 val_197 = detail::readField<u32>(detail::globalPtr(res_143), 0x0);
                    u32 val_198 = (0x10060000u + 0xfffff024u);
                    detail::writeField<u32>(detail::globalPtr(res_143), 0x4, val_198);
                    u8 gflag_199 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_197), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_199)));
                } else {
                    u32 res_200 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                    if (!((static_cast<s32>(res_200) == 0))) {
                        if (!((static_cast<s32>(res_200) == 0))) {
                            if (!((static_cast<s32>(res_200) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_200), 0x4,
                                                        0x10263910u);
                                u32 val_224 = (res_200 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_200), 0x0, val_224);
                            } else {
                                u32 res_225 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_225) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_225), 0x4,
                                                            0x10263910u);
                                    u32 val_226 = (res_200 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_225), 0x0,
                                                            val_226);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_200), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_200), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_200);
                        } else {
                            u32 res_227 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_227) == 0))) {
                                if (!((static_cast<s32>(res_227) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_227), 0x4,
                                                            0x10263910u);
                                    u32 val_251 = (res_200 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_227), 0x0,
                                                            val_251);
                                } else {
                                    u32 res_252 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_252) == 0))) {
                                        detail::writeField<u32>(detail::globalPtr(res_252), 0x4,
                                                                0x10263910u);
                                        u32 val_253 = (res_200 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_252), 0x0,
                                                                val_253);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_227), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_227), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_227);
                            }
                        }
                        u32 val_254 = detail::readField<u32>(detail::globalPtr(res_200), 0x0);
                        u32 val_255 = (0x10060000u + 0xfffff024u);
                        detail::writeField<u32>(detail::globalPtr(res_200), 0x4, val_255);
                        u8 gflag_256 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_254), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_256)));
                    }
                }
                u32 val_257 = (0x10060000u + 0xfffff054u);
                detail::writeField<u32>(detail::globalPtr(res_143), 0x4, val_257);
            }
        }
        mval_1 = detail::guestAddrOf(self);
    } else {
        u32 res_258 = botw::abi::call<u32>(0x0308e578u, 0x60u);
        if (!((static_cast<s32>(res_258) == 0))) {
            botw::abi::call<void>(0x021ead54u, res_258, param_u1);
            u32 val_260 = (res_258 + 0x28u);
            detail::writeField<u32>(detail::globalPtr(res_258), 0xc, 0x1005f0d8u);
            if (!((static_cast<s32>(val_260) == 0))) {
                detail::writeField<u32>(detail::globalPtr(val_260), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(val_260), 0x4, 0x10263910u);
            } else {
                u32 res_284 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!((static_cast<s32>(res_284) == 0))) {
                    detail::writeField<u32>(detail::globalPtr(res_284), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_284), 0x4, 0x10263910u);
                }
            }
            u32 val_285 = (res_258 + 0x34u);
            detail::writeField<u32>(detail::globalPtr(res_258), 0x30, 0x0u);
            if (!((static_cast<s32>(val_285) == 0))) {
                if (!((static_cast<s32>(val_285) == 0))) {
                    if (!((static_cast<s32>(val_285) == 0))) {
                        if (!((static_cast<s32>(val_285) == 0))) {
                            detail::writeField<u32>(detail::globalPtr(val_285), 0x4, 0x10263910u);
                            u32 val_309 = (val_285 + 0xcu);
                            detail::writeField<u32>(detail::globalPtr(val_285), 0x0, val_309);
                        } else {
                            u32 res_310 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                            if (!((static_cast<s32>(res_310) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_310), 0x4,
                                                        0x10263910u);
                                u32 val_311 = (val_285 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_310), 0x0, val_311);
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr(val_285), 0x8, 0x20u);
                        detail::writeField<u32>(detail::globalPtr(val_285), 0x4, 0x10263950u);
                        botw::abi::call<void>(0x030b0fbcu, val_285);
                    } else {
                        u32 res_312 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                        if (!((static_cast<s32>(res_312) == 0))) {
                            if (!((static_cast<s32>(res_312) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_312), 0x4,
                                                        0x10263910u);
                                u32 val_336 = (val_285 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_312), 0x0, val_336);
                            } else {
                                u32 res_337 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_337) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_337), 0x4,
                                                            0x10263910u);
                                    u32 val_338 = (val_285 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_337), 0x0,
                                                            val_338);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_312), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_312), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_312);
                        }
                    }
                    u32 val_339 = detail::readField<u32>(detail::globalPtr(val_285), 0x0);
                    u32 val_340 = (0x10060000u + 0xfffff024u);
                    detail::writeField<u32>(detail::globalPtr(val_285), 0x4, val_340);
                    u8 gflag_341 = detail::readGlobal<u8>(0x10263a00u);
                    detail::writeField<u8>(detail::globalPtr(val_339), 0x0,
                                           static_cast<u8>(static_cast<u32>(gflag_341)));
                } else {
                    u32 res_342 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                    if (!((static_cast<s32>(res_342) == 0))) {
                        if (!((static_cast<s32>(res_342) == 0))) {
                            if (!((static_cast<s32>(res_342) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_342), 0x4,
                                                        0x10263910u);
                                u32 val_366 = (res_342 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_342), 0x0, val_366);
                            } else {
                                u32 res_367 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_367) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_367), 0x4,
                                                            0x10263910u);
                                    u32 val_368 = (res_342 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_367), 0x0,
                                                            val_368);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_342), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_342), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_342);
                        } else {
                            u32 res_369 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_369) == 0))) {
                                if (!((static_cast<s32>(res_369) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_369), 0x4,
                                                            0x10263910u);
                                    u32 val_393 = (res_342 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_369), 0x0,
                                                            val_393);
                                } else {
                                    u32 res_394 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_394) == 0))) {
                                        detail::writeField<u32>(detail::globalPtr(res_394), 0x4,
                                                                0x10263910u);
                                        u32 val_395 = (res_342 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_394), 0x0,
                                                                val_395);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_369), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_369), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_369);
                            }
                        }
                        u32 val_396 = detail::readField<u32>(detail::globalPtr(res_342), 0x0);
                        u32 val_397 = (0x10060000u + 0xfffff024u);
                        detail::writeField<u32>(detail::globalPtr(res_342), 0x4, val_397);
                        u8 gflag_398 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_396), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_398)));
                    }
                }
                u32 val_399 = (0x10060000u + 0xfffff054u);
                detail::writeField<u32>(detail::globalPtr(val_285), 0x4, val_399);
            } else {
                u32 res_400 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                if (!((static_cast<s32>(res_400) == 0))) {
                    if (!((static_cast<s32>(res_400) == 0))) {
                        if (!((static_cast<s32>(res_400) == 0))) {
                            if (!((static_cast<s32>(res_400) == 0))) {
                                detail::writeField<u32>(detail::globalPtr(res_400), 0x4,
                                                        0x10263910u);
                                u32 val_424 = (res_400 + 0xcu);
                                detail::writeField<u32>(detail::globalPtr(res_400), 0x0, val_424);
                            } else {
                                u32 res_425 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                if (!((static_cast<s32>(res_425) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_425), 0x4,
                                                            0x10263910u);
                                    u32 val_426 = (res_400 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_425), 0x0,
                                                            val_426);
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_400), 0x8, 0x20u);
                            detail::writeField<u32>(detail::globalPtr(res_400), 0x4, 0x10263950u);
                            botw::abi::call<void>(0x030b0fbcu, res_400);
                        } else {
                            u32 res_427 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                            if (!((static_cast<s32>(res_427) == 0))) {
                                if (!((static_cast<s32>(res_427) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_427), 0x4,
                                                            0x10263910u);
                                    u32 val_451 = (res_400 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_427), 0x0,
                                                            val_451);
                                } else {
                                    u32 res_452 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_452) == 0))) {
                                        detail::writeField<u32>(detail::globalPtr(res_452), 0x4,
                                                                0x10263910u);
                                        u32 val_453 = (res_400 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_452), 0x0,
                                                                val_453);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_427), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_427), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_427);
                            }
                        }
                        u32 val_454 = detail::readField<u32>(detail::globalPtr(res_400), 0x0);
                        u32 val_455 = (0x10060000u + 0xfffff024u);
                        detail::writeField<u32>(detail::globalPtr(res_400), 0x4, val_455);
                        u8 gflag_456 = detail::readGlobal<u8>(0x10263a00u);
                        detail::writeField<u8>(detail::globalPtr(val_454), 0x0,
                                               static_cast<u8>(static_cast<u32>(gflag_456)));
                    } else {
                        u32 res_457 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
                        if (!((static_cast<s32>(res_457) == 0))) {
                            if (!((static_cast<s32>(res_457) == 0))) {
                                if (!((static_cast<s32>(res_457) == 0))) {
                                    detail::writeField<u32>(detail::globalPtr(res_457), 0x4,
                                                            0x10263910u);
                                    u32 val_481 = (res_457 + 0xcu);
                                    detail::writeField<u32>(detail::globalPtr(res_457), 0x0,
                                                            val_481);
                                } else {
                                    u32 res_482 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                    if (!((static_cast<s32>(res_482) == 0))) {
                                        detail::writeField<u32>(detail::globalPtr(res_482), 0x4,
                                                                0x10263910u);
                                        u32 val_483 = (res_457 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_482), 0x0,
                                                                val_483);
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_457), 0x8, 0x20u);
                                detail::writeField<u32>(detail::globalPtr(res_457), 0x4,
                                                        0x10263950u);
                                botw::abi::call<void>(0x030b0fbcu, res_457);
                            } else {
                                u32 res_484 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                                if (!((static_cast<s32>(res_484) == 0))) {
                                    if (!((static_cast<s32>(res_484) == 0))) {
                                        detail::writeField<u32>(detail::globalPtr(res_484), 0x4,
                                                                0x10263910u);
                                        u32 val_508 = (res_457 + 0xcu);
                                        detail::writeField<u32>(detail::globalPtr(res_484), 0x0,
                                                                val_508);
                                    } else {
                                        u32 res_509 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                                        if (!((static_cast<s32>(res_509) == 0))) {
                                            detail::writeField<u32>(detail::globalPtr(res_509), 0x4,
                                                                    0x10263910u);
                                            u32 val_510 = (res_457 + 0xcu);
                                            detail::writeField<u32>(detail::globalPtr(res_509), 0x0,
                                                                    val_510);
                                        }
                                    }
                                    detail::writeField<u32>(detail::globalPtr(res_484), 0x8, 0x20u);
                                    detail::writeField<u32>(detail::globalPtr(res_484), 0x4,
                                                            0x10263950u);
                                    botw::abi::call<void>(0x030b0fbcu, res_484);
                                }
                            }
                            u32 val_511 = detail::readField<u32>(detail::globalPtr(res_457), 0x0);
                            u32 val_512 = (0x10060000u + 0xfffff024u);
                            detail::writeField<u32>(detail::globalPtr(res_457), 0x4, val_512);
                            u8 gflag_513 = detail::readGlobal<u8>(0x10263a00u);
                            detail::writeField<u8>(detail::globalPtr(val_511), 0x0,
                                                   static_cast<u8>(static_cast<u32>(gflag_513)));
                        }
                    }
                    u32 val_514 = (0x10060000u + 0xfffff054u);
                    detail::writeField<u32>(detail::globalPtr(res_400), 0x4, val_514);
                }
            }
        }
        mval_1 = res_258;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x0223cf98,

            &action_GanonBeastASPlayFromActiveWp_GanonBeastASPlayFromActiveWp__0223cf98);

void action_GearRotate_GearRotate__0224dd18(ksys::act::ai::ActionBase* self, u32 param_u1) {
    if (!((static_cast<s32>(detail::guestAddrOf(self)) == 0))) {
        u32 val_1 = detail::readField<u32>(self, 0x48);
        detail::writeField<u32>(self, 0xc, 0x10061378u);
        if (!((static_cast<s32>(val_1) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, val_1, param_u1);
            detail::writeField<u32>(self, 0x48, 0x0u);
        }
        f32 fres_3 = botw::abi::call<f32>(0x030eb73cu, detail::addOffset(self, 0x4), 0x2u);
        u32 val_4 = (param_u1 & 0x1u);
        if (!((static_cast<s32>(val_4) == 0))) {
            botw::abi::call<void>(0x0308e6d0u, self, fres_3);
        }
    }
    return;
}
BOTW_EXPORT(0x0224dd18, &action_GearRotate_GearRotate__0224dd18);

} // namespace uking::action
