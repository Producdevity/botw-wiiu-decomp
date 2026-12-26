// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

bool action_DungeonMoveReset_init__02077484(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    (void)heap;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3b8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000d394u);
    detail::writeField<u32>(self, 0x44, val_2);
    u32 res_3 = botw::abi::call<u32>(0x03420b1cu, (val_1 + 0x40cu), detail::addOffset(self, 0x48),
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_4 = detail::readField<u32>(self, 0x1c);
    if (!((res_3 ^ 0x1u) == 0x0u)) {
        detail::writeField<u32>(self, 0x48, 0xffffffffu);
    }
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<u32>(self, 0x40, val_5);
    return true;
}
BOTW_EXPORT(0x02077484, &action_DungeonMoveReset_init__02077484);

bool action_ExpandSensorSlowly_init__02079258(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, 0x1000d85cu);
    u32 gval_6 = detail::readGlobal<u32>(0x10486ce0u);
    if (!(gval_6 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486cdcu), 0x0, 0x1000d83cu);
    }
    if (!(res_5 == 0x0u)) {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0xc, 0x14, 0x10486cdcu);
        if (!(res_7 == 0x0u)) {
            if (!(res_5 == 0x0u)) {
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, -3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, 3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, -3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, 3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, -3.40282347e+38f);
                botw::abi::call<void>(0x0348c6c4u, res_5, detail::addOffset(stack_buf.ptr(), 0x8));
                f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fres_11 = botw::abi::call<f32>(0x03491480u, res_5);
                detail::writeField<f32>(
                    self, 0x94,
                    static_cast<f32>(
                        static_cast<f32>(
                            static_cast<f32>(static_cast<f32>(fval_9 - fval_10) * 0.5f) +
                            static_cast<f32>(static_cast<f32>(fval_9 - fval_10) * 0.5f)) -
                        fres_11));
                botw::abi::call<void>(0x03491488u, res_5, detail::addOffset(self, 0x78),
                                      detail::addOffset(self, 0x84));
                botw::abi::call<void>(0x0362a51cu, detail::addOffset(self, 0x24), 0x10549864u, heap,
                                      val_1, 1.0f, 1.0f);
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x02079258, &action_ExpandSensorSlowly_init__02079258);

bool action_FollowIgniteToBonePos_init__0207b108(ksys::act::ai::ActionBase* self,
                                                 sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x020eba98u, self);
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 res_2 =
            detail::vcallWithThis<u32>(self, 0x78, 0x3c, detail::addOffset(self, 0x70), heap);
        if (res_2 != 0x0u) {
            detail::writeField<u16>(stack_buf.ptr(), 0x8, static_cast<u16>(0x0u));
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x207b4ecu);
            detail::writeField<u16>(stack_buf.ptr(), 0xa, static_cast<u16>(0xffffffffu));
            if (!(detail::addOffset(self, 0x8c) == nullptr)) {
                u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_3);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
                if (detail::addOffset(self, 0x8c) != nullptr) {
                    detail::writeField<u32>(detail::addOffset(self, 0x8c), 0x4,
                                            detail::guestAddrOf(self));
                    detail::writeField<u32>(detail::addOffset(self, 0x8c), 0x0, 0x1000dd0cu);
                    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                    detail::writeField<u32>(detail::addOffset(self, 0x8c), 0x8, val_5);
                    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                    detail::writeField<u32>(detail::addOffset(self, 0x8c), 0xc, val_6);
                } else {
                    u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                    if (!(res_7 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x4,
                                                detail::guestAddrOf(self));
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x0, 0x1000dd0cu);
                        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x8, val_8);
                        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                        detail::writeField<u32>(detail::globalPtr(res_7), 0xc, val_9);
                    }
                }
                detail::writeField<u32>(detail::addOffset(self, 0x8c), 0x0, 0x1000dd24u);
            }
            return true;
        } else {
            return false;
        }
    }
}
BOTW_EXPORT(0x0207b108, &action_FollowIgniteToBonePos_init__0207b108);

bool action_PriestBossBeamMove_init__0208a0f0(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    (void)heap;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    detail::writeField<u32>(self, 0x8c, val_2);
    u32 res_3 = botw::abi::call<u32>(0x037a7f44u, val_1, 0x10010d98u, 0x10010d90u);
    detail::writeField<u32>(self, 0x90, res_3);
    u32 res_4 = botw::abi::call<u32>(0x037a7f44u, val_1, 0x10010d98u, 0x10010d9cu);
    u32 val_5 = detail::readField<u32>(self, 0x8c);
    detail::writeField<u32>(self, 0x94, res_4);
    if (val_5 == 0x0u) {
        return false;
    } else {
        u32 val_6 = detail::readField<u32>(self, 0x90);
        if (val_6 == 0x0u) {
            return false;
        } else {
            if (res_4 != 0x0u) {
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
                botw::abi::call<void>(0x034878b0u, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
                u32 val_8 = detail::readField<u32>(self, 0x8c);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x5u);
                botw::abi::call<void>(0x034878b0u, val_8, detail::addOffset(stack_buf.ptr(), 0xc));
                u32 gval_9 = detail::readGlobal<u32>(0x10486cc0u);
                u32 val_10 = detail::readField<u32>(self, 0x8c);
                if (!(gval_9 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10486cc0u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10486cbcu), 0x0, 0x10010d5cu);
                }
                if (!(val_10 == 0x0u)) {
                    u32 res_11 =
                        detail::vcallAt<u32>(detail::globalPtr(val_10), 0xc, 0x14, 0x10486cbcu);
                    if (!(res_11 == 0x0u)) {
                        if (!(val_10 == 0x0u)) {
                            u32 val_12 = detail::readField<u32>(detail::globalPtr(val_10), 0x8c);
                            u32 mval_17 = 0u;
                            if (val_12 == 0x0u) {
                                u32 gval_13 = detail::readGlobal<u32>(0x10487100u);
                                if (!(gval_13 != 0x0u)) {
                                    detail::writeField<u32>(detail::globalPtr(0x10487100u), 0x0,
                                                            0x1u);
                                    detail::writeField<u32>(detail::globalPtr(0x104870fcu), 0x0,
                                                            0x10010d4cu);
                                }
                                mval_17 = 0x0u;
                            } else {
                                u32 val_14 = detail::readField<u32>(detail::globalPtr(val_12), 0x8);
                                u32 gval_15 = detail::readGlobal<u32>(0x10487100u);
                                u32 val_16 = detail::readField<u32>(detail::globalPtr(val_14), 0x0);
                                if (!(gval_15 != 0x0u)) {
                                    detail::writeField<u32>(detail::globalPtr(0x10487100u), 0x0,
                                                            0x1u);
                                    detail::writeField<u32>(detail::globalPtr(0x104870fcu), 0x0,
                                                            0x10010d4cu);
                                }
                                mval_17 = val_16;
                            }
                            if (!(mval_17 == 0x0u)) {
                                u32 res_18 = detail::vcallAt<u32>(detail::globalPtr(mval_17), 0x0,
                                                                  0xc, 0x104870fcu);
                                if (!(res_18 == 0x0u)) {
                                    if (!(mval_17 == 0x0u)) {
                                        f32 fval_19 =
                                            detail::readField<f32>(detail::globalPtr(mval_17), 0x4);
                                        detail::writeField<f32>(self, 0x80, fval_19);
                                    }
                                }
                            }
                        }
                    }
                }
                return true;
            } else {
                return false;
            }
        }
    }
}
BOTW_EXPORT(0x0208a0f0, &action_PriestBossBeamMove_init__0208a0f0);

bool action_AddNoUseTerritoryCounter_init__020b474c(ksys::act::ai::ActionBase* self,
                                                    sead::Heap* heap) {
    (void)heap;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x1c);
    detail::writeField<u8>(detail::globalPtr(val_1), 0x0, static_cast<u8>(0x0u));
    u32 val_2 = detail::readField<u32>(self, 0x10);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_3 ^ 0x80000000u));
    f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeGuest<u32>(0u + detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x8)),
                            static_cast<u32>(static_cast<s32>(static_cast<f64>(static_cast<f32>(
                                static_cast<f32>((dval_4 - 4503601774854144.0)) * 1.10000002f)))));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_6 = detail::readField<u32>(self, 0x14);
    u32 mval_7 = 0u;
    if (static_cast<s32>(val_3) >= static_cast<s32>(val_5)) {
        mval_7 = val_5;
    } else {
        mval_7 = val_3;
    }
    u32 mval_8 = 0u;
    if (static_cast<s32>(val_5) <= static_cast<s32>(val_3)) {
        mval_8 = val_3;
    } else {
        mval_8 = val_5;
    }
    detail::writeField<u32>(self, 0x30, mval_7);
    detail::writeField<u32>(self, 0x34, mval_8);
    detail::writeField<u32>(self, 0x20, 0x0u);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    if (!(!(static_cast<f64>(fval_9) > static_cast<f64>(0.0f)))) {
        detail::writeField<f32>(self, 0x2c, fval_9);
    }
    return true;
}
BOTW_EXPORT(0x020b474c, &action_AddNoUseTerritoryCounter_init__020b474c);

bool action_BalloonBase_init__021019fc(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    (void)heap;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    botw::abi::call<void>(0x021019f4u, self, fval_2);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
    return true;
}
BOTW_EXPORT(0x021019fc, &action_BalloonBase_init__021019fc);

bool action_BeamMove_init__02110a84(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    (void)heap;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    detail::writeField<u32>(self, 0x30, val_2);
    u32 res_3 = botw::abi::call<u32>(0x037a7f44u, val_1, 0x10024338u, 0x10024330u);
    detail::writeField<u32>(self, 0x34, res_3);
    u32 val_4 = detail::readField<u32>(self, 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037a7f44u, val_4, 0x10024338u, 0x1002433cu);
    u32 val_6 = detail::readField<u32>(self, 0x30);
    detail::writeField<u32>(self, 0x38, res_5);
    if (val_6 == 0x0u) {
        return false;
    } else {
        u32 val_7 = detail::readField<u32>(self, 0x34);
        if (val_7 != 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
            botw::abi::call<void>(0x034878b0u, val_6, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_9 = detail::readField<u32>(self, 0x30);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x5u);
            botw::abi::call<void>(0x034878b0u, val_9, detail::addOffset(stack_buf.ptr(), 0xc));
            return true;
        } else {
            return false;
        }
    }
}
BOTW_EXPORT(0x02110a84, &action_BeamMove_init__02110a84);

bool action_DgnObj_DLC_CogWheel_Rotate_init__0215e178(ksys::act::ai::ActionBase* self,
                                                      sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (!(val_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
        if (!(val_2 == 0x0u)) {
            u32 res_3 = botw::abi::call<u32>(0x0348609cu, val_2);
            detail::writeField<u32>(self, 0x78, res_3);
        }
    }
    u32 gval_4 = detail::readGlobal<u32>(0x10463748u);
    if (!(gval_4 == 0x0u)) {
        u32 val_5 = detail::readField<u32>(self, 0x10);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x02a19e48u, gval_4, static_cast<f32>(fval_6 * 0.0174532924f));
    }
    return true;
}
BOTW_EXPORT(0x0215e178, &action_DgnObj_DLC_CogWheel_Rotate_init__0215e178);

bool action_DungeonMove_init__021726ec(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3b8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1003586cu);
    detail::writeField<u32>(self, 0x50, val_2);
    u32 res_3 = botw::abi::call<u32>(0x03420b1cu, (val_1 + 0x40cu), detail::addOffset(self, 0x54),
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_4 = detail::readField<u32>(self, 0x18);
    if (!((res_3 ^ 0x1u) == 0x0u)) {
        detail::writeField<u32>(self, 0x54, 0xffffffffu);
    }
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<u32>(self, 0x4c, val_5);
    u32 res_6 = botw::abi::call<u32>(0x0308e5a0u, 0x8u, heap, 0x4u);
    if (!(res_6 == 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x0u);
    }
    detail::writeField<u32>(self, 0x5c, res_6);
    return true;
}
BOTW_EXPORT(0x021726ec, &action_DungeonMove_init__021726ec);

bool action_DungeonRotateBase_init__02175f90(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3b8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100361b0u);
    detail::writeField<u32>(self, 0x58, val_2);
    u32 res_3 = botw::abi::call<u32>(0x03420b1cu, (val_1 + 0x40cu), detail::addOffset(self, 0x5c),
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    if (!((res_3 ^ 0x1u) == 0x0u)) {
        detail::writeField<u32>(self, 0x5c, 0xffffffffu);
    }
    u32 val_4 = detail::readField<u32>(self, 0x14);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    u32 val_6 = detail::readField<u32>(self, 0x20);
    detail::writeField<u32>(self, 0x44, val_5);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<f32>(self, 0x4c, static_cast<f32>(fval_7 * 0.0174532924f));
    detail::writeField<f32>(self, 0x50, static_cast<f32>(fval_7 * 0.0174532924f));
    u32 res_8 = botw::abi::call<u32>(0x0308e5a0u, 0x8u, heap, 0x4u);
    if (!(res_8 == 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x0u);
    }
    detail::writeField<u32>(self, 0x60, res_8);
    u32 res_9 = botw::abi::call<u32>(0x0308e5a0u, 0x8u, heap, 0x4u);
    if (!(res_9 == 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x0u);
    }
    detail::writeField<u32>(self, 0x64, res_9);
    return true;
}
BOTW_EXPORT(0x02175f90, &action_DungeonRotateBase_init__02175f90);

bool action_EnemyAreaInOutSendMessage_init__02183430(ksys::act::ai::ActionBase* self,
                                                     sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x020deab4u, self, heap);
    if (res_1 != 0x0u) {
        u32 mval_4 = 0u;
        if (heap != nullptr) {
            mval_4 = detail::guestAddrOf(heap);
        } else {
            u32 gval_2 = detail::readGlobal<u32>(0x1046c8b0u);
            u32 res_3 = botw::abi::call<u32>(0x030aa1acu, gval_2);
            mval_4 = res_3;
        }
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(mval_4), 0xc, 0x34, 0x8u, 0x4u);
        u32 mval_9 = 0u;
        if (res_5 == 0x0u) {
            u32 val_6 = detail::readField<u32>(self, 0x40);
            mval_9 = val_6;
        } else {
            if (!(res_5 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x38u);
                detail::writeField<u8>(detail::globalPtr(res_5), 0x4, static_cast<u8>(0x0u));
            }
            u32 mval_8 = 0u;
            if (res_5 != 0x0u) {
                detail::writeField<u32>(self, 0x40, res_5);
                detail::writeField<u32>(self, 0x3c, 0x1u);
                mval_8 = res_5;
            } else {
                u32 val_7 = detail::readField<u32>(self, 0x40);
                mval_8 = val_7;
            }
            mval_9 = mval_8;
        }
        detail::writeField<u32>(detail::globalPtr(mval_9), 0x0, 0x23u);
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x02183430, &action_EnemyAreaInOutSendMessage_init__02183430);

bool action_EventDoorOpenAndClose_init__021a3778(ksys::act::ai::ActionBase* self,
                                                 sead::Heap* heap) {
    (void)heap;
    u32 res_1 = botw::abi::call<u32>(0x02163b78u, self);
    if (res_1 != 0x0u) {
        u32 val_2 = detail::readField<u32>(self, 0x24);
        detail::writeField<u8>(detail::globalPtr(val_2), 0x0, static_cast<u8>(0x0u));
        u32 val_3 = detail::readField<u32>(self, 0x28);
        detail::writeField<u8>(detail::globalPtr(val_3), 0x0, static_cast<u8>(0x0u));
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x021a3778, &action_EventDoorOpenAndClose_init__021a3778);

bool action_ExpandSensor_init__021cbcec(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, 0x100452ccu);
    u32 gval_6 = detail::readGlobal<u32>(0x10486ce0u);
    if (!(gval_6 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486cdcu), 0x0, 0x100452acu);
    }
    if (!(res_5 == 0x0u)) {
        u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0xc, 0x14, 0x10486cdcu);
        if (!(res_7 == 0x0u)) {
            if (!(res_5 == 0x0u)) {
                f32 fres_8 = botw::abi::call<f32>(0x03491480u, res_5);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, -3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, 3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, 3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x1c, -3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, 3.40282347e+38f);
                detail::writeField<f32>(stack_buf.ptr(), 0x18, -3.40282347e+38f);
                botw::abi::call<void>(0x0348c6c4u, res_5, detail::addOffset(stack_buf.ptr(), 0x8));
                f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                detail::writeField<f32>(
                    self, 0x90,
                    static_cast<f32>(
                        static_cast<f32>(
                            static_cast<f32>(static_cast<f32>(fval_10 - fval_11) * 0.5f) +
                            static_cast<f32>(static_cast<f32>(fval_10 - fval_11) * 0.5f)) -
                        fres_8));
                botw::abi::call<void>(0x03491488u, res_5, detail::addOffset(self, 0x74),
                                      detail::addOffset(self, 0x80));
                botw::abi::call<void>(0x0362a51cu, detail::addOffset(self, 0x20), 0x10549864u, heap,
                                      val_1, 1.0f, 1.0f);
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x021cbcec, &action_ExpandSensor_init__021cbcec);

bool action_ForceRagdollOffWaterFloatFreeze_init__021dfd14(ksys::act::ai::ActionBase* self,
                                                           sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0245f004u, self, heap);
    if (res_1 != 0x0u) {
        u32 val_2 = detail::readField<u32>(self, 0x40);
        detail::writeField<u32>(self, 0x44, 0x0u);
        u32 mval_39 = 0u;
        if (val_2 == 0x0u) {
            u32 gval_3 = detail::readGlobal<u32>(0x10487b54u);
            u32 gval_4 = detail::readGlobal<u32>(0x00000000u);
            if (!(gval_3 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x1004a280u);
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
            }
            mval_39 = gval_4;
        } else {
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
            u32 mval_37 = 0u;
            if (val_5 != 0x0u) {
                u32 gval_6 = detail::readGlobal<u32>(0x10487b54u);
                if (!(gval_6 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x1004a280u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0x0, 0xc, 0x10488774u);
                u32 mval_8 = 0u;
                if (res_7 != 0x0u) {
                    mval_8 = val_5;
                } else {
                    mval_8 = 0x0u;
                }
                u32 mval_16 = 0u;
                if (mval_8 != 0x0u) {
                    u32 val_9 = detail::readField<u32>(detail::globalPtr(mval_8), 0x80);
                    detail::writeField<u32>(detail::globalPtr(mval_8), 0x80, (val_9 + 0x1u));
                    detail::writeField<u32>(self, 0x44, val_2);
                    u32 gval_10 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
                    if (!(gval_10 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004a280u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_16 = val_11;
                } else {
                    u32 gval_12 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_13 = detail::readField<u32>(self, 0x44);
                    u32 val_14 = detail::readField<u32>(detail::globalPtr(val_13), 0x0);
                    if (!(gval_12 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004a280u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_16 = val_14;
                }
                mval_37 = mval_16;
            } else {
                u32 res_17 = botw::abi::call<u32>(0x0308e5a0u, 0x84u, heap, 0x4u);
                u32 mval_35 = 0u;
                if (res_17 == 0x0u) {
                    u32 gval_18 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_19 = detail::readField<u32>(self, 0x44);
                    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
                    if (!(gval_18 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004a280u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_35 = val_20;
                } else {
                    if (res_17 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_17), 0x0, 0x1004a230u);
                        if ((res_17 + 0x4u) != 0x0u) {
                            botw::abi::call<void>(0x0312496cu, (res_17 + 0x4u));
                            if (((res_17 + 0x4u) + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr(((res_17 + 0x4u) + 0x74u)),
                                                       0x0, static_cast<u8>(0x0u));
                            } else {
                                u32 res_22 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_22 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_22), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr((res_17 + 0x4u)), 0x78, 0x0u);
                        } else {
                            u32 res_23 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                            if (!(res_23 == 0x0u)) {
                                botw::abi::call<void>(0x0312496cu, res_23);
                                if ((res_23 + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(detail::globalPtr((res_23 + 0x74u)), 0x0,
                                                           static_cast<u8>(0x0u));
                                } else {
                                    u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_25 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_25), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_23), 0x78, 0x0u);
                            }
                        }
                    } else {
                        u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x80u);
                        if (!(res_26 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_26), 0x0, 0x1004a230u);
                            if ((res_26 + 0x4u) != 0x0u) {
                                botw::abi::call<void>(0x0312496cu, (res_26 + 0x4u));
                                if (((res_26 + 0x4u) + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(
                                        detail::globalPtr(((res_26 + 0x4u) + 0x74u)), 0x0,
                                        static_cast<u8>(0x0u));
                                } else {
                                    u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_28 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_28), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr((res_26 + 0x4u)), 0x78,
                                                        0x0u);
                            } else {
                                u32 res_29 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                                if (!(res_29 == 0x0u)) {
                                    botw::abi::call<void>(0x0312496cu, res_29);
                                    if ((res_29 + 0x74u) != 0x0u) {
                                        detail::writeField<u8>(detail::globalPtr((res_29 + 0x74u)),
                                                               0x0, static_cast<u8>(0x0u));
                                    } else {
                                        u32 res_31 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                        if (!(res_31 == 0x0u)) {
                                            detail::writeField<u8>(detail::globalPtr(res_31), 0x0,
                                                                   static_cast<u8>(0x0u));
                                        }
                                    }
                                    detail::writeField<u32>(detail::globalPtr(res_29), 0x78, 0x0u);
                                }
                            }
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_17), 0x80, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(res_17), 0x0, 0x1004a260u);
                    detail::writeField<u32>(detail::globalPtr(val_2), 0x0, res_17);
                    detail::writeField<u32>(self, 0x44, val_2);
                    u32 gval_32 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_33 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
                    if (!(gval_32 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004a280u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_35 = val_33;
                }
                mval_37 = mval_35;
            }
            mval_39 = mval_37;
        }
        u32 mval_42 = 0u;
        if (mval_39 == 0x0u) {
            mval_42 = 0x0u;
        } else {
            u32 res_40 = detail::vcallAt<u32>(detail::globalPtr(mval_39), 0x0, 0xc, 0x10488774u);
            u32 mval_41 = 0u;
            if (res_40 != 0x0u) {
                mval_41 = mval_39;
            } else {
                mval_41 = 0x0u;
            }
            mval_42 = mval_41;
        }
        if (!(mval_42 == 0x0u)) {
            if (!((mval_42 + 0x4u) == 0x0u)) {
                u8 flag_43 = detail::readField<u8>(detail::globalPtr((mval_42 + 0x4u)), 0x74);
                if (!((static_cast<u32>(flag_43) & 0x1u) != 0x0u)) {
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004a290u);
                    u8 flag_44 = detail::readField<u8>(detail::globalPtr((mval_42 + 0x4u)), 0x74);
                    if (!((static_cast<u32>(flag_44) & 0x1u) != 0x0u)) {
                        botw::abi::call<void>(0x03124a4cu, (mval_42 + 0x4u),
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, ((mval_42 + 0x4u) + 0x38u));
                        u8 flag_46 =
                            detail::readField<u8>(detail::globalPtr((mval_42 + 0x4u)), 0x74);
                        detail::writeField<u32>(detail::globalPtr((mval_42 + 0x4u)), 0x78, 0x0u);
                        detail::writeField<u8>(detail::globalPtr((mval_42 + 0x4u)), 0x74,
                                               static_cast<u8>((static_cast<u32>(flag_46) | 0x1u)));
                    }
                }
            }
        }
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x021dfd14, &action_ForceRagdollOffWaterFloatFreeze_init__021dfd14);

bool action_ForkAlwaysForceGetUp_init__021e4384(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x20);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        u32 val_3 = detail::readField<u32>(self, 0x10);
        detail::writeField<u32>(self, 0x54, 0x0u);
        u32 mval_40 = 0u;
        if (val_3 == 0x0u) {
            u32 gval_4 = detail::readGlobal<u32>(0x10487b54u);
            u32 gval_5 = detail::readGlobal<u32>(0x00000000u);
            if (!(gval_4 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x1004b430u);
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
            }
            mval_40 = gval_5;
        } else {
            u32 val_6 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
            u32 mval_38 = 0u;
            if (val_6 != 0x0u) {
                u32 gval_7 = detail::readGlobal<u32>(0x10487b54u);
                if (!(gval_7 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x1004b430u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_6), 0x0, 0xc, 0x10488774u);
                u32 mval_9 = 0u;
                if (res_8 != 0x0u) {
                    mval_9 = val_6;
                } else {
                    mval_9 = 0x0u;
                }
                u32 mval_17 = 0u;
                if (mval_9 != 0x0u) {
                    u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_9), 0x80);
                    detail::writeField<u32>(detail::globalPtr(mval_9), 0x80, (val_10 + 0x1u));
                    detail::writeField<u32>(self, 0x54, val_3);
                    u32 gval_11 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
                    if (!(gval_11 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004b430u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_17 = val_12;
                } else {
                    u32 gval_13 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_14 = detail::readField<u32>(self, 0x54);
                    u32 val_15 = detail::readField<u32>(detail::globalPtr(val_14), 0x0);
                    if (!(gval_13 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004b430u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_17 = val_15;
                }
                mval_38 = mval_17;
            } else {
                u32 res_18 = botw::abi::call<u32>(0x0308e5a0u, 0x84u, heap, 0x4u);
                u32 mval_36 = 0u;
                if (res_18 == 0x0u) {
                    u32 gval_19 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_20 = detail::readField<u32>(self, 0x54);
                    u32 val_21 = detail::readField<u32>(detail::globalPtr(val_20), 0x0);
                    if (!(gval_19 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004b430u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_36 = val_21;
                } else {
                    if (res_18 != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr(res_18), 0x0, 0x1004b3e0u);
                        if ((res_18 + 0x4u) != 0x0u) {
                            botw::abi::call<void>(0x0312496cu, (res_18 + 0x4u));
                            if (((res_18 + 0x4u) + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr(((res_18 + 0x4u) + 0x74u)),
                                                       0x0, static_cast<u8>(0x0u));
                            } else {
                                u32 res_23 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_23 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_23), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr((res_18 + 0x4u)), 0x78, 0x0u);
                        } else {
                            u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                            if (!(res_24 == 0x0u)) {
                                botw::abi::call<void>(0x0312496cu, res_24);
                                if ((res_24 + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(detail::globalPtr((res_24 + 0x74u)), 0x0,
                                                           static_cast<u8>(0x0u));
                                } else {
                                    u32 res_26 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_26 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_26), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_24), 0x78, 0x0u);
                            }
                        }
                    } else {
                        u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x80u);
                        if (!(res_27 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_27), 0x0, 0x1004b3e0u);
                            if ((res_27 + 0x4u) != 0x0u) {
                                botw::abi::call<void>(0x0312496cu, (res_27 + 0x4u));
                                if (((res_27 + 0x4u) + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(
                                        detail::globalPtr(((res_27 + 0x4u) + 0x74u)), 0x0,
                                        static_cast<u8>(0x0u));
                                } else {
                                    u32 res_29 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_29 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_29), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr((res_27 + 0x4u)), 0x78,
                                                        0x0u);
                            } else {
                                u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                                if (!(res_30 == 0x0u)) {
                                    botw::abi::call<void>(0x0312496cu, res_30);
                                    if ((res_30 + 0x74u) != 0x0u) {
                                        detail::writeField<u8>(detail::globalPtr((res_30 + 0x74u)),
                                                               0x0, static_cast<u8>(0x0u));
                                    } else {
                                        u32 res_32 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                        if (!(res_32 == 0x0u)) {
                                            detail::writeField<u8>(detail::globalPtr(res_32), 0x0,
                                                                   static_cast<u8>(0x0u));
                                        }
                                    }
                                    detail::writeField<u32>(detail::globalPtr(res_30), 0x78, 0x0u);
                                }
                            }
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_18), 0x80, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(res_18), 0x0, 0x1004b410u);
                    detail::writeField<u32>(detail::globalPtr(val_3), 0x0, res_18);
                    detail::writeField<u32>(self, 0x54, val_3);
                    u32 gval_33 = detail::readGlobal<u32>(0x10487b54u);
                    u32 val_34 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
                    if (!(gval_33 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c,
                                                0x1004b430u);
                        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                    }
                    mval_36 = val_34;
                }
                mval_38 = mval_36;
            }
            mval_40 = mval_38;
        }
        u32 mval_43 = 0u;
        if (mval_40 == 0x0u) {
            mval_43 = 0x0u;
        } else {
            u32 res_41 = detail::vcallAt<u32>(detail::globalPtr(mval_40), 0x0, 0xc, 0x10488774u);
            u32 mval_42 = 0u;
            if (res_41 != 0x0u) {
                mval_42 = mval_40;
            } else {
                mval_42 = 0x0u;
            }
            mval_43 = mval_42;
        }
        if (!(mval_43 == 0x0u)) {
            if (!((mval_43 + 0x4u) == 0x0u)) {
                u8 flag_44 = detail::readField<u8>(detail::globalPtr((mval_43 + 0x4u)), 0x74);
                if (!((static_cast<u32>(flag_44) & 0x1u) != 0x0u)) {
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004b440u);
                    u8 flag_45 = detail::readField<u8>(detail::globalPtr((mval_43 + 0x4u)), 0x74);
                    if (!((static_cast<u32>(flag_45) & 0x1u) != 0x0u)) {
                        botw::abi::call<void>(0x03124a4cu, (mval_43 + 0x4u),
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, ((mval_43 + 0x4u) + 0x38u));
                        u8 flag_47 =
                            detail::readField<u8>(detail::globalPtr((mval_43 + 0x4u)), 0x74);
                        detail::writeField<u32>(detail::globalPtr((mval_43 + 0x4u)), 0x78, 0x0u);
                        detail::writeField<u8>(detail::globalPtr((mval_43 + 0x4u)), 0x74,
                                               static_cast<u8>((static_cast<u32>(flag_47) | 0x1u)));
                    }
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x021e4384, &action_ForkAlwaysForceGetUp_init__021e4384);

bool action_ForkEmitShockWave_init__02201940(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x10051ad0u);
    }
    if (val_2 == 0x0u) {
        u32 res_3 = botw::abi::call<u32>(0x02201534u, self);
        botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x4c), res_3, 0x0u);
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (res_4 == 0x0u) {
            u32 res_5 = botw::abi::call<u32>(0x02201534u, self);
            botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x4c), res_5, 0x0u);
        } else {
            if (val_2 == 0x0u) {
                u32 res_6 = botw::abi::call<u32>(0x02201534u, self);
                botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x4c), res_6, 0x0u);
            } else {
                botw::abi::call<void>(0x03126af4u, (val_2 + 0xbf0u), detail::addOffset(self, 0x40),
                                      heap);
                u32 res_8 = botw::abi::call<u32>(0x031271f0u, (val_2 + 0xbf0u),
                                                 detail::addOffset(self, 0x40));
                u32 res_9 = botw::abi::call<u32>(0x0378da88u, res_8);
                if (res_9 != 0x0u) {
                    u32 res_10 = botw::abi::call<u32>(0x031271f0u, (val_2 + 0xbf0u),
                                                      detail::addOffset(self, 0x40));
                    u32 val_11 = detail::readField<u32>(self, 0x0);
                    u32 res_12 = botw::abi::call<u32>(0x0378de50u, res_10, 0x0u, val_11);
                    u32 gval_13 = detail::readGlobal<u32>(0x10485cd8u);
                    if (!(gval_13 != 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10051a80u);
                    }
                    u32 mval_16 = 0u;
                    if (res_12 == 0x0u) {
                        mval_16 = 0x0u;
                    } else {
                        u32 res_14 =
                            detail::vcallAt<u32>(detail::globalPtr(res_12), 0xe8, 0xc, 0x10485cdcu);
                        u32 mval_15 = 0u;
                        if (res_14 != 0x0u) {
                            mval_15 = res_12;
                        } else {
                            mval_15 = 0x0u;
                        }
                        mval_16 = mval_15;
                    }
                    u32 res_17 = botw::abi::call<u32>(0x0220177cu, self, mval_16);
                    if (!(res_17 != 0x0u)) {
                        u32 res_18 = botw::abi::call<u32>(0x02201534u, self);
                        botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x4c), res_18,
                                              0x0u);
                    }
                } else {
                    u32 res_19 = botw::abi::call<u32>(0x02201534u, self);
                    if (!(res_19 == 0x0u)) {
                        botw::abi::call<void>(0x03126e5cu, (val_2 + 0xbf0u),
                                              detail::addOffset(self, 0x40), res_19);
                    }
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x02201940, &action_ForkEmitShockWave_init__02201940);

bool action_ForkGanonBeastBeamShoot_init__022081f4(ksys::act::ai::ActionBase* self,
                                                   sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x30);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_4);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    if (!(static_cast<f64>(static_cast<f32>(
              std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                       static_cast<f64>(static_cast<f32>(
                           std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                    static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))) >
          static_cast<f64>(0.0f))) {
    } else {
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(
            stack_buf.ptr(), 0x10,
            static_cast<f32>(
                fval_8 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0x8,
            static_cast<f32>(
                fval_9 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            stack_buf.ptr(), 0xc,
            static_cast<f32>(
                fval_10 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_5 * fval_5))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                         static_cast<f64>(static_cast<f32>(fval_5 * fval_5)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>(
                            (1.0 /
                             std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                 static_cast<f64>(fval_7), static_cast<f64>(fval_7),
                                 static_cast<f64>(static_cast<f32>(std::fma(
                                     static_cast<f64>(fval_6), static_cast<f64>(fval_6),
                                     static_cast<f64>(static_cast<f32>(fval_5 * fval_5))))))))))) *
                        0.5f))));
    }
    u32 val_13 = detail::readField<u32>(self, 0x10);
    u32 val_14 = detail::readField<u32>(self, 0x2c);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
    botw::abi::call<void>(0x02b13ac8u, detail::addOffset(self, 0x34), heap,
                          detail::addOffset(self, 0x24), detail::addOffset(self, 0x1c),
                          detail::addOffset(self, 0x14), val_14,
                          detail::addOffset(stack_buf.ptr(), 0x8), 0xffffffffu, fval_15, 250.0f);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
    return true;
}
BOTW_EXPORT(0x022081f4, &action_ForkGanonBeastBeamShoot_init__022081f4);

bool action_ForkIgniteCarriedActor_init__0220e8b8(ksys::act::ai::ActionBase* self,
                                                  sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0221d9ecu, self);
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 res_2 =
            detail::vcallWithThis<u32>(self, 0x20, 0x3c, detail::addOffset(self, 0x18), heap);
        if (res_2 != 0x0u) {
            return true;
        } else {
            return false;
        }
    }
}
BOTW_EXPORT(0x0220e8b8, &action_ForkIgniteCarriedActor_init__0220e8b8);

bool action_ForkOctarockEnterReloadWig_init__02218f04(ksys::act::ai::ActionBase* self,
                                                      sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0221d9ecu, self);
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 res_2 =
            detail::vcallWithThis<u32>(self, 0x28, 0x3c, detail::addOffset(self, 0x20), heap);
        if (res_2 != 0x0u) {
            return true;
        } else {
            return false;
        }
    }
}
BOTW_EXPORT(0x02218f04, &action_ForkOctarockEnterReloadWig_init__02218f04);

bool action_ForkRagdollOff_init__0221af10(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x14);
    detail::writeField<u32>(self, 0x18, 0x0u);
    u32 mval_38 = 0u;
    if (val_1 == 0x0u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487b54u);
        u32 gval_3 = detail::readGlobal<u32>(0x00000000u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x100583a8u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
        }
        mval_38 = gval_3;
    } else {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        u32 mval_36 = 0u;
        if (val_4 != 0x0u) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487b54u);
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x100583a8u);
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
            }
            u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x10488774u);
            u32 mval_7 = 0u;
            if (res_6 != 0x0u) {
                mval_7 = val_4;
            } else {
                mval_7 = 0x0u;
            }
            u32 mval_15 = 0u;
            if (mval_7 != 0x0u) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(mval_7), 0x80);
                detail::writeField<u32>(detail::globalPtr(mval_7), 0x80, (val_8 + 0x1u));
                detail::writeField<u32>(self, 0x18, val_1);
                u32 gval_9 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_9 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x100583a8u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_10;
            } else {
                u32 gval_11 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_12 = detail::readField<u32>(self, 0x18);
                u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
                if (!(gval_11 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x100583a8u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_13;
            }
            mval_36 = mval_15;
        } else {
            u32 res_16 = botw::abi::call<u32>(0x0308e5a0u, 0x84u, heap, 0x4u);
            u32 mval_34 = 0u;
            if (res_16 == 0x0u) {
                u32 gval_17 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_18 = detail::readField<u32>(self, 0x18);
                u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
                if (!(gval_17 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x100583a8u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_19;
            } else {
                if (res_16 != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10058358u);
                    if ((res_16 + 0x4u) != 0x0u) {
                        botw::abi::call<void>(0x0312496cu, (res_16 + 0x4u));
                        if (((res_16 + 0x4u) + 0x74u) != 0x0u) {
                            detail::writeField<u8>(detail::globalPtr(((res_16 + 0x4u) + 0x74u)),
                                                   0x0, static_cast<u8>(0x0u));
                        } else {
                            u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                            if (!(res_21 == 0x0u)) {
                                detail::writeField<u8>(detail::globalPtr(res_21), 0x0,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr((res_16 + 0x4u)), 0x78, 0x0u);
                    } else {
                        u32 res_22 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                        if (!(res_22 == 0x0u)) {
                            botw::abi::call<void>(0x0312496cu, res_22);
                            if ((res_22 + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr((res_22 + 0x74u)), 0x0,
                                                       static_cast<u8>(0x0u));
                            } else {
                                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_24 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_24), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_22), 0x78, 0x0u);
                        }
                    }
                } else {
                    u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0x80u);
                    if (!(res_25 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_25), 0x0, 0x10058358u);
                        if ((res_25 + 0x4u) != 0x0u) {
                            botw::abi::call<void>(0x0312496cu, (res_25 + 0x4u));
                            if (((res_25 + 0x4u) + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr(((res_25 + 0x4u) + 0x74u)),
                                                       0x0, static_cast<u8>(0x0u));
                            } else {
                                u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_27 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_27), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr((res_25 + 0x4u)), 0x78, 0x0u);
                        } else {
                            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                            if (!(res_28 == 0x0u)) {
                                botw::abi::call<void>(0x0312496cu, res_28);
                                if ((res_28 + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(detail::globalPtr((res_28 + 0x74u)), 0x0,
                                                           static_cast<u8>(0x0u));
                                } else {
                                    u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_30 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_30), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_28), 0x78, 0x0u);
                            }
                        }
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_16), 0x80, 0x1u);
                detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10058388u);
                detail::writeField<u32>(detail::globalPtr(val_1), 0x0, res_16);
                detail::writeField<u32>(self, 0x18, val_1);
                u32 gval_31 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_32 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_31 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x100583a8u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_32;
            }
            mval_36 = mval_34;
        }
        mval_38 = mval_36;
    }
    u32 mval_41 = 0u;
    if (mval_38 == 0x0u) {
        mval_41 = 0x0u;
    } else {
        u32 res_39 = detail::vcallAt<u32>(detail::globalPtr(mval_38), 0x0, 0xc, 0x10488774u);
        u32 mval_40 = 0u;
        if (res_39 != 0x0u) {
            mval_40 = mval_38;
        } else {
            mval_40 = 0x0u;
        }
        mval_41 = mval_40;
    }
    if (!(mval_41 == 0x0u)) {
        if (!((mval_41 + 0x4u) == 0x0u)) {
            u8 flag_42 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
            if (!((static_cast<u32>(flag_42) & 0x1u) != 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100583b8u);
                u8 flag_43 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                if (!((static_cast<u32>(flag_43) & 0x1u) != 0x0u)) {
                    botw::abi::call<void>(0x03124a4cu, (mval_41 + 0x4u),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, ((mval_41 + 0x4u) + 0x38u));
                    u8 flag_45 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                    detail::writeField<u32>(detail::globalPtr((mval_41 + 0x4u)), 0x78, 0x0u);
                    detail::writeField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74,
                                           static_cast<u8>((static_cast<u32>(flag_45) | 0x1u)));
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x0221af10, &action_ForkRagdollOff_init__0221af10);

bool action_Freeze_init__02231b00(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x34);
    detail::writeField<u32>(self, 0x38, 0x0u);
    u32 mval_38 = 0u;
    if (val_1 == 0x0u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487b54u);
        u32 gval_3 = detail::readGlobal<u32>(0x00000000u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x1005d1ccu);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
        }
        mval_38 = gval_3;
    } else {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        u32 mval_36 = 0u;
        if (val_4 != 0x0u) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487b54u);
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x1005d1ccu);
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
            }
            u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x10488774u);
            u32 mval_7 = 0u;
            if (res_6 != 0x0u) {
                mval_7 = val_4;
            } else {
                mval_7 = 0x0u;
            }
            u32 mval_15 = 0u;
            if (mval_7 != 0x0u) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(mval_7), 0x80);
                detail::writeField<u32>(detail::globalPtr(mval_7), 0x80, (val_8 + 0x1u));
                detail::writeField<u32>(self, 0x38, val_1);
                u32 gval_9 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_9 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x1005d1ccu);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_10;
            } else {
                u32 gval_11 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_12 = detail::readField<u32>(self, 0x38);
                u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
                if (!(gval_11 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x1005d1ccu);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_13;
            }
            mval_36 = mval_15;
        } else {
            u32 res_16 = botw::abi::call<u32>(0x0308e5a0u, 0x84u, heap, 0x4u);
            u32 mval_34 = 0u;
            if (res_16 == 0x0u) {
                u32 gval_17 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_18 = detail::readField<u32>(self, 0x38);
                u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
                if (!(gval_17 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x1005d1ccu);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_19;
            } else {
                if (res_16 != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x1005d17cu);
                    if ((res_16 + 0x4u) != 0x0u) {
                        botw::abi::call<void>(0x0312496cu, (res_16 + 0x4u));
                        if (((res_16 + 0x4u) + 0x74u) != 0x0u) {
                            detail::writeField<u8>(detail::globalPtr(((res_16 + 0x4u) + 0x74u)),
                                                   0x0, static_cast<u8>(0x0u));
                        } else {
                            u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                            if (!(res_21 == 0x0u)) {
                                detail::writeField<u8>(detail::globalPtr(res_21), 0x0,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr((res_16 + 0x4u)), 0x78, 0x0u);
                    } else {
                        u32 res_22 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                        if (!(res_22 == 0x0u)) {
                            botw::abi::call<void>(0x0312496cu, res_22);
                            if ((res_22 + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr((res_22 + 0x74u)), 0x0,
                                                       static_cast<u8>(0x0u));
                            } else {
                                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_24 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_24), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_22), 0x78, 0x0u);
                        }
                    }
                } else {
                    u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0x80u);
                    if (!(res_25 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_25), 0x0, 0x1005d17cu);
                        if ((res_25 + 0x4u) != 0x0u) {
                            botw::abi::call<void>(0x0312496cu, (res_25 + 0x4u));
                            if (((res_25 + 0x4u) + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr(((res_25 + 0x4u) + 0x74u)),
                                                       0x0, static_cast<u8>(0x0u));
                            } else {
                                u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_27 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_27), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr((res_25 + 0x4u)), 0x78, 0x0u);
                        } else {
                            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                            if (!(res_28 == 0x0u)) {
                                botw::abi::call<void>(0x0312496cu, res_28);
                                if ((res_28 + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(detail::globalPtr((res_28 + 0x74u)), 0x0,
                                                           static_cast<u8>(0x0u));
                                } else {
                                    u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_30 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_30), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_28), 0x78, 0x0u);
                            }
                        }
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_16), 0x80, 0x1u);
                detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x1005d1acu);
                detail::writeField<u32>(detail::globalPtr(val_1), 0x0, res_16);
                detail::writeField<u32>(self, 0x38, val_1);
                u32 gval_31 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_32 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_31 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x1005d1ccu);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_32;
            }
            mval_36 = mval_34;
        }
        mval_38 = mval_36;
    }
    u32 mval_41 = 0u;
    if (mval_38 == 0x0u) {
        mval_41 = 0x0u;
    } else {
        u32 res_39 = detail::vcallAt<u32>(detail::globalPtr(mval_38), 0x0, 0xc, 0x10488774u);
        u32 mval_40 = 0u;
        if (res_39 != 0x0u) {
            mval_40 = mval_38;
        } else {
            mval_40 = 0x0u;
        }
        mval_41 = mval_40;
    }
    if (!(mval_41 == 0x0u)) {
        if (!((mval_41 + 0x4u) == 0x0u)) {
            u8 flag_42 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
            if (!((static_cast<u32>(flag_42) & 0x1u) != 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1005d1dcu);
                u8 flag_43 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                if (!((static_cast<u32>(flag_43) & 0x1u) != 0x0u)) {
                    botw::abi::call<void>(0x03124a4cu, (mval_41 + 0x4u),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, ((mval_41 + 0x4u) + 0x38u));
                    u8 flag_45 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                    detail::writeField<u32>(detail::globalPtr((mval_41 + 0x4u)), 0x78, 0x0u);
                    detail::writeField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74,
                                           static_cast<u8>((static_cast<u32>(flag_45) | 0x1u)));
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x02231b00, &action_Freeze_init__02231b00);

bool action_GetUpBase_init__02254d80(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0xec);
    detail::writeField<u32>(self, 0xe8, 0x0u);
    u32 mval_38 = 0u;
    if (val_1 == 0x0u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487b54u);
        u32 gval_3 = detail::readGlobal<u32>(0x00000000u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10062d50u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
        }
        mval_38 = gval_3;
    } else {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        u32 mval_36 = 0u;
        if (val_4 != 0x0u) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487b54u);
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x10062d50u);
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
            }
            u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x10488774u);
            u32 mval_7 = 0u;
            if (res_6 != 0x0u) {
                mval_7 = val_4;
            } else {
                mval_7 = 0x0u;
            }
            u32 mval_15 = 0u;
            if (mval_7 != 0x0u) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(mval_7), 0x80);
                detail::writeField<u32>(detail::globalPtr(mval_7), 0x80, (val_8 + 0x1u));
                detail::writeField<u32>(self, 0xe8, val_1);
                u32 gval_9 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_9 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10062d50u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_10;
            } else {
                u32 gval_11 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_12 = detail::readField<u32>(self, 0xe8);
                u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
                if (!(gval_11 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10062d50u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_13;
            }
            mval_36 = mval_15;
        } else {
            u32 res_16 = botw::abi::call<u32>(0x0308e5a0u, 0x84u, heap, 0x4u);
            u32 mval_34 = 0u;
            if (res_16 == 0x0u) {
                u32 gval_17 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_18 = detail::readField<u32>(self, 0xe8);
                u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
                if (!(gval_17 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10062d50u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_19;
            } else {
                if (res_16 != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10062d00u);
                    if ((res_16 + 0x4u) != 0x0u) {
                        botw::abi::call<void>(0x0312496cu, (res_16 + 0x4u));
                        if (((res_16 + 0x4u) + 0x74u) != 0x0u) {
                            detail::writeField<u8>(detail::globalPtr(((res_16 + 0x4u) + 0x74u)),
                                                   0x0, static_cast<u8>(0x0u));
                        } else {
                            u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                            if (!(res_21 == 0x0u)) {
                                detail::writeField<u8>(detail::globalPtr(res_21), 0x0,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr((res_16 + 0x4u)), 0x78, 0x0u);
                    } else {
                        u32 res_22 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                        if (!(res_22 == 0x0u)) {
                            botw::abi::call<void>(0x0312496cu, res_22);
                            if ((res_22 + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr((res_22 + 0x74u)), 0x0,
                                                       static_cast<u8>(0x0u));
                            } else {
                                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_24 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_24), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_22), 0x78, 0x0u);
                        }
                    }
                } else {
                    u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0x80u);
                    if (!(res_25 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_25), 0x0, 0x10062d00u);
                        if ((res_25 + 0x4u) != 0x0u) {
                            botw::abi::call<void>(0x0312496cu, (res_25 + 0x4u));
                            if (((res_25 + 0x4u) + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr(((res_25 + 0x4u) + 0x74u)),
                                                       0x0, static_cast<u8>(0x0u));
                            } else {
                                u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_27 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_27), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr((res_25 + 0x4u)), 0x78, 0x0u);
                        } else {
                            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                            if (!(res_28 == 0x0u)) {
                                botw::abi::call<void>(0x0312496cu, res_28);
                                if ((res_28 + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(detail::globalPtr((res_28 + 0x74u)), 0x0,
                                                           static_cast<u8>(0x0u));
                                } else {
                                    u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_30 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_30), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_28), 0x78, 0x0u);
                            }
                        }
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_16), 0x80, 0x1u);
                detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10062d30u);
                detail::writeField<u32>(detail::globalPtr(val_1), 0x0, res_16);
                detail::writeField<u32>(self, 0xe8, val_1);
                u32 gval_31 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_32 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_31 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10062d50u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_32;
            }
            mval_36 = mval_34;
        }
        mval_38 = mval_36;
    }
    u32 mval_41 = 0u;
    if (mval_38 == 0x0u) {
        mval_41 = 0x0u;
    } else {
        u32 res_39 = detail::vcallAt<u32>(detail::globalPtr(mval_38), 0x0, 0xc, 0x10488774u);
        u32 mval_40 = 0u;
        if (res_39 != 0x0u) {
            mval_40 = mval_38;
        } else {
            mval_40 = 0x0u;
        }
        mval_41 = mval_40;
    }
    if (!(mval_41 == 0x0u)) {
        if (!((mval_41 + 0x4u) == 0x0u)) {
            u8 flag_42 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
            if (!((static_cast<u32>(flag_42) & 0x1u) != 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10062d64u);
                u8 flag_43 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                if (!((static_cast<u32>(flag_43) & 0x1u) != 0x0u)) {
                    botw::abi::call<void>(0x03124a4cu, (mval_41 + 0x4u),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, ((mval_41 + 0x4u) + 0x38u));
                    u8 flag_45 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                    detail::writeField<u32>(detail::globalPtr((mval_41 + 0x4u)), 0x78, 0x0u);
                    detail::writeField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74,
                                           static_cast<u8>((static_cast<u32>(flag_45) | 0x1u)));
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x02254d80, &action_GetUpBase_init__02254d80);

bool action_GuardianMiniPracticeFlagSet_init__022743d0(ksys::act::ai::ActionBase* self,
                                                       sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x0, 0x4u);
    return true;
}
BOTW_EXPORT(0x022743d0, &action_GuardianMiniPracticeFlagSet_init__022743d0);

bool action_IgniteGrabAndShoot_init__022a3498(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 res_1 = detail::vcallWithThis<u32>(self, 0x1c, 0x3c, detail::addOffset(self, 0x14));
    if (res_1 == 0x0u) {
        return false;
    } else {
        u32 res_2 =
            detail::vcallWithThis<u32>(self, 0x38, 0x3c, detail::addOffset(self, 0x30), heap);
        if (res_2 != 0x0u) {
            return true;
        } else {
            return false;
        }
    }
}
BOTW_EXPORT(0x022a3498, &action_IgniteGrabAndShoot_init__022a3498);

bool action_PulleyChainASControl_init__02366668(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    (void)heap;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02366528u, self);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
    return true;
}
BOTW_EXPORT(0x02366668, &action_PulleyChainASControl_init__02366668);

bool action_Ragdoll_init__0236adf8(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0xa8);
    detail::writeField<u32>(self, 0x98, 0x0u);
    u32 mval_38 = 0u;
    if (val_1 == 0x0u) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487b54u);
        u32 gval_3 = detail::readGlobal<u32>(0x00000000u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10090fd0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
        }
        mval_38 = gval_3;
    } else {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        u32 mval_36 = 0u;
        if (val_4 != 0x0u) {
            u32 gval_5 = detail::readGlobal<u32>(0x10487b54u);
            if (!(gval_5 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10488774u), 0x0, 0x10090fd0u);
                detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
            }
            u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0x0, 0xc, 0x10488774u);
            u32 mval_7 = 0u;
            if (res_6 != 0x0u) {
                mval_7 = val_4;
            } else {
                mval_7 = 0x0u;
            }
            u32 mval_15 = 0u;
            if (mval_7 != 0x0u) {
                u32 val_8 = detail::readField<u32>(detail::globalPtr(mval_7), 0x80);
                detail::writeField<u32>(detail::globalPtr(mval_7), 0x80, (val_8 + 0x1u));
                detail::writeField<u32>(self, 0x98, val_1);
                u32 gval_9 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_9 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10090fd0u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_10;
            } else {
                u32 gval_11 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_12 = detail::readField<u32>(self, 0x98);
                u32 val_13 = detail::readField<u32>(detail::globalPtr(val_12), 0x0);
                if (!(gval_11 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10090fd0u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_15 = val_13;
            }
            mval_36 = mval_15;
        } else {
            u32 res_16 = botw::abi::call<u32>(0x0308e5a0u, 0x84u, heap, 0x4u);
            u32 mval_34 = 0u;
            if (res_16 == 0x0u) {
                u32 gval_17 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_18 = detail::readField<u32>(self, 0x98);
                u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x0);
                if (!(gval_17 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10090fd0u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_19;
            } else {
                if (res_16 != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10090f80u);
                    if ((res_16 + 0x4u) != 0x0u) {
                        botw::abi::call<void>(0x0312496cu, (res_16 + 0x4u));
                        if (((res_16 + 0x4u) + 0x74u) != 0x0u) {
                            detail::writeField<u8>(detail::globalPtr(((res_16 + 0x4u) + 0x74u)),
                                                   0x0, static_cast<u8>(0x0u));
                        } else {
                            u32 res_21 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                            if (!(res_21 == 0x0u)) {
                                detail::writeField<u8>(detail::globalPtr(res_21), 0x0,
                                                       static_cast<u8>(0x0u));
                            }
                        }
                        detail::writeField<u32>(detail::globalPtr((res_16 + 0x4u)), 0x78, 0x0u);
                    } else {
                        u32 res_22 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                        if (!(res_22 == 0x0u)) {
                            botw::abi::call<void>(0x0312496cu, res_22);
                            if ((res_22 + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr((res_22 + 0x74u)), 0x0,
                                                       static_cast<u8>(0x0u));
                            } else {
                                u32 res_24 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_24 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_24), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr(res_22), 0x78, 0x0u);
                        }
                    }
                } else {
                    u32 res_25 = botw::abi::call<u32>(0x0308e578u, 0x80u);
                    if (!(res_25 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_25), 0x0, 0x10090f80u);
                        if ((res_25 + 0x4u) != 0x0u) {
                            botw::abi::call<void>(0x0312496cu, (res_25 + 0x4u));
                            if (((res_25 + 0x4u) + 0x74u) != 0x0u) {
                                detail::writeField<u8>(detail::globalPtr(((res_25 + 0x4u) + 0x74u)),
                                                       0x0, static_cast<u8>(0x0u));
                            } else {
                                u32 res_27 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                if (!(res_27 == 0x0u)) {
                                    detail::writeField<u8>(detail::globalPtr(res_27), 0x0,
                                                           static_cast<u8>(0x0u));
                                }
                            }
                            detail::writeField<u32>(detail::globalPtr((res_25 + 0x4u)), 0x78, 0x0u);
                        } else {
                            u32 res_28 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
                            if (!(res_28 == 0x0u)) {
                                botw::abi::call<void>(0x0312496cu, res_28);
                                if ((res_28 + 0x74u) != 0x0u) {
                                    detail::writeField<u8>(detail::globalPtr((res_28 + 0x74u)), 0x0,
                                                           static_cast<u8>(0x0u));
                                } else {
                                    u32 res_30 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                                    if (!(res_30 == 0x0u)) {
                                        detail::writeField<u8>(detail::globalPtr(res_30), 0x0,
                                                               static_cast<u8>(0x0u));
                                    }
                                }
                                detail::writeField<u32>(detail::globalPtr(res_28), 0x78, 0x0u);
                            }
                        }
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_16), 0x80, 0x1u);
                detail::writeField<u32>(detail::globalPtr(res_16), 0x0, 0x10090fb0u);
                detail::writeField<u32>(detail::globalPtr(val_1), 0x0, res_16);
                detail::writeField<u32>(self, 0x98, val_1);
                u32 gval_31 = detail::readGlobal<u32>(0x10487b54u);
                u32 val_32 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
                if (!(gval_31 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10490000u), -0x788c, 0x10090fd0u);
                    detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x7b54, 0x1u);
                }
                mval_34 = val_32;
            }
            mval_36 = mval_34;
        }
        mval_38 = mval_36;
    }
    u32 mval_41 = 0u;
    if (mval_38 == 0x0u) {
        mval_41 = 0x0u;
    } else {
        u32 res_39 = detail::vcallAt<u32>(detail::globalPtr(mval_38), 0x0, 0xc, 0x10488774u);
        u32 mval_40 = 0u;
        if (res_39 != 0x0u) {
            mval_40 = mval_38;
        } else {
            mval_40 = 0x0u;
        }
        mval_41 = mval_40;
    }
    if (!(mval_41 == 0x0u)) {
        if (!((mval_41 + 0x4u) == 0x0u)) {
            u8 flag_42 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
            if (!((static_cast<u32>(flag_42) & 0x1u) != 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10090fe8u);
                u8 flag_43 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                if (!((static_cast<u32>(flag_43) & 0x1u) != 0x0u)) {
                    botw::abi::call<void>(0x03124a4cu, (mval_41 + 0x4u),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    botw::abi::call<void>(0x03c6fe5cu, 0x10549864u, ((mval_41 + 0x4u) + 0x38u));
                    u8 flag_45 = detail::readField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74);
                    detail::writeField<u32>(detail::globalPtr((mval_41 + 0x4u)), 0x78, 0x0u);
                    detail::writeField<u8>(detail::globalPtr((mval_41 + 0x4u)), 0x74,
                                           static_cast<u8>((static_cast<u32>(flag_45) | 0x1u)));
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x0236adf8, &action_Ragdoll_init__0236adf8);

bool action_RemainsWindBarrier_init__023834fc(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x0308e5a0u, 0x70u, heap, 0x4u);
    u32 mval_3 = 0u;
    if (res_1 == 0x0u) {
        mval_3 = res_1;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0312534cu, res_1);
        mval_3 = res_2;
    }
    detail::writeField<u32>(self, 0x18, mval_3);
    return true;
}
BOTW_EXPORT(0x023834fc, &action_RemainsWindBarrier_init__023834fc);

bool action_ShelterFromRain_init__023ac724(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    u32 mval_3 = 0u;
    if (heap != nullptr) {
        mval_3 = detail::guestAddrOf(heap);
    } else {
        u32 gval_1 = detail::readGlobal<u32>(0x1046c8b0u);
        u32 res_2 = botw::abi::call<u32>(0x030aa1acu, gval_1);
        mval_3 = res_2;
    }
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(mval_3), 0xc, 0x34, 0x8u, 0x4u);
    u32 mval_8 = 0u;
    if (res_4 == 0x0u) {
        u32 val_5 = detail::readField<u32>(self, 0x24);
        mval_8 = val_5;
    } else {
        if (!(res_4 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x38u);
            detail::writeField<u8>(detail::globalPtr(res_4), 0x4, static_cast<u8>(0x0u));
        }
        u32 mval_7 = 0u;
        if (res_4 != 0x0u) {
            detail::writeField<u32>(self, 0x20, 0x1u);
            detail::writeField<u32>(self, 0x24, res_4);
            mval_7 = res_4;
        } else {
            u32 val_6 = detail::readField<u32>(self, 0x24);
            mval_7 = val_6;
        }
        mval_8 = mval_7;
    }
    detail::writeField<u32>(detail::globalPtr(mval_8), 0x0, 0x24u);
    return true;
}
BOTW_EXPORT(0x023ac724, &action_ShelterFromRain_init__023ac724);

bool action_SiteBossSwordAfterImageMove_init__023da2e4(ksys::act::ai::ActionBase* self,
                                                       sead::Heap* heap) {
    (void)heap;
    u32 val_1 = detail::readField<u32>(self, 0x18);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x0,
                            detail::guestAddrOf(detail::addOffset(self, 0x44)));
    return true;
}
BOTW_EXPORT(0x023da2e4, &action_SiteBossSwordAfterImageMove_init__023da2e4);

bool action_SiteBossSwordShieldRepair_init__023e2728(ksys::act::ai::ActionBase* self,
                                                     sead::Heap* heap) {
    (void)heap;
    detail::writeField<u32>(self, 0x28, 0x0u);
    return true;
}
BOTW_EXPORT(0x023e2728, &action_SiteBossSwordShieldRepair_init__023e2728);

bool action_SetQuestStepAction_init__032bb1e4(ksys::act::ai::ActionBase* self, sead::Heap* heap) {
    (void)self;
    (void)heap;
    return true;
}
BOTW_EXPORT(0x032bb1e4, &action_SetQuestStepAction_init__032bb1e4);

bool action_DemoTriggerToggleVisible_oneShot__02073914(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x03798e3cu, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x03489708u, res_2, 0x10549dd0u, 1.1920929e-07f);
        botw::abi::call<void>(0x03489868u, res_2, 0x10549dd0u, 1.1920929e-07f);
    }
    u32 val_4 = detail::readField<u32>(self, 0x10);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    if (static_cast<u32>(flag_5) == 0x0u) {
        detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_6 | 0x20u));
        botw::abi::call<void>(0x0379c1b4u, val_1, 0x2bu, 0x1u);
        u32 val_8 = detail::readField<u32>(self, 0x14);
        u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
        if (!(static_cast<u32>(flag_9) == 0x0u)) {
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
            if (!(val_10 == 0x0u)) {
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
                botw::abi::call<void>(0x0382bd34u, val_10, detail::addOffset(stack_buf.ptr(), 0xc));
                u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x90);
                detail::writeField<u32>(detail::globalPtr(val_10), 0x90, (val_11 & 0xfffffffbu));
            }
        }
    } else {
        detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_6 & 0xffffffdfu));
        botw::abi::call<void>(0x0379c1b4u, val_1, 0x2bu, 0x0u);
        u32 val_13 = detail::readField<u32>(self, 0x14);
        u8 flag_14 = detail::readField<u8>(detail::globalPtr(val_13), 0x0);
        if (static_cast<u32>(flag_14) == 0x0u) {
        } else {
            u32 val_15 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
            if (val_15 == 0x0u) {
            } else {
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
                botw::abi::call<void>(0x03828af8u, val_15, detail::addOffset(stack_buf.ptr(), 0x8));
                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_15), 0x90);
                detail::writeField<u32>(detail::globalPtr(val_15), 0x90, (val_17 | 0x4u));
            }
        }
        u32 val_20 = detail::readField<u32>(self, 0x18);
        u8 flag_21 = detail::readField<u8>(detail::globalPtr(val_20), 0x0);
        if (!(static_cast<u32>(flag_21) == 0x0u)) {
            u32 val_22 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
            if (!(val_22 == 0x0u)) {
                botw::abi::call<void>(0x034bfb30u, val_22);
                botw::abi::call<void>(0x034bfb5cu, val_22, 0x1u);
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x02073914, &action_DemoTriggerToggleVisible_oneShot__02073914);

bool action_NoAutoPlacementEnemyDeadlyQuest_oneShot__02087a60(
    ksys::act::ai::ActionBase* self, ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10463578u);
    if (!(gval_1 == 0x0u)) {
        botw::abi::call<void>(0x02a00c60u, gval_1, 0x0u, 0x1u);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
    return true;
}
BOTW_EXPORT(0x02087a60, &action_NoAutoPlacementEnemyDeadlyQuest_oneShot__02087a60);

bool action_StopChargeChemicalWeaponPower_oneShot__02092928(
    ksys::act::ai::ActionBase* self, ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x100124c8u);
    }
    if (val_2 == 0x0u) {
        return true;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return true;
        } else {
            if (val_2 == 0x0u) {
                return true;
            } else {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
                if (val_4 != 0x0u) {
                    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x970);
                    if (!(val_5 == 0x0u)) {
                        botw::abi::call<void>(0x024b3048u, val_5);
                        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0x970);
                        if (!(val_6 == 0x0u)) {
                            u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x10);
                            detail::writeField<u8>(
                                detail::globalPtr(val_6), 0x10,
                                static_cast<u8>((static_cast<u32>(flag_7) | 0x10u)));
                        }
                    }
                    botw::abi::call<void>(0x02091a74u, self, 0.0f);
                    botw::abi::call<void>(0x02091c78u, self, 0x0u, 0.0f);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715ea8u);
                    botw::abi::call<void>(0x0370e720u, val_4, 0x0u, 0x1u,
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0.0f);
                    return true;
                } else {
                    return false;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02092928, &action_StopChargeChemicalWeaponPower_oneShot__02092928);

bool action_CopyMapPinPosition_oneShot__021494c0(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 gval_2 = detail::readGlobal<u32>(0x104698f8u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 res_4 = botw::abi::call<u32>(0x02ea235cu, gval_2, val_3);
    u32 gval_5 = detail::readGlobal<u32>(0x1046d5b0u);
    botw::abi::call<void>(0x032043b4u, gval_5, (res_4 + 0x18u), detail::addOffset(self, 0x14));
    return true;
}
BOTW_EXPORT(0x021494c0, &action_CopyMapPinPosition_oneShot__021494c0);

bool action_DemoVisibleOn_oneShot__0215b940(ksys::act::ai::ActionBase* self,
                                            ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_2 & 0xffffffdfu));
    u32 gval_3 = detail::readGlobal<u32>(0x1046d3acu);
    u32 res_4 = botw::abi::call<u32>(0x031cb284u, gval_3);
    if (!(res_4 != 0x0u)) {
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
        if (!(val_5 == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
            botw::abi::call<void>(0x03828af8u, val_5, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x90);
            detail::writeField<u32>(detail::globalPtr(val_5), 0x90, (val_7 | 0x4u));
        }
    }
    u32 val_8 = detail::readField<u32>(self, 0x0);
    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x3a0);
    u32 mval_13 = 0u;
    if (val_9 == 0x0u) {
        mval_13 = val_8;
    } else {
        botw::abi::call<void>(0x034bfb30u, val_9);
        botw::abi::call<void>(0x034bfb5cu, val_9, 0x1u);
        u32 val_12 = detail::readField<u32>(self, 0x0);
        mval_13 = val_12;
    }
    botw::abi::call<void>(0x0379c1b4u, mval_13, 0x2bu, 0x0u);
    return true;
}
BOTW_EXPORT(0x0215b940, &action_DemoVisibleOn_oneShot__0215b940);

bool action_EventCancelSleepTargetActor_oneShot__0219cb3c(ksys::act::ai::ActionBase* self,
                                                          ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 gval_1 = detail::readGlobal<u32>(0x1046d3acu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    u32 res_2 = botw::abi::call<u32>(0x031ca5b0u, gval_1, detail::addOffset(self, 0x10),
                                     detail::addOffset(self, 0x18));
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
        if (val_3 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            if (val_5 == 0x0u) {
            } else {
                botw::abi::call<void>(0x030e0c88u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            }
        } else {
            u32 val_8 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
            u32 res_9 = botw::abi::call<u32>(0x0378d87cu, val_8);
            u32 val_11 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
            u32 val_12 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
            u32 res_13 = botw::abi::call<u32>(
                0x0378d8dcu, val_11, val_12,
                static_cast<u32>(detail::readField<u8>(detail::globalPtr(res_2), 0x8)));
            if (!(res_13 == 0x0u)) {
                u32 gval_14 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_14 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x1003c874u);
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
                u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                if (!(val_18 == 0x0u)) {
                    botw::abi::call<void>(0x030e0c88u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_9);
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                if (val_21 == 0x0u) {
                } else {
                    botw::abi::call<void>(0x030e0c88u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                }
            }
        }
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return true;
}
BOTW_EXPORT(0x0219cb3c, &action_EventCancelSleepTargetActor_oneShot__0219cb3c);

bool action_EventDisableContactLayerTrigger_oneShot__021a1b90(
    ksys::act::ai::ActionBase* self, ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x034878b0u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return true;
}
BOTW_EXPORT(0x021a1b90, &action_EventDisableContactLayerTrigger_oneShot__021a1b90);

bool action_EventSendCatchWeaponMsgToPlayer_oneShot__021b93bc(
    ksys::act::ai::ActionBase* self, ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x03397658u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 gval_3 = detail::readGlobal<u32>(0x10463f38u);
        u32 res_4 = botw::abi::call<u32>(0x02d497c4u, gval_3);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x02b390c4u, detail::addOffset(self, 0x20), val_1);
            botw::abi::call<void>(0x02b38a18u, detail::addOffset(self, 0x10), res_4, 0x1u);
        }
    }
    return true;
}
BOTW_EXPORT(0x021b93bc, &action_EventSendCatchWeaponMsgToPlayer_oneShot__021b93bc);

bool action_EventSetItemDataToPouch_oneShot__021c0308(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x18);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_3) == static_cast<u32>(gflag_2)) {
        return false;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        u32 val_4 = detail::readField<u32>(self, 0x14);
        u32 val_5 = detail::readField<u32>(self, 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x0249cd14u, detail::addOffset(stack_buf.ptr(), 0x8), val_6, val_7);
        botw::abi::call<void>(0x02b77260u, detail::addOffset(self, 0x18),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        return true;
    }
}
BOTW_EXPORT(0x021c0308, &action_EventSetItemDataToPouch_oneShot__021c0308);

bool action_EventSleepTargetActor_oneShot__021c39ec(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 gval_1 = detail::readGlobal<u32>(0x1046d3acu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    u32 res_2 = botw::abi::call<u32>(0x031ca5b0u, gval_1, detail::addOffset(self, 0x10),
                                     detail::addOffset(self, 0x18));
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
        if (val_3 == 0xffffffffu) {
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            if (val_5 == 0x0u) {
            } else {
                botw::abi::call<void>(0x030e0bd0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            }
        } else {
            u32 val_8 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
            u32 res_9 = botw::abi::call<u32>(0x0378d87cu, val_8);
            u32 val_11 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
            u32 val_12 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
            u32 res_13 = botw::abi::call<u32>(
                0x0378d8dcu, val_11, val_12,
                static_cast<u32>(detail::readField<u8>(detail::globalPtr(res_2), 0x8)));
            if (!(res_13 == 0x0u)) {
                u32 gval_14 = detail::readGlobal<u32>(0x10485cd8u);
                if (!(gval_14 != 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                    detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10043978u);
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
                u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                if (!(val_18 == 0x0u)) {
                    botw::abi::call<void>(0x030e0bd0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                }
            } else {
                botw::abi::call<void>(0x030bb69cu, res_9);
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                if (val_21 == 0x0u) {
                } else {
                    botw::abi::call<void>(0x030e0bd0u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x0u);
                }
            }
        }
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return true;
}
BOTW_EXPORT(0x021c39ec, &action_EventSleepTargetActor_oneShot__021c39ec);

bool action_ForceSetPlayerRestartPosAngle_oneShot__021e11bc(
    ksys::act::ai::ActionBase* self, ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x021e0ea0u, self);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
    return true;
}
BOTW_EXPORT(0x021e11bc, &action_ForceSetPlayerRestartPosAngle_oneShot__021e11bc);

bool action_MarkPosition_oneShot__022f46b4(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x14);
    u32 val_2 = detail::readField<u32>(self, 0x10);
    u32 val_3 = detail::readField<u32>(self, 0x18);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 gval_6 = detail::readGlobal<u32>(0x104698f8u);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_7);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_5);
    botw::abi::call<void>(0x02ea8710u, gval_6, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
    return true;
}
BOTW_EXPORT(0x022f46b4, &action_MarkPosition_oneShot__022f46b4);

bool action_Msg2CameraResetNoConnect_oneShot__02301e04(ksys::act::ai::ActionBase* self,
                                                       ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x02e65cc4u, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x8800009u);
    auto* receiver = botw::abi::call<void*>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x030e9a28u, self, receiver, detail::addOffset(stack_buf.ptr(), 0x14),
                          0x0u);
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return true;
}
BOTW_EXPORT(0x02301e04, &action_Msg2CameraResetNoConnect_oneShot__02301e04);

bool action_NPCChangeBoots_oneShot__0230f0a0(ksys::act::ai::ActionBase* self,
                                             ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 != 0x1u) {
        if (val_2 != 0x2u) {
            if (val_2 != 0x3u) {
                u32 mval_3 = 0u;
                if (val_2 != 0x0u) {
                    mval_3 = 0x0u;
                } else {
                    mval_3 = 0x1u;
                }
                u32 val_4 = detail::readField<u32>(self, 0x0);
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x330);
                if (!(val_5 == 0x0u)) {
                    u32 gval_6 = detail::readGlobal<u32>(0x1046309cu);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_6);
                    u32 res_7 = botw::abi::call<u32>(0x039860ecu, val_5,
                                                     detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_7) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_7))) ==
                              0xffffffffu)) {
                            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_5), 0x1c);
                            u32 mval_11 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_7) >> 16) >= val_8) {
                                mval_11 = 0x0u;
                            } else {
                                u32 val_9 = detail::readField<u32>(detail::globalPtr(val_5), 0x24);
                                u32 val_10 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_7) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_9);
                                mval_11 = val_10;
                            }
                            u32 val_12 = detail::readField<u32>(detail::globalPtr(mval_11), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_12), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_7))),
                                mval_3);
                        }
                    }
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    u32 gval_14 = detail::readGlobal<u32>(0x104630a0u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_14);
                    u32 res_15 = botw::abi::call<u32>(0x039860ecu, val_5,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_15) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_15))) ==
                              0xffffffffu)) {
                            u32 val_16 = detail::readField<u32>(detail::globalPtr(val_5), 0x1c);
                            u32 mval_19 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_15) >> 16) >= val_16) {
                                mval_19 = 0x0u;
                            } else {
                                u32 val_17 = detail::readField<u32>(detail::globalPtr(val_5), 0x24);
                                u32 val_18 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_15) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_17);
                                mval_19 = val_18;
                            }
                            u32 val_20 = detail::readField<u32>(detail::globalPtr(mval_19), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_20), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_15))), 0x0u);
                        }
                    }
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    u32 gval_22 = detail::readGlobal<u32>(0x104630a4u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_22);
                    u32 res_23 = botw::abi::call<u32>(0x039860ecu, val_5,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_23) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_23))) ==
                              0xffffffffu)) {
                            u32 val_24 = detail::readField<u32>(detail::globalPtr(val_5), 0x1c);
                            u32 mval_27 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_23) >> 16) >= val_24) {
                                mval_27 = 0x0u;
                            } else {
                                u32 val_25 = detail::readField<u32>(detail::globalPtr(val_5), 0x24);
                                u32 val_26 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_23) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_25);
                                mval_27 = val_26;
                            }
                            u32 val_28 = detail::readField<u32>(detail::globalPtr(mval_27), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_28), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_23))), 0x0u,
                                mval_27);
                        }
                    }
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    u32 gval_30 = detail::readGlobal<u32>(0x104630a8u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_30);
                    u32 res_31 = botw::abi::call<u32>(0x039860ecu, val_5,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_31) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_31))) ==
                              0xffffffffu)) {
                            u32 val_32 = detail::readField<u32>(detail::globalPtr(val_5), 0x1c);
                            u32 mval_35 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_31) >> 16) >= val_32) {
                                mval_35 = 0x0u;
                            } else {
                                u32 val_33 = detail::readField<u32>(detail::globalPtr(val_5), 0x24);
                                u32 val_34 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_31) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_33);
                                mval_35 = val_34;
                            }
                            u32 val_36 = detail::readField<u32>(detail::globalPtr(mval_35), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_36), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_31))), 0x0u,
                                mval_35);
                        }
                    }
                }
            } else {
                u32 val_37 = detail::readField<u32>(self, 0x0);
                u32 val_38 = detail::readField<u32>(detail::globalPtr(val_37), 0x330);
                if (!(val_38 == 0x0u)) {
                    u32 gval_39 = detail::readGlobal<u32>(0x1046309cu);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_39);
                    u32 res_40 = botw::abi::call<u32>(0x039860ecu, val_38,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_40) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_40))) ==
                              0xffffffffu)) {
                            u32 val_41 = detail::readField<u32>(detail::globalPtr(val_38), 0x1c);
                            u32 mval_44 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_40) >> 16) >= val_41) {
                                mval_44 = 0x0u;
                            } else {
                                u32 val_42 =
                                    detail::readField<u32>(detail::globalPtr(val_38), 0x24);
                                u32 val_43 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_40) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_42);
                                mval_44 = val_43;
                            }
                            u32 val_45 = detail::readField<u32>(detail::globalPtr(mval_44), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_45), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_40))), 0x0u);
                        }
                    }
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    u32 gval_47 = detail::readGlobal<u32>(0x104630a0u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_47);
                    u32 res_48 = botw::abi::call<u32>(0x039860ecu, val_38,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_48) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_48))) ==
                              0xffffffffu)) {
                            u32 val_49 = detail::readField<u32>(detail::globalPtr(val_38), 0x1c);
                            u32 mval_52 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_48) >> 16) >= val_49) {
                                mval_52 = 0x0u;
                            } else {
                                u32 val_50 =
                                    detail::readField<u32>(detail::globalPtr(val_38), 0x24);
                                u32 val_51 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_48) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_50);
                                mval_52 = val_51;
                            }
                            u32 val_53 = detail::readField<u32>(detail::globalPtr(mval_52), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_53), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_48))), 0x0u);
                        }
                    }
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    u32 gval_55 = detail::readGlobal<u32>(0x104630a4u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_55);
                    u32 res_56 = botw::abi::call<u32>(0x039860ecu, val_38,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_56) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_56))) ==
                              0xffffffffu)) {
                            u32 val_57 = detail::readField<u32>(detail::globalPtr(val_38), 0x1c);
                            u32 mval_60 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_56) >> 16) >= val_57) {
                                mval_60 = 0x0u;
                            } else {
                                u32 val_58 =
                                    detail::readField<u32>(detail::globalPtr(val_38), 0x24);
                                u32 val_59 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_56) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_58);
                                mval_60 = val_59;
                            }
                            u32 val_61 = detail::readField<u32>(detail::globalPtr(mval_60), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_61), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_56))), 0x0u,
                                mval_60);
                        }
                    }
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                    u32 gval_63 = detail::readGlobal<u32>(0x104630a8u);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_63);
                    u32 res_64 = botw::abi::call<u32>(0x039860ecu, val_38,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                    if (!(static_cast<u32>(static_cast<s32>(res_64) >> 16) == 0xffffffffu)) {
                        if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_64))) ==
                              0xffffffffu)) {
                            u32 val_65 = detail::readField<u32>(detail::globalPtr(val_38), 0x1c);
                            u32 mval_68 = 0u;
                            if (static_cast<u32>(static_cast<s32>(res_64) >> 16) >= val_65) {
                                mval_68 = 0x0u;
                            } else {
                                u32 val_66 =
                                    detail::readField<u32>(detail::globalPtr(val_38), 0x24);
                                u32 val_67 = detail::readGuest<u32>(
                                    ((static_cast<u32>(static_cast<s32>(res_64) >> 16) << 2u) &
                                     0xfffffffcu) +
                                    val_66);
                                mval_68 = val_67;
                            }
                            u32 val_69 = detail::readField<u32>(detail::globalPtr(mval_68), 0x0);
                            detail::vcallAt<void>(
                                detail::globalPtr(val_69), 0x74, 0x1b4,
                                static_cast<u32>(static_cast<s32>(static_cast<s16>(res_64))), 0x1u,
                                mval_68);
                        }
                    }
                }
            }
        } else {
            u32 val_70 = detail::readField<u32>(self, 0x0);
            u32 val_71 = detail::readField<u32>(detail::globalPtr(val_70), 0x330);
            if (!(val_71 == 0x0u)) {
                u32 gval_72 = detail::readGlobal<u32>(0x1046309cu);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_72);
                u32 res_73 = botw::abi::call<u32>(0x039860ecu, val_71,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(static_cast<u32>(static_cast<s32>(res_73) >> 16) == 0xffffffffu)) {
                    if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_73))) ==
                          0xffffffffu)) {
                        u32 val_74 = detail::readField<u32>(detail::globalPtr(val_71), 0x1c);
                        u32 mval_77 = 0u;
                        if (static_cast<u32>(static_cast<s32>(res_73) >> 16) >= val_74) {
                            mval_77 = 0x0u;
                        } else {
                            u32 val_75 = detail::readField<u32>(detail::globalPtr(val_71), 0x24);
                            u32 val_76 = detail::readGuest<u32>(
                                ((static_cast<u32>(static_cast<s32>(res_73) >> 16) << 2u) &
                                 0xfffffffcu) +
                                val_75);
                            mval_77 = val_76;
                        }
                        u32 val_78 = detail::readField<u32>(detail::globalPtr(mval_77), 0x0);
                        detail::vcallAt<void>(
                            detail::globalPtr(val_78), 0x74, 0x1b4,
                            static_cast<u32>(static_cast<s32>(static_cast<s16>(res_73))), 0x0u);
                    }
                }
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                u32 gval_80 = detail::readGlobal<u32>(0x104630a0u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_80);
                u32 res_81 = botw::abi::call<u32>(0x039860ecu, val_71,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(static_cast<u32>(static_cast<s32>(res_81) >> 16) == 0xffffffffu)) {
                    if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_81))) ==
                          0xffffffffu)) {
                        u32 val_82 = detail::readField<u32>(detail::globalPtr(val_71), 0x1c);
                        u32 mval_85 = 0u;
                        if (static_cast<u32>(static_cast<s32>(res_81) >> 16) >= val_82) {
                            mval_85 = 0x0u;
                        } else {
                            u32 val_83 = detail::readField<u32>(detail::globalPtr(val_71), 0x24);
                            u32 val_84 = detail::readGuest<u32>(
                                ((static_cast<u32>(static_cast<s32>(res_81) >> 16) << 2u) &
                                 0xfffffffcu) +
                                val_83);
                            mval_85 = val_84;
                        }
                        u32 val_86 = detail::readField<u32>(detail::globalPtr(mval_85), 0x0);
                        detail::vcallAt<void>(
                            detail::globalPtr(val_86), 0x74, 0x1b4,
                            static_cast<u32>(static_cast<s32>(static_cast<s16>(res_81))), 0x0u);
                    }
                }
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                u32 gval_88 = detail::readGlobal<u32>(0x104630a4u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_88);
                u32 res_89 = botw::abi::call<u32>(0x039860ecu, val_71,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(static_cast<u32>(static_cast<s32>(res_89) >> 16) == 0xffffffffu)) {
                    if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_89))) ==
                          0xffffffffu)) {
                        u32 val_90 = detail::readField<u32>(detail::globalPtr(val_71), 0x1c);
                        u32 mval_93 = 0u;
                        if (static_cast<u32>(static_cast<s32>(res_89) >> 16) >= val_90) {
                            mval_93 = 0x0u;
                        } else {
                            u32 val_91 = detail::readField<u32>(detail::globalPtr(val_71), 0x24);
                            u32 val_92 = detail::readGuest<u32>(
                                ((static_cast<u32>(static_cast<s32>(res_89) >> 16) << 2u) &
                                 0xfffffffcu) +
                                val_91);
                            mval_93 = val_92;
                        }
                        u32 val_94 = detail::readField<u32>(detail::globalPtr(mval_93), 0x0);
                        detail::vcallAt<void>(
                            detail::globalPtr(val_94), 0x74, 0x1b4,
                            static_cast<u32>(static_cast<s32>(static_cast<s16>(res_89))), 0x1u,
                            mval_93);
                    }
                }
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                u32 gval_96 = detail::readGlobal<u32>(0x104630a8u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_96);
                u32 res_97 = botw::abi::call<u32>(0x039860ecu, val_71,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                if (!(static_cast<u32>(static_cast<s32>(res_97) >> 16) == 0xffffffffu)) {
                    if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_97))) ==
                          0xffffffffu)) {
                        u32 val_98 = detail::readField<u32>(detail::globalPtr(val_71), 0x1c);
                        u32 mval_101 = 0u;
                        if (static_cast<u32>(static_cast<s32>(res_97) >> 16) >= val_98) {
                            mval_101 = 0x0u;
                        } else {
                            u32 val_99 = detail::readField<u32>(detail::globalPtr(val_71), 0x24);
                            u32 val_100 = detail::readGuest<u32>(
                                ((static_cast<u32>(static_cast<s32>(res_97) >> 16) << 2u) &
                                 0xfffffffcu) +
                                val_99);
                            mval_101 = val_100;
                        }
                        u32 val_102 = detail::readField<u32>(detail::globalPtr(mval_101), 0x0);
                        detail::vcallAt<void>(
                            detail::globalPtr(val_102), 0x74, 0x1b4,
                            static_cast<u32>(static_cast<s32>(static_cast<s16>(res_97))), 0x0u,
                            mval_101);
                    }
                }
            }
        }
    } else {
        u32 val_103 = detail::readField<u32>(self, 0x0);
        u32 val_104 = detail::readField<u32>(detail::globalPtr(val_103), 0x330);
        if (!(val_104 == 0x0u)) {
            u32 gval_105 = detail::readGlobal<u32>(0x1046309cu);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_105);
            u32 res_106 =
                botw::abi::call<u32>(0x039860ecu, val_104, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(static_cast<u32>(static_cast<s32>(res_106) >> 16) == 0xffffffffu)) {
                if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_106))) ==
                      0xffffffffu)) {
                    u32 val_107 = detail::readField<u32>(detail::globalPtr(val_104), 0x1c);
                    u32 mval_110 = 0u;
                    if (static_cast<u32>(static_cast<s32>(res_106) >> 16) >= val_107) {
                        mval_110 = 0x0u;
                    } else {
                        u32 val_108 = detail::readField<u32>(detail::globalPtr(val_104), 0x24);
                        u32 val_109 = detail::readGuest<u32>(
                            ((static_cast<u32>(static_cast<s32>(res_106) >> 16) << 2u) &
                             0xfffffffcu) +
                            val_108);
                        mval_110 = val_109;
                    }
                    u32 val_111 = detail::readField<u32>(detail::globalPtr(mval_110), 0x0);
                    detail::vcallAt<void>(
                        detail::globalPtr(val_111), 0x74, 0x1b4,
                        static_cast<u32>(static_cast<s32>(static_cast<s16>(res_106))), 0x0u);
                }
            }
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            u32 gval_113 = detail::readGlobal<u32>(0x104630a0u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_113);
            u32 res_114 =
                botw::abi::call<u32>(0x039860ecu, val_104, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(static_cast<u32>(static_cast<s32>(res_114) >> 16) == 0xffffffffu)) {
                if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_114))) ==
                      0xffffffffu)) {
                    u32 val_115 = detail::readField<u32>(detail::globalPtr(val_104), 0x1c);
                    u32 mval_118 = 0u;
                    if (static_cast<u32>(static_cast<s32>(res_114) >> 16) >= val_115) {
                        mval_118 = 0x0u;
                    } else {
                        u32 val_116 = detail::readField<u32>(detail::globalPtr(val_104), 0x24);
                        u32 val_117 = detail::readGuest<u32>(
                            ((static_cast<u32>(static_cast<s32>(res_114) >> 16) << 2u) &
                             0xfffffffcu) +
                            val_116);
                        mval_118 = val_117;
                    }
                    u32 val_119 = detail::readField<u32>(detail::globalPtr(mval_118), 0x0);
                    detail::vcallAt<void>(
                        detail::globalPtr(val_119), 0x74, 0x1b4,
                        static_cast<u32>(static_cast<s32>(static_cast<s16>(res_114))), 0x1u);
                }
            }
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            u32 gval_121 = detail::readGlobal<u32>(0x104630a4u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_121);
            u32 res_122 =
                botw::abi::call<u32>(0x039860ecu, val_104, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(static_cast<u32>(static_cast<s32>(res_122) >> 16) == 0xffffffffu)) {
                if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_122))) ==
                      0xffffffffu)) {
                    u32 val_123 = detail::readField<u32>(detail::globalPtr(val_104), 0x1c);
                    u32 mval_126 = 0u;
                    if (static_cast<u32>(static_cast<s32>(res_122) >> 16) >= val_123) {
                        mval_126 = 0x0u;
                    } else {
                        u32 val_124 = detail::readField<u32>(detail::globalPtr(val_104), 0x24);
                        u32 val_125 = detail::readGuest<u32>(
                            ((static_cast<u32>(static_cast<s32>(res_122) >> 16) << 2u) &
                             0xfffffffcu) +
                            val_124);
                        mval_126 = val_125;
                    }
                    u32 val_127 = detail::readField<u32>(detail::globalPtr(mval_126), 0x0);
                    detail::vcallAt<void>(
                        detail::globalPtr(val_127), 0x74, 0x1b4,
                        static_cast<u32>(static_cast<s32>(static_cast<s16>(res_122))), 0x0u,
                        mval_126);
                }
            }
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            u32 gval_129 = detail::readGlobal<u32>(0x104630a8u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_129);
            u32 res_130 =
                botw::abi::call<u32>(0x039860ecu, val_104, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(static_cast<u32>(static_cast<s32>(res_130) >> 16) == 0xffffffffu)) {
                if (!(static_cast<u32>(static_cast<s32>(static_cast<s16>(res_130))) ==
                      0xffffffffu)) {
                    u32 val_131 = detail::readField<u32>(detail::globalPtr(val_104), 0x1c);
                    u32 mval_134 = 0u;
                    if (static_cast<u32>(static_cast<s32>(res_130) >> 16) >= val_131) {
                        mval_134 = 0x0u;
                    } else {
                        u32 val_132 = detail::readField<u32>(detail::globalPtr(val_104), 0x24);
                        u32 val_133 = detail::readGuest<u32>(
                            ((static_cast<u32>(static_cast<s32>(res_130) >> 16) << 2u) &
                             0xfffffffcu) +
                            val_132);
                        mval_134 = val_133;
                    }
                    u32 val_135 = detail::readField<u32>(detail::globalPtr(mval_134), 0x0);
                    detail::vcallAt<void>(
                        detail::globalPtr(val_135), 0x74, 0x1b4,
                        static_cast<u32>(static_cast<s32>(static_cast<s16>(res_130))), 0x0u,
                        mval_134);
                }
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x0230f0a0, &action_NPCChangeBoots_oneShot__0230f0a0);

bool action_NPCManufactItem_oneShot__0231ab80(ksys::act::ai::ActionBase* self,
                                              ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02e1a480u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
    botw::abi::call<void>(0x03075e04u, detail::addOffset(stack_buf.ptr(), 0xc));
    botw::abi::call<void>(0x02e1a4a0u, 0x0u);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
    return true;
}
BOTW_EXPORT(0x0231ab80, &action_NPCManufactItem_oneShot__0231ab80);

bool action_NPCPurchaseMaterial_oneShot__0231c518(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10469978u);
    u32 gval_2 = detail::readGlobal<u32>(0x1046d5b0u);
    u32 res_3 = botw::abi::call<u32>(0x02eb8cc0u, gval_1);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10084c10u);
    u32 res_4 =
        botw::abi::call<u32>(0x0320400cu, gval_2, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
    if (res_4 == 0x0u) {
        return false;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10084c04u);
        botw::abi::call<void>(0x03204a14u, gval_2, res_3, detail::addOffset(stack_buf.ptr(), 0x10));
        u32 gval_6 = detail::readGlobal<u32>(0x10469978u);
        botw::abi::call<void>(0x02eb8da8u, gval_6);
        return true;
    }
}
BOTW_EXPORT(0x0231c518, &action_NPCPurchaseMaterial_oneShot__0231c518);

bool action_NPCStartTurnToPlayer_oneShot__02321d9c(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8000078u);
    u32 val_3 = detail::readField<u32>(self, 0x0);
    detail::writeField<f32>(self, 0x14, static_cast<f32>(fval_2 * 0.5f));
    botw::abi::call<void>(0x030e9a28u, self,
                          detail::readField<u32>(detail::globalPtr(val_3), 0x3d8),
                          detail::addOffset(stack_buf.ptr(), 0x8), detail::addOffset(self, 0x14));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return true;
}
BOTW_EXPORT(0x02321d9c, &action_NPCStartTurnToPlayer_oneShot__02321d9c);

bool action_RecoverMasterSword_oneShot__0236f994(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x03076e94u, 0x0u, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    u32 res_2 = botw::abi::call<u32>(0x02b62ba8u, res_1);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
    if (val_3 == 0xffffffffu) {
        botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x8000023u);
        auto* receiver =
            botw::abi::call<void*>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x030e9a28u, self, receiver, detail::addOffset(stack_buf.ptr(), 0x20),
                              0x0u);
    } else {
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
        u32 res_8 = botw::abi::call<u32>(0x0378d87cu, val_7);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(res_2), 0x4);
        u32 res_12 = botw::abi::call<u32>(
            0x0378d8dcu, val_10, val_11,
            static_cast<u32>(detail::readField<u8>(detail::globalPtr(res_2), 0x8)));
        if (!(res_12 == 0x0u)) {
            u32 gval_13 = detail::readGlobal<u32>(0x10485cd8u);
            if (!(gval_13 != 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
                detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x10091b7cu);
            }
            u32 res_14 = detail::vcallAt<u32>(detail::globalPtr(res_12), 0xe8, 0xc, 0x10485cdcu);
            u32 mval_15 = 0u;
            if (res_14 != 0x0u) {
                mval_15 = res_12;
            } else {
                mval_15 = 0x0u;
            }
            botw::abi::call<void>(0x031f9dc0u, detail::addOffset(stack_buf.ptr(), 0x8), mval_15);
        }
        if (res_8 == 0x0u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x8000023u);
            auto* receiver =
                botw::abi::call<void*>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x030e9a28u, self, receiver,
                                  detail::addOffset(stack_buf.ptr(), 0x20), 0x0u);
        } else {
            botw::abi::call<void>(0x030bb69cu, res_8);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x8000023u);
            auto* receiver =
                botw::abi::call<void*>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
            botw::abi::call<void>(0x030e9a28u, self, receiver,
                                  detail::addOffset(stack_buf.ptr(), 0x20), 0x0u);
        }
    }
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x14, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x0200a328u, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x14), 0x0u);
    u32 val_25 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    if (!(val_25 == 0x0u)) {
        u32 res_26 = botw::abi::call<u32>(0x030e15b8u, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 val_27 = detail::readField<u32>(detail::globalPtr(res_26), 0x240);
        u32 val_28 = detail::readField<u32>(detail::globalPtr(res_26), 0x244);
        u32 mval_29 = 0u;
        if (val_27 <= 0x13u) {
            mval_29 = val_28;
        } else {
            mval_29 = (val_28 + 0x4cu);
        }
        u32 val_30 = detail::readField<u32>(detail::globalPtr(mval_29), 0x0);
        u8 flag_31 = detail::readField<u8>(detail::globalPtr(val_30), 0x2c);
        if (!(static_cast<u32>(flag_31) == 0x0u)) {
            detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x8000022u);
            auto* receiver =
                botw::abi::call<void*>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x14));
            botw::abi::call<void>(0x030e9a28u, self, receiver,
                                  detail::addOffset(stack_buf.ptr(), 0x24), 0x0u);
        }
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x14), 0x2u);
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return true;
}
BOTW_EXPORT(0x0236f994, &action_RecoverMasterSword_oneShot__0236f994);

bool action_ReserveParashawlStart_oneShot__02386a6c(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
    const bool res = botw::abi::call<bool>(0x02d38f88u, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return !res;
}
BOTW_EXPORT(0x02386a6c, &action_ReserveParashawlStart_oneShot__02386a6c);

bool action_SetCurrentDungeonClearFlag_oneShot__023a1044(ksys::act::ai::ActionBase* self,
                                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x0338c614u, self);
    u32 res_2 = botw::abi::call<u32>(0x02e1cf14u, res_1, 0x1u, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1009a2ccu);
    u32 res_3 = botw::abi::call<u32>(0x0338c614u, res_2);
    botw::abi::call<void>(0x03066600u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return true;
}
BOTW_EXPORT(0x023a1044, &action_SetCurrentDungeonClearFlag_oneShot__023a1044);

bool action_SetEnterDungeonFlag_oneShot__023a26cc(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c4fe90u, self);
    u32 res_2 = botw::abi::call<u32>(0x02e1d34cu, res_1, 0x1u, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1009a7f4u);
    u32 res_3 = botw::abi::call<u32>(0x02c4fe90u, res_2);
    botw::abi::call<void>(0x03066600u, res_3, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return true;
}
BOTW_EXPORT(0x023a26cc, &action_SetEnterDungeonFlag_oneShot__023a26cc);

bool action_SetGetFlag_oneShot__023a48ac(ksys::act::ai::ActionBase* self,
                                         ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02b7cf48u, self);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, res_1);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 res_3 = botw::abi::call<u32>(0x03394a48u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
    if ((res_3 ^ 0x1u) != 0x0u) {
        return false;
    } else {
        u32 res_4 = botw::abi::call<u32>(0x023a3c68u, self);
        if (res_4 != 0x0u) {
            return true;
        } else {
            return false;
        }
    }
}
BOTW_EXPORT(0x023a48ac, &action_SetGetFlag_oneShot__023a48ac);

bool action_SetPlayerStateToUnequipAndWait_oneShot__023a88c8(
    ksys::act::ai::ActionBase* self, ksys::act::ai::InlineParamPack* params) {
    (void)self;
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
    const bool res = botw::abi::call<bool>(0x02d3b438u, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return res;
}
BOTW_EXPORT(0x023a88c8, &action_SetPlayerStateToUnequipAndWait_oneShot__023a88c8);

bool action_StartMapOpenDemo_oneShot__023f8898(ksys::act::ai::ActionBase* self,
                                               ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (val_1 == 0x0u) {
        return false;
    } else {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_2);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_4);
        u32 res_5 = botw::abi::call<u32>(0x0307e020u, detail::addOffset(stack_buf.ptr(), 0x8),
                                         detail::addOffset(stack_buf.ptr(), 0xc), 5.0f);
        if (res_5 == 0x0u) {
            return false;
        } else {
            u32 val_6 = detail::readField<u32>(self, 0x10);
            u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u8 flag_8 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
            botw::abi::call<void>(0x03077aa0u, val_7, static_cast<u32>(flag_8));
            return true;
        }
    }
}
BOTW_EXPORT(0x023f8898, &action_StartMapOpenDemo_oneShot__023f8898);

bool action_WarpToActor_oneShot__024550bc(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (val_1 != 0x0u) {
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x274);
        detail::writeField<u32>(self, 0x64, val_2);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x278);
        detail::writeField<u32>(self, 0x68, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x27c);
        detail::writeField<u32>(self, 0x6c, val_4);
        detail::vcallAt<void>(self, 0xc, 0x104);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        detail::vcallAt<void>(detail::globalPtr(val_5), 0xe8, 0x2ac, detail::addOffset(self, 0x34),
                              0x0u, 0x1u);
        u32 gval_6 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        if (!(gval_6 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100b9dd8u);
        }
        if (!(val_7 == 0x0u)) {
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_7), 0xe8, 0xc, 0x104868f8u);
            if (!(res_8 == 0x0u)) {
                if (!(val_7 == 0x0u)) {
                    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_7), 0xb34);
                    f32 fval_10 = detail::readField<f32>(self, 0x50);
                    detail::writeField<f32>(detail::globalPtr(val_7), 0xbd8, fval_10);
                    detail::writeField<u32>(detail::globalPtr(val_7), 0xb34, (val_9 | 0x2u));
                }
            }
        }
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x024550bc, &action_WarpToActor_oneShot__024550bc);

bool action_WarpToAnchor_oneShot__02456670(ksys::act::ai::ActionBase* self,
                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (val_1 != 0x0u) {
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x274);
        detail::writeField<u32>(self, 0x50, val_2);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x278);
        detail::writeField<u32>(self, 0x54, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x27c);
        detail::writeField<u32>(self, 0x58, val_4);
        detail::vcallAt<void>(self, 0xc, 0x104);
        u32 val_5 = detail::readField<u32>(self, 0x0);
        detail::vcallAt<void>(detail::globalPtr(val_5), 0xe8, 0x2ac, detail::addOffset(self, 0x20),
                              0x0u, 0x1u);
        u32 gval_6 = detail::readGlobal<u32>(0x104868f4u);
        u32 val_7 = detail::readField<u32>(self, 0x0);
        if (!(gval_6 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104868f4u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104868f8u), 0x0, 0x100b9fb4u);
        }
        if (!(val_7 == 0x0u)) {
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_7), 0xe8, 0xc, 0x104868f8u);
            if (!(res_8 == 0x0u)) {
                if (!(val_7 == 0x0u)) {
                    u32 val_9 = detail::readField<u32>(detail::globalPtr(val_7), 0xb34);
                    f32 fval_10 = detail::readField<f32>(self, 0x3c);
                    detail::writeField<f32>(detail::globalPtr(val_7), 0xbd8, fval_10);
                    detail::writeField<u32>(detail::globalPtr(val_7), 0xb34, (val_9 | 0x2u));
                }
            }
        }
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x02456670, &action_WarpToAnchor_oneShot__02456670);

bool action_WarpToPos_oneShot__02458e08(ksys::act::ai::ActionBase* self,
                                        ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    if (val_1 != 0x0u) {
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x274);
        detail::writeField<u32>(self, 0x48, val_2);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x278);
        detail::writeField<u32>(self, 0x4c, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x27c);
        detail::writeField<u32>(self, 0x50, val_4);
        botw::abi::call<void>(0x02458da8u, self);
        u32 val_6 = detail::readField<u32>(self, 0x0);
        detail::vcallAt<void>(detail::globalPtr(val_6), 0xe8, 0x2ac, detail::addOffset(self, 0x18),
                              0x1u, 0x1u);
        botw::abi::call<void>(0x037b4ddcu, val_6);
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x02458e08, &action_WarpToPos_oneShot__02458e08);

bool action_PlayerLookAtObject_oneShot__02caf0b0(ksys::act::ai::ActionBase* self,
                                                 ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallAt<void>(self, 0xc, 0x10c);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x14));
    u32 val_3 = detail::readField<u32>(self, 0x24);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549dd0u);
    f32 gfval_5 = detail::readGlobal<f32>(0x10549dd8u);
    f32 gfval_6 = detail::readGlobal<f32>(0x10549dd4u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, gfval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, gfval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, gfval_6);
    if (!(val_3 != 0x0u)) {
        u32 res_7 =
            detail::vcallAt<u32>(self, 0xc, 0x114, detail::addOffset(stack_buf.ptr(), 0x14),
                                 detail::addOffset(stack_buf.ptr(), 0x8),
                                 detail::addOffset(self, 0x3c), detail::addOffset(self, 0x44));
        if (!(res_7 != 0x0u)) {
            detail::writeField<u32>(self, 0x28, 0x0u);
        }
    }
    u32 res_8 = botw::abi::call<u32>(0x0378da88u, detail::addOffset(stack_buf.ptr(), 0x14));
    if (res_8 == 0x0u) {
        detail::vcallAt<void>(self, 0xc, 0x124, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_10 = detail::readField<u32>(self, 0x28);
        if (val_10 != 0x0u) {
            if (val_10 != 0x1u) {
            } else {
                u32 val_11 = detail::readField<u32>(self, 0x0);
                u8 flag_12 = detail::readField<u8>(self, 0x39);
                botw::abi::call<void>(0x02d52714u, val_11, static_cast<u32>(flag_12), 0x0u,
                                      0x10549dd0u, 0x0u, 0x10549dd0u);
            }
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
        } else {
            u32 val_15 = detail::readField<u32>(self, 0x0);
            u8 flag_16 = detail::readField<u8>(self, 0x39);
            botw::abi::call<void>(0x02d528c8u, val_15, static_cast<u32>(flag_16));
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
        }
    } else {
        detail::vcallAt<void>(self, 0xc, 0x124, detail::addOffset(stack_buf.ptr(), 0x14),
                              0x10549dd0u);
        u32 val_19 = detail::readField<u32>(self, 0x28);
        if (val_19 != 0x0u) {
            if (val_19 != 0x1u) {
            } else {
                u32 val_20 = detail::readField<u32>(self, 0x0);
                u8 flag_21 = detail::readField<u8>(self, 0x39);
                botw::abi::call<void>(0x02d52714u, val_20, static_cast<u32>(flag_21), 0x0u,
                                      0x10549dd0u, 0x0u, 0x10549dd0u);
            }
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
        } else {
            u32 val_24 = detail::readField<u32>(self, 0x0);
            u8 flag_25 = detail::readField<u8>(self, 0x39);
            botw::abi::call<void>(0x02d528c8u, val_24, static_cast<u32>(flag_25));
            botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x14));
        }
    }
    return true;
}
BOTW_EXPORT(0x02caf0b0, &action_PlayerLookAtObject_oneShot__02caf0b0);

bool action_PlayerLookAtTheFront_oneShot__02caf824(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x14);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02d52714u, val_2, static_cast<u32>(flag_3), 0x0u, 0x10549dd0u, 0x0u,
                          0x10549dd0u);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
    return true;
}
BOTW_EXPORT(0x02caf824, &action_PlayerLookAtTheFront_oneShot__02caf824);

bool action_SetPlayerDrawingSword_oneShot__02cfeadc(ksys::act::ai::ActionBase* self,
                                                    ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 gval_1 = detail::readGlobal<u32>(0x10487008u);
    u32 val_2 = detail::readField<u32>(self, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487008u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487214u), 0x0, 0x101de0bcu);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10487214u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x314);
                detail::writeField<u8>(detail::globalPtr(res_4), 0xc, static_cast<u8>(0x0u));
                u32 gval_5 = detail::readGlobal<u32>(0x10470628u);
                botw::abi::call<void>(0x03572cdcu, gval_5, 0x0u);
            }
        }
    }
    return true;
}
BOTW_EXPORT(0x02cfeadc, &action_SetPlayerDrawingSword_oneShot__02cfeadc);

bool action_DemoGetItem_oneShot__03112488(ksys::act::ai::ActionBase* self,
                                          ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(self, 0x0);
    botw::abi::call<void>(0x0379afc8u, val_1, 0x0u);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3d0);
    if (val_3 == 0x0u) {
    } else {
        botw::abi::call<void>(0x03171e9cu, val_3);
    }
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
    if (!(val_6 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0382bd34u, val_6, detail::addOffset(stack_buf.ptr(), 0x8));
    }
    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_7 | 0x20u));
    return true;
}
BOTW_EXPORT(0x03112488, &action_DemoGetItem_oneShot__03112488);

bool action_DemoResetBoneCtrl_oneShot__03112e78(ksys::act::ai::ActionBase* self,
                                                ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(self, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037a4cb8u, val_1);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(self, 0x10);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x0);
        if (val_4 < 0x1u) {
            botw::abi::call<void>(0x03188ae0u, res_2);
        } else {
            if (val_4 == 0x1u) {
                botw::abi::call<void>(0x0318ad4cu, (res_2 + 0xcu));
            } else {
                if (val_4 == 0x2u) {
                    botw::abi::call<void>(0x031867acu, (res_2 + 0xb8u));
                }
            }
        }
        return true;
    } else {
        return false;
    }
}
BOTW_EXPORT(0x03112e78, &action_DemoResetBoneCtrl_oneShot__03112e78);

bool action_EventSetGameDataStringAction_oneShot__032ba048(ksys::act::ai::ActionBase* self,
                                                           ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 gval_1 = detail::readGlobal<u32>(0x1046d5b0u);
    detail::vcallWithThis<void>(self, 0x1c, 0x1c, detail::addOffset(self, 0x18));
    u32 val_3 = detail::readField<u32>(self, 0x18);
    return botw::abi::call<bool>(0x03203e5cu, gval_1, val_3, detail::addOffset(self, 0x10));
}
BOTW_EXPORT(0x032ba048, &action_EventSetGameDataStringAction_oneShot__032ba048);

bool action_EventBgmStartAction_oneShot__03500b84(ksys::act::ai::ActionBase* self,
                                                  ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x0351958cu, self);
    botw::abi::call<void>(0x03527644u, res_1, detail::addOffset(self, 0x10));
    return true;
}
BOTW_EXPORT(0x03500b84, &action_EventBgmStartAction_oneShot__03500b84);

bool action_GroupAllowEmitAction_oneShot__03502a40(ksys::act::ai::ActionBase* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x03bb14d8u, self);
    u32 res_2 = botw::abi::call<u32>(0x03bbffb8u, res_1, detail::addOffset(self, 0x10));
    if (res_2 != 0x0u) {
        detail::vcallAt<void>(detail::globalPtr(res_2), 0x8, 0x44, 0x1u);
        return true;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x03bb14d8u, res_2);
        u32 res_4 = botw::abi::call<u32>(0x03bc14c0u, res_3, detail::addOffset(self, 0x10));
        if (res_4 == 0x0u) {
            return false;
        } else {
            detail::vcallAt<void>(detail::globalPtr(res_4), 0x8, 0x44, 0x1u);
            return true;
        }
    }
}
BOTW_EXPORT(0x03502a40, &action_GroupAllowEmitAction_oneShot__03502a40);

bool action_GroupDisallowEmitAction_oneShot__03503070(ksys::act::ai::ActionBase* self,
                                                      ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x03bb14d8u, self);
    u32 res_2 = botw::abi::call<u32>(0x03bbffb8u, res_1, detail::addOffset(self, 0x10));
    if (res_2 != 0x0u) {
        detail::vcallAt<void>(detail::globalPtr(res_2), 0x8, 0x44, 0x0u);
        return true;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x03bb14d8u, res_2);
        u32 res_4 = botw::abi::call<u32>(0x03bc14c0u, res_3, detail::addOffset(self, 0x10));
        if (res_4 == 0x0u) {
            return false;
        } else {
            detail::vcallAt<void>(detail::globalPtr(res_4), 0x8, 0x44, 0x0u);
            return true;
        }
    }
}
BOTW_EXPORT(0x03503070, &action_GroupDisallowEmitAction_oneShot__03503070);

bool action_KillAllDemoSoundAction_oneShot__03503670(ksys::act::ai::ActionBase* self,
                                                     ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x03bb14d8u, self);
    if (!(res_1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x102d1ff4u);
        u32 res_2 =
            botw::abi::call<u32>(0x03bbffb8u, res_1, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_2 == 0x0u)) {
            detail::vcallAt<void>(detail::globalPtr(res_2), 0x8, 0x2c, -1.0f);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x102d1ffcu);
        u32 res_4 =
            botw::abi::call<u32>(0x03bbffb8u, res_1, detail::addOffset(stack_buf.ptr(), 0x10));
        if (!(res_4 == 0x0u)) {
            detail::vcallAt<void>(detail::globalPtr(res_4), 0x8, 0x2c, -1.0f);
        }
    }
    return true;
}
BOTW_EXPORT(0x03503670, &action_KillAllDemoSoundAction_oneShot__03503670);

} // namespace uking::action
