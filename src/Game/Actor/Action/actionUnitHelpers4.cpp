// Dual-mode Wii U / native layout.
#include <array>
#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void action_helper_023d6e08(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x104);
    u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, (res_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x10);
    u32 res_4 = detail::vcallAt<u32>(arg_p0, 0xc, 0x114);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    botw::abi::call<void>(0x0294d048u, val_5, 0x0u, res_1, arg_u1, 0x0u, res_4, 0x1u, 0x0u,
                          static_cast<f32>((dval_3 - 4503601774854144.0)), 1.0f);
}
BOTW_EXPORT(0x023d6e08, &action_helper_023d6e08);

void action_helper_023dadb4(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
    u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x114);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, (res_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x10);
    u32 res_4 = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    botw::abi::call<void>(0x0294d048u, val_5, 0x0u, res_1, arg_u1, 0x0u, res_4, 0x1u, 0x0u,
                          static_cast<f32>((dval_3 - 4503601774854144.0)), 1.0f);
}
BOTW_EXPORT(0x023dadb4, &action_helper_023dadb4);

void action_helper_02bf4cb4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x1ea);
    if (static_cast<u32>(flag_1) != 0x0u) {
        if (static_cast<u32>(flag_1) != 0x1u) {
            if (static_cast<u32>(flag_1) != 0x2u) {
                if (static_cast<u32>(flag_1) != 0x3u) {
                    botw::abi::call<void>(0x02bf483cu, arg_p0);
                    detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                    botw::abi::call<void>(0x02bf3088u, detail::addOffset(arg_p0, 0x1e8), 0x1u);
                } else {
                    botw::abi::call<void>(0x02bf45d0u, arg_p0);
                    detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                    botw::abi::call<void>(0x02bf3088u, detail::addOffset(arg_p0, 0x1e8), 0x1u);
                }
            } else {
                botw::abi::call<void>(0x02bf4520u, arg_p0);
                detail::writeField<f32>(arg_p0, 0x58, 1.0f);
                botw::abi::call<void>(0x02bf3088u, detail::addOffset(arg_p0, 0x1e8), 0x1u);
            }
        } else {
            botw::abi::call<void>(0x02bf4018u, arg_p0);
            detail::writeField<f32>(arg_p0, 0x58, 1.0f);
            botw::abi::call<void>(0x02bf3088u, detail::addOffset(arg_p0, 0x1e8), 0x1u);
        }
    } else {
        botw::abi::call<void>(0x02bf3fe0u, arg_p0);
        detail::writeField<f32>(arg_p0, 0x58, 1.0f);
        botw::abi::call<void>(0x02bf3088u, detail::addOffset(arg_p0, 0x1e8), 0x1u);
    }
}
BOTW_EXPORT(0x02bf4cb4, &action_helper_02bf4cb4);

u32 action_helper_02c64434(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    u32 res_3 = botw::abi::call<u32>(0x0370e3bcu, val_2, 0x0u, 0x0u);
    if (res_3 == 0x0u) {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37166a4u);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x394);
        u32 res_6 = botw::abi::call<u32>(0x0370f324u, val_5, 0x2u, 0x0u, 0x0u, 0x0u,
                                         detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
        if (res_6 == 0x0u) {
            return 0x0u;
        } else {
            u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x8dc);
            detail::writeField<u32>(detail::globalPtr(val_7), 0x8dc, (val_8 | 0x8000000u));
            u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x8dc);
            detail::writeField<u32>(detail::globalPtr(val_9), 0x8dc, (val_10 | 0x10000000u));
            detail::writeField<u8>(arg_p0, 0x10, static_cast<u8>(0x1u));
            return 0x1u;
        }
    } else {
        botw::abi::call<void>(0x030ea2ccu, arg_p0);
        return 0x1u;
    }
}
BOTW_EXPORT(0x02c64434, &action_helper_02c64434);

void action_helper_02cc8a84(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x8ec);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x8ec, (val_2 & 0xfffffffeu));
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr((val_3 + 0x12c8u)), 0x0);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr((val_3 + 0x12c8u)), 0x4);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr((val_3 + 0x1238u)), 0x0);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr((val_3 + 0x1238u)), 0x4);
    u32 val_8 = detail::readField<u32>(arg_p0, 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_4 - fval_6));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_5 - fval_7));
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_3), 0x12d0);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_3), 0x1240);
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_11);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_9 - fval_10));
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_12);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_13);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x1304, -1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x1300, fval_14);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x12fc, fval_14);
    u32 val_15 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_16 = detail::readField<f32>(detail::globalPtr(val_15), 0x0);
    f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    u32 val_20 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x8,
                            static_cast<f32>(fval_18 * static_cast<f32>(1.0f / fval_16)));
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10,
                            static_cast<f32>(fval_17 * static_cast<f32>(1.0f / fval_16)));
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0xc,
                            static_cast<f32>(fval_19 * static_cast<f32>(1.0f / fval_16)));
    u32 val_23 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_21);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_23);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_22);
    detail::writeField<f32>(detail::globalPtr(val_20), 0x12d4, fval_24);
    f32 fval_25 = detail::readField<f32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(detail::globalPtr(val_20), 0x12d8, fval_25);
    f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(detail::globalPtr(val_20), 0x12dc, fval_26);
}
BOTW_EXPORT(0x02cc8a84, &action_helper_02cc8a84);

void action_helper_020fbd48(void* arg_p0) {
    detail::vcallAt<void>(arg_p0, 0xc, 0x11c);
    f32 fres_2 = botw::abi::call<f32>(0x020fbad8u, arg_p0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x18);
    detail::writeField<f32>(arg_p0, 0x78, fres_2);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    botw::abi::call<void>(0x020fbbfcu, arg_p0, fval_4);
    f32 fres_6 = botw::abi::call<f32>(0x020fbb40u, arg_p0);
    detail::writeField<f32>(arg_p0, 0x7c, fres_6);
    f32 fres_7 = detail::vcallAt<f32>(arg_p0, 0xc, 0x154);
    botw::abi::call<void>(0x020fbcf8u, arg_p0, fres_7);
    detail::vcallAt<void>(arg_p0, 0xc, 0x14c, detail::addOffset(arg_p0, 0x2c),
                          detail::addOffset(arg_p0, 0x6c));
    u32 val_10 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_11 = botw::abi::call<u32>(0x037966a8u, val_10);
    if (!(res_11 == 0x0u)) {
        botw::abi::call<void>(0x0344a3e8u, res_11, 0x1u);
        f32 fval_12 = detail::readField<f32>(arg_p0, 0x2c);
        botw::abi::call<void>(0x03448b44u, res_11, static_cast<f32>(fval_12 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_11, detail::addOffset(arg_p0, 0x6c));
    }
}
BOTW_EXPORT(0x020fbd48, &action_helper_020fbd48);

void action_helper_023fa9cc(void* arg_p0, u32 arg_u1, u32 arg_u2, u32 arg_u3, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_u3 == 0x0u) {
        u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x104);
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0294d048u, val_2, arg_u1, res_1, arg_u2, 0x0u, 0x1u, 0x1u, 0x0u,
                              arg_f0, 1.0f);
    } else {
        u32 res_3 = detail::vcallAt<u32>(arg_p0, 0xc, 0x104);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
        botw::abi::call<void>(0x0294d048u, val_4, arg_u1, (res_3 | 0x40u), arg_u2, 0x0u, 0x1u, 0x1u,
                              0x0u, arg_f0, 1.0f);
    }
}
BOTW_EXPORT(0x023fa9cc, &action_helper_023fa9cc);

void action_helper_02bb0078(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        detail::writeField<u8>(arg_p0, 0x216, static_cast<u8>(0x0u));
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
        if (res_3 != 0x0u) {
            f32 fval_4 = detail::readField<f32>(arg_p0, 0x148);
            f32 fval_5 = detail::readField<f32>(arg_p0, 0x14c);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_3), 0x550);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_3), 0x554);
            f32 fval_8 = detail::readField<f32>(arg_p0, 0x150);
            detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_6 - fval_4));
            detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_7 - fval_5));
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            f32 fval_10 = detail::readField<f32>(arg_p1, 0x8);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_3), 0x558);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_11 - fval_8));
            f32 fval_14 = detail::readField<f32>(arg_p1, 0x0);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_9);
            f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x14);
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x18);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_17);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fval_14)));
            u32 mval_19 = 0u;
            if (!(static_cast<f64>(0.0f) <
                  static_cast<f64>(static_cast<f32>(std::fma(
                      static_cast<f64>(fval_18), static_cast<f64>((-(fval_14))),
                      static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_15 * fval_12) +
                                                        static_cast<f32>(fval_16 * fval_13)))))))) {
                mval_19 = 0x2u;
            } else {
                mval_19 = 0x1u;
            }
            detail::writeField<u8>(arg_p0, 0x216, static_cast<u8>(mval_19));
        } else {
            detail::writeField<u8>(arg_p0, 0x216, static_cast<u8>(0x0u));
        }
    }
}
BOTW_EXPORT(0x02bb0078, &action_helper_02bb0078);

u32 action_helper_02173f68(void* arg_p0, u32 arg_u1) {
    u32 mval_8 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02175ddcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10035d00u);
        if (detail::addOffset(arg_p0, 0x80) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x80), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x80), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x80), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x80), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x80), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x80), 0x4, 0x0u);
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
        if (detail::addOffset(arg_p0, 0x98) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x98), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x98), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x98), 0x8, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
            }
        }
        detail::writeField<u8>(arg_p0, 0xb4, static_cast<u8>(0x0u));
        detail::writeField<f32>(arg_p0, 0xa4, 0.0f);
        detail::writeField<f32>(arg_p0, 0xb0, 0.600000024f);
        detail::writeField<f32>(arg_p0, 0xa8, 0.0f);
        detail::writeField<f32>(arg_p0, 0xac, 0.0f);
        mval_8 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0xb8u);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x02175ddcu, res_4, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x10035d00u);
            if ((res_4 + 0x80u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x80u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x80u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x80u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x80u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x80u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x80u)), 0x4, 0x0u);
            } else {
                u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_6 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x0u);
                }
            }
            if ((res_4 + 0x98u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x98u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x98u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x98u)), 0x8, 0x0u);
            } else {
                u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_7 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_7), 0x8, 0x0u);
                }
            }
            detail::writeField<u8>(detail::globalPtr(res_4), 0xb4, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::globalPtr(res_4), 0xa4, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_4), 0xb0, 0.600000024f);
            detail::writeField<f32>(detail::globalPtr(res_4), 0xa8, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_4), 0xac, 0.0f);
        }
        mval_8 = res_4;
    }
    return mval_8;
}
BOTW_EXPORT(0x02173f68, &action_helper_02173f68);

u32 action_helper_02341d00(void* arg_p0, u32 arg_u1) {
    u32 mval_12 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x020f3fe4u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10089e78u);
        if (detail::addOffset(arg_p0, 0xd4) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xd4), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xd4), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xd4), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xd4), 0x0, 0x0u);
            if (detail::addOffset(arg_p0, 0xe4) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0xe4), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0xe4), 0x0, 0x10263a00u);
            } else {
                u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_2 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                }
            }
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xd4), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xd4), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xd4), 0x20, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x24u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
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
                detail::writeField<u32>(detail::globalPtr(res_3), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x20, 0x0u);
            }
        }
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02b44c48u, detail::addOffset(arg_p0, 0xf8), val_5);
        mval_12 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x1b0u);
        if (!(res_6 == 0x0u)) {
            botw::abi::call<void>(0x020f3fe4u, res_6, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x10089e78u);
            if ((res_6 + 0xd4u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_6 + 0xd4u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0xd4u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0xd4u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0xd4u)), 0x0, 0x0u);
                if (((res_6 + 0xd4u) + 0x10u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0xd4u) + 0x10u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_6 + 0xd4u) + 0x10u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_8 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_6 + 0xd4u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0xd4u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_6 + 0xd4u)), 0x20, 0x0u);
            } else {
                u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x24u);
                if (!(res_9 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_9), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x0u);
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
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_9), 0x20, 0x0u);
                }
            }
            u32 val_11 = detail::readField<u32>(detail::globalPtr(res_6), 0x0);
            botw::abi::call<void>(0x02b44c48u, (res_6 + 0xf8u), val_11);
        }
        mval_12 = res_6;
    }
    return mval_12;
}
BOTW_EXPORT(0x02341d00, &action_helper_02341d00);

f32 action_helper_0238f658(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x58);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    u32 gval_4 = detail::readGlobal<u32>(0x104864c8u);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_4 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104864c8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864ccu), 0x0, 0x10096930u);
    }
    f32 fmv_12 = 0.0f;
    if (val_5 == 0x0u) {
        fmv_12 = static_cast<f32>((dval_3 - 4503601774854144.0));
    } else {
        u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0xe8, 0xc, 0x104864ccu);
        f32 fmv_10 = 0.0f;
        if (res_6 == 0x0u) {
            fmv_10 = static_cast<f32>((dval_3 - 4503601774854144.0));
        } else {
            f32 fmv_9 = 0.0f;
            if (val_5 == 0x0u) {
                fmv_9 = static_cast<f32>((dval_3 - 4503601774854144.0));
            } else {
                f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_5), 0x910);
                f32 fmv_8 = 0.0f;
                if (static_cast<f64>(fval_7) < static_cast<f64>(0.0f)) {
                    fmv_8 = static_cast<f32>((dval_3 - 4503601774854144.0));
                } else {
                    fmv_8 = fval_7;
                }
                fmv_9 = fmv_8;
            }
            fmv_10 = fmv_9;
        }
        fmv_12 = fmv_10;
    }
    return fmv_12;
}
BOTW_EXPORT(0x0238f658, &action_helper_0238f658);

u32 action_helper_023adb7c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) >= static_cast<s32>(0x0u)) {
        u32 gval_3 = detail::readGlobal<u32>(0x104867bcu);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_3 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1009d488u);
        }
        u32 mval_7 = 0u;
        if (val_4 == 0x0u) {
            mval_7 = 0x0u;
        } else {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_4), 0xe8, 0xc, 0x104867b8u);
            u32 mval_6 = 0u;
            if (res_5 != 0x0u) {
                mval_6 = val_4;
            } else {
                mval_6 = 0x0u;
            }
            mval_7 = mval_6;
        }
        u32 mval_10 = 0u;
        if (mval_7 == 0x0u) {
            mval_10 = 0x0u;
        } else {
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(mval_7), 0xe8, 0x554);
            u32 mval_9 = 0u;
            if (res_8 == 0x0u) {
                mval_9 = 0x0u;
            } else {
                mval_9 = 0x1u;
            }
            mval_10 = mval_9;
        }
        return (mval_10 & 0xffu);
    } else {
        return 0x0u;
    }
}
BOTW_EXPORT(0x023adb7c, &action_helper_023adb7c);

void action_helper_023dc5dc(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10487aa4u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a4d74u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10487aa0u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                u8 flag_4 = detail::readField<u8>(arg_p0, 0x1a);
                if (!(static_cast<u32>(flag_4) == 0x0u)) {
                    botw::abi::call<void>(0x0248730cu, val_2, 0x1u, 0x0u, 0x1u);
                }
                u8 flag_6 = detail::readField<u8>(arg_p0, 0x19);
                if (!(static_cast<u32>(flag_6) == 0x0u)) {
                    botw::abi::call<void>(0x024873c4u, val_2, 0x1u);
                    u16 hval_8 = detail::readField<u16>(detail::globalPtr(val_2), 0xea4);
                    botw::abi::call<void>(0x024873e8u, val_2,
                                          (((static_cast<u32>(hval_8) >> 2u) & 0x1u) ^ 0x1u));
                }
                botw::abi::call<void>(0x02487634u, val_2);
            }
        }
    }
}
BOTW_EXPORT(0x023dc5dc, &action_helper_023dc5dc);

void action_helper_020d71f4(void* arg_p0, f32 arg_f0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x4);
    if (static_cast<f64>(fval_1) == static_cast<f64>(0.0f)) {
        detail::writeField<f32>(arg_p0, 0x4, arg_f0);
        detail::writeField<u32>(arg_p0, 0x8, 0x0u);
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x8);
        if (val_2 != 0x2u) {
            if (!(static_cast<f64>(static_cast<f32>(fval_1 * arg_f0)) < static_cast<f64>(0.0f))) {
                detail::writeField<f32>(arg_p0, 0x4, arg_f0);
                detail::writeField<u32>(arg_p0, 0x8, 0x0u);
            } else {
                detail::writeField<u32>(arg_p0, 0x8, 0x2u);
            }
        } else {
            if (static_cast<f64>(static_cast<f32>(fval_1 * arg_f0)) < static_cast<f64>(0.0f)) {
                botw::abi::call<void>(0x0379241cu, arg_p0, -1.0f);
                f32 fval_3 = detail::readField<f32>(arg_p0, 0x0);
                if (static_cast<f64>(fval_3) > static_cast<f64>(0.0f)) {
                    detail::writeField<u32>(arg_p0, 0x8, 0x2u);
                } else {
                    detail::writeField<f32>(arg_p0, 0x4, arg_f0);
                    detail::writeField<u32>(arg_p0, 0x8, 0x1u);
                }
            } else {
                detail::writeField<u32>(arg_p0, 0x8, 0x0u);
            }
        }
    }
}
BOTW_EXPORT(0x020d71f4, &action_helper_020d71f4);

void action_helper_02121f8c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100273f0u, 0x1u, 0x0u, 0x0u, -1.0f);
    u32 res_2 = botw::abi::call<u32>(0x02121ec4u, arg_p0);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
        const f32 result =
            botw::abi::call<f32>(0x02d3d370u, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x3715ea8u);
        botw::abi::call<void>(0x0370e720u, val_4, 0x0u, 0x0u,
                              detail::addOffset(stack_buf.ptr(), 0x14), result);
    }
}
BOTW_EXPORT(0x02121f8c, &action_helper_02121f8c);

u32 action_helper_021942e8(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003b170u);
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
    u32 mval_18 = 0u;
    if (mval_5 == 0x0u) {
        mval_18 = 0x0u;
    } else {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_5), 0x970);
        u32 mval_17 = 0u;
        if (val_6 == 0x0u) {
            u32 res_7 = botw::abi::call<u32>(0x021940a8u, arg_p0);
            u32 mval_10 = 0u;
            if (res_7 != 0x0u) {
                mval_10 = 0x1u;
            } else {
                u32 res_8 = botw::abi::call<u32>(0x02194190u, arg_p0);
                u32 mval_9 = 0u;
                if (res_8 == 0x0u) {
                    mval_9 = 0x0u;
                } else {
                    mval_9 = 0x1u;
                }
                mval_10 = mval_9;
            }
            mval_17 = mval_10;
        } else {
            u8 flag_11 = detail::readField<u8>(detail::globalPtr(val_6), 0x10);
            u32 mval_16 = 0u;
            if ((static_cast<u32>(flag_11) & 0x1u) != 0x0u) {
                mval_16 = 0x0u;
            } else {
                u32 res_12 = botw::abi::call<u32>(0x021940a8u, arg_p0);
                u32 mval_15 = 0u;
                if (res_12 != 0x0u) {
                    mval_15 = 0x1u;
                } else {
                    u32 res_13 = botw::abi::call<u32>(0x02194190u, arg_p0);
                    u32 mval_14 = 0u;
                    if (res_13 == 0x0u) {
                        mval_14 = 0x0u;
                    } else {
                        mval_14 = 0x1u;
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
BOTW_EXPORT(0x021942e8, &action_helper_021942e8);

u32 action_helper_021d58f0(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    if (((val_2 >> 26u) & 0x1u) != 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02b62bc8u, val_1);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0x1c, 0x44);
            u32 res_5 = botw::abi::call<u32>(0x02b6c870u, res_4);
            if (res_5 == 0x0u) {
                return 0x0u;
            } else {
                u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(res_3), 0x1c, 0xe4,
                                                 detail::addOffset(stack_buf.ptr(), 0x8));
                if (res_6 == 0x0u) {
                    return 0x0u;
                } else {
                    u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
                    botw::abi::call<void>(0x02959f64u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          val_7, res_3);
                    botw::abi::call<void>(0x021d5668u, arg_p0, arg_u1,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
                    return 0x1u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x021d58f0, &action_helper_021d58f0);

u32 action_helper_0237ba10() {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    u32 res_1 = botw::abi::call<u32>(0x02d41c94u, detail::addOffset(stack_buf.ptr(), 0x8));
    if (res_1 == 0x0u) {
        botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
        return 0x0u;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02d3fc64u, detail::addOffset(stack_buf.ptr(), 0x8));
        if (res_3 == 0x0u) {
            u32 res_4 = botw::abi::call<u32>(0x02d3f130u, detail::addOffset(stack_buf.ptr(), 0x8));
            if (res_4 == 0x0u) {
                u32 res_5 =
                    botw::abi::call<u32>(0x02d3da10u, detail::addOffset(stack_buf.ptr(), 0x8));
                if (res_5 == 0x0u) {
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    return 0x0u;
                } else {
                    botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8),
                                          0x2u);
                    return 0x3u;
                }
            } else {
                botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
                return 0x2u;
            }
        } else {
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            (void)detail::readField<u32>(stack_buf.ptr(), 0x1c);
            return 0x1u;
        }
    }
}
BOTW_EXPORT(0x0237ba10, &action_helper_0237ba10);

void action_helper_020e882c(void* arg_p0, void* arg_p1, u32 arg_u2) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x030e0790u, arg_u2, 0xf42c303u);
    if (res_1 == 0x0u) {
        detail::writeField<u8>(arg_p1, 0x0, static_cast<u8>(0x0u));
        return;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8000004u);
        auto* receiver = botw::abi::call<void*>(0x030e0414u, arg_u2);
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03799f3cu, val_3, receiver, detail::addOffset(stack_buf.ptr(), 0x8),
                              0x0u, 0x1u);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x031abb78u, val_5, 0x1001ceacu);
        detail::vcallAt<void>(arg_p0, 0xc, 0x154);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x0378a24cu, val_8, 0x0u);
        return;
    }
}
BOTW_EXPORT(0x020e882c, &action_helper_020e882c);

u32 action_helper_02217618(void* arg_p0, u32 arg_u1) {
    u32 mval_14 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x021f5de0u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10057228u);
        if (detail::addOffset(arg_p0, 0x28) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x28), 0xc, 0x0u);
            botw::abi::call<void>(0x0420cbd8u, detail::addOffset(arg_p0, 0x38), 0x3u, 0x8u,
                                  0x2217eecu);
            if (detail::addOffset(arg_p0, 0x50) != nullptr) {
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x4, 0x10263910u);
                detail::writeField<u32>(detail::addOffset(arg_p0, 0x50), 0x0, 0x10263a00u);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x10263a00u);
                }
            }
        } else {
            u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x30u);
            if (!(res_4 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x0u);
                botw::abi::call<void>(0x0420cbd8u, (res_4 + 0x10u), 0x3u, 0x8u, 0x2217eecu);
                if ((res_4 + 0x28u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x28u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_4 + 0x28u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_6 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x10263a00u);
                    }
                }
            }
        }
        mval_14 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x58u);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x021f5de0u, res_7, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_7), 0xc, 0x10057228u);
            if ((res_7 + 0x28u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_7 + 0x28u)), 0xc, 0x0u);
                botw::abi::call<void>(0x0420cbd8u, ((res_7 + 0x28u) + 0x10u), 0x3u, 0x8u,
                                      0x2217eecu);
                if (((res_7 + 0x28u) + 0x28u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x28u) + 0x28u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_7 + 0x28u) + 0x28u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_10 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_10), 0x0, 0x10263a00u);
                    }
                }
            } else {
                u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0x30u);
                if (!(res_11 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_11), 0xc, 0x0u);
                    botw::abi::call<void>(0x0420cbd8u, (res_11 + 0x10u), 0x3u, 0x8u, 0x2217eecu);
                    if ((res_11 + 0x28u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x28u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_11 + 0x28u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_13 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_13), 0x0, 0x10263a00u);
                        }
                    }
                }
            }
        }
        mval_14 = res_7;
    }
    return mval_14;
}
BOTW_EXPORT(0x02217618, &action_helper_02217618);

void action_helper_0235fec8(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x24);
    if (!(static_cast<f64>(static_cast<f32>(fval_1 / fval_2)) < static_cast<f64>(0.0f))) {
        f32 fmv_3 = 0.0f;
        if (!(static_cast<f64>(static_cast<f32>(fval_1 / fval_2)) > static_cast<f64>(1.0f))) {
            fmv_3 = static_cast<f32>(fval_1 / fval_2);
        } else {
            fmv_3 = 1.0f;
        }
        u32 gval_4 = detail::readGlobal<u32>(0x10463f38u);
        u32 res_5 = botw::abi::call<u32>(0x02d497c4u, gval_4);
        if (!(res_5 == 0x0u)) {
            u32 val_6 = detail::readField<u32>(arg_p0, 0x10);
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
            if (val_7 == 0x0u) {
                botw::abi::call<void>(0x02d37dd8u, res_5, fmv_3);
            } else {
                botw::abi::call<void>(0x02d37dd8u, res_5, static_cast<f32>(1.0f - fmv_3));
            }
        }
    } else {
        u32 gval_8 = detail::readGlobal<u32>(0x10463f38u);
        u32 res_9 = botw::abi::call<u32>(0x02d497c4u, gval_8);
        if (res_9 != 0x0u) {
            u32 val_10 = detail::readField<u32>(arg_p0, 0x10);
            u32 val_11 = detail::readField<u32>(detail::globalPtr(val_10), 0x0);
            if (val_11 == 0x0u) {
                botw::abi::call<void>(0x02d37dd8u, res_9, 0.0f);
            } else {
                botw::abi::call<void>(0x02d37dd8u, res_9, static_cast<f32>(1.0f - 0.0f));
            }
        }
    }
}
BOTW_EXPORT(0x0235fec8, &action_helper_0235fec8);

f32 action_helper_02b93c68(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1cc);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1d0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x204);
    f32 fval_6 = detail::readField<f32>(arg_p0, 0x200);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_6,
                          static_cast<f32>(1.0f - fval_4), 1.0f, fval_3,
                          detail::readField<f32>(detail::globalPtr(val_1), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x1cc);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x1bc);
    u32 val_10 = detail::readField<u32>(arg_p0, 0x1c0);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    u32 val_13 = detail::readField<u32>(arg_p0, 0x1d0);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_12, fval_12,
                          fval_11, fval_11, fval_15,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02b93c68, &action_helper_02b93c68);

void action_helper_02ba09ec(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x130u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x100);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 >= 0x4u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_4), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10263950u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x101b3b04u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa0)));
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x94));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x94);
        detail::writeField<u8>(detail::globalPtr(val_7), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x101b3b04u);
        botw::abi::call<void>(0x031f6aa0u, val_8, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x94));
        detail::writeField<u8>(arg_p0, 0x11d, static_cast<u8>(0x1u));
    } else {
        detail::writeField<u8>(arg_p0, 0x11d, static_cast<u8>(val_2));
    }
}
BOTW_EXPORT(0x02ba09ec, &action_helper_02ba09ec);

void action_helper_02ba0ac4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x130u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x104);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 >= 0x4u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_4), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10263950u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x101b3b04u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa0)));
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x94));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x94);
        detail::writeField<u8>(detail::globalPtr(val_7), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x101b3b04u);
        botw::abi::call<void>(0x031f6aa0u, val_8, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x94));
        detail::writeField<u8>(arg_p0, 0x11e, static_cast<u8>(0x3u));
    } else {
        detail::writeField<u8>(arg_p0, 0x11e, static_cast<u8>(val_2));
    }
}
BOTW_EXPORT(0x02ba0ac4, &action_helper_02ba0ac4);

void action_helper_02ba6b58(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x130u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x100);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 >= 0x4u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_4), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10263950u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x101b4624u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa0)));
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x94));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x94);
        detail::writeField<u8>(detail::globalPtr(val_7), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x101b4624u);
        botw::abi::call<void>(0x031f6aa0u, val_8, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x94));
        detail::writeField<u8>(arg_p0, 0x11d, static_cast<u8>(0x1u));
    } else {
        detail::writeField<u8>(arg_p0, 0x11d, static_cast<u8>(val_2));
    }
}
BOTW_EXPORT(0x02ba6b58, &action_helper_02ba6b58);

void action_helper_02ba6c30(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x130u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x104);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 >= 0x4u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x14)));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263950u);
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u8 gflag_5 = detail::readGlobal<u8>(0x10263a00u);
        detail::writeField<u8>(detail::globalPtr(val_4), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x80u);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10263950u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x101b4624u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94,
                                detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xa0)));
        botw::abi::call<void>(0x030b0fbcu, detail::addOffset(stack_buf.ptr(), 0x94));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x94);
        detail::writeField<u8>(detail::globalPtr(val_7), 0x0,
                               static_cast<u8>(static_cast<u32>(gflag_5)));
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x101b4624u);
        botw::abi::call<void>(0x031f6aa0u, val_8, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x94));
        detail::writeField<u8>(arg_p0, 0x11e, static_cast<u8>(0x3u));
    } else {
        detail::writeField<u8>(arg_p0, 0x11e, static_cast<u8>(val_2));
    }
}
BOTW_EXPORT(0x02ba6c30, &action_helper_02ba6c30);

void action_helper_02bd17f4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x1a9);
    if (((static_cast<u32>(flag_1) >> 1u) & 0x1u) == 0x0u) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x17c);
        const f32 rate = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
        const f32 result = botw::abi::call<f32>(0x02e590f0u, res_4);
        botw::abi::call<void>(0x02b8f350u, detail::addOffset(arg_p0, 0x78),
                              detail::addOffset(arg_p0, 0x60), result, rate);
        u32 res_7 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
        const f32 result_2 = botw::abi::call<f32>(0x02e590f0u, res_7);
        botw::abi::call<void>(0x02b8f350u, detail::addOffset(arg_p0, 0x7c),
                              detail::addOffset(arg_p0, 0x64), result_2, 0.4f);
    } else {
        u32 val_9 = detail::readField<u32>(arg_p0, 0x140);
        const f32 rate = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        u32 res_11 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
        const f32 result = botw::abi::call<f32>(0x02e590f0u, res_11);
        botw::abi::call<void>(0x02b8f350u, detail::addOffset(arg_p0, 0x78),
                              detail::addOffset(arg_p0, 0x60), result, rate);
        u32 res_14 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
        const f32 result_2 = botw::abi::call<f32>(0x02e590f0u, res_14);
        botw::abi::call<void>(0x02b8f350u, detail::addOffset(arg_p0, 0x7c),
                              detail::addOffset(arg_p0, 0x64), result_2, 0.4f);
    }
}
BOTW_EXPORT(0x02bd17f4, &action_helper_02bd17f4);

f32 action_helper_02be67b4(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x13c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x140);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x1a8);
    f32 fval_6 = detail::readField<f32>(arg_p0, 0x1a4);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_6,
                          static_cast<f32>(1.0f - fval_4), 1.0f, fval_3,
                          detail::readField<f32>(detail::globalPtr(val_1), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x13c);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x12c);
    u32 val_10 = detail::readField<u32>(arg_p0, 0x130);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
    u32 val_13 = detail::readField<u32>(arg_p0, 0x140);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_12, fval_12,
                          fval_11, fval_11, fval_15,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02be67b4, &action_helper_02be67b4);

// Moves a value by the stick: with a target from the lock-on, without one by the stick's x axis.
f32 action_helper_020d7120(u32 arg_u0, f32 value, f32 speed, f32 scale) {
    if (arg_u0 != 0u)
        return std::fma(botw::abi::call<f32>(0x02e585b8u, arg_u0), scale, value);
    botw::GuestLocal<std::array<be<f32>, 2>> stick;
    botw::abi::call<void>(0x02e58d1cu, stick.ptr());
    const f32 step = speed * detail::getWorldDelta(botw::abi::call<u32>(0x020077c4u));
    return -std::fma(static_cast<f32>((*stick)[0]), step, -value);
}
BOTW_EXPORT(0x020d7120, &action_helper_020d7120);

void action_helper_02104430(u32 arg_u0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u3 == 0x0u)) {
        botw::abi::call<void>(0x0337cfacu, arg_u3);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xbu);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0x8));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x2u);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0x10));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x0u);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0x14));
        u32 res_6 = botw::abi::call<u32>(0x03487148u, arg_u1);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, res_6);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, res_6);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0x18));
        u32 res_8 = botw::abi::call<u32>(0x03487148u, arg_u2);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, res_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, res_8);
        botw::abi::call<void>(0x0337cef8u, arg_u3, detail::addOffset(stack_buf.ptr(), 0x1c));
    }
}
BOTW_EXPORT(0x02104430, &action_helper_02104430);

void action_helper_0219e6b0(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10463f38u);
    u32 res_2 = botw::abi::call<u32>(0x02d497c4u, gval_1);
    if (res_2 == 0x0u) {
        return;
    } else {
        if (arg_u1 < 0x1u) {
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8000013u);
            botw::abi::call<void>(0x030e9a28u, arg_p0,
                                  detail::readField<u32>(detail::globalPtr(res_2), 0x3d8),
                                  detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
            return;
        } else {
            if (arg_u1 == 0x1u) {
                detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8000014u);
                botw::abi::call<void>(0x030e9a28u, arg_p0,
                                      detail::readField<u32>(detail::globalPtr(res_2), 0x3d8),
                                      detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                return;
            } else {
                if (arg_u1 == 0x2u) {
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x8000015u);
                    botw::abi::call<void>(0x030e9a28u, arg_p0,
                                          detail::readField<u32>(detail::globalPtr(res_2), 0x3d8),
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
                    return;
                } else {
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0219e6b0, &action_helper_0219e6b0);

u32 action_helper_021ccfbc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    const u32 result = botw::abi::call<u32>(0x02c1960cu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    u32 res_4 = botw::abi::call<u32>(0x034bcbbcu, val_3, result);
    if (res_4 == 0x0u) {
        return 0x0u;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10045530u);
        u32 res_5 =
            botw::abi::call<u32>(0x034a9a10u, res_4, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 gval_6 = detail::readGlobal<u32>(0x1048659cu);
        if (!(gval_6 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x1048659cu), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10487208u), 0x0, 0x10045490u);
        }
        u32 mval_9 = 0u;
        if (res_5 == 0x0u) {
            mval_9 = 0x0u;
        } else {
            u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(res_5), 0xc, 0x14, 0x10487208u);
            u32 mval_8 = 0u;
            if (res_7 != 0x0u) {
                mval_8 = res_5;
            } else {
                mval_8 = 0x0u;
            }
            mval_9 = mval_8;
        }
        return mval_9;
    }
}
BOTW_EXPORT(0x021ccfbc, &action_helper_021ccfbc);

u32 action_helper_022419ec(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (arg_u1 < 0x13u) {
        detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x02241854u, arg_p0, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
        u32 res_2 = botw::abi::call<u32>(0x030e0facu, detail::addOffset(stack_buf.ptr(), 0x8));
        if (res_2 == 0x0u) {
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            return 0x0u;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x800005bu);
            auto* receiver =
                botw::abi::call<void*>(0x030e0414u, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
            botw::abi::call<void>(0x03799f3cu, val_4, receiver,
                                  detail::addOffset(stack_buf.ptr(), 0x14), 0x0u, 0x1u);
            botw::abi::call<void>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
            return 0x1u;
        }
    } else {
        return 0x1u;
    }
}
BOTW_EXPORT(0x022419ec, &action_helper_022419ec);

void action_helper_0243fcac(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<f64>(-1.1920929e-07f) > static_cast<f64>((-(fval_2)))) {
        botw::abi::call<void>(0x03793c14u, detail::addOffset(arg_p0, 0x5c), fval_2);
        botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x5c));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
        if (!(res_6 == 0x0u)) {
            f32 fval_7 = detail::readField<f32>(arg_p0, 0x5c);
            f32 fval_8 = detail::readField<f32>(arg_p0, 0x60);
            f32 fval_9 = detail::readField<f32>(arg_p0, 0x64);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_7 * 30.0f));
            detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_8 * 30.0f));
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_9 * 30.0f));
            u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, val_11);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_12);
            botw::abi::call<void>(0x0344afc8u, res_6, detail::addOffset(stack_buf.ptr(), 0x14));
        }
    } else {
        if (static_cast<f64>((-(fval_2))) > static_cast<f64>(1.1920929e-07f)) {
            botw::abi::call<void>(0x03793c14u, detail::addOffset(arg_p0, 0x5c), fval_2);
            botw::abi::call<void>(0x03793ad8u, detail::addOffset(arg_p0, 0x5c));
            u32 val_15 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_16 = botw::abi::call<u32>(0x037966a8u, val_15);
            if (!(res_16 == 0x0u)) {
                f32 fval_17 = detail::readField<f32>(arg_p0, 0x5c);
                f32 fval_18 = detail::readField<f32>(arg_p0, 0x60);
                f32 fval_19 = detail::readField<f32>(arg_p0, 0x64);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_17 * 30.0f));
                detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_18 * 30.0f));
                u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0xc);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_20);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_19 * 30.0f));
                u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x10);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_21);
                detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_22);
                botw::abi::call<void>(0x0344afc8u, res_16,
                                      detail::addOffset(stack_buf.ptr(), 0x14));
            }
        } else {
            u32 val_23 = detail::readField<u32>(arg_p0, 0x0);
            u32 res_24 = botw::abi::call<u32>(0x037966a8u, val_23);
            if (!(res_24 == 0x0u)) {
                botw::abi::call<void>(0x0344afc8u, res_24, 0x10549dd0u);
            }
        }
    }
}
BOTW_EXPORT(0x0243fcac, &action_helper_0243fcac);

void action_helper_02baa5b0(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b57ecu);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x54u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b57f8u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x58u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b57e4u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x5cu),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b5800u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x60u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b57f0u);
    botw::abi::call<void>(0x030e9be0u, arg_u0, (arg_u0 + 0x64u),
                          detail::addOffset(stack_buf.ptr(), 0x8));
}
BOTW_EXPORT(0x02baa5b0, &action_helper_02baa5b0);

void action_helper_02166ac8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037a4ed8u, val_1);
    if (res_2 == 0x0u) {
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0xa8);
        u16 hval_4 = detail::readField<u16>(detail::globalPtr(res_2), 0x60);
        detail::writeField<u16>(detail::globalPtr(res_2), 0x60,
                                static_cast<u16>((static_cast<u32>(hval_4) | 0x10u)));
        detail::writeField<u32>(detail::globalPtr(res_2), 0xa8, ((val_3 | 0x42u) & 0xfffff3ffu));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_6 = botw::abi::call<u32>(0x0294e940u, val_5);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(res_6), 0x0);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_7);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(res_6), 0x4);
        u8 flag_10 = detail::readField<u8>(arg_p0, 0xa2);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_9);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(res_6), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_11);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
        if (static_cast<u32>(flag_10) != 0x0u) {
            f32 fval_13 = detail::readField<f32>(arg_p0, 0xa8);
            f32 fval_14 = detail::readField<f32>(arg_p0, 0xac);
            f32 fval_15 = detail::readField<f32>(arg_p0, 0xa4);
            detail::writeField<f32>(detail::globalPtr(res_2), 0xc, fval_14);
            detail::writeField<f32>(detail::globalPtr(res_2), 0x4, fval_15);
            detail::writeField<f32>(detail::globalPtr(res_2), 0x8,
                                    static_cast<f32>(fval_13 + fval_12));
        } else {
            f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_17 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(detail::globalPtr(res_2), 0xc, fval_17);
            detail::writeField<f32>(detail::globalPtr(res_2), 0x4, fval_18);
            detail::writeField<f32>(detail::globalPtr(res_2), 0x8,
                                    static_cast<f32>(fval_16 + fval_12));
        }
    }
}
BOTW_EXPORT(0x02166ac8, &action_helper_02166ac8);

void action_helper_021cbe70(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, 0x100452d4u);
    if (!(res_5 == 0x0u)) {
        botw::abi::call<void>(0x02c199ecu, res_5, 0x0u);
    }
    u8 flag_7 = detail::readField<u8>(arg_p0, 0x9c);
    if (!(static_cast<u32>(flag_7) != 0x0u)) {
        botw::abi::call<void>(0x0362a904u, detail::addOffset(arg_p0, 0x20), 0x2u);
        detail::writeField<u8>(arg_p0, 0x9c, static_cast<u8>(0x1u));
    }
    u32 res_9 = botw::abi::call<u32>(0x03799d7cu, val_1, 0x0u);
    if (!(res_9 == 0x0u)) {
        u8 flag_10 = detail::readField<u8>(detail::globalPtr(res_9), 0x88);
        if (!(static_cast<u32>(flag_10) == 0x2u)) {
            botw::abi::call<void>(0x031979fcu, res_9, 0x0u, 0x2u, 0x0u, 0x1u, 0x0u);
        }
    }
}
BOTW_EXPORT(0x021cbe70, &action_helper_021cbe70);

void action_helper_021f14fc(void* arg_p0, void* arg_p1, u32 arg_u2) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1004e430u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02019140u, val_2);
            }
        }
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    botw::abi::call<void>(0x0294d404u, val_5, val_6, arg_p1, 0x0u, arg_u2, 0x0u, 1.0f);
}
BOTW_EXPORT(0x021f14fc, &action_helper_021f14fc);

void action_helper_021f27d4(void* arg_p0, void* arg_p1, void* arg_p2) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1004e840u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 =
            detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u, 0x104867bcu);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02019140u, val_2);
            }
        }
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x28);
    botw::abi::call<void>(0x0294d53cu, val_5, val_6, arg_p1, 0x0u, arg_p2, val_7, 1.0f);
}
BOTW_EXPORT(0x021f27d4, &action_helper_021f27d4);

void action_helper_023b06a0(void* arg_p0, void* arg_p1, u32 arg_u2) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1009da48u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02019140u, val_2);
            }
        }
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    botw::abi::call<void>(0x0294d404u, val_5, val_6, arg_p1, 0x0u, arg_u2, 0x0u, 1.0f);
}
BOTW_EXPORT(0x023b06a0, &action_helper_023b06a0);

f32 action_helper_02b93a90(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x188);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x1e0);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1e4);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x18c);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), fval_2, fval_2,
                          fval_3, fval_3, fval_5,
                          detail::readField<f32>(detail::globalPtr(val_4), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x18c);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x188);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x1ec);
    f32 fval_13 = detail::readField<f32>(arg_p0, 0x1e8);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), 0.0f, fval_13,
                          static_cast<f32>(1.0f - fval_11), 1.0f, fval_10,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02b93a90, &action_helper_02b93a90);

f32 action_helper_02b93b60(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1b0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1b4);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1fc);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x1f8);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_5,
                          static_cast<f32>(1.0f - fval_3), 1.0f, fval_4,
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x1b0);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x1f0);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x1f4);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x1b4);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_9, fval_9,
                          fval_10, fval_10, fval_12,
                          detail::readField<f32>(detail::globalPtr(val_11), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02b93b60, &action_helper_02b93b60);

f32 action_helper_02b94c44(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1b0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x1f0);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1f4);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x1b4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), fval_2, fval_2,
                          fval_3, fval_3, fval_5,
                          detail::readField<f32>(detail::globalPtr(val_4), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x1b4);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x1b0);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x1fc);
    f32 fval_13 = detail::readField<f32>(arg_p0, 0x1f8);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), 0.0f, fval_13,
                          static_cast<f32>(1.0f - fval_11), 1.0f, fval_10,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02b94c44, &action_helper_02b94c44);

void action_helper_02b94d60(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x188);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18c);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1ec);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x1e8);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_5,
                          static_cast<f32>(1.0f - fval_3), 1.0f, fval_4,
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x188);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x1e0);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x1e4);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x18c);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_9, fval_9,
                          fval_10, fval_10, fval_12,
                          detail::readField<f32>(detail::globalPtr(val_11), 0x0));
    botw::abi::call<void>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02b94d60, &action_helper_02b94d60);

void action_helper_02bc6e54(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x034c9a98u, arg_u1);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0xc));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x1u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x10));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x14));
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xau);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x18));
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x9u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x1c));
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x2u);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x20));
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0xcu);
    botw::abi::call<void>(0x034c9b4cu, arg_u1, detail::addOffset(stack_buf.ptr(), 0x24));
}
BOTW_EXPORT(0x02bc6e54, &action_helper_02bc6e54);

f32 action_helper_02be5e94(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf4);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x164);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x168);
    u32 val_4 = detail::readField<u32>(arg_p0, 0xf8);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), fval_2, fval_2,
                          fval_3, fval_3, fval_5,
                          detail::readField<f32>(detail::globalPtr(val_4), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0xf8);
    u32 val_9 = detail::readField<u32>(arg_p0, 0xf4);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x178);
    f32 fval_13 = detail::readField<f32>(arg_p0, 0x174);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), 0.0f, fval_13,
                          static_cast<f32>(1.0f - fval_11), 1.0f, fval_10,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02be5e94, &action_helper_02be5e94);

f32 action_helper_02be77c0(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x120);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x124);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x194);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x190);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_5,
                          static_cast<f32>(1.0f - fval_3), 1.0f, fval_4,
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x120);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x188);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x18c);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x124);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_9, fval_9,
                          fval_10, fval_10, fval_12,
                          detail::readField<f32>(detail::globalPtr(val_11), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02be77c0, &action_helper_02be77c0);

f32 action_helper_02be8538(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x120);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x188);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x18c);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x124);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), fval_2, fval_2,
                          fval_3, fval_3, fval_5,
                          detail::readField<f32>(detail::globalPtr(val_4), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x124);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x120);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x194);
    f32 fval_13 = detail::readField<f32>(arg_p0, 0x190);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), 0.0f, fval_13,
                          static_cast<f32>(1.0f - fval_11), 1.0f, fval_10,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02be8538, &action_helper_02be8538);

void action_helper_02be8608(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf4);
    u32 val_2 = detail::readField<u32>(arg_p0, 0xf8);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x178);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x174);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_5,
                          static_cast<f32>(1.0f - fval_3), 1.0f, fval_4,
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0xf4);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x164);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x168);
    u32 val_11 = detail::readField<u32>(arg_p0, 0xf8);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_9, fval_9,
                          fval_10, fval_10, fval_12,
                          detail::readField<f32>(detail::globalPtr(val_11), 0x0));
    botw::abi::call<void>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02be8608, &action_helper_02be8608);

f32 action_helper_02bf2fac(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0xfc);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x180);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x184);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x100);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), fval_2, fval_2,
                          fval_3, fval_3, fval_5,
                          detail::readField<f32>(detail::globalPtr(val_4), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x100);
    u32 val_9 = detail::readField<u32>(arg_p0, 0xfc);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x194);
    f32 fval_13 = detail::readField<f32>(arg_p0, 0x190);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), 0.0f, fval_13,
                          static_cast<f32>(1.0f - fval_11), 1.0f, fval_10,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02bf2fac, &action_helper_02bf2fac);

f32 action_helper_02bf476c(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x128);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x12c);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1b0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x1ac);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_5,
                          static_cast<f32>(1.0f - fval_3), 1.0f, fval_4,
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x128);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x1a4);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x1a8);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x12c);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_9, fval_9,
                          fval_10, fval_10, fval_12,
                          detail::readField<f32>(detail::globalPtr(val_11), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02bf476c, &action_helper_02bf476c);

f32 action_helper_02bf5524(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x128);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x1a4);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x1a8);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x12c);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), fval_2, fval_2,
                          fval_3, fval_3, fval_5,
                          detail::readField<f32>(detail::globalPtr(val_4), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0x12c);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x128);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x1b0);
    f32 fval_13 = detail::readField<f32>(arg_p0, 0x1ac);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), 0.0f, fval_13,
                          static_cast<f32>(1.0f - fval_11), 1.0f, fval_10,
                          detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    return botw::abi::call<f32>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02bf5524, &action_helper_02bf5524);

void action_helper_02bf55f4(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_1 = detail::readField<u32>(arg_p0, 0xfc);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x100);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x194);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x190);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f, fval_5,
                          static_cast<f32>(1.0f - fval_3), 1.0f, fval_4,
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
    f32 fres_7 =
        botw::abi::call<f32>(0x02e55c78u, detail::addOffset(stack_buf.ptr(), 0x8), 0xau, arg_f0);
    botw::abi::call<void>(0x02e55e1cu, detail::addOffset(stack_buf.ptr(), 0x24));
    u32 val_8 = detail::readField<u32>(arg_p0, 0xfc);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x180);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x184);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x100);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
    botw::abi::call<void>(0x02e55e7cu, detail::addOffset(stack_buf.ptr(), 0x24), fval_9, fval_9,
                          fval_10, fval_10, fval_12,
                          detail::readField<f32>(detail::globalPtr(val_11), 0x0));
    botw::abi::call<void>(0x02e5614cu, detail::addOffset(stack_buf.ptr(), 0x24), fres_7);
}
BOTW_EXPORT(0x02bf55f4, &action_helper_02bf55f4);

void action_helper_0350e9a0() {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x03bb14d8u);
    if (!(res_1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x102d3f0cu);
        u32 res_2 =
            botw::abi::call<u32>(0x03bbffb8u, res_1, detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(res_2 == 0x0u)) {
            detail::vcallAt<void>(detail::globalPtr(res_2), 0x8, 0x2c, -1.0f);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x102d3f14u);
        u32 res_4 =
            botw::abi::call<u32>(0x03bbffb8u, res_1, detail::addOffset(stack_buf.ptr(), 0x10));
        if (!(res_4 == 0x0u)) {
            detail::vcallAt<void>(detail::globalPtr(res_4), 0x8, 0x2c, -1.0f);
        }
    }
}
BOTW_EXPORT(0x0350e9a0, &action_helper_0350e9a0);

u32 action_helper_020cf4c0(void* arg_p0, u32 arg_u1) {
    u32 mval_10 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10019598u);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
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
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
        } else {
            u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!(res_3 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0x0u);
                if ((res_3 + 0x8u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x8u)), 0x4, 0x10263910u);
                    detail::writeField<u32>(detail::globalPtr((res_3 + 0x8u)), 0x0, 0x10263a00u);
                } else {
                    u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_4 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr(res_3), 0x10, 0x0u);
            }
        }
        botw::abi::call<void>(0x02b614e0u, detail::addOffset(arg_p0, 0x24));
        mval_10 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
        if (!(res_5 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_5, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x10019598u);
            if ((res_5 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x4, 0x0u);
                if (((res_5 + 0x10u) + 0x8u) != 0x0u) {
                    detail::writeField<u32>(detail::globalPtr(((res_5 + 0x10u) + 0x8u)), 0x4,
                                            0x10263910u);
                    detail::writeField<u32>(detail::globalPtr(((res_5 + 0x10u) + 0x8u)), 0x0,
                                            0x10263a00u);
                } else {
                    u32 res_7 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                    if (!(res_7 == 0x0u)) {
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x4, 0x10263910u);
                        detail::writeField<u32>(detail::globalPtr(res_7), 0x0, 0x10263a00u);
                    }
                }
                detail::writeField<u32>(detail::globalPtr((res_5 + 0x10u)), 0x10, 0x0u);
            } else {
                u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!(res_8 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x4, 0x0u);
                    if ((res_8 + 0x8u) != 0x0u) {
                        detail::writeField<u32>(detail::globalPtr((res_8 + 0x8u)), 0x4,
                                                0x10263910u);
                        detail::writeField<u32>(detail::globalPtr((res_8 + 0x8u)), 0x0,
                                                0x10263a00u);
                    } else {
                        u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                        if (!(res_9 == 0x0u)) {
                            detail::writeField<u32>(detail::globalPtr(res_9), 0x4, 0x10263910u);
                            detail::writeField<u32>(detail::globalPtr(res_9), 0x0, 0x10263a00u);
                        }
                    }
                    detail::writeField<u32>(detail::globalPtr(res_8), 0x10, 0x0u);
                }
            }
            botw::abi::call<void>(0x02b614e0u, (res_5 + 0x24u));
        }
        mval_10 = res_5;
    }
    return mval_10;
}
BOTW_EXPORT(0x020cf4c0, &action_helper_020cf4c0);

u32 action_helper_0211e0b8(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486348u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486348u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864bcu), 0x0, 0x10026f0cu);
    }
    u32 mval_17 = 0u;
    if (val_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
        mval_17 = val_3;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864bcu);
        u32 mval_16 = 0u;
        if (res_4 == 0x0u) {
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
            mval_16 = val_5;
        } else {
            u32 mval_15 = 0u;
            if (val_2 == 0x0u) {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
                mval_15 = val_6;
            } else {
                u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x6ec);
                u32 mval_14 = 0u;
                if (res_7 == 0x0u) {
                    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
                    mval_14 = val_8;
                } else {
                    u32 res_9 = botw::abi::call<u32>(0x03486c10u, res_7);
                    u32 mval_13 = 0u;
                    if (res_9 != 0x0u) {
                        mval_13 = res_7;
                    } else {
                        u32 res_10 = botw::abi::call<u32>(0x03485c18u, res_7);
                        u32 mval_12 = 0u;
                        if (res_10 != 0x0u) {
                            mval_12 = res_7;
                        } else {
                            u32 val_11 = detail::readField<u32>(detail::globalPtr(val_2), 0xf4);
                            mval_12 = val_11;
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
    return mval_17;
}
BOTW_EXPORT(0x0211e0b8, &action_helper_0211e0b8);

void action_helper_02144ea4(void* arg_p0, u32 arg_u1) {
    if (!(arg_u1 != 0x0u)) {
        detail::vcallWithThis<void>(arg_p0, 0x2c, 0x1c, detail::addOffset(arg_p0, 0x28));
        u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    }
    u32 val_2 = detail::readField<u32>(arg_p0, 0xb4);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_3))) {
        detail::vcallWithThis<void>(arg_p0, 0xb8, 0x1c, detail::addOffset(arg_p0, 0xb4));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x8c);
        u32 val_6 = detail::readField<u32>(arg_p0, 0xb4);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_6, 0x0u, 0x0u, val_7, -1.0f);
    }
}
BOTW_EXPORT(0x02144ea4, &action_helper_02144ea4);

u32 action_helper_0218e998(void* arg_p0) {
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
    u32 mval_14 = 0u;
    if (mval_5 == 0x0u) {
        mval_14 = 0x0u;
    } else {
        u32 val_6 = detail::readField<u32>(detail::globalPtr(mval_5), 0x970);
        u32 mval_13 = 0u;
        if (val_6 == 0x0u) {
            u32 res_7 = botw::abi::call<u32>(0x0218e8a8u, arg_p0);
            u32 mval_8 = 0u;
            if (res_7 == 0x0u) {
                mval_8 = 0x0u;
            } else {
                mval_8 = 0x1u;
            }
            mval_13 = mval_8;
        } else {
            u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_6), 0x10);
            u32 mval_12 = 0u;
            if ((static_cast<u32>(flag_9) & 0x1u) != 0x0u) {
                mval_12 = 0x0u;
            } else {
                u32 res_10 = botw::abi::call<u32>(0x0218e8a8u, arg_p0);
                u32 mval_11 = 0u;
                if (res_10 == 0x0u) {
                    mval_11 = 0x0u;
                } else {
                    mval_11 = 0x1u;
                }
                mval_12 = mval_11;
            }
            mval_13 = mval_12;
        }
        mval_14 = mval_13;
    }
    return (mval_14 & 0xffu);
}
BOTW_EXPORT(0x0218e998, &action_helper_0218e998);

void action_helper_021d9758(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x54);
    if (static_cast<f64>(fval_1) > static_cast<f64>(1.1920929e-07f)) {
        botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x54));
        botw::abi::call<void>(0x02b73a54u, arg_u1, 0.0f);
        botw::abi::call<void>(0x02b744a0u, arg_u1, 0.0f);
        return;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0344a464u, arg_u1);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, res_2);
        u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, res_2);
        if (val_3 == 0x1u) {
            return;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x1u);
            botw::abi::call<void>(0x0344a898u, arg_u1, detail::addOffset(stack_buf.ptr(), 0xc));
            return;
        }
    }
}
BOTW_EXPORT(0x021d9758, &action_helper_021d9758);

void action_helper_020793d8(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xa8);
    if (!(static_cast<u32>(flag_1) != 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        detail::writeField<u8>(arg_p0, 0xa8, static_cast<u8>(0x1u));
        botw::abi::call<void>(0x0362a904u, detail::addOffset(arg_p0, 0x24), 0x2u);
        u32 res_4 = botw::abi::call<u32>(0x03799d7cu, val_2, 0x0u);
        if (res_4 != 0x0u && detail::readField<u8>(detail::globalPtr(res_4), 0x88) != 0x2u) {
            botw::abi::call<void>(0x031979fcu, res_4, 0x0u, 0x2u, 0x0u, 0x1u, 0x0u);
        }
        u32 res_9 = botw::abi::call<u32>(0x02c1960cu);
        detail::vcallAt<void>(detail::globalPtr(res_9), 0x4, 0x1c);
        u32 val_11 = detail::readField<u32>(detail::globalPtr(res_9), 0x0);
        u32 res_12 = botw::abi::call<u32>(0x037a7f44u, val_2, val_11, 0x1000d864u);
        if (!(res_12 == 0x0u)) {
            botw::abi::call<void>(0x02c199ecu, res_12, 0x0u);
        }
    }
}
BOTW_EXPORT(0x020793d8, &action_helper_020793d8);

u32 action_helper_020dd0dc(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    u32 res_1 = botw::abi::call<u32>(0x030e13c4u, arg_u1);
    if (res_1 != 0x0u) {
        u32 res_2 = botw::abi::call<u32>(0x0331e3d0u, (res_1 + 0x100u));
        u32 mval_30 = 0u;
        if (res_2 == 0x1u) {
            u32 mval_8 = 0u;
            if (res_1 == 0x0u) {
                mval_8 = 0x0u;
            } else {
                u32 val_3 = detail::readField<u32>(detail::globalPtr((res_1 + 0x100u)), 0x4);
                u32 mval_7 = 0u;
                if (val_3 != 0x1u) {
                    mval_7 = 0x0u;
                } else {
                    u32 mval_6 = 0u;
                    if (res_1 == 0x0u) {
                        mval_6 = 0x1u;
                    } else {
                        u32 res_4 = botw::abi::call<u32>(0x0331df04u, (res_1 + 0x100u));
                        u32 mval_5 = 0u;
                        if (res_4 != 0x0u) {
                            mval_5 = 0x0u;
                        } else {
                            mval_5 = 0x1u;
                        }
                        mval_6 = mval_5;
                    }
                    mval_7 = mval_6;
                }
                mval_8 = mval_7;
            }
            mval_30 = mval_8;
        } else {
            u32 mval_29 = 0u;
            if (res_2 == 0x3u) {
                u32 mval_14 = 0u;
                if (res_1 == 0x0u) {
                    mval_14 = 0x0u;
                } else {
                    u32 val_9 = detail::readField<u32>(detail::globalPtr((res_1 + 0x100u)), 0x4);
                    u32 mval_13 = 0u;
                    if (val_9 != 0x1u) {
                        mval_13 = 0x0u;
                    } else {
                        u32 mval_12 = 0u;
                        if (res_1 == 0x0u) {
                            mval_12 = 0x1u;
                        } else {
                            u32 res_10 = botw::abi::call<u32>(0x0331df04u, (res_1 + 0x100u));
                            u32 mval_11 = 0u;
                            if (res_10 != 0x0u) {
                                mval_11 = 0x0u;
                            } else {
                                mval_11 = 0x1u;
                            }
                            mval_12 = mval_11;
                        }
                        mval_13 = mval_12;
                    }
                    mval_14 = mval_13;
                }
                mval_29 = mval_14;
            } else {
                u32 mval_28 = 0u;
                if (res_2 == 0x4u) {
                    u32 mval_20 = 0u;
                    if (res_1 == 0x0u) {
                        mval_20 = 0x0u;
                    } else {
                        u32 val_15 =
                            detail::readField<u32>(detail::globalPtr((res_1 + 0x100u)), 0x4);
                        u32 mval_19 = 0u;
                        if (val_15 != 0x1u) {
                            mval_19 = 0x0u;
                        } else {
                            u32 mval_18 = 0u;
                            if (res_1 == 0x0u) {
                                mval_18 = 0x1u;
                            } else {
                                u32 res_16 = botw::abi::call<u32>(0x0331df04u, (res_1 + 0x100u));
                                u32 mval_17 = 0u;
                                if (res_16 != 0x0u) {
                                    mval_17 = 0x0u;
                                } else {
                                    mval_17 = 0x1u;
                                }
                                mval_18 = mval_17;
                            }
                            mval_19 = mval_18;
                        }
                        mval_20 = mval_19;
                    }
                    mval_28 = mval_20;
                } else {
                    u32 mval_27 = 0u;
                    if (res_2 != 0x6u) {
                        mval_27 = 0x0u;
                    } else {
                        u32 mval_26 = 0u;
                        if (res_1 == 0x0u) {
                            mval_26 = 0x0u;
                        } else {
                            u32 val_21 =
                                detail::readField<u32>(detail::globalPtr((res_1 + 0x100u)), 0x4);
                            u32 mval_25 = 0u;
                            if (val_21 != 0x1u) {
                                mval_25 = 0x0u;
                            } else {
                                u32 mval_24 = 0u;
                                if (res_1 == 0x0u) {
                                    mval_24 = 0x1u;
                                } else {
                                    u32 res_22 =
                                        botw::abi::call<u32>(0x0331df04u, (res_1 + 0x100u));
                                    u32 mval_23 = 0u;
                                    if (res_22 != 0x0u) {
                                        mval_23 = 0x0u;
                                    } else {
                                        mval_23 = 0x1u;
                                    }
                                    mval_24 = mval_23;
                                }
                                mval_25 = mval_24;
                            }
                            mval_26 = mval_25;
                        }
                        mval_27 = mval_26;
                    }
                    mval_28 = mval_27;
                }
                mval_29 = mval_28;
            }
            mval_30 = mval_29;
        }
        return (mval_30 & 0xffu);
    } else {
        return 0x0u;
    }
}
BOTW_EXPORT(0x020dd0dc, &action_helper_020dd0dc);

void action_helper_020ea63c(void* arg_p0, u32 arg_u1, u32 arg_u2, u32 arg_u3, u32 arg_u4) {
    (void)arg_u1;
    (void)arg_u3;
    (void)arg_u4;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1001d45cu);
    u32 res_1 = botw::abi::call<u32>(0x03be25b4u, detail::addOffset(stack_buf.ptr(), 0x8), arg_u4);
    detail::writeField<u32>(arg_p0, 0x48, res_1);
    if (!(res_1 == 0x0u)) {
        u8 flag_2 = detail::readField<u8>(detail::globalPtr(res_1), 0x68);
        detail::writeField<u8>(detail::globalPtr(res_1), 0x68,
                               static_cast<u8>((static_cast<u32>(flag_2) & 0xfffffffeu)));
        u32 val_3 = detail::readField<u32>(arg_p0, 0x48);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x68);
        detail::writeField<u8>(detail::globalPtr(val_3), 0x68,
                               static_cast<u8>((static_cast<u32>(flag_4) & 0xfffffffdu)));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x48);
        botw::abi::call<void>(0x03be18b8u, val_5, arg_u1);
        u32 val_7 = detail::readField<u32>(arg_p0, 0x48);
        botw::abi::call<void>(0x03be1978u, val_7, arg_u3);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x48);
        detail::vcallAt<void>(detail::globalPtr(val_8), 0x8, 0x4c, arg_u2);
    }
}
BOTW_EXPORT(0x020ea63c, &action_helper_020ea63c);

u32 action_helper_02121708(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x10027224u);
    }
    if (val_2 == 0x0u) {
        return (0x0u & 0xffu);
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return (0x0u & 0xffu);
        } else {
            u32 mval_6 = 0u;
            if (val_2 == 0x0u) {
                mval_6 = 0x0u;
            } else {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4ec);
                u32 mval_5 = 0u;
                if (res_4 == 0x0u) {
                    mval_5 = 0x0u;
                } else {
                    mval_5 = 0x1u;
                }
                mval_6 = mval_5;
            }
            return (mval_6 & 0xffu);
        }
    }
}
BOTW_EXPORT(0x02121708, &action_helper_02121708);

u32 action_helper_02121ec4(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x100273dcu);
    }
    if (val_2 == 0x0u) {
        return (0x0u & 0xffu);
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return (0x0u & 0xffu);
        } else {
            u32 mval_6 = 0u;
            if (val_2 == 0x0u) {
                mval_6 = 0x0u;
            } else {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4ec);
                u32 mval_5 = 0u;
                if (res_4 == 0x0u) {
                    mval_5 = 0x0u;
                } else {
                    mval_5 = 0x1u;
                }
                mval_6 = mval_5;
            }
            return (mval_6 & 0xffu);
        }
    }
}
BOTW_EXPORT(0x02121ec4, &action_helper_02121ec4);

u32 action_helper_02122648(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x10027594u);
    }
    if (val_2 == 0x0u) {
        return (0x0u & 0xffu);
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return (0x0u & 0xffu);
        } else {
            u32 mval_6 = 0u;
            if (val_2 == 0x0u) {
                mval_6 = 0x0u;
            } else {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4ec);
                u32 mval_5 = 0u;
                if (res_4 == 0x0u) {
                    mval_5 = 0x0u;
                } else {
                    mval_5 = 0x1u;
                }
                mval_6 = mval_5;
            }
            return (mval_6 & 0xffu);
        }
    }
}
BOTW_EXPORT(0x02122648, &action_helper_02122648);

u32 action_helper_0218b7ac(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0218aa94u, arg_p0, 0x0u);
    u32 val_1 = detail::readField<u32>(arg_p1, 0x4);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x70);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x6c);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x68);
    u32 val_5 = detail::readField<u32>(arg_p1, 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_2);
    if (!(static_cast<s32>(val_5) >= static_cast<s32>(val_1))) {
        u32 val_6 = detail::readField<u32>(arg_p1, 0xc);
        if (!(val_6 == 0x0u)) {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(val_6), 0x0);
            detail::writeField<u32>(arg_p1, 0xc, val_7);
        }
        if (!(val_6 == 0x0u)) {
            u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x0, val_8);
            u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x4, val_9);
            u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(detail::globalPtr(val_6), 0x8, val_10);
        }
        u32 val_11 = detail::readField<u32>(arg_p1, 0x0);
        u32 val_12 = detail::readField<u32>(arg_p1, 0x4);
        if (!(static_cast<s32>(val_11) >= static_cast<s32>(val_12))) {
            u32 val_13 = detail::readField<u32>(arg_p1, 0x8);
            detail::writeGuest<u32>(((val_11 << 2u) & 0xfffffffcu) + val_13, val_6);
            u32 val_14 = detail::readField<u32>(arg_p1, 0x0);
            detail::writeField<u32>(arg_p1, 0x0, (val_14 + 0x1u));
        }
    }
    u32 val_15 = detail::readField<u32>(arg_p0, 0x24);
    u32 val_16 = detail::readField<u32>(detail::globalPtr(val_15), 0x0);
    return val_16;
}
BOTW_EXPORT(0x0218b7ac, &action_helper_0218b7ac);

void action_helper_02228c2c(void* arg_p0, u32 arg_u1, u32 arg_u2, u32 arg_u3, f32 arg_f0) {
    (void)arg_f0;
    if (arg_u3 == 0x0u) {
        u32 res_1 = botw::abi::call<u32>(0x021f5fd0u, arg_p0);
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02228bc0u, arg_p0, val_2, arg_u1, res_1, arg_u2, 0x0u, 0x1u, arg_f0,
                              1.0f);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x021f5fd0u, arg_p0);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x02228bc0u, arg_p0, val_4, arg_u1, (res_3 | 0x40u), arg_u2, 0x0u,
                              0x1u, arg_f0, 1.0f);
    }
}
BOTW_EXPORT(0x02228c2c, &action_helper_02228c2c);

void action_helper_0227d96c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 != 0x0u) {
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263a00u);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x37165dcu);
        u32 res_3 =
            botw::abi::call<u32>(0x0370f324u, val_2, 0x44u, detail::addOffset(stack_buf.ptr(), 0xc),
                                 0x0u, 0x0u, detail::addOffset(stack_buf.ptr(), 0x1c), 0x1u);
        if (!(res_3 == 0x0u)) {
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x030b3e24u, detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0xc));
            f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            botw::abi::call<void>(0x0227d53cu, arg_p0, fval_4);
        }
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x0227d96c, &action_helper_0227d96c);

u32 action_helper_02365ed8(void* arg_p0) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u32>(arg_p0, 0x8, 0x0u);
            detail::writeField<u32>(arg_p0, 0xc, 0x0u);
            detail::writeField<u32>(arg_p0, 0x4, 0xffffffffu);
            detail::writeField<u32>(arg_p0, 0x0, 0xffffffffu);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x10u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0xffffffffu);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0xffffffffu);
            }
        }
        if (detail::addOffset(arg_p0, 0x14) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x14), 0x0, 0x0u);
            if (!(detail::addOffset(arg_p0, 0x18) != nullptr)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x14), 0x14, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x14), 0x15, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x14), 0x16, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::addOffset(arg_p0, 0x14), 0x10, 0.0f);
            detail::writeField<u8>(detail::addOffset(arg_p0, 0x14), 0x17, static_cast<u8>(0x0u));
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x18u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                if (!((res_2 + 0x4u) != 0x0u)) {
                    botw::abi::call<void>(0x0308e578u, 0xcu);
                }
                detail::writeField<u8>(detail::globalPtr(res_2), 0x14, static_cast<u8>(0x0u));
                detail::writeField<u8>(detail::globalPtr(res_2), 0x15, static_cast<u8>(0x0u));
                detail::writeField<u8>(detail::globalPtr(res_2), 0x16, static_cast<u8>(0x0u));
                detail::writeField<f32>(detail::globalPtr(res_2), 0x10, 0.0f);
                detail::writeField<u8>(detail::globalPtr(res_2), 0x17, static_cast<u8>(0x0u));
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x2cu);
        if (!(res_3 == 0x0u)) {
            if (res_3 != 0x0u) {
                detail::writeField<u32>(detail::globalPtr(res_3), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x4, 0xffffffffu);
                detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0xffffffffu);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x10u);
                if (!(res_4 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0xffffffffu);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0xffffffffu);
                }
            }
            if ((res_3 + 0x14u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x14u)), 0x0, 0x0u);
                if (!(((res_3 + 0x14u) + 0x4u) != 0x0u)) {
                    botw::abi::call<void>(0x0308e578u, 0xcu);
                }
                detail::writeField<u8>(detail::globalPtr((res_3 + 0x14u)), 0x14,
                                       static_cast<u8>(0x0u));
                detail::writeField<u8>(detail::globalPtr((res_3 + 0x14u)), 0x15,
                                       static_cast<u8>(0x0u));
                detail::writeField<u8>(detail::globalPtr((res_3 + 0x14u)), 0x16,
                                       static_cast<u8>(0x0u));
                detail::writeField<f32>(detail::globalPtr((res_3 + 0x14u)), 0x10, 0.0f);
                detail::writeField<u8>(detail::globalPtr((res_3 + 0x14u)), 0x17,
                                       static_cast<u8>(0x0u));
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x18u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                    if (!((res_5 + 0x4u) != 0x0u)) {
                        botw::abi::call<void>(0x0308e578u, 0xcu);
                    }
                    detail::writeField<u8>(detail::globalPtr(res_5), 0x14, static_cast<u8>(0x0u));
                    detail::writeField<u8>(detail::globalPtr(res_5), 0x15, static_cast<u8>(0x0u));
                    detail::writeField<u8>(detail::globalPtr(res_5), 0x16, static_cast<u8>(0x0u));
                    detail::writeField<f32>(detail::globalPtr(res_5), 0x10, 0.0f);
                    detail::writeField<u8>(detail::globalPtr(res_5), 0x17, static_cast<u8>(0x0u));
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x02365ed8, &action_helper_02365ed8);

f32 action_helper_023f0434(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 == 0x0u) {
        return 30.0f;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x3715f50u);
        f32 fres_3 = botw::abi::call<f32>(0x03712cfcu, val_2, 0x0u, 0x0u,
                                          detail::addOffset(stack_buf.ptr(), 0x8));
        if (!(static_cast<f64>(fres_3) > static_cast<f64>(30.0f))) {
            return fres_3;
        } else {
            return static_cast<f32>(((static_cast<f64>(static_cast<f32>(
                                         static_cast<f32>(fres_3 - 15.0f) - 30.0f))) >= 0.0
                                         ? (static_cast<f64>(static_cast<f32>(fres_3 - 15.0f)))
                                         : (static_cast<f64>(30.0f))));
        }
    }
}
BOTW_EXPORT(0x023f0434, &action_helper_023f0434);

u32 action_helper_024635c0(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x100bc7e0u);
    }
    if (val_2 == 0x0u) {
        return (0x0u & 0xffu);
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
            return (0x0u & 0xffu);
        } else {
            u32 mval_6 = 0u;
            if (val_2 == 0x0u) {
                mval_6 = 0x0u;
            } else {
                u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x4cc);
                u32 mval_5 = 0u;
                if (res_4 == 0x0u) {
                    mval_5 = 0x0u;
                } else {
                    mval_5 = 0x1u;
                }
                mval_6 = mval_5;
            }
            return (mval_6 & 0xffu);
        }
    }
}
BOTW_EXPORT(0x024635c0, &action_helper_024635c0);

void action_helper_0246ca60(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    if ((static_cast<u32>(flag_1) & 0x1u) != 0x0u) {
        botw::abi::call<void>(0x022e3094u, arg_p0, arg_p1);
        u32 val_3 = detail::readField<u32>(arg_p0, 0xdc);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        botw::abi::call<void>(0x03c6fdb4u, (val_4 + 0x1f8u),
                              detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_6 = detail::readField<f32>(arg_p1, 0x4);
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(arg_p1, 0x0, val_7);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(arg_p1, 0x4, val_8);
        detail::writeField<u32>(arg_p1, 0x8, val_9);
        return;
    } else {
        if (((static_cast<u32>(flag_1) >> 1u) & 0x1u) == 0x0u) {
            botw::abi::call<void>(0x022e3094u, arg_p0, arg_p1);
            return;
        } else {
            botw::abi::call<void>(0x022e3094u, arg_p0, arg_p1);
            u32 val_11 = detail::readField<u32>(arg_p0, 0xdc);
            u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
            f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
            detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
            botw::abi::call<void>(0x03c6fdb4u, (val_12 + 0x1f8u),
                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            f32 fval_14 = detail::readField<f32>(arg_p1, 0x4);
            u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x8);
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_14);
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            detail::writeField<u32>(arg_p1, 0x0, val_15);
            u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x10);
            detail::writeField<u32>(arg_p1, 0x4, val_16);
            detail::writeField<u32>(arg_p1, 0x8, val_17);
            return;
        }
    }
}
BOTW_EXPORT(0x0246ca60, &action_helper_0246ca60);

void action_helper_02bf8390(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0x0u) {
    } else {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x7d4);
        detail::writeField<f32>(arg_p1, 0x0, fval_2);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x7d8);
        detail::writeField<f32>(arg_p1, 0x4, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x7dc);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        detail::writeField<f32>(arg_p1, 0x8, fval_4);
        u32 res_5 =
            botw::abi::call<u32>(0x02e5b500u, arg_p1, detail::addOffset(stack_buf.ptr(), 0x8));
        if (res_5 != 0x0u) {
            f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_7 = detail::readField<f32>(arg_p1, 0x4);
            detail::writeField<f32>(
                arg_p1, 0x4,
                static_cast<f32>(((static_cast<f64>(static_cast<f32>(
                                      static_cast<f32>(fval_6 + 0.0500000007f) - fval_7))) >= 0.0
                                      ? (static_cast<f64>(static_cast<f32>(fval_6 + 0.0500000007f)))
                                      : (static_cast<f64>(fval_7)))));
            u32 val_8 = detail::readField<u32>(arg_p0, 0xa4);
            detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_6 + 0.0500000007f));
            f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_8), 0x0);
            detail::writeField<f32>(
                arg_p1, 0x4,
                static_cast<f32>(
                    static_cast<f32>(
                        ((static_cast<f64>(static_cast<f32>(
                             static_cast<f32>(fval_6 + 0.0500000007f) - fval_7))) >= 0.0
                             ? (static_cast<f64>(static_cast<f32>(fval_6 + 0.0500000007f)))
                             : (static_cast<f64>(fval_7)))) +
                    fval_9));
        } else {
            u32 val_10 = detail::readField<u32>(arg_p0, 0xa4);
            f32 fval_11 = detail::readField<f32>(arg_p1, 0x4);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_10), 0x0);
            detail::writeField<f32>(arg_p1, 0x4, static_cast<f32>(fval_11 + fval_12));
        }
    }
}
BOTW_EXPORT(0x02bf8390, &action_helper_02bf8390);

void action_helper_02118dd0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x104);
    u8 flag_2 = detail::readField<u8>(arg_p0, 0xb);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_2) | 0x4u)));
    u32 res_3 = botw::abi::call<u32>(0x02b62ba8u, res_1);
    botw::abi::call<void>(0x0378dc60u, detail::addOffset(arg_p0, 0x1c), res_3);
    detail::vcallWithThis<void>(arg_p0, 0x30, 0x54, detail::addOffset(arg_p0, 0x1c),
                                detail::addOffset(arg_p0, 0x1c));
    u32 val_6 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x10);
    detail::writeField<u16>(arg_p0, 0x3a, static_cast<u16>(0xffffffffu));
    detail::writeField<u32>(arg_p0, 0x34, val_7);
    detail::writeField<u16>(arg_p0, 0x38, static_cast<u16>(0xffffffffu));
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x8);
    f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x4);
    f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_10);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
    botw::abi::call<void>(0x02000afcu, detail::addOffset(arg_p0, 0x58),
                          detail::addOffset(stack_buf.ptr(), 0x8), val_11);
    u32 val_13 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x03798804u, val_13, detail::addOffset(arg_p0, 0x1c));
}
BOTW_EXPORT(0x02118dd0, &action_helper_02118dd0);

void action_helper_02145128(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0xb0, 0x1c, detail::addOffset(arg_p0, 0xac));
    u32 val_1 = detail::readField<u32>(arg_p0, 0xac);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(arg_p0, 0xc4);
    u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_3))) {
        detail::vcallWithThis<void>(arg_p0, 0xc8, 0x1c, detail::addOffset(arg_p0, 0xc4));
        u32 val_5 = detail::readField<u32>(arg_p0, 0x8c);
        u32 val_6 = detail::readField<u32>(arg_p0, 0xc4);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_6, 0x0u, 0x0u, val_7, -1.0f);
    }
}
BOTW_EXPORT(0x02145128, &action_helper_02145128);

u32 action_helper_0218f090(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003abbcu);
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
    u32 mval_17 = 0u;
    if (mval_5 == 0x0u) {
        mval_17 = 0x0u;
    } else {
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(mval_5), 0x8a0);
        u32 mval_16 = 0u;
        if (static_cast<u32>(flag_6) == 0x0u) {
            mval_16 = 0x0u;
        } else {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_5), 0x874);
            u32 mval_15 = 0u;
            if (val_7 == 0x0u) {
                u8 flag_8 = detail::readField<u8>(detail::globalPtr(mval_5), 0x951);
                u32 mval_10 = 0u;
                if (static_cast<u32>(flag_8) != 0x0u) {
                    mval_10 = 0x0u;
                } else {
                    u32 mval_9 = 0u;
                    if (val_7 == 0x2u) {
                        mval_9 = 0x0u;
                    } else {
                        mval_9 = 0x1u;
                    }
                    mval_10 = mval_9;
                }
                mval_15 = mval_10;
            } else {
                u32 mval_14 = 0u;
                if (val_7 != 0x2u) {
                    mval_14 = 0x0u;
                } else {
                    u8 flag_11 = detail::readField<u8>(detail::globalPtr(mval_5), 0x951);
                    u32 mval_13 = 0u;
                    if (static_cast<u32>(flag_11) != 0x0u) {
                        mval_13 = 0x0u;
                    } else {
                        u32 mval_12 = 0u;
                        if (val_7 == 0x2u) {
                            mval_12 = 0x0u;
                        } else {
                            mval_12 = 0x1u;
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
    return (mval_17 & 0xffu);
}
BOTW_EXPORT(0x0218f090, &action_helper_0218f090);

void action_helper_0220b174(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
    if (static_cast<s32>(val_1) <= static_cast<s32>(0x0u)) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486254u);
        u32 val_3 = detail::readField<u32>(arg_p0, 0x8);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486254u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10486510u), 0x0, 0x100539f0u);
        }
        if (val_3 == 0x0u) {
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x1c, 0xc, 0x10486510u);
            if (res_4 == 0x0u) {
            } else {
                u32 mval_7 = 0u;
                (void)mval_7;
                if (val_3 == 0x0u) {
                    mval_7 = val_3;
                } else {
                    u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x1c, 0x124);
                    u32 res_6 = botw::abi::call<u32>(0x0339488cu, res_5, 0xc43b7064u);
                    if (!(res_6 != 0x0u)) {
                        detail::writeField<u32>(arg_p1, 0x0, 0x0u);
                    }
                    mval_7 = res_6;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0220b174, &action_helper_0220b174);

void action_helper_0229b644(void* arg_p0, void* arg_p1) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x1006f0a0u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                botw::abi::call<void>(0x02019140u, val_2);
            }
        }
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
    botw::abi::call<void>(0x0294d404u, val_4, val_6, arg_p1, 0x0u, 0x0u, 0x0u, 1.0f);
}
BOTW_EXPORT(0x0229b644, &action_helper_0229b644);

void action_helper_0238436c() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2b0c, 0x0u);
    detail::writeField<u8>(detail::globalPtr(0x104bd4f8u), 0x3, static_cast<u8>(0x0u));
    detail::writeField<u8>(detail::globalPtr(0x104bd4f8u), 0x0, static_cast<u8>(0x46u));
    detail::writeField<u8>(detail::globalPtr(0x104bd4fcu), 0x2, static_cast<u8>(0x81u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2af4, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2af0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104bd4f8u), 0x1, static_cast<u8>(0x14u));
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2af8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104bd4fcu), 0x3, static_cast<u8>(0xffu));
    detail::writeField<u8>(detail::globalPtr(0x104bd500u), 0x3, static_cast<u8>(0xffu));
    detail::writeField<u8>(detail::globalPtr(0x104bd504u), 0x2, static_cast<u8>(0x0u));
    detail::writeField<u8>(detail::globalPtr(0x104bd4f8u), 0x2, static_cast<u8>(0x0u));
    detail::writeField<u8>(detail::globalPtr(0x104bd500u), 0x2, static_cast<u8>(0x4u));
    detail::writeField<u8>(detail::globalPtr(0x104bd4fcu), 0x1, static_cast<u8>(0xa4u));
    detail::writeField<u8>(detail::globalPtr(0x104bd504u), 0x3, static_cast<u8>(0xffu));
    detail::writeField<u8>(detail::globalPtr(0x104bd500u), 0x1, static_cast<u8>(0x8u));
    detail::writeField<u8>(detail::globalPtr(0x104bd500u), 0x0, static_cast<u8>(0x18u));
    detail::writeField<u8>(detail::globalPtr(0x104bd504u), 0x1, static_cast<u8>(0x8u));
    detail::writeField<u8>(detail::globalPtr(0x104bd4fcu), 0x0, static_cast<u8>(0xffu));
    detail::writeField<u8>(detail::globalPtr(0x104bd504u), 0x0, static_cast<u8>(0x2du));
}
BOTW_EXPORT(0x0238436c, &action_helper_0238436c);

u32 action_helper_023d30b4(void* arg_p0, void* arg_p1) {
    u32 gval_1 = detail::readGlobal<u32>(0x10487aa4u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10487aa4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10487aa0u), 0x0, 0x100a36e0u);
    }
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10487aa0u);
        if (res_3 == 0x0u) {
            return 0x0u;
        } else {
            if (val_2 == 0x0u) {
                return 0x0u;
            } else {
                if ((val_2 + 0xf04u) == 0x0u) {
                    return 0x0u;
                } else {
                    u32 mval_4 = 0u;
                    if (detail::guestAddrOf(arg_p1) >= 0x14u) {
                        mval_4 = ((val_2 + 0xf04u) + 0x12cu);
                    } else {
                        mval_4 =
                            (((val_2 + 0xf04u) + 0x12cu) +
                             static_cast<u32>(static_cast<s32>(detail::guestAddrOf(arg_p1)) * 12));
                    }
                    return mval_4;
                }
            }
        }
    }
}
BOTW_EXPORT(0x023d30b4, &action_helper_023d30b4);

void action_helper_02b9e630(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10549db0u);
    u32 gval_2 = detail::readGlobal<u32>(0x10549db4u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_1);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_2);
    botw::abi::call<void>(0x02e58d1cu, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    if (static_cast<f64>(fval_4) != static_cast<f64>(0.0f)) {
        detail::writeField<u8>(arg_p0, 0xd1, static_cast<u8>(0x2u));
    } else {
        f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        if (static_cast<f64>(fval_5) == static_cast<f64>(0.0f)) {
            u32 res_6 = botw::abi::call<u32>(0x02b9e62cu, arg_p0);
            if (res_6 != 0x0u) {
                detail::writeField<u8>(arg_p0, 0xd1, static_cast<u8>(0x0u));
            } else {
                u8 flag_7 = detail::readField<u8>(arg_p0, 0xd1);
                if (static_cast<u32>(flag_7) == 0x0u) {
                    f32 fval_8 = detail::readField<f32>(arg_p0, 0x90);
                    if (!(static_cast<f64>(1.0f) > static_cast<f64>(fval_8))) {
                        detail::writeField<u8>(arg_p0, 0xd1, static_cast<u8>(0x1u));
                    }
                } else {
                    if (!(static_cast<u32>(flag_7) <= 0x2u)) {
                        detail::writeField<u8>(arg_p0, 0xd1, static_cast<u8>(0x0u));
                    }
                }
            }
        } else {
            detail::writeField<u8>(arg_p0, 0xd1, static_cast<u8>(0x2u));
        }
    }
}
BOTW_EXPORT(0x02b9e630, &action_helper_02b9e630);

void action_helper_0213f8a0(void* arg_p0, void* arg_p1) {
    u32 gval_1 = detail::readGlobal<u32>(0x104864c8u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104864c8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864ccu), 0x0, 0x1002b608u);
    }
    if (val_2 == 0x0u) {
        return;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864ccu);
        if (res_3 == 0x0u) {
            return;
        } else {
            if (val_2 == 0x0u) {
                return;
            } else {
                u16 hval_4 = detail::readField<u16>(detail::globalPtr(val_2), 0x90c);
                if (arg_p1 == nullptr) {
                    detail::writeField<u16>(
                        detail::globalPtr(val_2), 0x90c,
                        static_cast<u16>((static_cast<u32>(hval_4) & 0xffffffdfu)));
                    return;
                } else {
                    detail::writeField<u16>(detail::globalPtr(val_2), 0x90c,
                                            static_cast<u16>((static_cast<u32>(hval_4) | 0x20u)));
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0213f8a0, &action_helper_0213f8a0);

void action_helper_02166b98(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x037940ecu, detail::addOffset(arg_p0, 0x7c), fval_2);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x7c));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x210);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x220);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_11);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_10);
        botw::abi::call<void>(0x02b63230u, res_6, detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_14 = detail::readField<f32>(arg_p0, 0x7c);
        botw::abi::call<void>(0x03448b44u, res_6, static_cast<f32>(fval_14 * 30.0f));
    }
}
BOTW_EXPORT(0x02166b98, &action_helper_02166b98);

void action_helper_0217e814(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x10037b08u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                detail::vcallWithThis<void>(arg_p0, 0x50, 0x1c, detail::addOffset(arg_p0, 0x4c));
                u32 val_5 = detail::readField<u32>(arg_p0, 0x4c);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_5);
                botw::abi::call<void>(0x03126cb0u, (val_2 + 0xbf0u),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
            }
        }
    }
}
BOTW_EXPORT(0x0217e814, &action_helper_0217e814);

void action_helper_0217fbe0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x10037d88u);
    }
    if (!(val_2 == 0x0u)) {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (!(res_3 == 0x0u)) {
            if (!(val_2 == 0x0u)) {
                detail::vcallWithThis<void>(arg_p0, 0xec, 0x1c, detail::addOffset(arg_p0, 0xe8));
                u32 val_5 = detail::readField<u32>(arg_p0, 0xe8);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
                detail::writeField<u32>(stack_buf.ptr(), 0x8, val_5);
                botw::abi::call<void>(0x03126cb0u, (val_2 + 0xbf0u),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
            }
        }
    }
}
BOTW_EXPORT(0x0217fbe0, &action_helper_0217fbe0);

void action_helper_021ccb18(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    u32 mval_6 = 0u;
    if (val_2 == 0x0u) {
        mval_6 = val_1;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x13u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xfu);
        botw::abi::call<void>(0x03487618u, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        botw::abi::call<void>(0x03489294u, val_2, 0x2u);
        botw::abi::call<void>(0x03489708u, val_2, 0x10549dd0u, 1.1920929e-07f);
        botw::abi::call<void>(0x03489868u, val_2, 0x10549dd0u, 1.1920929e-07f);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        mval_6 = val_5;
    }
    botw::abi::call<void>(0x02b62e04u, mval_6);
}
BOTW_EXPORT(0x021ccb18, &action_helper_021ccb18);

void action_helper_023720b8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x037940ecu, detail::addOffset(arg_p0, 0x20), fval_2);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x20));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x210);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x220);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_11);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_10);
        botw::abi::call<void>(0x02b63230u, res_6, detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_14 = detail::readField<f32>(arg_p0, 0x20);
        botw::abi::call<void>(0x03448b44u, res_6, static_cast<f32>(fval_14 * 30.0f));
    }
}
BOTW_EXPORT(0x023720b8, &action_helper_023720b8);

void action_helper_023b0550(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x037940ecu, detail::addOffset(arg_p0, 0x3c), fval_2);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x3c));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x200);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_7), 0x210);
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_9);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_7), 0x220);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_11);
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_12);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_10);
        botw::abi::call<void>(0x02b63230u, res_6, detail::addOffset(stack_buf.ptr(), 0x14));
        f32 fval_14 = detail::readField<f32>(arg_p0, 0x3c);
        botw::abi::call<void>(0x03448b44u, res_6, static_cast<f32>(fval_14 * 30.0f));
    }
}
BOTW_EXPORT(0x023b0550, &action_helper_023b0550);

void action_helper_023fe96c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x20), val_1);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_2);
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_3);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 * 0.00111111114f));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 * 0.00111111114f));
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_7);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_9);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_8 * 0.00111111114f));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    u32 val_11 = detail::readField<u32>(arg_p0, 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_10);
    f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
    botw::abi::call<void>(0x02b74230u, val_1, fval_12);
    u32 val_13 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_13), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_1, fval_14);
}
BOTW_EXPORT(0x023fe96c, &action_helper_023fe96c);

void action_helper_02b96b6c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x0379241cu, detail::addOffset(stack_buf.ptr(), 0x8), 1.0f);
    f32 fval_1 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    if (!(static_cast<f64>(0.0f) < static_cast<f64>(fval_1))) {
        detail::writeField<f32>(arg_p0, 0x120, 0.00999999978f);
        detail::writeField<f32>(arg_p0, 0x124, 100.0f);
    } else {
        detail::writeField<f32>(arg_p0, 0x124, static_cast<f32>(1.0f / fval_1));
        detail::writeField<f32>(arg_p0, 0x120, fval_1);
        if (static_cast<f64>(static_cast<f32>(1.0f / fval_1)) !=
            static_cast<f64>(static_cast<f32>(1.0f / fval_1))) {
            detail::writeField<f32>(arg_p0, 0x120, 0.00999999978f);
            detail::writeField<f32>(arg_p0, 0x124, 100.0f);
        } else {
            if (!(!(static_cast<f64>(3.40282347e+38f) <
                    static_cast<f64>(std::fabs(static_cast<f32>(1.0f / fval_1)))))) {
                detail::writeField<f32>(arg_p0, 0x120, 0.00999999978f);
                detail::writeField<f32>(arg_p0, 0x124, 100.0f);
            }
        }
    }
}
BOTW_EXPORT(0x02b96b6c, &action_helper_02b96b6c);

void action_helper_02b9b184(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10549dd4u);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_1);
    botw::abi::call<void>(0x02b97108u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_4 = detail::readField<f32>(arg_p0, 0xa4);
    f32 fres_5 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_4);
    f32 fval_6 = detail::readField<f32>(arg_p0, 0xa8);
    f32 fres_7 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x78);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x74);
    f32 fval_12 = detail::readField<f32>(arg_p0, 0x7c);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(
        arg_p0, 0x74,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_11)),
                                  static_cast<f64>(fres_5), static_cast<f64>(fval_11))));
    detail::writeField<f32>(
        arg_p0, 0x78,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_8 - fval_10)),
                                  static_cast<f64>(fres_7), static_cast<f64>(fval_10))));
    detail::writeField<f32>(
        arg_p0, 0x7c,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_12)),
                                  static_cast<f64>(fres_5), static_cast<f64>(fval_12))));
}
BOTW_EXPORT(0x02b9b184, &action_helper_02b9b184);

void action_helper_02be6368(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x0379241cu, detail::addOffset(stack_buf.ptr(), 0x8), 1.0f);
    f32 fval_1 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    if (!(static_cast<f64>(0.0f) < static_cast<f64>(fval_1))) {
        detail::writeField<f32>(arg_p0, 0xd4, 0.00999999978f);
        detail::writeField<f32>(arg_p0, 0xd8, 100.0f);
    } else {
        detail::writeField<f32>(arg_p0, 0xd8, static_cast<f32>(1.0f / fval_1));
        detail::writeField<f32>(arg_p0, 0xd4, fval_1);
        if (static_cast<f64>(static_cast<f32>(1.0f / fval_1)) !=
            static_cast<f64>(static_cast<f32>(1.0f / fval_1))) {
            detail::writeField<f32>(arg_p0, 0xd4, 0.00999999978f);
            detail::writeField<f32>(arg_p0, 0xd8, 100.0f);
        } else {
            if (!(!(static_cast<f64>(3.40282347e+38f) <
                    static_cast<f64>(std::fabs(static_cast<f32>(1.0f / fval_1)))))) {
                detail::writeField<f32>(arg_p0, 0xd4, 0.00999999978f);
                detail::writeField<f32>(arg_p0, 0xd8, 100.0f);
            }
        }
    }
}
BOTW_EXPORT(0x02be6368, &action_helper_02be6368);

void action_helper_02be8900(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10549dd4u);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_1);
    botw::abi::call<void>(0x02be665cu, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x98);
    f32 fres_5 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_4);
    f32 fval_6 = detail::readField<f32>(arg_p0, 0x9c);
    f32 fres_7 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x78);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x74);
    f32 fval_12 = detail::readField<f32>(arg_p0, 0x7c);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(
        arg_p0, 0x74,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_11)),
                                  static_cast<f64>(fres_5), static_cast<f64>(fval_11))));
    detail::writeField<f32>(
        arg_p0, 0x78,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_8 - fval_10)),
                                  static_cast<f64>(fres_7), static_cast<f64>(fval_10))));
    detail::writeField<f32>(
        arg_p0, 0x7c,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_12)),
                                  static_cast<f64>(fres_5), static_cast<f64>(fval_12))));
}
BOTW_EXPORT(0x02be8900, &action_helper_02be8900);

void action_helper_02bf34cc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    botw::abi::call<void>(0x0379241cu, detail::addOffset(stack_buf.ptr(), 0x8), 1.0f);
    f32 fval_1 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    if (!(static_cast<f64>(0.0f) < static_cast<f64>(fval_1))) {
        detail::writeField<f32>(arg_p0, 0xdc, 0.00999999978f);
        detail::writeField<f32>(arg_p0, 0xe0, 100.0f);
    } else {
        detail::writeField<f32>(arg_p0, 0xe0, static_cast<f32>(1.0f / fval_1));
        detail::writeField<f32>(arg_p0, 0xdc, fval_1);
        if (static_cast<f64>(static_cast<f32>(1.0f / fval_1)) !=
            static_cast<f64>(static_cast<f32>(1.0f / fval_1))) {
            detail::writeField<f32>(arg_p0, 0xdc, 0.00999999978f);
            detail::writeField<f32>(arg_p0, 0xe0, 100.0f);
        } else {
            if (!(!(static_cast<f64>(3.40282347e+38f) <
                    static_cast<f64>(std::fabs(static_cast<f32>(1.0f / fval_1)))))) {
                detail::writeField<f32>(arg_p0, 0xdc, 0.00999999978f);
                detail::writeField<f32>(arg_p0, 0xe0, 100.0f);
            }
        }
    }
}
BOTW_EXPORT(0x02bf34cc, &action_helper_02bf34cc);

void action_helper_02bf58ec(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10549dd4u);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dd0u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_1);
    botw::abi::call<void>(0x02bf37c0u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x94);
    f32 fres_5 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_4);
    f32 fval_6 = detail::readField<f32>(arg_p0, 0x98);
    f32 fres_7 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), fval_6);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_10 = detail::readField<f32>(arg_p0, 0x78);
    f32 fval_11 = detail::readField<f32>(arg_p0, 0x74);
    f32 fval_12 = detail::readField<f32>(arg_p0, 0x7c);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(
        arg_p0, 0x74,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_9 - fval_11)),
                                  static_cast<f64>(fres_5), static_cast<f64>(fval_11))));
    detail::writeField<f32>(
        arg_p0, 0x78,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_8 - fval_10)),
                                  static_cast<f64>(fres_7), static_cast<f64>(fval_10))));
    detail::writeField<f32>(
        arg_p0, 0x7c,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_13 - fval_12)),
                                  static_cast<f64>(fres_5), static_cast<f64>(fval_12))));
}
BOTW_EXPORT(0x02bf58ec, &action_helper_02bf58ec);

void action_helper_0327fc84(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
        detail::writeField<u32>(arg_p0, 0xc, 0x1029ee78u);
        detail::writeField<u32>(arg_p0, 0x18, 0x1029efa8u);
        if (!(val_1 == 0x0u)) {
            (void)detail::readField<u32>(arg_p0, 0x2c);
            u32 gval_3 = detail::readGlobal<u32>(0x1046c8b0u);
            u32 res_4 = botw::abi::call<u32>(0x030a9eb8u, gval_3, val_1);
            u32 val_5 = detail::readField<u32>(arg_p0, 0x30);
            detail::vcallAt<void>(detail::globalPtr(res_4), 0xc, 0x3c, val_5);
            detail::writeField<u32>(arg_p0, 0x2c, 0x0u);
            detail::writeField<u32>(arg_p0, 0x30, 0x0u);
        }
        if (!(arg_p0 == nullptr)) {
            detail::writeField<u32>(arg_p0, 0x18, 0x1029e914u);
            botw::abi::call<void>(0x030eb73cu, detail::addOffset(arg_p0, 0x4), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x0327fc84, &action_helper_0327fc84);

void action_helper_0207971c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x03799d7cu, val_1, 0x0u);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x031968e4u, res_2);
    }
    u8 flag_3 = detail::readField<u8>(arg_p0, 0xa8);
    if (!(static_cast<u32>(flag_3) == 0x0u)) {
        detail::writeField<u8>(arg_p0, 0xa8, static_cast<u8>(0x0u));
        botw::abi::call<void>(0x0362ac60u, detail::addOffset(arg_p0, 0x24), 0.0f);
        botw::abi::call<void>(0x0362a9f8u, detail::addOffset(arg_p0, 0x24), 0x0u);
        u32 res_6 = botw::abi::call<u32>(0x02c1960cu);
        detail::vcallAt<void>(detail::globalPtr(res_6), 0x4, 0x1c);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(res_6), 0x0);
        u32 res_9 = botw::abi::call<u32>(0x037a7f44u, val_1, val_8, 0x1000d87cu);
        if (!(res_9 == 0x0u)) {
            botw::abi::call<void>(0x02c19bfcu, res_9);
        }
    }
}
BOTW_EXPORT(0x0207971c, &action_helper_0207971c);

u32 action_helper_020b9700(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378de50u, detail::addOffset(arg_p0, 0x3c), 0x0u, val_1);
    u32 gval_3 = detail::readGlobal<u32>(0x10485cd8u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485cd8u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485cdcu), 0x0, 0x1001582cu);
    }
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc, 0x10485cdcu);
        if (res_4 == 0x0u) {
            return 0x0u;
        } else {
            if (res_2 == 0x0u) {
                return 0x0u;
            } else {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x3b0);
                if (val_5 != 0x0u) {
                    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x10);
                    return ((val_6 >> 6u) & 0x1u);
                } else {
                    return 0x0u;
                }
            }
        }
    }
}
BOTW_EXPORT(0x020b9700, &action_helper_020b9700);

void action_helper_0212e7d0(void* arg_p0, void* arg_p1, void* arg_p2, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x8);
    f32 fval_2 = detail::readField<f32>(arg_p2, 0x8);
    f32 fval_3 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_4 = detail::readField<f32>(arg_p1, 0x4);
    f32 fval_5 = detail::readField<f32>(arg_p2, 0x0);
    f32 fval_6 = detail::readField<f32>(arg_p2, 0x4);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_2 - fval_1));
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_5 - fval_3));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_6 - fval_4));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x4c, val_7);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, val_8);
    detail::writeField<u32>(stack_buf.ptr(), 0x48, val_10);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x44);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x48);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, static_cast<f32>(fval_11 * arg_f0));
    detail::writeField<f32>(stack_buf.ptr(), 0x18, static_cast<f32>(fval_12 * arg_f0));
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x14);
    u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x38, val_13);
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, val_14);
    f32 fval_15 = detail::readField<f32>(stack_buf.ptr(), 0x38);
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, static_cast<f32>(fval_9 * arg_f0));
    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, static_cast<f32>(fval_3 + fval_15));
    detail::writeField<f32>(stack_buf.ptr(), 0x24, static_cast<f32>(fval_4 + fval_16));
    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x20);
    detail::writeField<u32>(stack_buf.ptr(), 0x40, val_17);
    f32 fval_19 = detail::readField<f32>(stack_buf.ptr(), 0x40);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_18);
    f32 fval_20 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
    u32 val_21 = detail::readField<u32>(stack_buf.ptr(), 0x24);
    detail::writeField<f32>(arg_p0, 0x0, fval_20);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_1 + fval_19));
    u32 val_22 = detail::readField<u32>(stack_buf.ptr(), 0x28);
    detail::writeField<u32>(stack_buf.ptr(), 0x30, val_21);
    f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x30);
    detail::writeField<u32>(stack_buf.ptr(), 0x34, val_22);
    f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x34);
    detail::writeField<f32>(arg_p0, 0x4, fval_23);
    detail::writeField<f32>(arg_p0, 0x8, fval_24);
}
BOTW_EXPORT(0x0212e7d0, &action_helper_0212e7d0);

u32 action_helper_021943c4(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003b170u);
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
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(mval_5), 0x8a0);
        u32 mval_14 = 0u;
        if (static_cast<u32>(flag_6) == 0x0u) {
            u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_5), 0x768);
            u32 mval_8 = 0u;
            if (val_7 != 0x9u) {
                mval_8 = 0x0u;
            } else {
                mval_8 = 0x1u;
            }
            mval_14 = mval_8;
        } else {
            u32 val_9 = detail::readField<u32>(detail::globalPtr(mval_5), 0x874);
            u32 mval_13 = 0u;
            if (val_9 == 0x0u) {
                mval_13 = 0x1u;
            } else {
                u32 mval_12 = 0u;
                if (val_9 == 0x2u) {
                    mval_12 = 0x1u;
                } else {
                    u32 val_10 = detail::readField<u32>(detail::globalPtr(mval_5), 0x768);
                    u32 mval_11 = 0u;
                    if (val_10 != 0x9u) {
                        mval_11 = 0x0u;
                    } else {
                        mval_11 = 0x1u;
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
BOTW_EXPORT(0x021943c4, &action_helper_021943c4);

void action_helper_021f1088(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x021f1088, &action_helper_021f1088);

void action_helper_021f28a4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x021f28a4, &action_helper_021f28a4);

void action_helper_0226deb8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_5);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_6);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(arg_p0, 0x28, fval_10);
    detail::writeField<f32>(arg_p0, 0x24, fval_7);
    detail::writeField<f32>(arg_p0, 0x20, fval_8);
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                      static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_11 = detail::readField<f32>(arg_p0, 0x28);
        f32 fval_12 = detail::readField<f32>(arg_p0, 0x20);
        f32 fval_13 = detail::readField<f32>(arg_p0, 0x24);
        detail::writeField<f32>(
            arg_p0, 0x28,
            static_cast<f32>(
                fval_11 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x20,
            static_cast<f32>(
                fval_12 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p0, 0x24,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_7 * fval_7))))))))))))),
                        static_cast<f64>(static_cast<f32>(
                            std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                     static_cast<f64>(static_cast<f32>(std::fma(
                                         static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                         static_cast<f64>(static_cast<f32>(fval_7 * fval_7)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_10), static_cast<f64>(fval_10),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_8), static_cast<f64>(fval_8),
                                    static_cast<f64>(static_cast<f32>(fval_7 * fval_7))))))))))) *
                        0.5f))));
    }
    u32 val_14 = detail::readField<u32>(arg_p0, 0x44);
    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_14), 0x0);
    detail::writeField<f32>(arg_p0, 0x2c, fval_15);
}
BOTW_EXPORT(0x0226deb8, &action_helper_0226deb8);

void action_helper_02279cc4(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x74, 0x1c, detail::addOffset(arg_p0, 0x70));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x70);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x6c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    if (!(val_3 == 0x0u)) {
        detail::vcallWithThis<void>(arg_p0, 0x74, 0x1c, detail::addOffset(arg_p0, 0x70));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x6c);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x70);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, val_5, 0x0u, val_6, 0x0u, -1.0f);
    }
}
BOTW_EXPORT(0x02279cc4, &action_helper_02279cc4);

void action_helper_0229b708(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x0229b708, &action_helper_0229b708);

u32 action_helper_023104a4(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x4fc);
    if (val_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x28);
        if (val_3 == 0x0u) {
            return 0x0u;
        } else {
            detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100825c8u);
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x28);
            u32 res_5 =
                botw::abi::call<u32>(0x0313dafcu, val_4, detail::addOffset(stack_buf.ptr(), 0x8));
            if (res_5 == 0x0u) {
                return 0x0u;
            } else {
                u32 val_6 = detail::readField<u32>(detail::globalPtr(res_5), 0x38);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_6);
                u32 val_7 = detail::readField<u32>(detail::globalPtr(res_5), 0x3c);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
                u32 val_8 = detail::readField<u32>(detail::globalPtr(res_5), 0x40);
                f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x14);
                detail::writeField<u32>(stack_buf.ptr(), 0x18, val_8);
                f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
                detail::writeField<f32>(arg_p1, 0x4, fval_9);
                f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                detail::writeField<f32>(arg_p1, 0x8, fval_10);
                detail::writeField<f32>(arg_p1, 0x0, fval_11);
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x023104a4, &action_helper_023104a4);

void action_helper_023b0354(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x58u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x28));
    detail::writeField<u8>(stack_buf.ptr(), 0x40, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x3c, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x38, 1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x34, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x4u);
    botw::abi::call<void>(0x0294caa0u, val_2, val_3, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x28));
}
BOTW_EXPORT(0x023b0354, &action_helper_023b0354);

u32 action_helper_0241e4fc(void* arg_p0, u32 arg_u1) {
    u32 mval_8 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0379468cu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100affecu);
        if (detail::addOffset(arg_p0, 0x10) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0xc, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x10), 0x4, 0x0u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x14u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x0u);
            }
        }
        botw::abi::call<void>(0x03793f2cu, detail::addOffset(arg_p0, 0x24));
        if (!(detail::addOffset(arg_p0, 0x30) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0x24u);
        }
        detail::writeField<u8>(arg_p0, 0x58, static_cast<u8>(0x0u));
        detail::writeField<f32>(arg_p0, 0x54, 0.0f);
        mval_8 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x5cu);
        if (!(res_4 == 0x0u)) {
            botw::abi::call<void>(0x0379468cu, res_4, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_4), 0xc, 0x100affecu);
            if ((res_4 + 0x10u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0xc, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_4 + 0x10u)), 0x4, 0x0u);
            } else {
                u32 res_6 = botw::abi::call<u32>(0x0308e578u, 0x14u);
                if (!(res_6 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0xc, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_6), 0x4, 0x0u);
                }
            }
            botw::abi::call<void>(0x03793f2cu, (res_4 + 0x24u));
            if (!((res_4 + 0x30u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0x24u);
            }
            detail::writeField<u8>(detail::globalPtr(res_4), 0x58, static_cast<u8>(0x0u));
            detail::writeField<f32>(detail::globalPtr(res_4), 0x54, 0.0f);
        }
        mval_8 = res_4;
    }
    return mval_8;
}
BOTW_EXPORT(0x0241e4fc, &action_helper_0241e4fc);

void action_helper_0206e558(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0383f67cu, detail::addOffset(arg_p0, 0x7ec));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x7d4);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    detail::writeField<f32>(arg_p0, 0x84c, fval_4);
    detail::writeField<f32>(arg_p0, 0x848, 0.0f);
    detail::writeField<u8>(arg_p0, 0x86b, static_cast<u8>(0x0u));
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x214);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_6);
    u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_3), 0x224);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_7);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_8);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_9);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(arg_p0, 0x804, fval_12);
    detail::writeField<f32>(arg_p0, 0x800, fval_10);
    detail::writeField<f32>(arg_p0, 0x7fc, fval_13);
    const u32 result = botw::abi::call<u32>(0x033aa78cu, val_3, 0x0u);
    u32 val_15 = detail::readField<u32>(arg_p0, 0x874);
    botw::abi::call<void>(0x033a613cu, val_15, result, -1.0f);
}
BOTW_EXPORT(0x0206e558, &action_helper_0206e558);

void action_helper_0221fedc(void* arg_p0, f32 arg_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    f64 dmv_6 = 0.0;
    if (static_cast<u32>(flag_2) == 0x0u) {
        dmv_6 = static_cast<f64>(arg_f0);
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        f32 fres_4 = botw::abi::call<f32>(0x02958cc0u, val_3);
        dmv_6 = ((static_cast<f64>(static_cast<f32>(fres_4 - arg_f0))) >= 0.0
                     ? (static_cast<f64>(arg_f0))
                     : (static_cast<f64>(fres_4)));
    }
    f32 gfval_7 = detail::readGlobal<f32>(0x10549de8u);
    f32 gfval_8 = detail::readGlobal<f32>(0x10549df0u);
    u32 val_9 = detail::readField<u32>(arg_p0, 0x0);
    f32 gfval_10 = detail::readGlobal<f32>(0x10549decu);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_7)));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_10)));
    u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_8)));
    u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_12);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_13);
    botw::abi::call<void>(0x02b74230u, val_9, static_cast<f32>(dmv_6));
}
BOTW_EXPORT(0x0221fedc, &action_helper_0221fedc);

void action_helper_022c319c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    if (!(val_1 == 0x0u)) {
        botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x20), val_1);
        u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_3);
        f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_5);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 * 0.00111111114f));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_6);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_7 * 0.00111111114f));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_9 * 0.00111111114f));
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_10);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_11);
        u32 res_12 = botw::abi::call<u32>(0x037966a8u, val_1);
        if (!(res_12 == 0x0u)) {
            botw::abi::call<void>(0x02b73c60u, res_12, detail::addOffset(stack_buf.ptr(), 0x2c),
                                  0.100000001f);
        }
    }
}
BOTW_EXPORT(0x022c319c, &action_helper_022c319c);

void action_helper_023d3424(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_3);
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_4 + 1.0f));
    u32 res_6 = botw::abi::call<u32>(0x023d30b4u, arg_p0, arg_u1);
    if (!(res_6 == 0x0u)) {
        u32 res_7 = botw::abi::call<u32>(0x0378da88u, res_6);
        if (!(res_7 == 0x0u)) {
            botw::abi::call<void>(0x023d32ccu, arg_p0, res_6,
                                  detail::addOffset(stack_buf.ptr(), 0x8), arg_u1, 1.0f);
        }
    }
}
BOTW_EXPORT(0x023d3424, &action_helper_023d3424);

void action_helper_02bed7f4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x4);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(fval_1)));
    u32 val_4 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(fval_2)));
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(fval_3)));
    u32 val_5 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_5);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    f32 fval_8 = detail::readField<f32>(arg_p0, 0x0);
    f32 fval_9 = detail::readField<f32>(arg_p0, 0x4);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_11 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<f32>(arg_p0, 0x8, static_cast<f32>(fval_3 + fval_7));
    f32 fval_12 = detail::readField<f32>(arg_p0, 0x14);
    detail::writeField<f32>(arg_p0, 0x0, static_cast<f32>(fval_8 + fval_10));
    detail::writeField<f32>(arg_p0, 0x4, static_cast<f32>(fval_9 + fval_11));
    f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_14 = detail::readField<f32>(arg_p0, 0xc);
    f32 fval_15 = detail::readField<f32>(arg_p0, 0x10);
    detail::writeField<f32>(arg_p0, 0xc, static_cast<f32>(fval_14 + fval_10));
    detail::writeField<f32>(arg_p0, 0x10, static_cast<f32>(fval_15 + fval_11));
    detail::writeField<f32>(arg_p0, 0x14, static_cast<f32>(fval_12 + fval_13));
    f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_17 = detail::readField<f32>(arg_p0, 0x20);
    f32 fval_18 = detail::readField<f32>(arg_p0, 0x18);
    f32 fval_19 = detail::readField<f32>(arg_p0, 0x1c);
    detail::writeField<f32>(arg_p0, 0x18, static_cast<f32>(fval_18 + fval_10));
    detail::writeField<f32>(arg_p0, 0x1c, static_cast<f32>(fval_19 + fval_11));
    detail::writeField<f32>(arg_p0, 0x20, static_cast<f32>(fval_17 + fval_16));
    f32 fval_20 = detail::readField<f32>(arg_p0, 0x2c);
    f32 fval_21 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    f32 fval_22 = detail::readField<f32>(arg_p0, 0x24);
    f32 fval_23 = detail::readField<f32>(arg_p0, 0x28);
    detail::writeField<f32>(arg_p0, 0x24, static_cast<f32>(fval_22 + fval_10));
    detail::writeField<f32>(arg_p0, 0x28, static_cast<f32>(fval_23 + fval_11));
    detail::writeField<f32>(arg_p0, 0x2c, static_cast<f32>(fval_20 + fval_21));
}
BOTW_EXPORT(0x02bed7f4, &action_helper_02bed7f4);

u32 action_helper_0236cb50(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10090f70u);
    }
    if (val_2 == 0x0u) {
        return 0x1u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x10485ce4u);
        if (res_3 == 0x0u) {
            return 0x1u;
        } else {
            if (val_2 == 0x0u) {
                return 0x1u;
            } else {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x550);
                if (val_4 == 0x0u) {
                    return 0x1u;
                } else {
                    u32 res_5 = botw::abi::call<u32>(0x02b0c8e4u, val_4);
                    if (res_5 == 0x0u) {
                        return 0x0u;
                    } else {
                        return 0x1u;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0236cb50, &action_helper_0236cb50);

void action_helper_0236cce0(void* arg_p0) {
    botw::abi::call<void>(0x0236c5e8u, arg_p0);
    u32 gval_2 = detail::readGlobal<u32>(0x10485ce0u);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x10090f70u);
    }
    if (val_3 == 0x0u) {
        botw::abi::call<void>(0x0236c7b8u, arg_p0);
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10485ce4u);
        if (res_4 != 0x0u) {
            if (!(val_3 == 0x0u)) {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x550);
                if (!(val_5 == 0x0u)) {
                    botw::abi::call<void>(0x02b0b674u, val_5);
                }
            }
            botw::abi::call<void>(0x0236c7b8u, arg_p0);
        } else {
            botw::abi::call<void>(0x0236c7b8u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x0236cce0, &action_helper_0236cce0);

f32 action_helper_0240a8b4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    f32 fmv_3 = 0.0f;
    if (val_1 == 0x0u) {
        fmv_3 = 3.0f;
    } else {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
        fmv_3 = fval_2;
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x34);
    f32 fmv_6 = 0.0f;
    if (val_4 == 0x0u) {
        fmv_6 = 20.0f;
    } else {
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        fmv_6 = fval_5;
    }
    f32 fmv_12 = 0.0f;
    if (static_cast<f64>(fmv_6) < static_cast<f64>(fmv_3)) {
        fmv_12 = fmv_3;
    } else {
        u32 gval_7 = detail::readGlobal<u32>(0x1046c948u);
        u32 res_8 = botw::abi::call<u32>(0x030c499cu, gval_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, ((res_8 >> 9u) | 0x3f800000u));
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        fmv_12 = static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_9 - 1.0f)),
                                           static_cast<f64>(static_cast<f32>(fmv_6 - fmv_3)),
                                           static_cast<f64>(fmv_3)));
    }
    return fmv_12;
}
BOTW_EXPORT(0x0240a8b4, &action_helper_0240a8b4);

void action_helper_0245d800(void* arg_p0) {
    botw::abi::call<void>(0x0245f00cu, arg_p0);
    u32 gval_2 = detail::readGlobal<u32>(0x10486330u);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_2 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486330u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10486334u), 0x0, 0x100bb25cu);
    }
    if (!(val_3 == 0x0u)) {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0xc, 0x10486334u);
        if (!(res_4 == 0x0u)) {
            if (!(val_3 == 0x0u)) {
                u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0xe8, 0x4bc, 0x3u);
                if (!(res_5 != 0x0u)) {
                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                }
            }
        }
    }
}
BOTW_EXPORT(0x0245d800, &action_helper_0245d800);

void action_helper_03267eec(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x03267614u, arg_p0);
    if (!(res_1 == 0x0u)) {
        u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
        botw::abi::call<void>(0x0378dce8u, res_1, res_2, 0x0u);
        detail::vcallAt<void>(detail::globalPtr(res_1), 0x14, 0x54, res_1);
        detail::vcallWithThis<void>(arg_p0, 0x14, 0x1c, detail::addOffset(arg_p0, 0x10));
        u32 val_6 = detail::readField<u32>(arg_p0, 0x10);
        detail::writeField<u16>(detail::globalPtr(res_1), 0x1e, static_cast<u16>(0xffffffffu));
        detail::writeField<u32>(detail::globalPtr(res_1), 0x18, val_6);
        detail::writeField<u16>(detail::globalPtr(res_1), 0x1c, static_cast<u16>(0xffffffffu));
        botw::abi::call<void>(0x032677dcu, arg_p0);
        u32 val_8 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03798804u, val_8, res_1);
    }
}
BOTW_EXPORT(0x03267eec, &action_helper_03267eec);

void action_helper_02116390(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x3f4);
    u32 gval_3 = detail::readGlobal<u32>(0x104862c4u);
    if (!(gval_3 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104862c4u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104879e4u), 0x0, 0x100255b0u);
    }
    if (res_2 == 0x0u) {
    } else {
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x4, 0xc, 0x104879e4u);
        if (!(res_4 == 0x0u)) {
            if (!(res_2 == 0x0u)) {
                u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x10);
                if (!(val_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(val_5), 0x464,
                                            detail::guestAddrOf(arg_p1));
                }
            }
        }
    }
}
BOTW_EXPORT(0x02116390, &action_helper_02116390);

u32 action_helper_021ed408(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953498u, val_1, 0x47u, 0x0u, 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x5c);
        botw::abi::call<void>(0x03c6fdb4u, (val_3 + 0x1f8u), val_4,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03c6fe5cu, (val_6 + 0x1f8u), arg_p1);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(arg_p1, 0x2c, fval_7);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(arg_p1, 0xc, fval_8);
        detail::writeField<f32>(arg_p1, 0x1c, fval_9);
        return 0x1u;
    }
}
BOTW_EXPORT(0x021ed408, &action_helper_021ed408);

u32 action_helper_021edbb0(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02953498u, val_1, 0x3bu, 0x0u, 0x0u, 0x0u);
    if (res_2 == 0x0u) {
        return 0x0u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_4 = detail::readField<u32>(arg_p0, 0x64);
        botw::abi::call<void>(0x03c6fdb4u, (val_3 + 0x1f8u), val_4,
                              detail::addOffset(stack_buf.ptr(), 0x8));
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03c6fe5cu, (val_6 + 0x1f8u), arg_p1);
        f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(arg_p1, 0x2c, fval_7);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        detail::writeField<f32>(arg_p1, 0xc, fval_8);
        detail::writeField<f32>(arg_p1, 0x1c, fval_9);
        return 0x1u;
    }
}
BOTW_EXPORT(0x021edbb0, &action_helper_021edbb0);

u32 action_helper_023700f4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x25);
    u32 mval_14 = 0u;
    if (static_cast<u32>(flag_1) != 0x0u) {
        mval_14 = 0x0u;
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x02c1b5c4u, val_2, 0x0u);
        u32 mval_13 = 0u;
        if (res_3 != 0x0u) {
            mval_13 = 0x1u;
        } else {
            u32 res_4 = botw::abi::call<u32>(0x02c1b6c0u, val_2, 0x0u);
            u32 mval_12 = 0u;
            if (res_4 != 0x0u) {
                mval_12 = 0x1u;
            } else {
                u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
                u32 res_6 = botw::abi::call<u32>(0x02c1b38cu, val_5, 0x0u);
                u32 mval_11 = 0u;
                if (res_6 != 0x0u) {
                    mval_11 = 0x1u;
                } else {
                    u32 res_7 = botw::abi::call<u32>(0x02370050u, arg_p0);
                    u32 mval_10 = 0u;
                    if (res_7 != 0x0u) {
                        mval_10 = 0x1u;
                    } else {
                        u32 res_8 = botw::abi::call<u32>(0x023700a0u, arg_p0);
                        u32 mval_9 = 0u;
                        if (res_8 == 0x0u) {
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
        mval_14 = mval_13;
    }
    return (mval_14 & 0xffu);
}
BOTW_EXPORT(0x023700f4, &action_helper_023700f4);

u32 action_helper_024284ec(void* arg_p0, u32 arg_u1) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x023455c0u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100b20e4u);
        if (detail::addOffset(arg_p0, 0x18) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x10, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x14, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x18, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x1c, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x0, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x4, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0x8, 0x0u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x18), 0xc, 0x0u);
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
        if (!(detail::addOffset(arg_p0, 0x38) != nullptr)) {
            botw::abi::call<void>(0x0308e578u, 0xcu);
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x44u);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x023455c0u, res_3, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_3), 0xc, 0x100b20e4u);
            if ((res_3 + 0x18u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x10, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x14, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x18, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x1c, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x0, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x4, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0x8, 0x0u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x18u)), 0xc, 0x0u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x20u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x10, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x14, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x18, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x1c, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x8, 0x0u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0xc, 0x0u);
                }
            }
            if (!((res_3 + 0x38u) != 0x0u)) {
                botw::abi::call<void>(0x0308e578u, 0xcu);
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x024284ec, &action_helper_024284ec);

u32 action_helper_02bd933c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02bd9118u, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0xd4);
    if (res_1 != val_2) {
        detail::writeField<f32>(arg_p0, 0x33c, 0.0f);
    } else {
        u32 gval_3 = detail::readGlobal<u32>(0x1047c258u);
        u32 res_4 = botw::abi::call<u32>(0x04005070u, res_1);
        u32 val_5 = detail::readGuest<u32>(((res_4 << 2u) & 0xfffffffcu) + 0x1054aba0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_5);
        u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 mval_7 = 0u;
        if (val_6 >= 0x3u) {
            mval_7 = (gval_3 + 0xc0u);
        } else {
            mval_7 = ((gval_3 + 0xc0u) + ((val_6 << 2u) & 0xfffffffcu));
        }
        u32 val_8 = detail::readField<u32>(detail::globalPtr(mval_7), 0x0);
        botw::abi::call<void>(0x02034490u, detail::addOffset(arg_p0, 0x33c), 3000.0f,
                              detail::readField<f32>(detail::globalPtr(val_8), 0x0));
    }
    return res_1;
}
BOTW_EXPORT(0x02bd933c, &action_helper_02bd933c);

u32 action_helper_02be0dc8(void* arg_p0, f32 arg_f0, f32 arg_f1, f32 arg_f2) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<f32>(arg_p0, 0x4, arg_f1);
            detail::writeField<f32>(arg_p0, 0x0, arg_f0);
            detail::writeField<f32>(arg_p0, 0x8, arg_f2);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_1 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_1), 0x4, arg_f1);
                detail::writeField<f32>(detail::globalPtr(res_1), 0x0, arg_f0);
                detail::writeField<f32>(detail::globalPtr(res_1), 0x8, arg_f2);
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<f32>(detail::globalPtr(res_2), 0x4, arg_f1);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x0, arg_f0);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x8, arg_f2);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x4, arg_f1);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x0, arg_f0);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x8, arg_f2);
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02be0dc8, &action_helper_02be0dc8);

void action_helper_02bebc34(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    u32 res_1 = botw::abi::call<u32>(0x02beba30u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
    if (res_1 != 0x0u) {
        u32 res_2 = botw::abi::call<u32>(0x02bebc0cu, detail::addOffset(arg_p0, 0x168), 0x2u);
        f32 fval_3 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fmv_9 = 0.0f;
        if (res_2 != 0x0u) {
            fmv_9 = fval_3;
        } else {
            f32 fval_4 = detail::readField<f32>(arg_p0, 0xb0);
            f32 fmv_8 = 0.0f;
            if (!(static_cast<f64>(fval_4) > static_cast<f64>(fval_3))) {
                fmv_8 = fval_3;
            } else {
                f32 fres_5 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10),
                                                  0.400000006f);
                f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 fval_7 = detail::readField<f32>(arg_p0, 0xb0);
                fmv_8 =
                    static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_6 - fval_7)),
                                              static_cast<f64>(fres_5), static_cast<f64>(fval_7)));
            }
            fmv_9 = fmv_8;
        }
        detail::writeField<f32>(arg_p0, 0xb0, fmv_9);
        botw::abi::call<void>(0x02bebc24u, detail::addOffset(arg_p0, 0x168), 0x2u);
        return;
    } else {
        botw::abi::call<void>(0x02bebbfcu, detail::addOffset(arg_p0, 0x168), 0x2u);
        return;
    }
}
BOTW_EXPORT(0x02bebc34, &action_helper_02bebc34);

void action_helper_02bf4520(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_1 == 0x0u)) {
        f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x55c);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x560);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x550);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_1), 0x554);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_4 - fval_2));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_5 - fval_3));
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_1), 0x558);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(res_1), 0x564);
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_6 - fval_7));
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_9);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_10);
        u32 res_11 = botw::abi::call<u32>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x14),
                                          detail::addOffset(stack_buf.ptr(), 0x20));
        f32 fval_12 = detail::readField<f32>(arg_p0, 0x198);
        f32 fval_13 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(arg_p0, 0xa0, fval_12);
        f32 fres_14 =
            botw::abi::call<f32>(0x02e5527cu, res_11, static_cast<f32>(fval_13 - fval_12));
        f32 fval_15 = detail::readField<f32>(arg_p0, 0x1b4);
        f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<f32>(arg_p0, 0xc4, fval_15);
        detail::writeField<f32>(arg_p0, 0xa4, fres_14);
        detail::writeField<f32>(arg_p0, 0xc8, static_cast<f32>(fval_16 - fval_15));
        botw::abi::call<void>(0x02bf4128u, arg_p0);
    }
}
BOTW_EXPORT(0x02bf4520, &action_helper_02bf4520);

f32 action_helper_02bf59ac(void* arg_p0) {
    f32 speed = 0.0f;
    if (const u32 res_1 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10)))
        speed = botw::abi::call<f32>(0x02c1072cu, res_1 + 0x550u);

    const f32 limit =
        detail::readField<f32>(detail::globalPtr(detail::readField<u32>(arg_p0, 0x154)), 0x0);
    f32 ratio = speed * 28.5714283f;
    if (ratio < -1.0f)
        return -(-1.0f * limit);
    if (ratio > 1.0f)
        ratio = 1.0f;
    return -(ratio * limit);
}
BOTW_EXPORT(0x02bf59ac, &action_helper_02bf59ac);

void action_helper_02155590(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    if (!(arg_u1 == 0x0u)) {
        u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
        u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        botw::abi::call<void>(0x037946f0u, arg_p0, arg_u1, 0x0u, val_2, 0x0u, -1.0f);
    }
    u32 val_3 = detail::readField<u32>(arg_p0, 0x128);
    if (!(static_cast<s32>(val_3) <= static_cast<s32>(0x0u))) {
        if (!(arg_u2 == 0x0u)) {
            u32 val_4 = detail::readField<u32>(arg_p0, 0x14);
            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
            botw::abi::call<void>(0x037946f0u, arg_p0, arg_u2, 0x0u, val_5, 0x0u, -1.0f);
        }
    }
}
BOTW_EXPORT(0x02155590, &action_helper_02155590);

void action_helper_021cc1a8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1960cu);
    detail::vcallAt<void>(detail::globalPtr(res_2), 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x0);
    u32 res_5 = botw::abi::call<u32>(0x037a7f44u, val_1, val_4, 0x100452ecu);
    if (!(res_5 == 0x0u)) {
        botw::abi::call<void>(0x02c19bfcu, res_5);
    }
    botw::abi::call<void>(0x0362ac60u, detail::addOffset(arg_p0, 0x20), 0.0f);
    botw::abi::call<void>(0x0362a9f8u, detail::addOffset(arg_p0, 0x20), 0x0u);
    detail::writeField<u8>(arg_p0, 0x9c, static_cast<u8>(0x0u));
    u32 res_8 = botw::abi::call<u32>(0x03799d7cu, val_1, 0x0u);
    if (!(res_8 == 0x0u)) {
        botw::abi::call<void>(0x031968e4u, res_8);
    }
}
BOTW_EXPORT(0x021cc1a8, &action_helper_021cc1a8);

void action_helper_021e9d2c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        f32 gfval_3 = detail::readGlobal<f32>(0x10549de8u);
        f32 gfval_4 = detail::readGlobal<f32>(0x10549df0u);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x14);
        f32 gfval_6 = detail::readGlobal<f32>(0x10549decu);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, (-(gfval_3)));
        u32 val_7 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, (-(gfval_4)));
        u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x10);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_7);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, (-(gfval_6)));
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        botw::abi::call<void>(0x02b73c60u, res_2, detail::addOffset(stack_buf.ptr(), 0x14),
                              fval_10);
        u32 val_11 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
        botw::abi::call<void>(0x02b744a0u, res_2, fval_12);
    }
}
BOTW_EXPORT(0x021e9d2c, &action_helper_021e9d2c);

u32 action_helper_021ff71c(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x64);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffu);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x37165dcu);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x60);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
    u32 val_6 = detail::readField<u32>(detail::globalPtr(val_4), 0x0);
    u32 res_7 = botw::abi::call<u32>(0x0370f324u, val_5, 0x47u, 0x0u, val_2, val_6,
                                     detail::addOffset(stack_buf.ptr(), 0x8), 0x1u);
    if (res_7 == 0x0u) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x021ff5a8u, arg_p0, arg_u1);
        return 0x1u;
    }
}
BOTW_EXPORT(0x021ff71c, &action_helper_021ff71c);

void action_helper_022a01fc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
        if (!(val_4 == 0x0u)) {
            u32 val_5 = detail::readField<u32>(arg_p0, 0x20);
            f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
            botw::abi::call<void>(0x02b73b54u, val_4, fval_6);
            u32 val_7 = detail::readField<u32>(arg_p0, 0x24);
            f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
            botw::abi::call<void>(0x02b745b4u, val_4, fval_8);
        }
        return;
    } else {
        u32 val_9 = detail::readField<u32>(arg_p0, 0x20);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        botw::abi::call<void>(0x02b73a54u, res_2, fval_10);
        u32 val_11 = detail::readField<u32>(arg_p0, 0x24);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
        botw::abi::call<void>(0x02b744a0u, res_2, fval_12);
        return;
    }
}
BOTW_EXPORT(0x022a01fc, &action_helper_022a01fc);

void action_helper_02420878(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0339a0d0u, val_1);
    if (arg_u1 != 0x0u) {
        botw::abi::call<void>(0x02420728u, arg_p0);
    } else {
        if (!(res_2 == 0x0u)) {
            u8 flag_3 = detail::readField<u8>(arg_p0, 0x14);
            if (static_cast<u32>(flag_3) == 0x0u) {
                botw::abi::call<void>(0x02420728u, arg_p0);
            } else {
                botw::abi::call<void>(0x03125264u, detail::addOffset(arg_p0, 0x18));
                f32 fval_5 = detail::readField<f32>(arg_p0, 0x1c);
                if (!(static_cast<f64>(fval_5) > static_cast<f64>(1.1920929e-07f))) {
                    botw::abi::call<void>(0x02420728u, arg_p0);
                }
            }
        }
    }
    detail::writeField<u8>(arg_p0, 0x14, static_cast<u8>(res_2));
    if (!(res_2 == 0x0u)) {
        detail::vcallAt<void>(detail::globalPtr(val_1), 0xe8, 0x35c);
    }
}
BOTW_EXPORT(0x02420878, &action_helper_02420878);

void action_helper_02bab404(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd4);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_1);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x101b5f0cu);
    u32 res_2 = botw::abi::call<u32>(
        0x0339a6f8u, detail::addOffset(arg_p0, 0xc0), detail::addOffset(stack_buf.ptr(), 0xc),
        detail::addOffset(arg_p0, 0xcc), detail::addOffset(stack_buf.ptr(), 0x8));
    if (res_2 == 0x0u) {
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0313c2dcu, res_2, 0x0u);
        if (res_3 == 0x0u) {
            botw::abi::call<void>(0x0339fc38u, res_2, arg_u1);
            return;
        } else {
            botw::abi::call<void>(0x02e59fe0u, res_3, arg_u1);
            return;
        }
    }
}
BOTW_EXPORT(0x02bab404, &action_helper_02bab404);

void action_helper_02cf6df8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x8dc);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x8dc, (val_2 | 0x2u));
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x8e4);
    detail::writeField<u32>(detail::globalPtr(val_3), 0x8e4, (val_4 | 0x20000u));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    detail::vcallAt<void>(detail::globalPtr(val_5), 0xe8, 0x83c);
    u32 val_7 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_8 = botw::abi::call<u32>(0x037966a8u, val_7);
    if (!(res_8 == 0x0u)) {
        botw::abi::call<void>(0x0344a3e8u, res_8, 0x1u);
        u32 val_9 = detail::readField<u32>(arg_p0, 0x14);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(val_9), 0x0);
        botw::abi::call<void>(0x0344e840u, res_8, fval_10);
    }
    u32 val_11 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
    detail::writeField<f32>(detail::globalPtr(val_12), 0x1ae4, fval_13);
    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_11), 0x0);
    detail::writeField<f32>(detail::globalPtr(val_12), 0x1ae8, fval_14);
}
BOTW_EXPORT(0x02cf6df8, &action_helper_02cf6df8);

void action_helper_032ce6f8(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        botw::abi::call<void>(0x039883bcu, detail::addOffset(arg_p0, 0xa40), 0x2u);
        botw::abi::call<void>(0x039883bcu, detail::addOffset(arg_p0, 0xa20), 0x2u);
        if (arg_p0 == nullptr) {
        } else {
            detail::writeField<u32>(arg_p0, 0x14, 0x102a89c0u);
            detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
            botw::abi::call<void>(0x0420cd64u, detail::addOffset(arg_p0, 0x20), 0x14u, 0x80u,
                                  0x32ce604u, 0x0u);
            botw::abi::call<void>(0x0385a654u, arg_p0, 0x0u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x032ce6f8, &action_helper_032ce6f8);

void action_helper_020ef624(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0339a630u, val_1, detail::addOffset(arg_p0, 0x3c),
                                     0x10549fecu, 0x0u);
    if (res_2 != 0x0u) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_3);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_2), 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_4);
        u32 val_5 = detail::readField<u32>(detail::globalPtr(res_2), 0x40);
        detail::writeField<u32>(arg_p1, 0x0, val_3);
        detail::writeField<u32>(arg_p1, 0x8, val_5);
        detail::writeField<u32>(arg_p1, 0x4, val_4);
        return;
    } else {
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x204);
        detail::writeField<f32>(arg_p1, 0x0, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x214);
        detail::writeField<f32>(arg_p1, 0x4, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(val_6), 0x224);
        detail::writeField<f32>(arg_p1, 0x8, fval_9);
        return;
    }
}
BOTW_EXPORT(0x020ef624, &action_helper_020ef624);

u32 action_helper_02140638(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c19940u, val_1);
    if (res_2 == 0x0u) {
        f32 fres_3 = detail::vcallAt<f32>(arg_p0, 0xc, 0x114);
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x68);
        u32 mval_9 = 0u;
        if (static_cast<f64>(fval_4) > static_cast<f64>(fres_3)) {
            mval_9 = 0x1u;
        } else {
            u8 flag_5 = detail::readField<u8>(arg_p0, 0x78);
            u32 mval_8 = 0u;
            if (static_cast<u32>(flag_5) == 0x0u) {
                mval_8 = 0x0u;
            } else {
                f32 fval_6 = detail::readField<f32>(arg_p0, 0x6c);
                u32 mval_7 = 0u;
                if (!(static_cast<f64>(fval_6) > static_cast<f64>(1.1920929e-07f))) {
                    mval_7 = 0x1u;
                } else {
                    mval_7 = 0x0u;
                }
                mval_8 = mval_7;
            }
            mval_9 = mval_8;
        }
        return (mval_9 & 0xffu);
    } else {
        return 0x1u;
    }
}
BOTW_EXPORT(0x02140638, &action_helper_02140638);

void action_helper_0218e800(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x10486440u);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10486440u), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104864a4u), 0x0, 0x1003aa18u);
    }
    if (val_2 == 0x0u) {
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104864a4u);
        if (res_3 == 0x0u) {
        } else {
            if (val_2 == 0x0u) {
            } else {
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x970);
                u32 mval_7 = 0u;
                (void)mval_7;
                if (val_4 == 0x0u) {
                    mval_7 = val_4;
                } else {
                    botw::abi::call<void>(0x024aa09cu, val_4);
                    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x970);
                    if (!(val_5 == 0x0u)) {
                        u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x10);
                        detail::writeField<u8>(detail::globalPtr(val_5), 0x10,
                                               static_cast<u8>((static_cast<u32>(flag_6) | 0x4u)));
                    }
                    mval_7 = val_5;
                }
            }
        }
    }
}
BOTW_EXPORT(0x0218e800, &action_helper_0218e800);

void action_helper_021d3f60(void* arg_p0, void* arg_p1, u32 arg_u2, u32 arg_u3, u32 arg_u4,
                            void* arg_p5) {
    (void)arg_u2;
    (void)arg_u3;
    (void)arg_u4;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p5, 0x0);
    if (val_1 == 0xffffffffu) {
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x14);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
        u32 res_4 = botw::abi::call<u32>(0x02b62bc8u, val_3);
        if (res_4 == 0x0u) {
        } else {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_4), 0x1c, 0x44);
            if (res_5 == 0x1eu) {
            } else {
                u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(res_4), 0x1c, 0x10c);
                if (!(res_6 == 0x0u)) {
                    u32 val_7 = detail::readField<u32>(detail::globalPtr(res_6), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, (val_7 & 0x3fu));
                    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
                    if (!(val_8 == 0x4u)) {
                        detail::writeField<u32>(arg_p1, 0x0, 0x0u);
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x021d3f60, &action_helper_021d3f60);

void action_helper_022952b4(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        u8 flag_1 = detail::readField<u8>(arg_p0, 0x38);
        detail::writeField<u32>(arg_p0, 0xc, 0x1006cd64u);
        if (!(static_cast<u32>(flag_1) == 0x0u)) {
            u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
            if (!(val_2 == 0x0u)) {
                detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
                botw::abi::call<void>(0x0308e808u, detail::addOffset(arg_p0, 0x10));
                u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x8);
                detail::writeField<u32>(detail::globalPtr(val_2), 0x8, (val_4 - 0x1u));
            }
            detail::writeField<u8>(arg_p0, 0x38, static_cast<u8>(0x0u));
        }
        botw::abi::call<void>(0x030a5ab4u, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x022952b4, &action_helper_022952b4);

u32 action_helper_0237ca28(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    if (val_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x1048a294u);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x1048a294u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x1048a290u), 0x0, 0x10093ac0u);
        }
        if (val_3 == 0x0u) {
            return 0x0u;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc, 0x1048a290u);
            if (res_4 == 0x0u) {
                return 0x0u;
            } else {
                if (val_3 == 0x0u) {
                    return 0x0u;
                } else {
                    return (val_3 + 0x4u);
                }
            }
        }
    }
}
BOTW_EXPORT(0x0237ca28, &action_helper_0237ca28);

void action_helper_023e8594(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x48);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_4), 0x4);
    f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(arg_p1, 0x0, static_cast<f32>(fval_6 - fval_8));
    detail::writeField<f32>(arg_p1, 0x4, static_cast<f32>(fval_7 - fval_9));
    f32 fval_10 = detail::readField<f32>(arg_p1, 0x4);
    f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_4), 0x8);
    f32 fval_12 = detail::readField<f32>(arg_p1, 0x0);
    detail::writeField<f32>(arg_p1, 0x8, static_cast<f32>(fval_11 - fval_5));
    if (!(!(static_cast<f64>(static_cast<f32>(
                std::fma(static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                         static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                         static_cast<f64>(static_cast<f32>(
                             std::fma(static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                      static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))) >
            static_cast<f64>(0.0f)))) {
        f32 fval_13 = detail::readField<f32>(arg_p1, 0x8);
        f32 fval_14 = detail::readField<f32>(arg_p1, 0x0);
        f32 fval_15 = detail::readField<f32>(arg_p1, 0x4);
        detail::writeField<f32>(
            arg_p1, 0x8,
            static_cast<f32>(
                fval_13 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p1, 0x0,
            static_cast<f32>(
                fval_14 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
        detail::writeField<f32>(
            arg_p1, 0x4,
            static_cast<f32>(
                fval_15 *
                static_cast<f32>(
                    static_cast<f32>(-std::fma(
                        static_cast<f64>(static_cast<f32>(
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))) *
                            static_cast<f32>(
                                (1.0 / std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                           static_cast<f64>(static_cast<f32>(std::fma(
                                               static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                               static_cast<f64>(
                                                   static_cast<f32>(fval_10 * fval_10))))))))))))),
                        static_cast<f64>(static_cast<f32>(std::fma(
                            static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                            static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                            static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                static_cast<f64>(static_cast<f32>(fval_10 * fval_10)))))))),
                        -static_cast<f64>(3.0f))) *
                    static_cast<f32>(
                        static_cast<f32>((
                            1.0 /
                            std::sqrt(static_cast<f64>(static_cast<f32>(std::fma(
                                static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                static_cast<f64>(static_cast<f32>(fval_11 - fval_5)),
                                static_cast<f64>(static_cast<f32>(std::fma(
                                    static_cast<f64>(fval_12), static_cast<f64>(fval_12),
                                    static_cast<f64>(static_cast<f32>(fval_10 * fval_10))))))))))) *
                        0.5f))));
    }
}
BOTW_EXPORT(0x023e8594, &action_helper_023e8594);

u32 action_helper_02bc0040(void* arg_p0) {
    u32 mval_6 = 0u;
    if (arg_p0 != nullptr) {
        detail::writeField<u32>(arg_p0, 0x0, 0x0u);
        if (detail::addOffset(arg_p0, 0x4) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x4), 0x0, 0x10263a00u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0x4), 0x4, 0x10263910u);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x10263910u);
            }
        }
        if (detail::addOffset(arg_p0, 0xc) != nullptr) {
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xc), 0x0, 0x10263a00u);
            detail::writeField<u32>(detail::addOffset(arg_p0, 0xc), 0x4, 0x10263910u);
        } else {
            u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x8u);
            if (!(res_2 == 0x0u)) {
                detail::writeField<u32>(detail::globalPtr(res_2), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr(res_2), 0x4, 0x10263910u);
            }
        }
        mval_6 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x14u);
        if (!(res_3 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_3), 0x0, 0x0u);
            if ((res_3 + 0x4u) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x4u)), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0x4u)), 0x4, 0x10263910u);
            } else {
                u32 res_4 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_4 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_4), 0x4, 0x10263910u);
                }
            }
            if ((res_3 + 0xcu) != 0x0u) {
                detail::writeField<u32>(detail::globalPtr((res_3 + 0xcu)), 0x0, 0x10263a00u);
                detail::writeField<u32>(detail::globalPtr((res_3 + 0xcu)), 0x4, 0x10263910u);
            } else {
                u32 res_5 = botw::abi::call<u32>(0x0308e578u, 0x8u);
                if (!(res_5 == 0x0u)) {
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x0, 0x10263a00u);
                    detail::writeField<u32>(detail::globalPtr(res_5), 0x4, 0x10263910u);
                }
            }
        }
        mval_6 = res_3;
    }
    return mval_6;
}
BOTW_EXPORT(0x02bc0040, &action_helper_02bc0040);

u32 action_helper_0326afc0(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0xc, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x1029b3bcu);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x0u);
    detail::vcallWithThis<void>(arg_p0, 0x18, 0x1c, detail::addOffset(arg_p0, 0x14));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x14);
    u32 res_3 =
        botw::abi::call<u32>(0x03b9f900u, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8), val_2);
    if (res_3 == 0x0u) {
        return 0x0u;
    } else {
        botw::abi::call<void>(0x03b911c4u, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(arg_p0, 0x28));
        return 0x1u;
    }
}
BOTW_EXPORT(0x0326afc0, &action_helper_0326afc0);

u32 action_helper_032bd74c(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        detail::writeField<u32>(arg_p0, 0x18, 0x102a6d40u);
        if (arg_p0 != nullptr) {
            detail::writeField<f32>(arg_p0, 0x4, 0.0f);
            detail::writeField<f32>(arg_p0, 0x0, 0.0f);
            detail::writeField<f32>(arg_p0, 0x8, 0.0f);
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_1 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_1), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_1), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_1), 0x8, 0.0f);
            }
        }
        detail::writeField<f32>(arg_p0, 0x10, 0.0f);
        detail::writeField<u32>(arg_p0, 0x14, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0x5b8d7fu);
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1cu);
        if (!(res_2 == 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(res_2), 0x18, 0x102a6d40u);
            if (res_2 != 0x0u) {
                detail::writeField<f32>(detail::globalPtr(res_2), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_2), 0x8, 0.0f);
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_3), 0x8, 0.0f);
                }
            }
            detail::writeField<f32>(detail::globalPtr(res_2), 0x10, 0.0f);
            detail::writeField<u32>(detail::globalPtr(res_2), 0x14, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_2), 0xc, 0x5b8d7fu);
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x032bd74c, &action_helper_032bd74c);

void action_helper_0338f7b8(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0xc, 0x102b8498u);
        u32 gval_1 = detail::readGlobal<u32>(0x1046e11cu);
        if (!(detail::guestAddrOf(arg_p0) != gval_1)) {
            u32 gval_2 = detail::readGlobal<u32>(0x1046e118u);
            detail::writeField<u32>(detail::globalPtr(0x1046e11cu), 0x0, 0x0u);
            detail::vcallAt<void>(detail::globalPtr(gval_2), 0x28, 0xc, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x10470000u), -0x1ee8, 0x0u);
        }
        botw::abi::call<void>(0x030a5ab4u, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x0338f7b8, &action_helper_0338f7b8);
} // namespace uking::action
