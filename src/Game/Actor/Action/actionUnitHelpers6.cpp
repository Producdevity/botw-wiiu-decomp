// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_02182344(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu, arg_p0);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    detail::vcallWithThis<void>(arg_p0, 0x2c, 0x1c, detail::addOffset(arg_p0, 0x28));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x28);
    botw::abi::call<void>(0x037a7f44u, val_1, val_4, val_6);
}
BOTW_EXPORT(0x02182344, &action_helper_02182344);

void action_helper_021fa9dc(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0348792cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x4u);
        botw::abi::call<void>(0x0348792cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0xdu);
        botw::abi::call<void>(0x0348792cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x10));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x5u);
        botw::abi::call<void>(0x0348792cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x14));
    }
}
BOTW_EXPORT(0x021fa9dc, &action_helper_021fa9dc);

u32 action_helper_02201498(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_5 = 0u;
    if (val_2 < 0x1u) {
        mval_5 = 0x0u;
    } else {
        u32 mval_4 = 0u;
        if (val_2 > 0x3u) {
            mval_4 = 0x0u;
        } else {
            u8 flag_3 = detail::readField<u8>(detail::globalPtr((val_2 + 0x10050000u)), 0x1ae3);
            mval_4 = static_cast<u32>(flag_3);
        }
        mval_5 = mval_4;
    }
    u32 val_6 = detail::readField<u32>(arg_p0, 0x28);
    u8 flag_7 = detail::readField<u8>(detail::globalPtr(val_6), 0x0);
    u32 val_8 = detail::readField<u32>(arg_p0, 0x30);
    u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
    u32 mval_10 = 0u;
    if (static_cast<u32>(flag_7) == 0x0u) {
        mval_10 = mval_5;
    } else {
        mval_10 = (mval_5 | 0x8u);
    }
    u32 val_11 = detail::readField<u32>(arg_p0, 0x2c);
    u8 flag_12 = detail::readField<u8>(detail::globalPtr(val_11), 0x0);
    u32 mval_13 = 0u;
    if (static_cast<u32>(flag_9) == 0x0u) {
        mval_13 = mval_10;
    } else {
        mval_13 = (mval_10 | 0x40u);
    }
    u32 val_14 = detail::readField<u32>(arg_p0, 0x34);
    u8 flag_15 = detail::readField<u8>(detail::globalPtr(val_14), 0x0);
    u32 mval_16 = 0u;
    if (static_cast<u32>(flag_12) == 0x0u) {
        mval_16 = mval_13;
    } else {
        mval_16 = (mval_13 | 0x100u);
    }
    u32 mval_17 = 0u;
    if (static_cast<u32>(flag_15) == 0x0u) {
        mval_17 = mval_16;
    } else {
        mval_17 = (mval_16 | 0x8000u);
    }
    return mval_17;
}
BOTW_EXPORT(0x02201498, &action_helper_02201498);

u32 action_helper_02245f70(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x0);
    u32 mval_18 = 0u;
    if (static_cast<f64>(fval_1) != static_cast<f64>(fval_1)) {
        mval_18 = 0x1u;
    } else {
        f32 fval_2 = detail::readField<f32>(arg_p0, 0x4);
        u32 mval_17 = 0u;
        if (static_cast<f64>(fval_2) != static_cast<f64>(fval_2)) {
            mval_17 = 0x1u;
        } else {
            f32 fval_3 = detail::readField<f32>(arg_p0, 0x8);
            u32 mval_16 = 0u;
            if (static_cast<f64>(fval_3) != static_cast<f64>(fval_3)) {
                mval_16 = 0x1u;
            } else {
                f32 fval_4 = detail::readField<f32>(arg_p0, 0xc);
                u32 mval_15 = 0u;
                if (static_cast<f64>(fval_4) != static_cast<f64>(fval_4)) {
                    mval_15 = 0x1u;
                } else {
                    f32 fval_5 = detail::readField<f32>(arg_p0, 0x10);
                    u32 mval_14 = 0u;
                    if (static_cast<f64>(fval_5) != static_cast<f64>(fval_5)) {
                        mval_14 = 0x1u;
                    } else {
                        f32 fval_6 = detail::readField<f32>(arg_p0, 0x14);
                        u32 mval_13 = 0u;
                        if (static_cast<f64>(fval_6) != static_cast<f64>(fval_6)) {
                            mval_13 = 0x1u;
                        } else {
                            f32 fval_7 = detail::readField<f32>(arg_p0, 0x18);
                            u32 mval_12 = 0u;
                            if (static_cast<f64>(fval_7) != static_cast<f64>(fval_7)) {
                                mval_12 = 0x1u;
                            } else {
                                f32 fval_8 = detail::readField<f32>(arg_p0, 0x1c);
                                u32 mval_11 = 0u;
                                if (static_cast<f64>(fval_8) != static_cast<f64>(fval_8)) {
                                    mval_11 = 0x1u;
                                } else {
                                    f32 fval_9 = detail::readField<f32>(arg_p0, 0x20);
                                    u32 mval_10 = 0u;
                                    if (static_cast<f64>(fval_9) != static_cast<f64>(fval_9)) {
                                        mval_10 = 0x1u;
                                    } else {
                                        mval_10 = 0x0u;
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
                mval_16 = mval_15;
            }
            mval_17 = mval_16;
        }
        mval_18 = mval_17;
    }
    return (mval_18 & 0xffu);
}
BOTW_EXPORT(0x02245f70, &action_helper_02245f70);

u32 action_helper_0225cd00(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x10263910u);
            detail::writeField<u32>(arg_p0, 0x0, 0x10263a00u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x10263a00u);
            }
        }
        detail::writeField<u32>(arg_p0, 0xc, 0x0u);
        detail::writeField<u8>(arg_p0, 0x8, static_cast<u8>(0x0u));
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
            detail::writeField<u8>(detail::globalPtr(res_2), 0x8, static_cast<u8>(0x0u));
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x0225cd00, &action_helper_0225cd00);

void action_helper_022a02ac(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02231768u, arg_u0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100701a8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x20u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100701b8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x24u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x022a02ac, &action_helper_022a02ac);

u32 action_helper_022c3654(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x24);
    u32 res_5 = botw::abi::call<u32>(0x0295545cu, val_4, val_3, fval_2, 999.0f, 3.14159274f);
    u32 mval_10 = 0u;
    if (res_5 == 0x0u) {
        mval_10 = 0x1u;
    } else {
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_7 = detail::readField<u32>(arg_p0, 0x24);
        u32 res_8 = botw::abi::call<u32>(0x02b74dacu, val_6, val_7);
        u32 mval_9 = 0u;
        if (res_8 != 0x0u) {
            mval_9 = 0x1u;
        } else {
            mval_9 = 0x0u;
        }
        mval_10 = mval_9;
    }
    return (mval_10 & 0xffu);
}
BOTW_EXPORT(0x022c3654, &action_helper_022c3654);

void action_helper_022f2f3c(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    if (!(val_1 == arg_u1)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
        if (val_3 == 0x0u) {
            detail::writeField<u32>(arg_p0, 0x10, arg_u1);
        } else {
            if (arg_u1 < 0x1u) {
                botw::abi::call<void>(0x03489294u, val_3, 0x0u);
                detail::writeField<u32>(arg_p0, 0x10, arg_u1);
            } else {
                if (arg_u1 == 0x1u) {
                    botw::abi::call<void>(0x03489294u, val_3, 0x2u);
                    detail::writeField<u32>(arg_p0, 0x10, arg_u1);
                } else {
                    detail::writeField<u32>(arg_p0, 0x10, arg_u1);
                }
            }
        }
    }
}
BOTW_EXPORT(0x022f2f3c, &action_helper_022f2f3c);

f32 action_helper_02403650(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02b62bc8u, val_1);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x14);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        return fval_4;
    } else {
        u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x3c);
        if (res_5 < 0x1u) {
            u32 val_6 = detail::readField<u32>(arg_p0, 0x14);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
            return fval_7;
        } else {
            if (res_5 > 0x2u) {
                u32 val_8 = detail::readField<u32>(arg_p0, 0x14);
                f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
                return fval_9;
            } else {
                u32 val_10 = detail::readField<u32>(arg_p0, 0x1c);
                f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
                return fval_11;
            }
        }
    }
}
BOTW_EXPORT(0x02403650, &action_helper_02403650);

void action_helper_024468d0(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x023fea2cu, arg_u0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b7078u);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x18u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b7080u);
    botw::abi::call<void>(0x030e9b44u, arg_u0, (arg_u0 + 0x1cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x024468d0, &action_helper_024468d0);

void action_helper_02456c1c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_6);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_8 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    botw::abi::call<void>(0x0243f28cu, detail::addOffset(arg_p0, 0x20),
                          detail::addOffset(arg_p0, 0x50), detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x02456c1c, &action_helper_02456c1c);

void action_helper_02bb1e4c(u32 arg_u0, u32 arg_u1) {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, (arg_u0 + 0x10u));
    if (res_1 == 0x0u) {
        return;
    } else {
        if (arg_u1 == 0x0u) {
            detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                   static_cast<u8>(0x2u));
            return;
        } else {
            if (arg_u1 == 0x2u) {
                detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                       static_cast<u8>(0x1u));
                return;
            } else {
                detail::writeField<u8>(detail::globalPtr((res_1 + 0x550u)), 0x77c,
                                       static_cast<u8>(0x0u));
                return;
            }
        }
    }
}
BOTW_EXPORT(0x02bb1e4c, &action_helper_02bb1e4c);

u32 action_helper_0327ee50(void* arg_p0, u32 arg_u1) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        botw::abi::call<void>(0x03286550u, detail::addOffset(arg_p0, 0x10), arg_p0);
        detail::writeField<u32>(arg_p0, 0xc, 0x1029e814u);
        detail::writeField<u32>(arg_p0, 0x18, 0x1029e914u);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
        if (!(res_2 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_2, arg_u1);
            botw::abi::call<void>(0x03286550u, (res_2 + 0x10u), res_2);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x1029e814u);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x1029e914u);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x0327ee50, &action_helper_0327ee50);

u32 action_helper_02142b04(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 res_4 = botw::abi::call<u32>(0x0294fdb0u, val_1, val_3);
    u32 mval_9 = 0u;
    if (res_4 != 0x0u) {
        mval_9 = 0x1u;
    } else {
        u32 val_5 = detail::readField<u32>(arg_p0, 0x18);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        u32 res_7 = botw::abi::call<u32>(0x0294fe0cu, val_1, val_6);
        u32 mval_8 = 0u;
        if (res_7 != 0x0u) {
            mval_8 = 0x1u;
        } else {
            mval_8 = 0x0u;
        }
        mval_9 = mval_8;
    }
    return (mval_9 & 0xffu);
}
BOTW_EXPORT(0x02142b04, &action_helper_02142b04);

void action_helper_02145408(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xbc);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0xc0, 0x1c, detail::addOffset(arg_p0, 0xbc));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x8c);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        u32 val_6 = detail::readField<u32>(arg_p0, 0xbc);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_6, 0x1u, 0x0u, val_5, -1.0f);
    }
}
BOTW_EXPORT(0x02145408, &action_helper_02145408);

void action_helper_021741a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x80);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x98);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0xa8);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fmv_18 = 0.0f;
    if (val_2 != 0x0u) {
        detail::writeField<f32>(arg_p0, 0xa4, fval_5);
        f32 fmv_11 = 0.0f;
        if (static_cast<f64>(-1.1920929e-07f) >
            static_cast<f64>(static_cast<f32>(fval_4 - fval_5))) {
            f32 fval_6 = detail::readField<f32>(arg_p0, 0x48);
            f32 fval_7 = detail::readField<f32>(arg_p0, 0xa4);
            detail::writeField<f32>(arg_p0, 0xac, fval_6);
            fmv_11 = fval_7;
        } else {
            f32 fmv_10 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(fval_4 - fval_5)) >
                  static_cast<f64>(1.1920929e-07f))) {
                fmv_10 = fval_5;
            } else {
                f32 fval_8 = detail::readField<f32>(arg_p0, 0x48);
                f32 fval_9 = detail::readField<f32>(arg_p0, 0xa4);
                detail::writeField<f32>(arg_p0, 0xac, fval_8);
                fmv_10 = fval_9;
            }
            fmv_11 = fmv_10;
        }
        fmv_18 = fmv_11;
    } else {
        detail::writeField<f32>(arg_p0, 0xa4, (-(fval_5)));
        f32 fmv_17 = 0.0f;
        if (!(static_cast<f64>(-1.1920929e-07f) >
              static_cast<f64>(static_cast<f32>(fval_4 - (-(fval_5)))))) {
            f32 fmv_14 = 0.0f;
            if (!(static_cast<f64>(static_cast<f32>(fval_4 - (-(fval_5)))) >
                  static_cast<f64>(1.1920929e-07f))) {
                fmv_14 = (-(fval_5));
            } else {
                f32 fval_12 = detail::readField<f32>(arg_p0, 0x48);
                f32 fval_13 = detail::readField<f32>(arg_p0, 0xa4);
                detail::writeField<f32>(arg_p0, 0xac, fval_12);
                fmv_14 = fval_13;
            }
            fmv_17 = fmv_14;
        } else {
            f32 fval_15 = detail::readField<f32>(arg_p0, 0x48);
            f32 fval_16 = detail::readField<f32>(arg_p0, 0xa4);
            detail::writeField<f32>(arg_p0, 0xac, fval_15);
            fmv_17 = fval_16;
        }
        fmv_18 = fmv_17;
    }
    detail::writeField<f32>(arg_p0, 0xa8, fmv_18);
}
BOTW_EXPORT(0x021741a0, &action_helper_021741a0);

void action_helper_021d5c48(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x84);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x88, 0x1c, detail::addOffset(arg_p0, 0x84));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x7c);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x84);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_5, static_cast<u32>(flag_6), 0x0u, 0x0u,
                              -1.0f);
    }
}
BOTW_EXPORT(0x021d5c48, &action_helper_021d5c48);

void action_helper_021d5cc0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x8c);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x90, 0x1c, detail::addOffset(arg_p0, 0x8c));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x80);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x8c);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_5, static_cast<u32>(flag_6), 0x0u, 0x0u,
                              -1.0f);
    }
}
BOTW_EXPORT(0x021d5cc0, &action_helper_021d5cc0);

void action_helper_021f75c4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x448);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1004f664u);
        u32 res_3 =
            botw::abi::call<u32>(0x032a1ea0u, val_2, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_3 == 0x0u)) {
            u32 res_4 = botw::abi::call<u32>(0x02b173f8u, res_3);
            if (!(res_4 != 0x0u)) {
                botw::abi::call<void>(0x02b17548u, res_3);
            }
        }
    }
}
BOTW_EXPORT(0x021f75c4, &action_helper_021f75c4);

void action_helper_02227780(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x14), val_1);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_5);
    botw::abi::call<void>(0x02b74230u, val_3, arg_f0);
}
BOTW_EXPORT(0x02227780, &action_helper_02227780);

void action_helper_022a1f5c(void* arg_p0) {
    botw::abi::call<void>(0x0234498cu, arg_p0);
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            detail::vcallWithThis<void>(arg_p0, 0x2c, 0x4c, detail::addOffset(arg_p0, 0x24));
        }
    }
}
BOTW_EXPORT(0x022a1f5c, &action_helper_022a1f5c);

void action_helper_02307f38(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x78);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x7c, 0x1c, detail::addOffset(arg_p0, 0x78));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x74);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x78);
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_5, static_cast<u32>(flag_6), 0x0u, 0x0u,
                              -1.0f);
    }
}
BOTW_EXPORT(0x02307f38, &action_helper_02307f38);

void action_helper_02361d0c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10263a00u);
    u32 res_2 = botw::abi::call<u32>(0x02953354u, val_1, 0x22u,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x0u);
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        botw::abi::call<void>(0x02b7ec3cu, detail::addOffset(arg_p0, 0x4c),
                              detail::addOffset(arg_p0, 0xa4), fval_3);
        detail::writeField<u8>(arg_p0, 0xa1, static_cast<u8>(0x1u));
    }
}
BOTW_EXPORT(0x02361d0c, &action_helper_02361d0c);

void action_helper_0237c150(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::vcallWithThis<void>(arg_p0, 0x64, 0x1c, detail::addOffset(arg_p0, 0x60));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    (void)detail::readField<u32>(arg_p0, 0x60);
    botw::abi::call<void>(0x0383e968u, val_2);
    u32 res_5 = botw::abi::call<u32>(0x0383f634u, detail::addOffset(arg_p0, 0x6c));
    if (!(res_5 == 0x0u)) {
        botw::abi::call<void>(0x0237bfacu, arg_p0);
        botw::abi::call<void>(0x0383f49cu, detail::addOffset(arg_p0, 0x6c),
                              detail::addOffset(stack_buf.ptr(), 0x8));
    }
}
BOTW_EXPORT(0x0237c150, &action_helper_0237c150);

void action_helper_02380870(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    if (!(val_2 == 0x0u)) {
        u32 res_3 = botw::abi::call<u32>(0x03485c18u, val_2);
        if (!(res_3 == 0x0u)) {
            u32 res_4 =
                botw::abi::call<u32>(0x02380114u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
            if (!(res_4 == 0x0u)) {
                botw::abi::call<void>(0x03489708u, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                                      1.1920929e-07f);
            }
        }
    }
}
BOTW_EXPORT(0x02380870, &action_helper_02380870);

void action_helper_02418734(u32 arg_u0, u32 arg_u1, void* arg_p2) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fres_1 = botw::abi::call<f32>(0x0348846cu, arg_u1);
    f32 fval_2 = detail::readField<f32>(arg_p2, 0x0);
    f32 fval_3 = detail::readField<f32>(arg_p2, 0x4);
    f32 fval_4 = detail::readField<f32>(arg_p2, 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_2 * fres_1));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_3 * fres_1));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_4 * fres_1));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x0348ca28u, arg_u1, detail::addOffset(stack_buf.ptr(), 0x14));
}
BOTW_EXPORT(0x02418734, &action_helper_02418734);

void action_helper_0245aad4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fres_2 = botw::abi::call<f32>(0x03799940u, val_1);
    if (!(static_cast<f64>(fres_2) > static_cast<f64>(0.0f))) {
        botw::abi::call<void>(0x0245a9a0u, arg_p0);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        (void)detail::readField<f32>(detail::globalPtr(val_4), 0x214);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x10);
        (void)detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    } else {
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03799940u, val_8);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x10);
        (void)detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    }
}
BOTW_EXPORT(0x0245aad4, &action_helper_0245aad4);

void action_helper_024613d4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fres_2 = botw::abi::call<f32>(0x03799940u, val_1);
    if (!(static_cast<f64>(fres_2) > static_cast<f64>(0.0f))) {
        botw::abi::call<void>(0x02461294u, arg_p0);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        (void)detail::readField<f32>(detail::globalPtr(val_4), 0x214);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x10);
        (void)detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    } else {
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03799940u, val_8);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x10);
        (void)detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    }
}
BOTW_EXPORT(0x024613d4, &action_helper_024613d4);

void action_helper_02baabb0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        u8 flag_2 = detail::readField<u8>(detail::globalPtr(res_1), 0xccd);
        u8 flag_3 = detail::readField<u8>(detail::globalPtr(res_1), 0xcce);
        detail::writeField<u8>(detail::globalPtr(res_1), 0xccc,
                               static_cast<u8>(static_cast<u32>(flag_2)));
        if (static_cast<u32>(flag_3) >= 0x2u) {
            botw::abi::call<void>(
                0x0378dc60u, (res_1 + 0xc7cu),
                ((res_1 + 0xc7cu) +
                 static_cast<u32>(static_cast<s32>(((static_cast<u32>(flag_3) + 0x1u) & 0x1u)) *
                                  12)));
        } else {
            botw::abi::call<void>(
                0x0378dc60u,
                ((res_1 + 0xc7cu) +
                 static_cast<u32>(static_cast<s32>(static_cast<u32>(flag_3)) * 12)),
                ((res_1 + 0xc7cu) +
                 static_cast<u32>(static_cast<s32>(((static_cast<u32>(flag_3) + 0x1u) & 0x1u)) *
                                  12)));
        }
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x02baabb0, &action_helper_02baabb0);

void action_helper_02bb1ec8(void* arg_p0) {
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x219);
        botw::abi::call<void>(0x02bb1e4cu, arg_p0, static_cast<u32>(flag_2));
    } else {
        u32 res_3 = detail::vcallAt<u32>(arg_p0, 0xc, 0x24);
        if (res_3 == 0x0u) {
            u8 flag_4 = detail::readField<u8>(arg_p0, 0x218);
            botw::abi::call<void>(0x02bb1e4cu, arg_p0, static_cast<u32>(flag_4));
        } else {
            u8 flag_5 = detail::readField<u8>(arg_p0, 0x219);
            botw::abi::call<void>(0x02bb1e4cu, arg_p0, static_cast<u32>(flag_5));
        }
    }
}
BOTW_EXPORT(0x02bb1ec8, &action_helper_02bb1ec8);

void action_helper_02bd0364(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10549db0u);
    u32 gval_2 = detail::readGlobal<u32>(0x10549db4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_1);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_2);
    botw::abi::call<void>(0x02e58d1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    if (static_cast<f64>(fval_3) != static_cast<f64>(0.0f)) {
        detail::writeField<f32>(arg_p0, 0x28, 45.0f);
    } else {
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        if (static_cast<f64>(fval_4) == static_cast<f64>(0.0f)) {
            detail::writeField<f32>(arg_p0, 0x28, 0.0f);
        } else {
            detail::writeField<f32>(arg_p0, 0x28, 45.0f);
        }
    }
}
BOTW_EXPORT(0x02bd0364, &action_helper_02bd0364);

f32 action_helper_02cbe558(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x38);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1)))) != 0x1u) {
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1)))) != 0x2u) {
            if (static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1)))) !=
                0x3u) {
                if (static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1)))) !=
                    0x4u) {
                    if (static_cast<u32>(
                            static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1)))) != 0x5u) {
                        return 0.0f;
                    } else {
                        u32 val_2 = detail::readField<u32>(arg_p0, 0x28);
                        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
                        return fval_3;
                    }
                } else {
                    u32 val_4 = detail::readField<u32>(arg_p0, 0x24);
                    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
                    return fval_5;
                }
            } else {
                u32 val_6 = detail::readField<u32>(arg_p0, 0x20);
                f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
                return fval_7;
            }
        } else {
            u32 val_8 = detail::readField<u32>(arg_p0, 0x1c);
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
            return fval_9;
        }
    } else {
        u32 val_10 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
        return fval_11;
    }
}
BOTW_EXPORT(0x02cbe558, &action_helper_02cbe558);

void action_helper_0338f93c(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x0, 0x102b89a0u);
        detail::writeField<u32>(arg_p0, 0xf0, 0x102b89b0u);
        detail::writeField<u32>(arg_p0, 0xec, 0x102b89c8u);
        botw::abi::call<void>(0x03796418u, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x0338f93c, &action_helper_0338f93c);

void action_helper_0207a4b4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x46f4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x46f0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x46eb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x46f8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4700, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x470c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4708,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x46fc, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x46ec, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4704, 3.40282347e+38f);
}
BOTW_EXPORT(0x0207a4b4, &action_helper_0207a4b4);

void action_helper_0207d554() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x468c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4688, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x4677, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4690, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x467c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4698, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4684,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4694, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x4678, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4680, 3.40282347e+38f);
}
BOTW_EXPORT(0x0207d554, &action_helper_0207d554);

void action_helper_020840c0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1000f9c0u);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu, arg_p0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    u32 res_4 =
        botw::abi::call<u32>(0x034bcc24u, val_3, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
    if (!(res_4 == 0x0u)) {
        botw::abi::call<void>(0x03485f68u, res_4);
    }
    detail::writeField<u8>(arg_p0, 0xfc, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x020840c0, &action_helper_020840c0);

void action_helper_0208977c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3954, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3960, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x393f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3948, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3958, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x394c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x395c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3950, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3944, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3940, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x0208977c, &action_helper_0208977c);

void action_helper_0208bd70() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x37b4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x37b0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x379f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x37b8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x37a4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x37c0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x37ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x37bc, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x37a0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x37a8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0208bd70, &action_helper_0208bd70);

void action_helper_020ccea8(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x10);
    f32 gfval_5 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_5)));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    botw::abi::call<void>(0x02b74230u, val_1, fval_9);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x020ccea8, &action_helper_020ccea8);

void action_helper_020cec88(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x0);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x14);
    f32 gfval_5 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_2)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_5)));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_6);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    botw::abi::call<void>(0x02b74230u, val_1, fval_9);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x020cec88, &action_helper_020cec88);

void action_helper_020cfbd4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24e8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24e4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24d3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24ec, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24d8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x24e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24f0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x24d4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x24dc, 3.40282347e+38f);
}
BOTW_EXPORT(0x020cfbd4, &action_helper_020cfbd4);

void action_helper_020d20c0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x249c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x2498, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2487, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24a0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x248c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2494,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x24a4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x2488, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x2490, 3.40282347e+38f);
}
BOTW_EXPORT(0x020d20c0, &action_helper_020d20c0);

void action_helper_020eb2dc() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1578, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1574, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x156f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x157c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1584, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1590, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x158c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1580, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x1570, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1588, 3.40282347e+38f);
}
BOTW_EXPORT(0x020eb2dc, &action_helper_020eb2dc);

void action_helper_02104370(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x98);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fres_3 = botw::abi::call<f32>(0x02103624u, arg_p0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x98);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    if (!(static_cast<f64>(fres_3) < static_cast<f64>((-(fval_2))))) {
        if (!(static_cast<f64>(fres_3) > static_cast<f64>(fval_5))) {
        } else {
        }
    } else {
    }
}
BOTW_EXPORT(0x02104370, &action_helper_02104370);

void action_helper_02104504() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x9c0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x9bc, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x9b7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x9c4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x9cc, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x9d8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x9d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x9c8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x9b8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x9d0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02104504, &action_helper_02104504);

void action_helper_0210bae4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x90c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x908, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x8f7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x910, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x8fc, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x918, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x904,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x914, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x8f8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x900, 3.40282347e+38f);
}
BOTW_EXPORT(0x0210bae4, &action_helper_0210bae4);

void action_helper_021121b8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x878, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x874, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x863, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x87c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x868, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x884, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x870,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x880, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x864, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x86c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021121b8, &action_helper_021121b8);

void action_helper_02118a58(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x8c);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x90, 0x1c, detail::addOffset(arg_p0, 0x8c));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x8c);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_4, 0x0u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x02118a58, &action_helper_02118a58);

void action_helper_0211b858() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x448, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x458, 0.052359879f);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x454, 0.000174532921f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x443, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x45c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x450,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x44c, 3.40282347e+38f);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x444, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x0211b858, &action_helper_0211b858);

void action_helper_0212fe1c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb70, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb74, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0xb85, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb6c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb80, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb64, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xb78,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0xb68, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0xb84, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0xb7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0212fe1c, &action_helper_0212fe1c);

void action_helper_0214264c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1778, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x177c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1781, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1774, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x176c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1760, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1764,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x1770, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), 0x1780, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x1768, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214264c, &action_helper_0214264c);

void action_helper_0216021c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    u32 gval_2 = detail::readGlobal<u32>(0x10549de8u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549df0u);
    u32 gval_4 = detail::readGlobal<u32>(0x10549decu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_3);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_5 * fval_6));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_7 * fval_6));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_8 * fval_6));
    botw::abi::call<void>(0x0294dac4u, val_9, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u, 0x0u,
                          0x0u, 0x0u);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x0216021c, &action_helper_0216021c);

void action_helper_021606a0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x5c);
    u32 gval_2 = detail::readGlobal<u32>(0x10549de8u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549df0u);
    u32 gval_4 = detail::readGlobal<u32>(0x10549decu);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_3);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_5 * fval_6));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_7 * fval_6));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_8 * fval_6));
    botw::abi::call<void>(0x0294dac4u, val_9, detail::addOffset(stack_buf.ptr(), 0x8), 0x1u, 0x0u,
                          0x0u, 0x0u);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x021606a0, &action_helper_021606a0);

void action_helper_021803cc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xdc);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (static_cast<s32>(val_2) > static_cast<s32>(0x0u)) {
        mval_3 = val_2;
    } else {
        mval_3 = 0x1u;
    }
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (mval_3 ^ 0x80000000u));
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    f64 dval_4 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<u8>(arg_p0, 0x100, static_cast<u8>(0x0u));
    detail::writeField<f32>(arg_p0, 0xf4, static_cast<f32>((dval_4 - 4503601774854144.0)));
    detail::writeField<f32>(arg_p0, 0xf8, static_cast<f32>((dval_4 - 4503601774854144.0)));
    detail::writeField<f32>(arg_p0, 0xfc, -1.0f);
    botw::abi::call<void>(0x021801e8u, arg_p0);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
}
BOTW_EXPORT(0x021803cc, &action_helper_021803cc);

u32 action_helper_021a12f4(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        detail::writeField<u32>(arg_p0, 0x0, 0x1003d51cu);
        if (detail::addOffset(arg_p0, 0x4) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x4), 0x0, 0x0u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x4u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x0u);
            }
        }
        detail::writeField<u32>(arg_p0, 0x4, 0xfffff8bfu);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_2 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x1003d51cu);
            if ((res_2 + 0x4u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_2 + 0x4u)), 0x0, 0x0u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x4u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0xfffff8bfu);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x021a12f4, &action_helper_021a12f4);

void action_helper_021cc774() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6560, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x655c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x6557, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6564, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x656c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6578, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6574,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x6568, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x6558, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x6570, 3.40282347e+38f);
}
BOTW_EXPORT(0x021cc774, &action_helper_021cc774);

void action_helper_021d6eac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x60);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x64, 0x1c, detail::addOffset(arg_p0, 0x60));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x60);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_4, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x021d6eac, &action_helper_021d6eac);

void action_helper_021d6f20(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x68);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x6c, 0x1c, detail::addOffset(arg_p0, 0x68));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x68);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_4, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x021d6f20, &action_helper_021d6f20);

void action_helper_021d8be4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x58);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x5c, 0x1c, detail::addOffset(arg_p0, 0x58));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x58);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_4, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x021d8be4, &action_helper_021d8be4);

void action_helper_021d8c58(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x60);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x64, 0x1c, detail::addOffset(arg_p0, 0x60));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x60);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_4, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x021d8c58, &action_helper_021d8c58);

void action_helper_021db490() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5cd0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5ccc, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5cbb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5cd4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5cc0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5cdc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5cc8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5cd8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5cbc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5cc4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021db490, &action_helper_021db490);

void action_helper_021e9224() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53a0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x539c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x538b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53a4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5390, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53ac, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5398,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x53a8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x538c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5394, 3.40282347e+38f);
}
BOTW_EXPORT(0x021e9224, &action_helper_021e9224);

void action_helper_021ebe30() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52a4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52a0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x528f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52a8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5294, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52b0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x529c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x52ac, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5290, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5298, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ebe30, &action_helper_021ebe30);

void action_helper_021ee330() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5098, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5094, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5083, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x509c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x5088, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x5090,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x50a0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x5084, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x508c, 3.40282347e+38f);
}
BOTW_EXPORT(0x021ee330, &action_helper_021ee330);

void action_helper_021ef9e0(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x02e65ca0u, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x8800005u);
    botw::abi::call<void>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x030e9a28u, arg_u0);
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
}
BOTW_EXPORT(0x021ef9e0, &action_helper_021ef9e0);

void action_helper_021f4ff0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4968, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4964, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x495f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x496c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4974, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4980, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x497c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4970, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4960, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4978, 3.40282347e+38f);
}
BOTW_EXPORT(0x021f4ff0, &action_helper_021f4ff0);

void action_helper_021f7e28() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x475c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4758, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4747, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4760, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x474c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4768, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4754,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4764, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4748, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4750, 3.40282347e+38f);
}
BOTW_EXPORT(0x021f7e28, &action_helper_021f7e28);

void action_helper_021f894c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4718, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4714, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x470f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x471c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4724, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4730, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x472c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4720, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x4710, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4728, 3.40282347e+38f);
}
BOTW_EXPORT(0x021f894c, &action_helper_021f894c);

void action_helper_02204da4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c2c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c28, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c17, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c30, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c1c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c38, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c24,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3c34, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3c18, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3c20, 3.40282347e+38f);
}
BOTW_EXPORT(0x02204da4, &action_helper_02204da4);

void action_helper_022052f0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) >= static_cast<s32>(0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
        f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(arg_p0, 0x3c, static_cast<f32>((dval_3 - 4503601774854144.0)));
        detail::writeField<f32>(arg_p0, 0x40, static_cast<f32>((dval_3 - 4503601774854144.0)));
        detail::writeField<f32>(arg_p0, 0x44, -1.0f);
    } else {
        detail::writeField<f32>(arg_p0, 0x3c, 1.0f);
        detail::writeField<f32>(arg_p0, 0x40, 1.0f);
        detail::writeField<f32>(arg_p0, 0x44, 0.0f);
    }
}
BOTW_EXPORT(0x022052f0, &action_helper_022052f0);

u32 action_helper_0220b9f0(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0xc, 0x0u);
            detail::writeField<u32>(arg_p0, 0x0, 0x0u);
            detail::writeField<u32>(arg_p0, 0x8, 0x0u);
            detail::writeField<u32>(arg_p0, 0x4, 0x0u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x0u);
            }
        }
        detail::writeField<u32>(arg_p0, 0x10, 0xffffffffu);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x14u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                }
            }
            detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0xffffffffu);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x0220b9f0, &action_helper_0220b9f0);

void action_helper_0220fce8() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3384, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3380, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x336f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3388, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3374, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x3390, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x337c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x338c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x3370, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x3378, 3.40282347e+38f);
}
BOTW_EXPORT(0x0220fce8, &action_helper_0220fce8);

void action_helper_02222b94() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23f0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23ec, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x23db, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23f4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23e0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23fc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23e8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x23f8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x23dc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x23e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02222b94, &action_helper_02222b94);

void action_helper_02227938() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ef4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ef0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1edf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ef8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1ee4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1f00, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1eec,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1efc, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1ee0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1ee8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02227938, &action_helper_02227938);

void action_helper_0223e2a0() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1578, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1574, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1563, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x157c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1568, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1584, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1570,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1580, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x1564, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x156c, 3.40282347e+38f);
}
BOTW_EXPORT(0x0223e2a0, &action_helper_0223e2a0);

void action_helper_0224c214() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x85c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x858, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x847, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x860, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x84c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x868, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x854,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x864, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), -0x848, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x850, 3.40282347e+38f);
}
BOTW_EXPORT(0x0224c214, &action_helper_0224c214);

void action_helper_02256d00() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x42c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x430, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x441, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x428, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x420, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x434,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x424, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x440, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x438, 3.40282347e+38f);
}
BOTW_EXPORT(0x02256d00, &action_helper_02256d00);

void action_helper_022655a4() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x11d4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x11d8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x11e9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x11d0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x11e4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x11c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x11dc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x11cc, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x11e8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x11e0, 3.40282347e+38f);
}
BOTW_EXPORT(0x022655a4, &action_helper_022655a4);

void action_helper_0226f838() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16fc, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16e0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1701, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16ec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x16f8, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16e8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x16f4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16e4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x16f0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1700, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x0226f838, &action_helper_0226f838);

void action_helper_02273fec() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1c90, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1c94, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1ca5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1c8c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1ca0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1c84, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1c98,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1c88, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x1ca4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x1c9c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02273fec, &action_helper_02273fec);

void action_helper_022948a4() {
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x2900, 3.40282347e+38f);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28f8, 0.52359879f);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28f0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x2904, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x28f4, 0x19999999u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2908, static_cast<u8>(0x0u));
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x2909, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x28fc,
                            detail::bitsToFloat(0x7f800000u));
}
BOTW_EXPORT(0x022948a4, &action_helper_022948a4);

void action_helper_022bc028() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b5c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b60, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3b71, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b58, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b6c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b50, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3b64,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x3b54, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x3b70, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x3b68, 3.40282347e+38f);
}
BOTW_EXPORT(0x022bc028, &action_helper_022bc028);

void action_helper_022ccb30() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43a8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43ac, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x43b1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43a4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x439c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x4390, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4394,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x43a0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x43b0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x4398, 3.40282347e+38f);
}
BOTW_EXPORT(0x022ccb30, &action_helper_022ccb30);

void action_helper_022e32bc() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x521c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5220, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5231, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5218, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x522c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5210, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5224,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5214, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x5230, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5228, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e32bc, &action_helper_022e32bc);

void action_helper_022eda94() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5838, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x583c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x584d, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5834, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5848, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x582c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5840,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x5830, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x584c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x5844, 3.40282347e+38f);
}
BOTW_EXPORT(0x022eda94, &action_helper_022eda94);

void action_helper_02308e0c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0x80, 0x1c, detail::addOffset(arg_p0, 0x7c));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x7c);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_4, 0x1u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x02308e0c, &action_helper_02308e0c);

void action_helper_02324c28() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ac8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ac4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6ab3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6acc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ab8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ad4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6ac0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ad0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6ab4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6abc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02324c28, &action_helper_02324c28);

void action_helper_02327b28() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6a98, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6a94, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6a8f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6a9c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6aa4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6ab0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6aac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6aa0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x6a90, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6aa8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02327b28, &action_helper_02327b28);

void action_helper_0232f8f0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x69ec, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x69e8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x69e3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x69f0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x69f8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6a04, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6a00,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x69f4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x69e4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x69fc, 3.40282347e+38f);
}
BOTW_EXPORT(0x0232f8f0, &action_helper_0232f8f0);

void action_helper_0233aecc(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10088454u);
    botw::abi::call<void>(0x030e9d18u, arg_u0, (arg_u0 + 0x10u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008844cu);
    botw::abi::call<void>(0x030e9aa8u, arg_u0, (arg_u0 + 0x14u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x0233aecc, &action_helper_0233aecc);

void action_helper_02362164() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x440c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4408, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x43f7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4410, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x43fc, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4418, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4404,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4414, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x43f8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4400, 3.40282347e+38f);
}
BOTW_EXPORT(0x02362164, &action_helper_02362164);

void action_helper_02369c90() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3ea0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3e9c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3e97, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3ea4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3eac, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3eb8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3eb4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3ea8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3e98, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3eb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02369c90, &action_helper_02369c90);

void action_helper_0236cdec() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3cf0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3cec, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3cdb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3cf4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3ce0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3cfc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3ce8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3cf8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3cdc, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3ce4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0236cdec, &action_helper_0236cdec);

u32 action_helper_0236e748(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c1b6c0u, val_3, 0x0u);
        if (res_4 == 0x0u) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    } else {
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0xe8);
        if ((val_5 & 0x1u) != 0x0u) {
            return 0x0u;
        } else {
            u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_7 = botw::abi::call<u32>(0x02c1b6c0u, val_6, 0x0u);
            if (res_7 == 0x0u) {
                return 0x0u;
            } else {
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x0236e748, &action_helper_0236e748);

void action_helper_02373dac() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36bc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36b8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x36a7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36c0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36ac, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x36b4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36c4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x36a8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x36b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02373dac, &action_helper_02373dac);

void action_helper_0237aba0() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x327c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3278, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3267, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3280, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x326c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3288, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3274,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x3284, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x3268, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x3270, 3.40282347e+38f);
}
BOTW_EXPORT(0x0237aba0, &action_helper_0237aba0);

void action_helper_0238d11c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1ff0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1fec, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x1fe7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1ff4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1ffc, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2008, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2004,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x1ff8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x1fe8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2000, 3.40282347e+38f);
}
BOTW_EXPORT(0x0238d11c, &action_helper_0238d11c);

void action_helper_023ac978() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x88, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x84, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x73, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x8c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x78, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x94, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x80,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x90, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), -0x74, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x7c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ac978, &action_helper_023ac978);

void action_helper_023b1980() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4e8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4dc, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4fd, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4f4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e4, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4f0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4e0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4ec, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4f8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x4fc, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x023b1980, &action_helper_023b1980);

void action_helper_023bd224() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xbc0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xbc4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xbd5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xbbc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xbd0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xbb4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xbc8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0xbb8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0xbd4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0xbcc, 3.40282347e+38f);
}
BOTW_EXPORT(0x023bd224, &action_helper_023bd224);

void action_helper_023cef10() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2160, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2164, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x2175, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x215c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2170, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2154, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2168,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2158, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x2174, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x216c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023cef10, &action_helper_023cef10);

void action_helper_023d5eec() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2974, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2978, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x2989, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2970, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2984, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x2968, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x297c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x296c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x2988, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x2980, 3.40282347e+38f);
}
BOTW_EXPORT(0x023d5eec, &action_helper_023d5eec);

void action_helper_023ec5b4() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f6c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f70, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f81, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f68, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f7c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f60, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x3f64, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x3f80, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x3f78, 3.40282347e+38f);
}
BOTW_EXPORT(0x023ec5b4, &action_helper_023ec5b4);

void action_helper_023f4678() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4190, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4194, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x41a5, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x418c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x41a0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4184, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x4198,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x4188, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x41a4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x419c, 3.40282347e+38f);
}
BOTW_EXPORT(0x023f4678, &action_helper_023f4678);

void action_helper_023fea2c(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a9f48u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x10u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100a9f58u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x14u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x023fea2c, &action_helper_023fea2c);

void action_helper_02422054() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61b0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61b4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x61b9, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61ac, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61a4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6198, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x619c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61a8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x61b8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x61a0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02422054, &action_helper_02422054);

void action_helper_02423c78() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61e8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61ec, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x61f1, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61e4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61dc, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x61d4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x61e0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x61f0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x61d8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02423c78, &action_helper_02423c78);

void action_helper_02424cfc() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6414, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6418, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6429, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6410, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6424, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6408, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x641c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x640c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104c0000u), 0x6428, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6420, 3.40282347e+38f);
}
BOTW_EXPORT(0x02424cfc, &action_helper_02424cfc);

void action_helper_0243fbc8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu, arg_p0);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037a7f44u, val_1, val_5, val_4);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x02c1a140u, res_6, 0x0u);
    }
}
BOTW_EXPORT(0x0243fbc8, &action_helper_0243fbc8);

void action_helper_024469e8(void* arg_p0) {
    botw::abi::call<void>(0x023fe96cu, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    if (static_cast<s32>(val_3) <= static_cast<s32>(0x0u)) {
        return;
    } else {
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x20);
        if (static_cast<f64>(fval_4) > static_cast<f64>(1.1920929e-07f)) {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x20));
            return;
        } else {
            botw::abi::call<void>(0x030ea2ccu, arg_p0);
            return;
        }
    }
}
BOTW_EXPORT(0x024469e8, &action_helper_024469e8);

void action_helper_024619fc() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x73bc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x73b8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x73a7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x73c0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x73ac, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x73c8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x73b4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x73c4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x73a8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x73b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x024619fc, &action_helper_024619fc);

void action_helper_02467248() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x703c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7038, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x7027, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7040, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x702c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7048, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x7034,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7044, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x7028, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x7030, 3.40282347e+38f);
}
BOTW_EXPORT(0x02467248, &action_helper_02467248);

void action_helper_02467d88() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7018, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7014, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x7003, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x701c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7008, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7024, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x7010,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x7020, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x7004, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x700c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02467d88, &action_helper_02467d88);

void action_helper_024695c8() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fe4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fe0, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x6fcf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fe8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fd4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6ff0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x6fdc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fec, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x6fd0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x6fd8, 3.40282347e+38f);
}
BOTW_EXPORT(0x024695c8, &action_helper_024695c8);

void action_helper_0246a378() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fb0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fac, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x6f9b, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fb4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fa0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fbc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x6fa8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6fb8, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x6f9c, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x6fa4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0246a378, &action_helper_0246a378);

void action_helper_0246cc1c() {
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6df8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6df4, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x6de3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6dfc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6de8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6e04, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x6df0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104d0000u), -0x6e00, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104d0000u), -0x6de4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104d0000u), -0x6dec, 3.40282347e+38f);
}
BOTW_EXPORT(0x0246cc1c, &action_helper_0246cc1c);

void action_helper_02b8efd8(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b2624u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x38u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b261cu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x3cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02b8efd8, &action_helper_02b8efd8);

u32 action_helper_02b96d20() {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x02e5b5a8u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02d3f64cu, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 mval_4 = 0u;
        if (res_3 == 0x0u) {
            mval_4 = 0x0u;
        } else {
            mval_4 = 0x1u;
        }
        mval_5 = mval_4;
    }
    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return (mval_5 & 0xffu);
}
BOTW_EXPORT(0x02b96d20, &action_helper_02b96d20);

void action_helper_02bc4c18(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x184);
    u32 mval_7 = 0u;
    f32 fmv_8 = 0.0f;
    if (val_3 != 0x0u) {
        mval_7 = detail::guestAddrOf(arg_p0);
        fmv_8 = static_cast<f32>(fval_2 * 0.0174532924f);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
        f32 fmv_6 = 0.0f;
        if (res_4 == 0x0u) {
            fmv_6 = static_cast<f32>(fval_2 * 0.0174532924f);
        } else {
            f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_4), 0x574);
            fmv_6 = static_cast<f32>(static_cast<f32>(fval_2 * 0.0174532924f) + fval_5);
        }
        mval_7 = res_4;
        fmv_8 = fmv_6;
    }
    botw::abi::call<void>(0x02e58b34u, mval_7, fmv_8);
}
BOTW_EXPORT(0x02bc4c18, &action_helper_02bc4c18);

void action_helper_02bd264c(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x1ab);
    if (!(static_cast<u32>(flag_1) == arg_u1)) {
        if (static_cast<u32>(flag_1) != 0x2u) {
            botw::abi::call<void>(0x02bd2044u, arg_p0);
            botw::abi::call<void>(0x02bd261cu, arg_p0);
            detail::writeField<f32>(arg_p0, 0xf4, 1.0f);
        } else {
            botw::abi::call<void>(0x02bd200cu, arg_p0);
            botw::abi::call<void>(0x02bd261cu, arg_p0);
            detail::writeField<f32>(arg_p0, 0xf4, 1.0f);
        }
    }
}
BOTW_EXPORT(0x02bd264c, &action_helper_02bd264c);

void action_helper_02bd575c(void* arg_p0) {
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x2c);
    if (!(res_1 != 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x24);
        if (!(res_2 != 0x0u)) {
            u32 res_3 = botw::abi::call<u32>(0x02bd5618u, arg_p0);
            if (!(res_3 == 0x0u)) {
                botw::abi::call<void>(0x030ea2ccu, arg_p0);
            }
        }
    }
}
BOTW_EXPORT(0x02bd575c, &action_helper_02bd575c);

void action_helper_02bec0c8(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x100);
    if (!(!(static_cast<f64>(fval_1) < static_cast<f64>(3000.0f)))) {
        botw::abi::call<void>(0x0379241cu, detail::addOffset(arg_p0, 0x100), 1.0f);
        f32 fval_2 = detail::readField<f32>(arg_p0, 0x100);
        if (!(!(static_cast<f64>(3000.0f) < static_cast<f64>(fval_2)))) {
            detail::writeField<f32>(arg_p0, 0x100, 3000.0f);
        }
    }
}
BOTW_EXPORT(0x02bec0c8, &action_helper_02bec0c8);

f32 action_helper_02c7473c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x914);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x2c);
    if (val_2 != 0x0u) {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x30);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x17d8);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        return static_cast<f32>(
            std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_5), static_cast<f64>(fval_7)));
    } else {
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_1), 0x19bc);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_8 ^ 0x80000000u));
        f64 dval_9 = detail::readField<f64>(stack_buf.ptr(), 0x8);
        u32 val_10 = detail::readField<u32>(arg_p0, 0x34);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
        return static_cast<f32>(
            std::fma(static_cast<f64>(fval_12),
                     static_cast<f64>(static_cast<f32>((dval_9 - 4503601774854144.0))),
                     static_cast<f64>(fval_11)));
    }
}
BOTW_EXPORT(0x02c7473c, &action_helper_02c7473c);

void action_helper_02cf6494(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344a3e8u, res_2, 0x1u);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        f32 fres_6 = botw::abi::call<f32>(0x02d5fe98u, val_5);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        botw::abi::call<void>(0x0344e840u, res_2, static_cast<f32>(fval_7 * fres_6));
    }
}
BOTW_EXPORT(0x02cf6494, &action_helper_02cf6494);

void action_helper_020faf34(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xbc);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    botw::abi::call<void>(0x0294cbccu, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x44);
}
BOTW_EXPORT(0x020faf34, &action_helper_020faf34);

u32 action_helper_02126814(u32 arg_u0) {
    u32 mval_6 = 0u;
    if (arg_u0 != 0x0u) {
        if (!((arg_u0 + 0x4u) != 0x0u)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        if (!((arg_u0 + 0x10u) != 0x0u)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        if (!((arg_u0 + 0x1cu) != 0x0u)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        mval_6 = arg_u0;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x28u);
        if (!(res_3 == 0x0u)) {
            if (!((res_3 + 0x4u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            if (!((res_3 + 0x10u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            if (!((res_3 + 0x1cu) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x02126814, &action_helper_02126814);

void action_helper_02180658(void* arg_p0) {
    botw::abi::call<void>(0x0211bd70u, arg_p0);
    u8 flag_2 = detail::readField<u8>(arg_p0, 0x100);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_2)))) != 0x0u) {
        return;
    } else {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0xf4);
        if (!(static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f))) {
            botw::abi::call<void>(0x0218064cu, arg_p0);
            return;
        } else {
            botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0xf4));
            return;
        }
    }
}
BOTW_EXPORT(0x02180658, &action_helper_02180658);

u32 action_helper_021fb268(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x10263910u);
            detail::writeField<u32>(arg_p0, 0x0, 0x10263a00u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x10263a00u);
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x021fb268, &action_helper_021fb268);

u32 action_helper_02206c14(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x10263910u);
            detail::writeField<u32>(arg_p0, 0x0, 0x10263a00u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x10263a00u);
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02206c14, &action_helper_02206c14);

void action_helper_02239424(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xa4);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0xa8, 0x1c, detail::addOffset(arg_p0, 0xa4));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        (void)detail::readField<u32>(arg_p0, 0xa4);
        botw::abi::call<void>(0x0383e968u, val_5);
        detail::writeField<u8>(arg_p0, 0xc6, static_cast<u8>(0x1u));
    }
}
BOTW_EXPORT(0x02239424, &action_helper_02239424);

void action_helper_0225cf08(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd4);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    botw::abi::call<void>(0x0294cbccu, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x44);
}
BOTW_EXPORT(0x0225cf08, &action_helper_0225cf08);

u32 action_helper_02273ee0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_3) != static_cast<u32>(gflag_2)) {
        return detail::guestAddrOf(detail::addOffset(arg_p0, 0x50));
    } else {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x39c);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x78);
        if (val_6 == 0x0u) {
            return 0x10549fecu;
        } else {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_4), 0x39c);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x78);
            u32 val_9 = detail::readField<u32>(detail::globalPtr(val_8), 0x240);
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x244);
            u32 mval_11 = 0u;
            if (val_9 <= 0x41u) {
                mval_11 = val_10;
            } else {
                mval_11 = (val_10 + 0x104u);
            }
            u32 val_12 = detail::readField<u32>(detail::globalPtr(mval_11), 0x0);
            if (val_12 == 0x0u) {
                return 0x10549fecu;
            } else {
                return (val_12 + 0x78u);
            }
        }
    }
}
BOTW_EXPORT(0x02273ee0, &action_helper_02273ee0);

u32 action_helper_022a0150(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02231678u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x24, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x100701d0u);
        detail::writeField<u32>(arg_p0, 0x20, 0x0u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x28u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x02231678u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x24, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x100701d0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x20, 0x0u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x022a0150, &action_helper_022a0150);

u32 action_helper_022a1e18(void* arg_p0, u32 arg_u1) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02344874u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10070b34u);
        botw::abi::call<void>(0x024439c0u, detail::addOffset(arg_p0, 0x24), arg_p0);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x44u);
        if (!(res_2 == 0x0u)) {
            botw::abi::call<void>(0x02344874u, res_2, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x10070b34u);
            botw::abi::call<void>(0x024439c0u, (res_2 + 0x24u), res_2);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x022a1e18, &action_helper_022a1e18);

u32 action_helper_022b542c(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x10263910u);
            detail::writeField<u32>(arg_p0, 0x0, 0x10263a00u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x10263a00u);
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x022b542c, &action_helper_022b542c);

void action_helper_022f6698(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x40, 0x2u);
    detail::vcallWithThis<void>(arg_p0, 0x34, 0x1c, detail::addOffset(arg_p0, 0x30));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02953114u, val_3, 0x1u);
}
BOTW_EXPORT(0x022f6698, &action_helper_022f6698);

void action_helper_02344374(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x28));
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x28);
        botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_3 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(arg_p0, 0x34));
    }
}
BOTW_EXPORT(0x02344374, &action_helper_02344374);

void action_helper_023459cc(void* arg_p0) {
    botw::abi::call<void>(0x0245f008u, arg_p0);
    detail::vcallWithThis<void>(arg_p0, 0x44, 0x1c, detail::addOffset(arg_p0, 0x40));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x3c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x40);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_2, static_cast<u32>(flag_3), 0x0u, 0x0u, -1.0f);
    u8 flag_4 = detail::readField<u8>(arg_p0, 0xb);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_4) & 0xfffffffbu)));
}
BOTW_EXPORT(0x023459cc, &action_helper_023459cc);

u32 action_helper_0236cc70(void* arg_p0) {
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x12c);
    if (static_cast<s32>(res_1) <= static_cast<s32>(0x0u)) {
        return 0x0u;
    } else {
        f32 fval_2 = detail::readField<f32>(arg_p0, 0x60);
        if (!(static_cast<f64>(fval_2) < static_cast<f64>(0.0f))) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}
BOTW_EXPORT(0x0236cc70, &action_helper_0236cc70);

void action_helper_023c5294(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd0);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        detail::vcallWithThis<void>(arg_p0, 0xd4, 0x1c, detail::addOffset(arg_p0, 0xd0));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        (void)detail::readField<u32>(arg_p0, 0xd0);
        botw::abi::call<void>(0x0383e968u, val_5);
        detail::writeField<u8>(arg_p0, 0xde, static_cast<u8>(0x1u));
    }
}
BOTW_EXPORT(0x023c5294, &action_helper_023c5294);

void action_helper_023ec21c(void* arg_p0) {
    botw::abi::call<void>(0x022c4438u, arg_p0);
    u32 val_1 = detail::readField<u32>(arg_p0, 0x8c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_2) == 0x0u)) {
        detail::vcallWithThis<void>(arg_p0, 0x94, 0x1c, detail::addOffset(arg_p0, 0x90));
        u32 val_3 = detail::readField<u32>(arg_p0, 0x90);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_3, 0x0u, 0x0u, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x023ec21c, &action_helper_023ec21c);

u32 action_helper_023fe8ec(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02aa9b78u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x14, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x100a9f70u);
        detail::writeField<u32>(arg_p0, 0x10, 0x0u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x18u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x02aa9b78u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x100a9f70u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x10, 0x0u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x023fe8ec, &action_helper_023fe8ec);

void action_helper_02411f20(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 gfval_1 = detail::readGlobal<f32>(0x10549de8u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549decu);
    f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_1)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_3)));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_7);
    botw::abi::call<void>(0x02b74230u, val_2, 0.100000001f);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x02411f20, &action_helper_02411f20);

void action_helper_0243fc3c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x50));
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x50);
        botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_3 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(arg_p0, 0x80));
    }
}
BOTW_EXPORT(0x0243fc3c, &action_helper_0243fc3c);

void action_helper_0243fe9c(void* arg_p0) {
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x50));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x02b63230u, res_3, detail::addOffset(arg_p0, 0x80));
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x50);
        botw::abi::call<void>(0x03448b44u, res_3, static_cast<f32>(fval_4 * 30.0f));
    }
}
BOTW_EXPORT(0x0243fe9c, &action_helper_0243fe9c);

void action_helper_024403e8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu, arg_p0);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037a7f44u, val_1, val_5, val_4);
    if (!(res_6 == 0x0u)) {
        botw::abi::call<void>(0x02c19bfcu, res_6);
    }
}
BOTW_EXPORT(0x024403e8, &action_helper_024403e8);

u32 action_helper_024485f4(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x4, 0x10263910u);
            detail::writeField<u32>(arg_p0, 0x0, 0x10263a00u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x10263a00u);
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x024485f4, &action_helper_024485f4);

void action_helper_024701d8(void* arg_p0, f32 arg_f0) {
    (void)arg_f0;
    detail::vcallAt<void>(arg_p0, 0xc, 0x10c);
    botw::abi::call<void>(0x033a613cu, detail::addOffset(arg_p0, 0x10));
    botw::abi::call<void>(0x033a6174u, detail::addOffset(arg_p0, 0x10), 0x1u);
}
BOTW_EXPORT(0x024701d8, &action_helper_024701d8);

u32 action_helper_02ba8bf0(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02b8f3fcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x101b5298u);
        detail::writeField<u32>(arg_p0, 0x14, 0x101b5410u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x28u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x02b8f3fcu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x101b5298u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x14, 0x101b5410u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x02ba8bf0, &action_helper_02ba8bf0);

void action_helper_02bd6470(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1b0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 res_3 = botw::abi::call<u32>(0x02e58aacu, arg_p0, fval_2);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x1b4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    botw::abi::call<void>(0x02e58aacu, res_3, fval_5);
    botw::abi::call<void>(0x02e58adcu, detail::addOffset(arg_p0, 0x134));
}
BOTW_EXPORT(0x02bd6470, &action_helper_02bd6470);

void action_helper_02be0d2c(void* arg_p0, f32 arg_f0, f32 arg_f1) {
    if (arg_p0 != nullptr) {
        detail::writeField<f32>(arg_p0, 0x4, arg_f1);
        detail::writeField<f32>(arg_p0, 0x0, arg_f0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_1 == 0x0u)) {
            detail::writeField<f32>(detail::globalPtr(res_1), 0x4, arg_f1);
            detail::writeField<f32>(detail::globalPtr(res_1), 0x0, arg_f0);
        }
    }
}
BOTW_EXPORT(0x02be0d2c, &action_helper_02be0d2c);

void action_helper_0206803c(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x1046d3acu);
    u32 res_2 = botw::abi::call<u32>(0x031ca674u, gval_1);
    if (res_2 != 0x0u) {
        detail::writeField<u8>(arg_p0, 0x2a9, static_cast<u8>(0x1u));
    } else {
        u32 res_3 = botw::abi::call<u32>(0x031cb284u, gval_1);
        if (res_3 == 0x0u) {
            detail::writeField<u8>(arg_p0, 0x2a9, static_cast<u8>(0x0u));
        } else {
            detail::writeField<u8>(arg_p0, 0x2a9, static_cast<u8>(0x1u));
        }
    }
}
BOTW_EXPORT(0x0206803c, &action_helper_0206803c);

u32 action_helper_0206a8b4(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (detail::addOffset(arg_p0, 0xc) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xc), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xc), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xc), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xc), 0x4, 0x0u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x0u);
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
        if (!(res_2 == 0x0u)) {
            if ((res_2 + 0xcu) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_2 + 0xcu)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_2 + 0xcu)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_2 + 0xcu)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_2 + 0xcu)), 0x4, 0x0u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x0206a8b4, &action_helper_0206a8b4);

void action_helper_02090d64(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 mval_10 = 0u;
    if (val_1 == 0x0u) {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x124);
        mval_10 = static_cast<u32>(flag_2);
    } else {
        u8 flag_3 = detail::readField<u8>(arg_p0, 0x124);
        u8 flag_4 = detail::readField<u8>(arg_p0, 0x125);
        u32 mval_9 = 0u;
        if (static_cast<u32>(flag_3) == 0x0u) {
            u32 mval_6 = 0u;
            if (static_cast<u32>(flag_4) == 0x0u) {
                mval_6 = static_cast<u32>(flag_3);
            } else {
                botw::abi::call<void>(0x0339a0c4u, val_1);
                u8 flag_5 = detail::readField<u8>(arg_p0, 0x124);
                mval_6 = static_cast<u32>(flag_5);
            }
            mval_9 = mval_6;
        } else {
            u32 mval_8 = 0u;
            if (static_cast<u32>(flag_4) != 0x0u) {
                mval_8 = static_cast<u32>(flag_3);
            } else {
                botw::abi::call<void>(0x0339a080u, val_1);
                u8 flag_7 = detail::readField<u8>(arg_p0, 0x124);
                mval_8 = static_cast<u32>(flag_7);
            }
            mval_9 = mval_8;
        }
        mval_10 = mval_9;
    }
    detail::writeField<u8>(arg_p0, 0x125, static_cast<u8>(mval_10));
}
BOTW_EXPORT(0x02090d64, &action_helper_02090d64);

void action_helper_02091400(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 mval_10 = 0u;
    if (val_1 == 0x0u) {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x24);
        mval_10 = static_cast<u32>(flag_2);
    } else {
        u8 flag_3 = detail::readField<u8>(arg_p0, 0x24);
        u8 flag_4 = detail::readField<u8>(arg_p0, 0x25);
        u32 mval_9 = 0u;
        if (static_cast<u32>(flag_3) == 0x0u) {
            u32 mval_6 = 0u;
            if (static_cast<u32>(flag_4) == 0x0u) {
                mval_6 = static_cast<u32>(flag_3);
            } else {
                botw::abi::call<void>(0x0339a0c4u, val_1);
                u8 flag_5 = detail::readField<u8>(arg_p0, 0x24);
                mval_6 = static_cast<u32>(flag_5);
            }
            mval_9 = mval_6;
        } else {
            u32 mval_8 = 0u;
            if (static_cast<u32>(flag_4) != 0x0u) {
                mval_8 = static_cast<u32>(flag_3);
            } else {
                botw::abi::call<void>(0x0339a080u, val_1);
                u8 flag_7 = detail::readField<u8>(arg_p0, 0x24);
                mval_8 = static_cast<u32>(flag_7);
            }
            mval_9 = mval_8;
        }
        mval_10 = mval_9;
    }
    detail::writeField<u8>(arg_p0, 0x25, static_cast<u8>(mval_10));
}
BOTW_EXPORT(0x02091400, &action_helper_02091400);

void action_helper_020b611c(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x020ba9ecu, arg_p0);
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0xc4);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_1), 0xbc);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
        if (!(static_cast<f64>(static_cast<f32>(std::fma(
                  static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                  static_cast<f64>(static_cast<f32>(fval_6 - fval_5)),
                  static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_4 - fval_3) *
                                                    static_cast<f32>(fval_4 - fval_3)))))) <
              static_cast<f64>(0.0100000007f))) {
            botw::abi::call<void>(0x024c4a00u, res_1, fval_6, fval_4);
        }
    }
}
BOTW_EXPORT(0x020b611c, &action_helper_020b611c);

u32 action_helper_020fc9b8(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x020fb6f8u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x84, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x10020620u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x88u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x020fb6f8u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x84, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x10020620u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x020fc9b8, &action_helper_020fc9b8);

void action_helper_0210a1a0(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02b14d4cu, (arg_u0 + 0x94u));
        botw::abi::call<void>(0x02b61568u, (arg_u0 + 0x8cu));
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0210a1a0, &action_helper_0210a1a0);

void action_helper_0213b954(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    if (arg_p0 != nullptr) {
        u32 mval_3 = 0u;
        u32 mval_4 = 0u;
        if (static_cast<s32>(arg_u1) <= static_cast<s32>(0x0u)) {
            mval_3 = 0x0u;
            mval_4 = 0x0u;
        } else {
            u32 mval_1 = 0u;
            u32 mval_2 = 0u;
            if (arg_u2 != 0x0u) {
                mval_1 = arg_u1;
                mval_2 = arg_u2;
            } else {
                mval_1 = 0x0u;
                mval_2 = 0x0u;
            }
            mval_3 = mval_1;
            mval_4 = mval_2;
        }
        detail::writeField<u32>(arg_p0, 0x4, mval_4);
        detail::writeField<u32>(arg_p0, 0x0, mval_3);
    } else {
        u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
        if (!(res_5 == 0x0u)) {
            u32 mval_8 = 0u;
            u32 mval_9 = 0u;
            if (static_cast<s32>(arg_u1) <= static_cast<s32>(0x0u)) {
                mval_8 = 0x0u;
                mval_9 = 0x0u;
            } else {
                u32 mval_6 = 0u;
                u32 mval_7 = 0u;
                if (arg_u2 != 0x0u) {
                    mval_6 = arg_u1;
                    mval_7 = arg_u2;
                } else {
                    mval_6 = 0x0u;
                    mval_7 = 0x0u;
                }
                mval_8 = mval_6;
                mval_9 = mval_7;
            }
            detail::writeField<u32>(detail::globalPtr(res_5), 0x4, mval_9);
            detail::writeField<u32>(detail::globalPtr(res_5), 0x0, mval_8);
        }
    }
}
BOTW_EXPORT(0x0213b954, &action_helper_0213b954);

void action_helper_0222b1f8(void* arg_p0, u32 arg_u1, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x54);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(arg_f0 * 30.0f));
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x0379440cu, detail::addOffset(arg_p0, 0x28),
                          detail::addOffset(stack_buf.ptr(), 0x8), fval_2,
                          static_cast<f32>(arg_f0 * 30.0f), 0.00499999989f);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x28);
    botw::abi::call<void>(0x03448b44u, arg_u1, fval_3);
}
BOTW_EXPORT(0x0222b1f8, &action_helper_0222b1f8);

u32 action_helper_0225947c(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0210da34u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x78, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x10063cc4u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x7cu);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x0210da34u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x78, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x10063cc4u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x0225947c, &action_helper_0225947c);

u32 action_helper_0225e140(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x023066e4u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x74, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x10064af8u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x78u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x023066e4u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x74, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x10064af8u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x0225e140, &action_helper_0225e140);

void action_helper_0228567c(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0xc, 0x1006ca10u);
        botw::abi::call<void>(0x0347339cu, detail::addOffset(arg_p0, 0x24), 0x2u);
        detail::writeField<u32>(arg_p0, 0xc, 0x102c94acu);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x0228567c, &action_helper_0228567c);

void action_helper_022c53a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
        if (val_4 == 0x0u) {
        } else {
            botw::abi::call<void>(0x02b745b4u, val_4, 0.5f);
        }
        botw::abi::call<void>(0x022c4ba0u, arg_p0);
    } else {
        botw::abi::call<void>(0x02b744a0u, res_2, 0.5f);
        botw::abi::call<void>(0x022c4ba0u, arg_p0);
    }
}
BOTW_EXPORT(0x022c53a0, &action_helper_022c53a0);

void action_helper_02358a58(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x023587a0u, arg_p0);
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x394);
        if (!(val_3 == 0x0u)) {
            u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x10b);
            if (!(((static_cast<u32>(flag_4) >> 1u) & 0x1u) == 0x0u)) {
                botw::abi::call<void>(0x0370e02cu, val_3);
                u32 val_6 = detail::readField<u32>(arg_p0, 0x70);
                botw::abi::call<void>(0x037102f8u, val_3, val_6);
            }
        }
    }
}
BOTW_EXPORT(0x02358a58, &action_helper_02358a58);

u32 action_helper_0236cc04(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x68);
    if (!(static_cast<f64>(fval_1) > static_cast<f64>(0.0f))) {
        (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
        return 0x1u;
    } else {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x74);
        if (!(static_cast<f64>(fval_3) > static_cast<f64>(0.0f))) {
            (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
            return 0x1u;
        } else {
            f32 fval_5 = detail::readField<f32>(arg_p0, 0x80);
            if (!(static_cast<f64>(fval_5) > static_cast<f64>(0.0f))) {
                (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
                return 0x1u;
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0236cb50u, arg_p0);
                if (res_7 == 0x0u) {
                    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
                    return 0x0u;
                } else {
                    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
                    return 0x1u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0236cc04, &action_helper_0236cc04);

void action_helper_02372e08(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    if (val_1 != 0x0u) {
        u32 res_2 = botw::abi::call<u32>(0x03485c18u, val_1);
        if (!(res_2 != 0x0u)) {
            u32 val_3 = detail::readField<u32>(arg_p0, 0x1c);
            u32 val_4 = detail::readField<u32>(arg_p0, 0x28);
            botw::abi::call<void>(0x03486d80u, val_4, val_3);
            u32 val_6 = detail::readField<u32>(arg_p0, 0x28);
            botw::abi::call<void>(0x03485e4cu, val_6);
        }
    } else {
        botw::abi::call<void>(0x02372cc8u, arg_p0);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x28);
        if (!(val_8 == 0x0u)) {
            u32 res_9 = botw::abi::call<u32>(0x03485c18u, val_8);
            if (!(res_9 != 0x0u)) {
                u32 val_10 = detail::readField<u32>(arg_p0, 0x1c);
                u32 val_11 = detail::readField<u32>(arg_p0, 0x28);
                botw::abi::call<void>(0x03486d80u, val_11, val_10);
                u32 val_13 = detail::readField<u32>(arg_p0, 0x28);
                botw::abi::call<void>(0x03485e4cu, val_13);
            }
        }
    }
}
BOTW_EXPORT(0x02372e08, &action_helper_02372e08);

u32 action_helper_023e8d38(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x020ff788u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0x7c, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x100a6c54u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x80u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x020ff788u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x7c, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x100a6c54u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x023e8d38, &action_helper_023e8d38);

u32 action_helper_02c6430c(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02aa9b78u, arg_p0, arg_u1);
        detail::writeField<u8>(arg_p0, 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(arg_p0, 0xc, 0x101c8c58u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x14u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x02aa9b78u, res_1, arg_u1);
            detail::writeField<u8>(detail::globalPtr(res_1), 0x10, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x101c8c58u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x02c6430c, &action_helper_02c6430c);

u32 action_helper_03119614(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u8>(arg_p0, 0x10, static_cast<u8>(0x0u));
        detail::writeField<u32>(arg_p0, 0xc, 0x10282748u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x14u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_1, arg_u1);
            detail::writeField<u8>(detail::globalPtr(res_1), 0x10, static_cast<u8>(0x0u));
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x10282748u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x03119614, &action_helper_03119614);

u32 action_helper_032812b4(void* arg_p0, u32 arg_u1) {
    u32 res_1 = botw::abi::call<u32>(0x030e13c4u, arg_u1);
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0331df04u, (res_1 + 0x100u));
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            detail::writeField<u8>(arg_p0, 0x2c, static_cast<u8>(0x1u));
            return 0x1u;
        }
    }
}
BOTW_EXPORT(0x032812b4, &action_helper_032812b4);

void action_helper_020683a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::vcallWithThis<void>(arg_p0, 0x6a8, 0x1c, detail::addOffset(arg_p0, 0x6a4));
    (void)detail::readField<u32>(arg_p0, 0x6a4);
    botw::abi::call<void>(0x0383e968u, val_1);
    botw::abi::call<void>(0x02068180u, arg_p0, detail::addOffset(arg_p0, 0x278));
}
BOTW_EXPORT(0x020683a0, &action_helper_020683a0);

void action_helper_020861c8(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x84, 0x1000f900u);
        botw::abi::call<void>(0x03177798u, arg_p0);
        botw::abi::call<void>(0x03176280u, detail::addOffset(arg_p0, 0x10), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x020861c8, &action_helper_020861c8);

void action_helper_02089cfc(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953498u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0208911cu, arg_p0, arg_u1);
        detail::writeField<u8>(arg_p0, 0x100, static_cast<u8>(0x1u));
    }
}
BOTW_EXPORT(0x02089cfc, &action_helper_02089cfc);

void action_helper_020cce28(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x020cce14u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        (void)detail::readField<f32>(arg_p0, 0x20);
        botw::abi::call<void>(0x02b738c0u, res_2);
    }
}
BOTW_EXPORT(0x020cce28, &action_helper_020cce28);

void action_helper_020cea28(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x30);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x34);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x3c);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x38);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_1 * fval_3));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_2 * fval_3));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_4 * fval_3));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_5);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
    botw::abi::call<void>(0x03c6fe08u, (val_6 + 0x1f8u), detail::addOffset(stack_buf.ptr(), 0x14),
                          arg_u1);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x020cea28, &action_helper_020cea28);

void action_helper_020cec08(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x020cea28u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        (void)detail::readField<f32>(arg_p0, 0x2c);
        botw::abi::call<void>(0x02b738c0u, res_2);
    }
}
BOTW_EXPORT(0x020cec08, &action_helper_020cec08);

void action_helper_020fc4a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x2c);
        botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_3 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(arg_p0, 0x6c));
    }
}
BOTW_EXPORT(0x020fc4a0, &action_helper_020fc4a0);

void action_helper_021014a0(u32 arg_u0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    (void)arg_u0;
    (void)arg_u1;
    (void)arg_u2;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u3 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xbu);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x2u);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0x10));
    }
}
BOTW_EXPORT(0x021014a0, &action_helper_021014a0);

void action_helper_021082f4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x3fc);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x84);
        if (!(val_3 != 0x0u)) {
            detail::vcallAt<void>(detail::globalPtr(res_2), 0x1c, 0x5c, 0x4u,
                                  detail::addOffset(arg_p0, 0x7c));
        }
    }
}
BOTW_EXPORT(0x021082f4, &action_helper_021082f4);

void action_helper_021310f8(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x18, 0x10028e18u);
        botw::abi::call<void>(0x0378da14u, detail::addOffset(arg_p0, 0x60));
        botw::abi::call<void>(0x0327f58cu, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x021310f8, &action_helper_021310f8);

void action_helper_021966bc(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b7f8a0u, detail::addOffset(arg_p0, 0x1c), val_1);
    botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x40));
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x40);
    botw::abi::call<void>(0x02b81398u, detail::addOffset(arg_p0, 0x1c),
                          detail::addOffset(arg_p0, 0x4c), arg_u1, arg_u1, 0x1u, 0x1u, fval_3);
}
BOTW_EXPORT(0x021966bc, &action_helper_021966bc);

void action_helper_02239498(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xa4);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        u8 flag_4 = detail::readField<u8>(arg_p0, 0xc6);
        if (!(static_cast<u32>(flag_4) == 0x0u)) {
            u32 res_5 = botw::abi::call<u32>(0x0383f578u, detail::addOffset(arg_p0, 0xf8), 0x1u);
            if (!(res_5 == 0x0u)) {
                botw::abi::call<void>(0x0383f67cu, detail::addOffset(arg_p0, 0xf8));
            }
        }
    }
}
BOTW_EXPORT(0x02239498, &action_helper_02239498);

void action_helper_0226d960(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953498u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0226d2c8u, arg_p0, arg_u1);
        detail::writeField<u8>(arg_p0, 0xe4, static_cast<u8>(0x1u));
    }
}
BOTW_EXPORT(0x0226d960, &action_helper_0226d960);
} // namespace uking::action
