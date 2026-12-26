// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_020f86a0(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x020f86a0, &action_helper_020f86a0);

u32 action_helper_02112160(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x78);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x240);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x244);
    u32 mval_6 = 0u;
    if (val_4 <= 0x8u) {
        mval_6 = val_5;
    } else {
        mval_6 = (val_5 + 0x20u);
    }
    u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_6), 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x2c);
    return val_8;
}
BOTW_EXPORT(0x02112160, &action_helper_02112160);

u32 action_helper_0211218c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x78);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x240);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x244);
    u32 mval_6 = 0u;
    if (val_4 <= 0x8u) {
        mval_6 = val_5;
    } else {
        mval_6 = (val_5 + 0x20u);
    }
    u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_6), 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0xc8);
    return val_8;
}
BOTW_EXPORT(0x0211218c, &action_helper_0211218c);

u32 action_helper_0213fd40(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x78);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x240);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x244);
    u32 mval_6 = 0u;
    if (val_4 <= 0x8u) {
        mval_6 = val_5;
    } else {
        mval_6 = (val_5 + 0x20u);
    }
    u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_6), 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x2c);
    return val_8;
}
BOTW_EXPORT(0x0213fd40, &action_helper_0213fd40);

u32 action_helper_0213fd6c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x78);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x240);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x244);
    u32 mval_6 = 0u;
    if (val_4 <= 0x8u) {
        mval_6 = val_5;
    } else {
        mval_6 = (val_5 + 0x20u);
    }
    u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_6), 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0xc8);
    return val_8;
}
BOTW_EXPORT(0x0213fd6c, &action_helper_0213fd6c);

void action_helper_0216e304(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0x30u);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x0216e304, &action_helper_0216e304);

void action_helper_021793f0(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x021793f0, &action_helper_021793f0);

u32 action_helper_02217e58(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x78);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x240);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x244);
    u32 mval_6 = 0u;
    if (val_4 <= 0x8u) {
        mval_6 = val_5;
    } else {
        mval_6 = (val_5 + 0x20u);
    }
    u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_6), 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x6c);
    return val_8;
}
BOTW_EXPORT(0x02217e58, &action_helper_02217e58);

void action_helper_022b4a94(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0x8u);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x022b4a94, &action_helper_022b4a94);

void action_helper_022bd9e8(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x022bd9e8, &action_helper_022bd9e8);

void action_helper_022d8288(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x022d8288, &action_helper_022d8288);

void action_helper_022e3330(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x022e3330, &action_helper_022e3330);

void action_helper_022ec7b4(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x022ec7b4, &action_helper_022ec7b4);

f32 action_helper_022ed0dc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x260);
    return static_cast<f32>(((static_cast<f64>(static_cast<f32>(fval_2 - -0.100000001f))) >= 0.0
                                 ? (static_cast<f64>(1.0f))
                                 : (static_cast<f64>(0.99000001f))));
}
BOTW_EXPORT(0x022ed0dc, &action_helper_022ed0dc);

void action_helper_022fed58(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x022fed58, &action_helper_022fed58);

u32 action_helper_0235cba0(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x03393850u, arg_u1);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
    return ((res_1 ^ 0x1u) & 0xffu);
}
BOTW_EXPORT(0x0235cba0, &action_helper_0235cba0);

void action_helper_023966e4(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x023966e4, &action_helper_023966e4);

void action_helper_023975fc(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x023975fc, &action_helper_023975fc);

u32 action_helper_0239d668(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x39c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x78);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x240);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_3), 0x244);
    u32 mval_6 = 0u;
    if (val_4 <= 0x8u) {
        mval_6 = val_5;
    } else {
        mval_6 = (val_5 + 0x20u);
    }
    u32 val_7 = detail::readField<u32>(detail::globalPtr(mval_6), 0x0);
    u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x3c);
    return val_8;
}
BOTW_EXPORT(0x0239d668, &action_helper_0239d668);

u32 action_helper_0242ffbc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x037966a8u, val_1);
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
    return 0x10549dd0u;
}
BOTW_EXPORT(0x0242ffbc, &action_helper_0242ffbc);

void action_helper_02bc4934(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1a4);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 == 0x1u) {
        detail::writeField<u32>(arg_p0, 0x17c, 0xffffffffu);
        return;
    } else {
        if (val_2 < 0x4u) {
            detail::writeField<u32>(arg_p0, 0x17c, val_2);
            return;
        } else {
            detail::writeField<u32>(arg_p0, 0x17c, 0xffffffffu);
            return;
        }
    }
}
BOTW_EXPORT(0x02bc4934, &action_helper_02bc4934);

void action_helper_02be0d9c(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    if (!(arg_u0 != 0x0u)) {
        botw::abi::call<void>(0x0308e578u, 0xcu);
    }
    (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
}
BOTW_EXPORT(0x02be0d9c, &action_helper_02be0d9c);

u32 action_helper_02c7ed0c(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x48);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x40);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x44);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    detail::writeField<f32>(arg_p1, 0x0, fval_5);
    detail::writeField<f32>(arg_p1, 0x4, fval_6);
    detail::writeField<f32>(arg_p1, 0x8, fval_3);
    return 0x1u;
}
BOTW_EXPORT(0x02c7ed0c, &action_helper_02c7ed0c);

u32 action_helper_02c84b88(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        return 0x1u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
        return botw::abi::call<u32>(0x0370e3bcu, val_4, 0x0u, 0x0u);
    }
}
BOTW_EXPORT(0x02c84b88, &action_helper_02c84b88);

u32 action_helper_02126a34(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    if (arg_u1 > 0x3u) {
        return 0x10027a2cu;
    } else {
        u32 val_1 = detail::readGuest<u32>(((arg_u1 << 2u) & 0xfffffffcu) + 0x10027a30u);
        return val_1;
    }
}
BOTW_EXPORT(0x02126a34, &action_helper_02126a34);

u32 action_helper_0214f4e0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 < 0x1u) {
        return botw::abi::call<u32>(0x033a4318u, arg_p0);
    } else {
        if (val_2 == 0x1u) {
            return botw::abi::call<u32>(0x033a4360u, arg_p0);
        } else {
            return 0x10549fecu;
        }
    }
}
BOTW_EXPORT(0x0214f4e0, &action_helper_0214f4e0);

u32 action_helper_022175f0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x60);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) > static_cast<s32>(0x0u)) {
        return val_2;
    } else {
        return detail::vcallAt<u32>(arg_p0, 0xc, 0x10c);
    }
}
BOTW_EXPORT(0x022175f0, &action_helper_022175f0);

u32 action_helper_022c7fb4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x6c);
    u32 mval_4 = 0u;
    if (static_cast<u32>(flag_1) != 0x0u) {
        mval_4 = 0x0u;
    } else {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0x55);
        u32 mval_3 = 0u;
        if (static_cast<u32>(flag_2) == 0x0u) {
            mval_3 = 0x0u;
        } else {
            mval_3 = 0x1u;
        }
        mval_4 = mval_3;
    }
    return (mval_4 & 0xffu);
}
BOTW_EXPORT(0x022c7fb4, &action_helper_022c7fb4);

void action_helper_0238c2ec(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x34, 0x6u);
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100964c4u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0238c2ec, &action_helper_0238c2ec);

void action_helper_0238c410(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x34, 0x3u);
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100964d4u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0238c410, &action_helper_0238c410);

void action_helper_0238c4cc(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x34, 0x5u);
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100964ecu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0238c4cc, &action_helper_0238c4cc);

u32 action_helper_023c030c(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    if (arg_u1 > 0x3u) {
        return 0x100a0c80u;
    } else {
        u32 val_1 = detail::readGuest<u32>(((arg_u1 << 2u) & 0xfffffffcu) + 0x100a0c84u);
        return val_1;
    }
}
BOTW_EXPORT(0x023c030c, &action_helper_023c030c);

u32 action_helper_024453b4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x34);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return botw::abi::call<u32>(0x0295a97cu, val_2);
}
BOTW_EXPORT(0x024453b4, &action_helper_024453b4);

bool action_helper_0246c2c0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x74);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        return true;
    } else {
        return botw::abi::call<bool>(0x03794838u, arg_p0, 0x0u, 0x0u);
    }
}
BOTW_EXPORT(0x0246c2c0, &action_helper_0246c2c0);

void action_helper_0338f680(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x14, 0x0u);
    detail::writeField<f32>(arg_p0, 0x20, 0.0f);
    detail::writeField<u32>(arg_p0, 0x10, 0x0u);
    detail::writeField<f32>(arg_p0, 0x18, 0.0f);
    detail::writeField<u32>(arg_p0, 0x1c, 0x0u);
    detail::writeField<u32>(arg_p0, 0x24, 0x0u);
}
BOTW_EXPORT(0x0338f680, &action_helper_0338f680);

u32 action_helper_0208a82c(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x18);
    u32 mval_3 = 0u;
    if (((val_1 >> 1u) & 0x1u) != 0x0u) {
        mval_3 = 0x1u;
    } else {
        u32 mval_2 = 0u;
        if (((val_1 >> 3u) & 0x1u) != 0x0u) {
            mval_2 = 0x1u;
        } else {
            mval_2 = 0x0u;
        }
        mval_3 = mval_2;
    }
    return (mval_3 & 0xffu);
}
BOTW_EXPORT(0x0208a82c, &action_helper_0208a82c);

f32 action_helper_0208dcd4(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0xc);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x4);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x8);
    return static_cast<f32>(
        std::fma(static_cast<f64>(fval_4), static_cast<f64>(fval_4),
                 static_cast<f64>(static_cast<f32>(
                     std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3),
                              static_cast<f64>(static_cast<f32>(std::fma(
                                  static_cast<f64>(fval_2), static_cast<f64>(fval_2),
                                  static_cast<f64>(static_cast<f32>(fval_1 * fval_1))))))))));
}
BOTW_EXPORT(0x0208dcd4, &action_helper_0208dcd4);

void action_helper_02093030(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_3 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(arg_p0, 0x0, val_2);
    detail::writeField<u32>(arg_p0, 0x4, val_3);
    detail::writeField<u32>(arg_p0, 0x8, val_1);
}
BOTW_EXPORT(0x02093030, &action_helper_02093030);

u32 action_helper_020b7c44(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    if (arg_p1 == nullptr) {
        return 0x0u;
    } else {
        u32 val_1 = detail::readField<u32>(arg_p1, 0x4fc);
        if (val_1 == 0x0u) {
            return 0x0u;
        } else {
            u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x28);
            return val_2;
        }
    }
}
BOTW_EXPORT(0x020b7c44, &action_helper_020b7c44);

u32 action_helper_0211165c(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x18);
    u32 mval_3 = 0u;
    if (((val_1 >> 1u) & 0x1u) != 0x0u) {
        mval_3 = 0x1u;
    } else {
        u32 mval_2 = 0u;
        if (((val_1 >> 3u) & 0x1u) != 0x0u) {
            mval_2 = 0x1u;
        } else {
            mval_2 = 0x0u;
        }
        mval_3 = mval_2;
    }
    return (mval_3 & 0xffu);
}
BOTW_EXPORT(0x0211165c, &action_helper_0211165c);

void action_helper_021dbc30(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x98);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (static_cast<u32>(flag_2) == 0x0u) {
        mval_3 = 0x1u;
    } else {
        mval_3 = 0x40000001u;
    }
    detail::writeField<u32>(arg_p0, 0x78, mval_3);
}
BOTW_EXPORT(0x021dbc30, &action_helper_021dbc30);

void action_helper_02294a2c(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    if (arg_u2 == 0x0u) {
        detail::writeField<u32>(arg_p0, 0x0, (val_1 & ~arg_u1));
        return;
    } else {
        detail::writeField<u32>(arg_p0, 0x0, (val_1 | arg_u1));
        return;
    }
}
BOTW_EXPORT(0x02294a2c, &action_helper_02294a2c);

f32 action_helper_022ddc04(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xa8);
    if (static_cast<u32>(flag_1) == 0x0u) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x14);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        return fval_3;
    } else {
        u32 val_4 = detail::readField<u32>(arg_p0, 0xa0);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        return fval_5;
    }
}
BOTW_EXPORT(0x022ddc04, &action_helper_022ddc04);

void action_helper_0238b000(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x34, 0x0u);
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10096464u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0238b000, &action_helper_0238b000);

void action_helper_02b9a004(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    if (arg_u2 == 0x0u) {
        detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
        return;
    } else {
        detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
        return;
    }
}
BOTW_EXPORT(0x02b9a004, &action_helper_02b9a004);

void action_helper_02ba09a8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xfc);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if ((val_2 + 0x1u) < 0x5u) {
        mval_3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(val_2)));
    } else {
        mval_3 = 0xffffffffu;
    }
    detail::writeField<u8>(arg_p0, 0x11c, static_cast<u8>(mval_3));
}
BOTW_EXPORT(0x02ba09a8, &action_helper_02ba09a8);

void action_helper_02ba6b14(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xfc);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if ((val_2 + 0x1u) < 0x5u) {
        mval_3 = static_cast<u32>(static_cast<s32>(static_cast<s8>(val_2)));
    } else {
        mval_3 = 0xffffffffu;
    }
    detail::writeField<u8>(arg_p0, 0x11c, static_cast<u8>(mval_3));
}
BOTW_EXPORT(0x02ba6b14, &action_helper_02ba6b14);

void action_helper_02bd02a8(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    if (arg_u2 == 0x0u) {
        detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
        return;
    } else {
        detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
        return;
    }
}
BOTW_EXPORT(0x02bd02a8, &action_helper_02bd02a8);

void action_helper_02bde934(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x48);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x108);
    detail::writeField<f32>(
        arg_p1, 0x0,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_4 - fval_3)),
                                  static_cast<f64>(fval_5), static_cast<f64>(fval_3))));
}
BOTW_EXPORT(0x02bde934, &action_helper_02bde934);

void action_helper_02be0ef8(void* arg_p0, void* arg_p1) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x4);
    f32 fval_3 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_4 = detail::readField<f32>(arg_p1, 0x4);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x8);
    detail::writeField<f32>(arg_p0, 0x0, static_cast<f32>(fval_1 + fval_3));
    detail::writeField<f32>(arg_p0, 0x4, static_cast<f32>(fval_2 + fval_4));
    f32 fval_6 = detail::readField<f32>(arg_p1, 0x8);
    detail::writeField<f32>(arg_p0, 0x8, static_cast<f32>(fval_5 + fval_6));
}
BOTW_EXPORT(0x02be0ef8, &action_helper_02be0ef8);

void action_helper_02be0f60(u32 arg_u0, void* arg_p1, u32 arg_u2) {
    f32 fval_1 = detail::readGuest<f32>(arg_u0 + ((arg_u2 << 2u) & 0xfffffffcu));
    detail::writeField<f32>(arg_p1, 0x0, fval_1);
    f32 fval_2 =
        detail::readField<f32>(detail::globalPtr((arg_u0 + ((arg_u2 << 2u) & 0xfffffffcu))), 0x10);
    detail::writeField<f32>(arg_p1, 0x4, fval_2);
    f32 fval_3 =
        detail::readField<f32>(detail::globalPtr((arg_u0 + ((arg_u2 << 2u) & 0xfffffffcu))), 0x20);
    detail::writeField<f32>(arg_p1, 0x8, fval_3);
}
BOTW_EXPORT(0x02be0f60, &action_helper_02be0f60);

void action_helper_02be2f3c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x4c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x50);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x84);
    detail::writeField<f32>(
        arg_p0, 0x90,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_4 - fval_3)),
                                  static_cast<f64>(fval_5), static_cast<f64>(fval_3))));
}
BOTW_EXPORT(0x02be2f3c, &action_helper_02be2f3c);

void action_helper_02be31b0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x6c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x70);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x84);
    detail::writeField<f32>(
        arg_p0, 0xa0,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fval_4 - fval_3)),
                                  static_cast<f64>(fval_5), static_cast<f64>(fval_3))));
}
BOTW_EXPORT(0x02be31b0, &action_helper_02be31b0);

void action_helper_02cc7d80(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    if (arg_u2 == 0x0u) {
        detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
        return;
    } else {
        detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
        return;
    }
}
BOTW_EXPORT(0x02cc7d80, &action_helper_02cc7d80);

void action_helper_032b81ec() {
    botw::abi::call<void>(0x0420cd64u, 0x1054d050u, 0x5u, 0x34u, 0x32b8704u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x032b81ec, &action_helper_032b81ec);

f32 action_helper_0208dcb4(f32 arg_f0) {
    return static_cast<f32>(
        1.0f + static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(arg_f0 - 1.0f)),
                                         static_cast<f64>(static_cast<f32>(arg_f0 - 1.0f)),
                                         static_cast<f64>(-1.0f))));
}
BOTW_EXPORT(0x0208dcb4, &action_helper_0208dcb4);

void action_helper_020bef98(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p0, 0x90, -1.0f);
    detail::writeField<f32>(arg_p0, 0x88, fval_2);
    detail::writeField<f32>(arg_p0, 0x8c, fval_2);
}
BOTW_EXPORT(0x020bef98, &action_helper_020bef98);

void action_helper_020f0b94(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    f32 gfval_1 = detail::readGlobal<f32>(0x10549dd0u);
    detail::writeField<f32>(arg_p1, 0x0, gfval_1);
    f32 gfval_2 = detail::readGlobal<f32>(0x10549dd4u);
    detail::writeField<f32>(arg_p1, 0x4, gfval_2);
    f32 gfval_3 = detail::readGlobal<f32>(0x10549dd8u);
    detail::writeField<f32>(arg_p1, 0x8, gfval_3);
}
BOTW_EXPORT(0x020f0b94, &action_helper_020f0b94);

void action_helper_020f0bb4(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x020f0bb4, &action_helper_020f0bb4);

void action_helper_020fa920(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1001ff10u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fa920, &action_helper_020fa920);

void action_helper_020fa940(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1001ff20u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fa940, &action_helper_020fa940);

void action_helper_020fa960(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1001ff2cu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fa960, &action_helper_020fa960);

void action_helper_020fa980(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1001ff3cu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fa980, &action_helper_020fa980);

void action_helper_020fb31c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10020198u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fb31c, &action_helper_020fb31c);

void action_helper_020fb33c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100201a8u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fb33c, &action_helper_020fb33c);

void action_helper_020fb35c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100201b4u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fb35c, &action_helper_020fb35c);

void action_helper_020fb37c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100201c4u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fb37c, &action_helper_020fb37c);

void action_helper_0210bf40(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100230c4u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0210bf40, &action_helper_0210bf40);

f32 action_helper_0210d44c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xbe);
    if (static_cast<u32>(flag_1) == 0x0u) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x14);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        return fval_3;
    } else {
        f32 fval_4 = detail::readField<f32>(arg_p0, 0x90);
        return fval_4;
    }
}
BOTW_EXPORT(0x0210d44c, &action_helper_0210d44c);

void action_helper_0210d46c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100232f0u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0210d46c, &action_helper_0210d46c);

u32 action_helper_0213f084(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x54);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (val_2 != 0x1u) {
        return 0x800u;
    } else {
        return 0x2000u;
    }
}
BOTW_EXPORT(0x0213f084, &action_helper_0213f084);

void action_helper_0216693c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100338b8u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0216693c, &action_helper_0216693c);

void action_helper_02167430(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100338fcu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02167430, &action_helper_02167430);

void action_helper_02167604(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10033918u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02167604, &action_helper_02167604);

void action_helper_0217c2c8(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100370e4u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0217c2c8, &action_helper_0217c2c8);

void action_helper_02196054(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1003b908u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02196054, &action_helper_02196054);

void action_helper_021d74f0(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10047ad0u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x021d74f0, &action_helper_021d74f0);

void action_helper_021e5508(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x021e5508, &action_helper_021e5508);

void action_helper_021e75c8(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x021e75c8, &action_helper_021e75c8);

void action_helper_021e7980(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x021e7980, &action_helper_021e7980);

u32 action_helper_021f0a60(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02953498u, val_5, 0x47u, 0x0u, val_4, val_3);
}
BOTW_EXPORT(0x021f0a60, &action_helper_021f0a60);

void action_helper_021f14dc(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x021f14dc, &action_helper_021f14dc);

u32 action_helper_021f2584(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02953498u, val_5, 0x47u, 0x0u, val_4, val_3);
}
BOTW_EXPORT(0x021f2584, &action_helper_021f2584);

u32 action_helper_02201514(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(val_2) >= static_cast<s32>(0x0u)) {
        return val_2;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        return botw::abi::call<u32>(0x02b71800u, val_3);
    }
}
BOTW_EXPORT(0x02201514, &action_helper_02201514);

void action_helper_022305ac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p0, 0x8c, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<f32>(arg_p0, 0x90, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<f32>(arg_p0, 0x94, fval_4);
}
BOTW_EXPORT(0x022305ac, &action_helper_022305ac);

void action_helper_02247c4c(void* arg_p0, void* arg_p1) {
    detail::writeField<f32>(arg_p1, 0x0, 0.0f);
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p1, 0x8, 0.0f);
    detail::writeField<f32>(arg_p1, 0x4, fval_2);
}
BOTW_EXPORT(0x02247c4c, &action_helper_02247c4c);

void action_helper_0225e51c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10064c8cu, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0225e51c, &action_helper_0225e51c);

void action_helper_0226665c(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(arg_p1, 0x0, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(arg_p1, 0x4, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(arg_p1, 0x8, val_4);
}
BOTW_EXPORT(0x0226665c, &action_helper_0226665c);

void action_helper_02266f6c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100665a8u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02266f6c, &action_helper_02266f6c);

void action_helper_022692e8(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10066b28u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022692e8, &action_helper_022692e8);

void action_helper_02269c48(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10066fd0u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02269c48, &action_helper_02269c48);

void action_helper_0226b3ac(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1006763cu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0226b3ac, &action_helper_0226b3ac);

void action_helper_0226c334(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100679f4u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0226c334, &action_helper_0226c334);

void action_helper_0227bcc8(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1006b068u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0227bcc8, &action_helper_0227bcc8);

void action_helper_0227c220(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1006b1e8u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0227c220, &action_helper_0227c220);

void action_helper_02300490(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x4c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(arg_p1, 0x0, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(arg_p1, 0x4, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(arg_p1, 0x8, val_4);
}
BOTW_EXPORT(0x02300490, &action_helper_02300490);

void action_helper_02304c3c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007f0d8u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02304c3c, &action_helper_02304c3c);

void action_helper_02304efc(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007f268u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02304efc, &action_helper_02304efc);

void action_helper_02305634(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007f588u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02305634, &action_helper_02305634);

void action_helper_023058fc(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007f71cu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023058fc, &action_helper_023058fc);

void action_helper_02305c20(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007f8b0u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02305c20, &action_helper_02305c20);

void action_helper_02305ee8(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007fa40u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02305ee8, &action_helper_02305ee8);

void action_helper_02306194(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007fbc8u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02306194, &action_helper_02306194);

void action_helper_023061b4(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007fbd4u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023061b4, &action_helper_023061b4);

void action_helper_023061d4(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007fbdcu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023061d4, &action_helper_023061d4);

void action_helper_02306488(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1007fda0u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02306488, &action_helper_02306488);

void action_helper_0230829c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100803e8u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0230829c, &action_helper_0230829c);

void action_helper_023092b0(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100808ecu, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023092b0, &action_helper_023092b0);

void action_helper_023411a8(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x1fc);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x20c);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x21c);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x023411a8, &action_helper_023411a8);

void action_helper_023411c8(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x200);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x210);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x220);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x023411c8, &action_helper_023411c8);

f32 action_helper_02363f40(f32 arg_f0) {
    return static_cast<f32>(
        1.0f + static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(arg_f0 - 1.0f)),
                                         static_cast<f64>(static_cast<f32>(arg_f0 - 1.0f)),
                                         static_cast<f64>(-1.0f))));
}
BOTW_EXPORT(0x02363f40, &action_helper_02363f40);

void action_helper_02371f08(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x10092460u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02371f08, &action_helper_02371f08);

void action_helper_023b7e78(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x1009ef20u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023b7e78, &action_helper_023b7e78);

void action_helper_023c61a4(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x204);
    detail::writeField<f32>(arg_p1, 0x0, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x214);
    detail::writeField<f32>(arg_p1, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x224);
    detail::writeField<f32>(arg_p1, 0x8, fval_4);
}
BOTW_EXPORT(0x023c61a4, &action_helper_023c61a4);

void action_helper_023e7db0(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100a67a8u, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023e7db0, &action_helper_023e7db0);

void action_helper_023ebd44(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100a73fcu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023ebd44, &action_helper_023ebd44);

void action_helper_0241c698(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(arg_p1, 0x0, val_2);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x4);
    detail::writeField<u32>(arg_p1, 0x4, val_3);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<u32>(arg_p1, 0x8, val_4);
}
BOTW_EXPORT(0x0241c698, &action_helper_0241c698);

u32 action_helper_02420f50(u32 arg_u0, void* arg_p1, void* arg_p2) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
    detail::writeField<u32>(arg_p2, 0x0, val_1);
    u32 val_2 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u32>(arg_p2, 0x4, val_2);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x8);
    detail::writeField<u32>(arg_p2, 0x8, val_3);
    return 0x1u;
}
BOTW_EXPORT(0x02420f50, &action_helper_02420f50);

u32 action_helper_02422414(u32 arg_u0, void* arg_p1, void* arg_p2) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
    detail::writeField<u32>(arg_p2, 0x0, val_1);
    u32 val_2 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u32>(arg_p2, 0x4, val_2);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x8);
    detail::writeField<u32>(arg_p2, 0x8, val_3);
    return 0x1u;
}
BOTW_EXPORT(0x02422414, &action_helper_02422414);

u32 action_helper_02422d00(u32 arg_u0, void* arg_p1, void* arg_p2) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
    detail::writeField<u32>(arg_p2, 0x0, val_1);
    u32 val_2 = detail::readField<u32>(arg_p1, 0x4);
    detail::writeField<u32>(arg_p2, 0x4, val_2);
    u32 val_3 = detail::readField<u32>(arg_p1, 0x8);
    detail::writeField<u32>(arg_p2, 0x8, val_3);
    return 0x1u;
}
BOTW_EXPORT(0x02422d00, &action_helper_02422d00);

void action_helper_02424cdc(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100b147cu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02424cdc, &action_helper_02424cdc);

void action_helper_02425040(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100b15f8u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02425040, &action_helper_02425040);

void action_helper_02428258(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100b1e78u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02428258, &action_helper_02428258);

void action_helper_02429394(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100b20d0u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02429394, &action_helper_02429394);

void action_helper_0242a2ac(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100b24acu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0242a2ac, &action_helper_0242a2ac);

void action_helper_0242ffe8(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100b3c08u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0242ffe8, &action_helper_0242ffe8);

void action_helper_0243020c(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100b3c18u, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0243020c, &action_helper_0243020c);

void action_helper_02469e18(void* arg_p0) {
    botw::abi::call<void>(0x037946f0u, arg_p0, 0x100bd76cu, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02469e18, &action_helper_02469e18);

void action_helper_02b916c8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1f0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (val_2 >= 0x2u) {
        mval_3 = 0x0u;
    } else {
        mval_3 = (val_2 & 0xffu);
    }
    detail::writeField<u8>(arg_p0, 0x200, static_cast<u8>(mval_3));
}
BOTW_EXPORT(0x02b916c8, &action_helper_02b916c8);

u32 action_helper_02b93964(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1d8);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (val_2 >= 0x3u) {
        mval_3 = 0x0u;
    } else {
        mval_3 = 0x1u;
    }
    return (mval_3 & 0xffu);
}
BOTW_EXPORT(0x02b93964, &action_helper_02b93964);

void action_helper_02bafa64(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (val_2 >= 0x2u) {
        mval_3 = 0x1u;
    } else {
        mval_3 = (val_2 & 0xffu);
    }
    detail::writeField<u8>(arg_p0, 0x217, static_cast<u8>(mval_3));
}
BOTW_EXPORT(0x02bafa64, &action_helper_02bafa64);

void action_helper_02bcd39c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (val_2 < 0x3u) {
        mval_3 = (val_2 & 0xffu);
    } else {
        mval_3 = 0x1u;
    }
    detail::writeField<u8>(arg_p0, 0x94, static_cast<u8>(mval_3));
}
BOTW_EXPORT(0x02bcd39c, &action_helper_02bcd39c);

void action_helper_020ba900(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x134);
    detail::writeField<u32>(arg_p0, 0x134, (val_1 & 0xfffffffeu));
    detail::writeField<f32>(arg_p0, 0x24, 0.0f);
}
BOTW_EXPORT(0x020ba900, &action_helper_020ba900);

u32 action_helper_020dceec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x84);
    u32 mval_2 = 0u;
    if (val_1 >= 0x5u) {
        mval_2 = 0x0u;
    } else {
        mval_2 = 0x1u;
    }
    return (mval_2 & 0xffu);
}
BOTW_EXPORT(0x020dceec, &action_helper_020dceec);

u32 action_helper_0212962c(u32 arg_u0, u32 arg_u1, u32 arg_u2) {
    (void)arg_u0;
    return (0x104a0800u +
            static_cast<u32>(
                static_cast<s32>((static_cast<u32>(static_cast<s32>(arg_u1) * 5) + arg_u2)) * 12));
}
BOTW_EXPORT(0x0212962c, &action_helper_0212962c);

void action_helper_02148dbc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (static_cast<s32>(val_2) >= static_cast<s32>(0x1u)) {
        mval_3 = val_2;
    } else {
        mval_3 = 0x1u;
    }
    detail::writeField<u32>(arg_p0, 0x1c, mval_3);
}
BOTW_EXPORT(0x02148dbc, &action_helper_02148dbc);

f32 action_helper_0216c774(f32 arg_f0) {
    return static_cast<f32>(static_cast<f32>(arg_f0 * arg_f0) *
                            static_cast<f32>(3.0f - static_cast<f32>(arg_f0 + arg_f0)));
}
BOTW_EXPORT(0x0216c774, &action_helper_0216c774);

void action_helper_02176eb8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p0, 0x50, static_cast<f32>(fval_2 * 0.0174532924f));
}
BOTW_EXPORT(0x02176eb8, &action_helper_02176eb8);

void action_helper_02228d94(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x28);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_2), 0x0);
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02953484u, val_5, 0x0u, val_3, val_4);
}
BOTW_EXPORT(0x02228d94, &action_helper_02228d94);

void action_helper_0226ee18(u32 arg_u0) {
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x0);
    botw::abi::call<void>(0x0383e968u, val_1, 0x100684f8u, 0x2u, (arg_u0 + 0x48u));
}
BOTW_EXPORT(0x0226ee18, &action_helper_0226ee18);

void action_helper_0238ed84(u32 arg_u0) {
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x0);
    botw::abi::call<void>(0x0383e968u, val_1, 0x10096990u, 0x2u, (arg_u0 + 0xf8u));
}
BOTW_EXPORT(0x0238ed84, &action_helper_0238ed84);

void action_helper_0243f850(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0243f850, &action_helper_0243f850);

bool action_helper_02b8f490(void* arg_p0, void* heap) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
    return detail::vcallAt<bool>(arg_p0, 0xc, 0x104, heap);
}
BOTW_EXPORT(0x02b8f490, &action_helper_02b8f490);

void action_helper_02b908f8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1a0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1a4);
    botw::abi::call<void>(0x02e58adcu, detail::addOffset(arg_p0, 0x1f8),
                          detail::addOffset(arg_p0, 0x1fc),
                          detail::readField<f32>(detail::globalPtr(val_1), 0x0),
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
}
BOTW_EXPORT(0x02b908f8, &action_helper_02b908f8);

void action_helper_02b96a1c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x17c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(
        arg_p0, 0x8c,
        static_cast<f32>(((static_cast<f64>(fval_2)) >= 0.0 ? (static_cast<f64>(fval_2))
                                                            : (static_cast<f64>(0.0f)))));
}
BOTW_EXPORT(0x02b96a1c, &action_helper_02b96a1c);

void action_helper_02bc4960(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1a8);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (val_2 < 0x4u) {
        mval_3 = val_2;
    } else {
        mval_3 = 0x3u;
    }
    detail::writeField<u32>(arg_p0, 0x180, mval_3);
}
BOTW_EXPORT(0x02bc4960, &action_helper_02bc4960);

void action_helper_02bc497c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1ac);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (val_2 < 0x2u) {
        mval_3 = val_2;
    } else {
        mval_3 = 0x1u;
    }
    detail::writeField<u32>(arg_p0, 0x184, mval_3);
}
BOTW_EXPORT(0x02bc497c, &action_helper_02bc497c);

void action_helper_02bc4998(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1b0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    u32 mval_3 = 0u;
    if (val_2 < 0x3u) {
        mval_3 = val_2;
    } else {
        mval_3 = 0x1u;
    }
    detail::writeField<u32>(arg_p0, 0x188, mval_3);
}
BOTW_EXPORT(0x02bc4998, &action_helper_02bc4998);

void action_helper_02bd1060(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x114);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x118);
    botw::abi::call<void>(0x02e58adcu, detail::addOffset(arg_p0, 0x34),
                          detail::addOffset(arg_p0, 0x38),
                          detail::readField<f32>(detail::globalPtr(val_1), 0x0),
                          detail::readField<f32>(detail::globalPtr(val_2), 0x0));
}
BOTW_EXPORT(0x02bd1060, &action_helper_02bd1060);

u32 action_helper_02bde4d0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x3a4);
    if (val_1 != 0x1u) {
        return detail::guestAddrOf(detail::addOffset(arg_p0, 0x1a8));
    } else {
        return detail::guestAddrOf(detail::addOffset(arg_p0, 0x1d8));
    }
}
BOTW_EXPORT(0x02bde4d0, &action_helper_02bde4d0);

f32 action_helper_02bde958(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x3a4);
    if (val_1 != 0x1u) {
        f32 fval_2 = detail::readField<f32>(arg_p0, 0x21c);
        return fval_2;
    } else {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x220);
        return fval_3;
    }
}
BOTW_EXPORT(0x02bde958, &action_helper_02bde958);

void action_helper_02beb54c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x160);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(
        arg_p0, 0xf8,
        static_cast<f32>(((static_cast<f64>(fval_2)) >= 0.0 ? (static_cast<f64>(fval_2))
                                                            : (static_cast<f64>(0.0f)))));
}
BOTW_EXPORT(0x02beb54c, &action_helper_02beb54c);

void action_helper_0338f79c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    detail::writeField<u32>(arg_p0, 0x10, (val_1 + 0x1u));
    detail::writeField<u32>(arg_p0, 0x1c, (val_2 + 0x1u));
}
BOTW_EXPORT(0x0338f79c, &action_helper_0338f79c);

void action_helper_02091a50(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    detail::writeField<u32>(arg_p0, 0x10, 0xffffffffu);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
}
BOTW_EXPORT(0x02091a50, &action_helper_02091a50);

f32 action_helper_02093efc(void* arg_p0, f32 arg_f0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x118);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return static_cast<f32>(
        ((static_cast<f64>(static_cast<f32>(static_cast<f32>(fval_2 + fval_2) - arg_f0))) >= 0.0
             ? (static_cast<f64>(arg_f0))
             : (static_cast<f64>(static_cast<f32>(fval_2 + fval_2)))));
}
BOTW_EXPORT(0x02093efc, &action_helper_02093efc);

u32 action_helper_020ccdfc(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02953354u, val_1, 0x2fu, arg_u1, 0x0u, 0x0u);
}
BOTW_EXPORT(0x020ccdfc, &action_helper_020ccdfc);

u32 action_helper_020cce90(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x029534d8u, val_1, 0x2fu, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x020cce90, &action_helper_020cce90);

u32 action_helper_020cea10(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02953354u, val_1, 0x2fu, arg_u1, 0x0u, 0x0u);
}
BOTW_EXPORT(0x020cea10, &action_helper_020cea10);

u32 action_helper_020cec70(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x029534d8u, val_1, 0x2fu, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x020cec70, &action_helper_020cec70);

void action_helper_020ddec4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x2c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (static_cast<u32>(flag_1) == 0x0u) {
        botw::abi::call<void>(0x0339a0c4u, val_2);
        return;
    } else {
        botw::abi::call<void>(0x0339a080u, val_2);
        return;
    }
}
BOTW_EXPORT(0x020ddec4, &action_helper_020ddec4);

f32 action_helper_020e8cf8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return static_cast<f32>(fval_2 * 0.5f);
}
BOTW_EXPORT(0x020e8cf8, &action_helper_020e8cf8);

f32 action_helper_0218f808(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return static_cast<f32>(fval_2 * 30.0f);
}
BOTW_EXPORT(0x0218f808, &action_helper_0218f808);

void action_helper_02226b34(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x029534d8u, val_1, 0x29u, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02226b34, &action_helper_02226b34);

u32 action_helper_02249c18(void* arg_p0, u32 arg_u1) {
    if (arg_u1 != 0x0u) {
        u32 val_1 = detail::readField<u32>(arg_p0, 0x5c);
        return val_1;
    } else {
        return botw::abi::call<u32>(0x0224af2cu, arg_p0, 0x0u);
    }
}
BOTW_EXPORT(0x02249c18, &action_helper_02249c18);

u32 action_helper_0229b328(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02953498u, val_1, 0x47u, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x0229b328, &action_helper_0229b328);

f32 action_helper_022e0f68(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    return static_cast<f32>(fval_3 - fval_4);
}
BOTW_EXPORT(0x022e0f68, &action_helper_022e0f68);

f32 action_helper_022e1284(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    return static_cast<f32>(fval_3 + fval_4);
}
BOTW_EXPORT(0x022e1284, &action_helper_022e1284);

void action_helper_0238b24c(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x28);
    botw::abi::call<void>(0x03c6fdb4u, (val_2 + 0x34u), val_3, arg_u1);
}
BOTW_EXPORT(0x0238b24c, &action_helper_0238b24c);

u32 action_helper_023afc4c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02953498u, val_1, 0x47u, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023afc4c, &action_helper_023afc4c);

void action_helper_0243fd80(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p0, 0x50, fval_2);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p0, 0x54, fval_3);
}
BOTW_EXPORT(0x0243fd80, &action_helper_0243fd80);

u32 action_helper_02b96c2c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return ((((val_2 ^ 0x1u)) == 0u ? 32u : static_cast<u32>(__builtin_clz((val_2 ^ 0x1u)))) >> 5u);
}
BOTW_EXPORT(0x02b96c2c, &action_helper_02b96c2c);

u32 action_helper_02b9781c(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    return (
        (((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))))) >>
        5u);
}
BOTW_EXPORT(0x02b9781c, &action_helper_02b9781c);

f32 action_helper_02bbcb28(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return static_cast<f32>(fval_2 * 0.0174532924f);
}
BOTW_EXPORT(0x02bbcb28, &action_helper_02bbcb28);

u32 action_helper_02bbe1a0(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    return (
        (((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))))) >>
        5u);
}
BOTW_EXPORT(0x02bbe1a0, &action_helper_02bbe1a0);

u32 action_helper_02bd05e8(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    return (
        (((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))))) >>
        5u);
}
BOTW_EXPORT(0x02bd05e8, &action_helper_02bd05e8);

u32 action_helper_02bd93ec(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    u32 mval_1 = 0u;
    if (arg_u1 >= 0x3u) {
        mval_1 = 0x0u;
    } else {
        mval_1 = 0x1u;
    }
    return (mval_1 & 0xffu);
}
BOTW_EXPORT(0x02bd93ec, &action_helper_02bd93ec);

f32 action_helper_02be0c38(f32 arg_f0) {
    return static_cast<f32>(
        ((static_cast<f64>(arg_f0)) >= 0.0 ? (static_cast<f64>(1.0f)) : (static_cast<f64>(-1.0f))));
}
BOTW_EXPORT(0x02be0c38, &action_helper_02be0c38);

u32 action_helper_02be6e4c(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    return (
        (((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))))) >>
        5u);
}
BOTW_EXPORT(0x02be6e4c, &action_helper_02be6e4c);

u32 action_helper_02bebc0c(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    return (
        (((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))))) >>
        5u);
}
BOTW_EXPORT(0x02bebc0c, &action_helper_02bebc0c);

u32 action_helper_02bf3d24(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    return (
        (((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))) == 0u
             ? 32u
             : static_cast<u32>(__builtin_clz((static_cast<u32>(flag_1) & (arg_u1 & 0xffu))))) >>
        5u);
}
BOTW_EXPORT(0x02bf3d24, &action_helper_02bf3d24);

void action_helper_02bf9c74(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0xb8);
    detail::writeField<f32>(arg_p0, 0xbc, static_cast<f32>(1.0f - fval_1));
}
BOTW_EXPORT(0x02bf9c74, &action_helper_02bf9c74);

f32 action_helper_02cc7c70(f32 arg_f0) {
    return static_cast<f32>(
        ((static_cast<f64>(arg_f0)) >= 0.0 ? (static_cast<f64>(1.0f)) : (static_cast<f64>(-1.0f))));
}
BOTW_EXPORT(0x02cc7c70, &action_helper_02cc7c70);

void action_helper_020685f4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<f32>(arg_p0, 0x2ac, (-(fval_2)));
}
BOTW_EXPORT(0x020685f4, &action_helper_020685f4);

void action_helper_020cce14(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x03c6fe08u, (val_1 + 0x1f8u), detail::addOffset(arg_p0, 0x24), arg_u1);
}
BOTW_EXPORT(0x020cce14, &action_helper_020cce14);

void action_helper_020cdcd8(u32 arg_u0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x20);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b744a0u, arg_u1, fval_2);
}
BOTW_EXPORT(0x020cdcd8, &action_helper_020cdcd8);

void action_helper_020fceb8(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x020fceb8, &action_helper_020fceb8);

void action_helper_021057ac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::vcallAt<void>(detail::globalPtr(val_1), 0xe8, 0x35c);
}
BOTW_EXPORT(0x021057ac, &action_helper_021057ac);

void action_helper_0210bc14(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0210bc14, &action_helper_0210bc14);

void action_helper_0210dc04(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0210dc04, &action_helper_0210dc04);

void action_helper_02110290(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02110290, &action_helper_02110290);

u32 action_helper_02112d28(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x398);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x90);
    return ((val_3 >> 14u) & 0x1u);
}
BOTW_EXPORT(0x02112d28, &action_helper_02112d28);

void action_helper_02119050(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02119050, &action_helper_02119050);

void action_helper_0211bb88(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    detail::vcallAt<void>(arg_p1, 0x1c, 0x3c);
}
BOTW_EXPORT(0x0211bb88, &action_helper_0211bb88);

void action_helper_0213148c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0213148c, &action_helper_0213148c);

void action_helper_02161f68(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02161f68, &action_helper_02161f68);

void action_helper_02171e94(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02171e94, &action_helper_02171e94);

void action_helper_0217499c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0217499c, &action_helper_0217499c);

void action_helper_02175b28(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02175b28, &action_helper_02175b28);

void action_helper_0217a604(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0217a604, &action_helper_0217a604);

void action_helper_021d7fc8(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x021d7fc8, &action_helper_021d7fc8);

void action_helper_021db5c0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x021db5c0, &action_helper_021db5c0);

void action_helper_021eb370(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x021eb370, &action_helper_021eb370);

void action_helper_021fbddc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02953430u, val_1, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x021fbddc, &action_helper_021fbddc);

void action_helper_021fbdf0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02953518u, val_1, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x021fbdf0, &action_helper_021fbdf0);

void action_helper_021fc170(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02953518u, val_1, 0x0u, 0x0u, 0x0u);
}
BOTW_EXPORT(0x021fc170, &action_helper_021fc170);

void action_helper_02259618(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02259618, &action_helper_02259618);

void action_helper_0225e2e8(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0225e2e8, &action_helper_0225e2e8);

void action_helper_0229a3a0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0229a3a0, &action_helper_0229a3a0);

void action_helper_0229af90(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0229af90, &action_helper_0229af90);

void action_helper_022a03f4(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x022a03f4, &action_helper_022a03f4);

bool action_helper_022a1ef0(void* arg_p0, void* heap) {
    return detail::vcallWithThis<bool>(arg_p0, 0x2c, 0x3c, detail::addOffset(arg_p0, 0x24), heap);
}
BOTW_EXPORT(0x022a1ef0, &action_helper_022a1ef0);

void action_helper_022a210c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x022a210c, &action_helper_022a210c);

void action_helper_022c1768(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x022c1768, &action_helper_022c1768);

void action_helper_022c54d8(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x022c54d8, &action_helper_022c54d8);

void action_helper_022c5948(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x022c5948, &action_helper_022c5948);

void action_helper_022ce53c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x022ce53c, &action_helper_022ce53c);

u32 action_helper_022ce570(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x8c);
    return ((((val_1 ^ 0x1u)) == 0u ? 32u : static_cast<u32>(__builtin_clz((val_1 ^ 0x1u)))) >> 5u);
}
BOTW_EXPORT(0x022ce570, &action_helper_022ce570);

f32 action_helper_022e4734(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x60);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return static_cast<f32>(fval_2 + fval_3);
}
BOTW_EXPORT(0x022e4734, &action_helper_022e4734);

void action_helper_022e542c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x022e542c, &action_helper_022e542c);

f32 action_helper_022e56a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x60);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return static_cast<f32>(fval_2 + fval_3);
}
BOTW_EXPORT(0x022e56a0, &action_helper_022e56a0);

void action_helper_02307ab0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02307ab0, &action_helper_02307ab0);

void action_helper_0234571c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0234571c, &action_helper_0234571c);

void action_helper_0235b1c8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x78);
    u32 gval_2 = detail::readGlobal<u32>(0x1046d3acu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x031ca378u, gval_2, val_3);
}
BOTW_EXPORT(0x0235b1c8, &action_helper_0235b1c8);

f32 action_helper_02398b58(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x94);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return static_cast<f32>(fval_3 * fval_2);
}
BOTW_EXPORT(0x02398b58, &action_helper_02398b58);

void action_helper_023e913c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x023e913c, &action_helper_023e913c);

void action_helper_023eb6cc(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x023eb6cc, &action_helper_023eb6cc);

void action_helper_023feb74(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x023feb74, &action_helper_023feb74);

void action_helper_024067cc(void* arg_p0, u32 arg_u1, u32 arg_u2) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02959f64u, arg_u2, val_1, arg_u1);
}
BOTW_EXPORT(0x024067cc, &action_helper_024067cc);

void action_helper_024143d8(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x024143d8, &action_helper_024143d8);

void action_helper_0241f3b0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0241f3b0, &action_helper_0241f3b0);

bool action_helper_02424bac(void* arg_p0, void* heap) {
    return detail::vcallWithThis<bool>(arg_p0, 0x20, 0x3c, detail::addOffset(arg_p0, 0x18), heap);
}
BOTW_EXPORT(0x02424bac, &action_helper_02424bac);

void action_helper_02429694(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02429694, &action_helper_02429694);

void action_helper_02446adc(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02446adc, &action_helper_02446adc);

void action_helper_02b905d4(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02b905d4, &action_helper_02b905d4);

f32 action_helper_02b971f4(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x8c);
    return static_cast<f32>(fval_1 * 1.5f);
}
BOTW_EXPORT(0x02b971f4, &action_helper_02b971f4);

void action_helper_02ba0988(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf8);
    u32 gval_2 = detail::readGlobal<u32>(0x1046d3acu);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x031ca378u, gval_2, val_3);
}
BOTW_EXPORT(0x02ba0988, &action_helper_02ba0988);

void action_helper_02ba8e5c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02ba8e5c, &action_helper_02ba8e5c);

void action_helper_02bc238c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02bc238c, &action_helper_02bc238c);

f32 action_helper_02bc4e80(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x19c);
    return static_cast<f32>(1.0f - fval_1);
}
BOTW_EXPORT(0x02bc4e80, &action_helper_02bc4e80);

void action_helper_02be6710(void* arg_p0) {
    detail::writeField<f32>(arg_p0, 0x84, 0.0f);
    detail::writeField<f32>(arg_p0, 0x88, 0.0f);
}
BOTW_EXPORT(0x02be6710, &action_helper_02be6710);

void action_helper_02bf343c(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x1dc);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x1d8);
    detail::writeField<f32>(arg_p0, 0xcc, static_cast<f32>(fval_1 - fval_2));
}
BOTW_EXPORT(0x02bf343c, &action_helper_02bf343c);

void action_helper_02c647c8(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x02c647c8, &action_helper_02c647c8);

void action_helper_03119bdc(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x03119bdc, &action_helper_03119bdc);

void action_helper_03261e8c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x03261e8c, &action_helper_03261e8c);

void action_helper_0327efc4(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0327efc4, &action_helper_0327efc4);

void action_helper_0328030c(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x6c); }
BOTW_EXPORT(0x0328030c, &action_helper_0328030c);

void action_helper_03324d28(u32 arg_u0, void* arg_p1, void* arg_p2) {
    (void)arg_u0;
    detail::writeField<u32>(arg_p1, 0x0, 0xffffffffu);
    detail::writeField<u32>(arg_p2, 0x0, 0x0u);
}
BOTW_EXPORT(0x03324d28, &action_helper_03324d28);

void action_helper_020ccf1c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_2, fval_3);
}
BOTW_EXPORT(0x020ccf1c, &action_helper_020ccf1c);

void action_helper_020cecfc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_2, fval_3);
}
BOTW_EXPORT(0x020cecfc, &action_helper_020cecfc);

void action_helper_020dca3c(u32 arg_u0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x34);
    botw::abi::call<void>(0x030e0790u, arg_u1, val_1);
}
BOTW_EXPORT(0x020dca3c, &action_helper_020dca3c);

void action_helper_020dcf08(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x88);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(arg_p0, 0x84, val_2);
}
BOTW_EXPORT(0x020dcf08, &action_helper_020dcf08);

void action_helper_020dd0bc(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::abi::call<void>(0x030e0790u, arg_u1, 0x19f6c13au);
}
BOTW_EXPORT(0x020dd0bc, &action_helper_020dd0bc);

void action_helper_020fbfc4(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x124); }
BOTW_EXPORT(0x020fbfc4, &action_helper_020fbfc4);

void action_helper_020fbfe0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x12c); }
BOTW_EXPORT(0x020fbfe0, &action_helper_020fbfe0);

void action_helper_020fc508(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b741a4u, val_2, fval_3);
}
BOTW_EXPORT(0x020fc508, &action_helper_020fc508);

void action_helper_02133d24(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x03c6fe5cu, arg_u1, (arg_u0 + 0x74u));
}
BOTW_EXPORT(0x02133d24, &action_helper_02133d24);

void action_helper_02133ff8(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x03c6fe5cu, arg_u1, (arg_u0 + 0x74u));
}
BOTW_EXPORT(0x02133ff8, &action_helper_02133ff8);

void action_helper_02148dac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(arg_p0, 0x18, val_2);
}
BOTW_EXPORT(0x02148dac, &action_helper_02148dac);

void action_helper_0214fe6c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_2, fval_3);
}
BOTW_EXPORT(0x0214fe6c, &action_helper_0214fe6c);

void action_helper_02174558(void* arg_p0) { detail::writeField<f32>(arg_p0, 0x4c, 0.0f); }
BOTW_EXPORT(0x02174558, &action_helper_02174558);

void action_helper_02182218(u32 arg_u0) {
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u0), 0x0);
    botw::abi::call<void>(0x0339e0c0u, val_1, (arg_u0 + 0x3cu));
}
BOTW_EXPORT(0x02182218, &action_helper_02182218);

void action_helper_02186234(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    botw::abi::call<void>(0x02b38a6cu, detail::addOffset(arg_p0, 0x94), val_1, 0x1u);
}
BOTW_EXPORT(0x02186234, &action_helper_02186234);

void action_helper_0227ab94(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x03c6fe5cu, arg_u1, (arg_u0 + 0x74u));
}
BOTW_EXPORT(0x0227ab94, &action_helper_0227ab94);

void action_helper_02286e38(u32 arg_u0) {
    botw::abi::call<void>(0x0379241cu, (arg_u0 + 0x210u), 1.0f);
}
BOTW_EXPORT(0x02286e38, &action_helper_02286e38);

u32 action_helper_02299364(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return botw::abi::call<u32>(0x0294feb8u, val_2, val_3);
}
BOTW_EXPORT(0x02299364, &action_helper_02299364);

void action_helper_022a070c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b741a4u, val_1, 0.100000001f);
}
BOTW_EXPORT(0x022a070c, &action_helper_022a070c);

void action_helper_022a0adc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b741a4u, val_2, fval_3);
}
BOTW_EXPORT(0x022a0adc, &action_helper_022a0adc);

void action_helper_022c09fc(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x154); }
BOTW_EXPORT(0x022c09fc, &action_helper_022c09fc);

void action_helper_022c4ed0(u32 arg_u0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    (void)arg_u0;
    botw::abi::call<void>(0x02959f64u, arg_u1, arg_u2, arg_u3);
}
BOTW_EXPORT(0x022c4ed0, &action_helper_022c4ed0);

void action_helper_0236b568(u32 arg_u0) {
    botw::abi::call<void>(0x0379241cu, (arg_u0 + 0x60u), -1.0f);
}
BOTW_EXPORT(0x0236b568, &action_helper_0236b568);

void action_helper_0238d800(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x30, static_cast<u8>(0x1u));
    botw::abi::call<void>(0x03670228u, detail::addOffset(arg_p0, 0x14));
}
BOTW_EXPORT(0x0238d800, &action_helper_0238d800);

void action_helper_023b6f08(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b741a4u, val_2, fval_3);
}
BOTW_EXPORT(0x023b6f08, &action_helper_023b6f08);

void action_helper_023b6f18(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_2, fval_3);
}
BOTW_EXPORT(0x023b6f18, &action_helper_023b6f18);

void action_helper_023b7ef8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x34);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b741a4u, val_2, fval_3);
}
BOTW_EXPORT(0x023b7ef8, &action_helper_023b7ef8);

void action_helper_023b7f08(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_2, fval_3);
}
BOTW_EXPORT(0x023b7f08, &action_helper_023b7f08);

void action_helper_023ec574(u32 arg_u0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    (void)arg_u0;
    botw::abi::call<void>(0x0295a0bcu, arg_u1, arg_u2, arg_u3);
}
BOTW_EXPORT(0x023ec574, &action_helper_023ec574);

void action_helper_023fe95c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_1) | 0x4u)));
}
BOTW_EXPORT(0x023fe95c, &action_helper_023fe95c);

void action_helper_02411f10(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b746c0u, val_1, 0.99000001f);
}
BOTW_EXPORT(0x02411f10, &action_helper_02411f10);

void action_helper_024619ec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x02b746c0u, val_2, fval_3);
}
BOTW_EXPORT(0x024619ec, &action_helper_024619ec);

void action_helper_028eb5dc(void* arg_p0) {
    botw::abi::call<void>(0x037b8284u, arg_p0, 0x1015c96cu, 0x0u);
}
BOTW_EXPORT(0x028eb5dc, &action_helper_028eb5dc);

void action_helper_028eb5ec(void* arg_p0) {
    botw::abi::call<void>(0x037b8284u, arg_p0, 0x1015c984u, 0x0u);
}
BOTW_EXPORT(0x028eb5ec, &action_helper_028eb5ec);

void action_helper_02b8fdd0(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
}
BOTW_EXPORT(0x02b8fdd0, &action_helper_02b8fdd0);

void action_helper_02b900e4(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02b900e4, &action_helper_02b900e4);

void action_helper_02b96850(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02b96850, &action_helper_02b96850);

void action_helper_02b99eb8(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
}
BOTW_EXPORT(0x02b99eb8, &action_helper_02b99eb8);

void action_helper_02b9e424(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02b9e424, &action_helper_02b9e424);

void action_helper_02ba8c60(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x154); }
BOTW_EXPORT(0x02ba8c60, &action_helper_02ba8c60);

void action_helper_02ba8cc0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x164); }
BOTW_EXPORT(0x02ba8cc0, &action_helper_02ba8cc0);

void action_helper_02ba8cd0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x16c); }
BOTW_EXPORT(0x02ba8cd0, &action_helper_02ba8cd0);

void action_helper_02ba8ce0(void* arg_p0) { detail::vcallAt<void>(arg_p0, 0xc, 0x174); }
BOTW_EXPORT(0x02ba8ce0, &action_helper_02ba8ce0);

void action_helper_02bbdeb0(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02bbdeb0, &action_helper_02bbdeb0);

void action_helper_02bd0298(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
}
BOTW_EXPORT(0x02bd0298, &action_helper_02bd0298);

void action_helper_02bd04bc(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02bd04bc, &action_helper_02bd04bc);

void action_helper_02bd8a20(void* arg_p0) { detail::writeField<f32>(arg_p0, 0x33c, 0.0f); }
BOTW_EXPORT(0x02bd8a20, &action_helper_02bd8a20);

void action_helper_02be5f70(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02be5f70, &action_helper_02be5f70);

void action_helper_02bebbfc(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
}
BOTW_EXPORT(0x02bebbfc, &action_helper_02bebbfc);

void action_helper_02bebc24(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02bebc24, &action_helper_02bebc24);

f32 action_helper_02becb0c(f32 arg_f0) {
    return static_cast<f32>(((static_cast<f64>(arg_f0)) >= 0.0 ? (static_cast<f64>(arg_f0))
                                                               : (static_cast<f64>(0.0f))));
}
BOTW_EXPORT(0x02becb0c, &action_helper_02becb0c);

void action_helper_02bf3088(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02bf3088, &action_helper_02bf3088);

void action_helper_02bf3914(void* arg_p0) { detail::writeField<f32>(arg_p0, 0x84, 0.0f); }
BOTW_EXPORT(0x02bf3914, &action_helper_02bf3914);

void action_helper_02bf8458(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02bf8458, &action_helper_02bf8458);

f32 action_helper_02cc7ca8(f32 arg_f0) { return static_cast<f32>(arg_f0 * 57.2957764f); }
BOTW_EXPORT(0x02cc7ca8, &action_helper_02cc7ca8);

void action_helper_02cc7d60(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) | arg_u1)));
}
BOTW_EXPORT(0x02cc7d60, &action_helper_02cc7d60);

void action_helper_02cc7d70(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>((static_cast<u32>(flag_1) & ~arg_u1)));
}
BOTW_EXPORT(0x02cc7d70, &action_helper_02cc7d70);

void action_helper_0311c588(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x0, 0x0u);
    detail::writeField<u8>(arg_p0, 0x4, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x0311c588, &action_helper_0311c588);

void action_helper_0326c2f8(void* arg_p0) {
    detail::writeField<u32>(arg_p0, 0x0, 0x0u);
    detail::writeField<u8>(arg_p0, 0x4, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x0326c2f8, &action_helper_0326c2f8);

u32 action_helper_0207a9a4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x48);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0207a9a4, &action_helper_0207a9a4);

u32 action_helper_0207a9b0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x4c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0207a9b0, &action_helper_0207a9b0);

u32 action_helper_0208256c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0208256c, &action_helper_0208256c);

u32 action_helper_02086230() { return 0x10549fecu; }
BOTW_EXPORT(0x02086230, &action_helper_02086230);

u32 action_helper_0208623c() { return 0x10549fecu; }
BOTW_EXPORT(0x0208623c, &action_helper_0208623c);

f32 action_helper_0208799c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0208799c, &action_helper_0208799c);

u32 action_helper_0208abc4(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x18);
    return (val_1 & 0x1u);
}
BOTW_EXPORT(0x0208abc4, &action_helper_0208abc4);

u32 action_helper_0208be78(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0208be78, &action_helper_0208be78);

f32 action_helper_02090738() { return 2.0f; }
BOTW_EXPORT(0x02090738, &action_helper_02090738);

f32 action_helper_02090b18() { return 2.0f; }
BOTW_EXPORT(0x02090b18, &action_helper_02090b18);

void action_helper_020913ec(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x24, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x020913ec, &action_helper_020913ec);

u32 action_helper_02093054(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02093054, &action_helper_02093054);

u32 action_helper_02093060(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02093060, &action_helper_02093060);

f32 action_helper_020bbe6c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020bbe6c, &action_helper_020bbe6c);

f32 action_helper_020c4074(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x68);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020c4074, &action_helper_020c4074);

void action_helper_020ce614(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x020ce614, &action_helper_020ce614);

f32 action_helper_020d6a38(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x40);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020d6a38, &action_helper_020d6a38);

f32 action_helper_020d6a44(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020d6a44, &action_helper_020d6a44);

void action_helper_020ddeb0(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x2c, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x020ddeb0, &action_helper_020ddeb0);

f32 action_helper_020e25d8() { return 0.5f; }
BOTW_EXPORT(0x020e25d8, &action_helper_020e25d8);

f32 action_helper_020e25f0() { return 0.0f; }
BOTW_EXPORT(0x020e25f0, &action_helper_020e25f0);

f32 action_helper_020e8308() { return 0.5f; }
BOTW_EXPORT(0x020e8308, &action_helper_020e8308);

f32 action_helper_020e833c() { return 0.0f; }
BOTW_EXPORT(0x020e833c, &action_helper_020e833c);

f32 action_helper_020e8cec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020e8cec, &action_helper_020e8cec);

void action_helper_020e8f44(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    detail::writeField<u8>(arg_p1, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x020e8f44, &action_helper_020e8f44);

f32 action_helper_020e914c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020e914c, &action_helper_020e914c);

f32 action_helper_020e9158() { return 1.0f; }
BOTW_EXPORT(0x020e9158, &action_helper_020e9158);

f32 action_helper_020ea334() { return 0.5f; }
BOTW_EXPORT(0x020ea334, &action_helper_020ea334);

f32 action_helper_020ea368() { return 0.0f; }
BOTW_EXPORT(0x020ea368, &action_helper_020ea368);

void action_helper_020eb694(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x03c6fe5cu, (val_1 + 0x1f8u), arg_u1);
}
BOTW_EXPORT(0x020eb694, &action_helper_020eb694);

void action_helper_020f2e3c(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x020f2e3c, &action_helper_020f2e3c);

f32 action_helper_020f6d04(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020f6d04, &action_helper_020f6d04);

f32 action_helper_020faa7c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020faa7c, &action_helper_020faa7c);

f32 action_helper_020fb4e4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020fb4e4, &action_helper_020fb4e4);

u32 action_helper_020fbfd4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
}
BOTW_EXPORT(0x020fbfd4, &action_helper_020fbfd4);

f32 action_helper_020fc9ac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020fc9ac, &action_helper_020fc9ac);

u32 action_helper_020fce4c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x020fce4c, &action_helper_020fce4c);

u32 action_helper_020fce58(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x020fce58, &action_helper_020fce58);

f32 action_helper_020fcee8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x020fcee8, &action_helper_020fcee8);

u32 action_helper_021051ec() {
    u32 gval_1 = detail::readGlobal<u32>(0x1046d3acu);
    return botw::abi::call<u32>(0x031ca674u, gval_1);
}
BOTW_EXPORT(0x021051ec, &action_helper_021051ec);

f32 action_helper_02107e90(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02107e90, &action_helper_02107e90);

f32 action_helper_02108eb0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x78);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02108eb0, &action_helper_02108eb0);

f32 action_helper_021091ec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x021091ec, &action_helper_021091ec);

f32 action_helper_02109520(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02109520, &action_helper_02109520);

f32 action_helper_02109898(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02109898, &action_helper_02109898);

f32 action_helper_02109b88(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02109b88, &action_helper_02109b88);

u32 action_helper_0210bb9c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0210bb9c, &action_helper_0210bb9c);

u32 action_helper_0210bba8(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0210bba8, &action_helper_0210bba8);

u32 action_helper_0210bbb4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0210bbb4, &action_helper_0210bbb4);

f32 action_helper_0210d854(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0210d854, &action_helper_0210d854);

u32 action_helper_0210db8c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0210db8c, &action_helper_0210db8c);

u32 action_helper_0210db98(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0210db98, &action_helper_0210db98);

u32 action_helper_0210dba4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0210dba4, &action_helper_0210dba4);

f32 action_helper_0210dc2c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0210dc2c, &action_helper_0210dc2c);

f32 action_helper_0210e3f0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0210e3f0, &action_helper_0210e3f0);

f32 action_helper_0210e6e0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0210e6e0, &action_helper_0210e6e0);

u32 action_helper_02110218(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02110218, &action_helper_02110218);

u32 action_helper_02110224(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02110224, &action_helper_02110224);

u32 action_helper_02110230(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02110230, &action_helper_02110230);

f32 action_helper_02110670() { return 2.0f; }
BOTW_EXPORT(0x02110670, &action_helper_02110670);

u32 action_helper_021118a8(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x18);
    return (val_1 & 0x1u);
}
BOTW_EXPORT(0x021118a8, &action_helper_021118a8);

f32 action_helper_0211237c() { return 0.300000012f; }
BOTW_EXPORT(0x0211237c, &action_helper_0211237c);

u32 action_helper_02118fd0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02118fd0, &action_helper_02118fd0);

u32 action_helper_02118fdc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02118fdc, &action_helper_02118fdc);

u32 action_helper_02118fe8(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02118fe8, &action_helper_02118fe8);

u32 action_helper_0211c408(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0211c408, &action_helper_0211c408);

void action_helper_0211cac8(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x0211cac8, &action_helper_0211cac8);

u32 action_helper_0213141c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0213141c, &action_helper_0213141c);

u32 action_helper_02131428(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02131428, &action_helper_02131428);

u32 action_helper_02131434(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02131434, &action_helper_02131434);

void action_helper_0213270c(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x0213270c, &action_helper_0213270c);

u32 action_helper_0213f274(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0213f274, &action_helper_0213f274);

u32 action_helper_0213f280(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0213f280, &action_helper_0213f280);

u32 action_helper_021407c0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x021407c0, &action_helper_021407c0);

u32 action_helper_021407cc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x021407cc, &action_helper_021407cc);

u32 action_helper_02140bac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02140bac, &action_helper_02140bac);

u32 action_helper_02140bb8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02140bb8, &action_helper_02140bb8);

u32 action_helper_0215b730(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0215b730, &action_helper_0215b730);

u32 action_helper_0215b73c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0215b73c, &action_helper_0215b73c);

u32 action_helper_0215fbb8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0215fbb8, &action_helper_0215fbb8);

void action_helper_02160974(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02160974, &action_helper_02160974);

u32 action_helper_02160e68(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02160e68, &action_helper_02160e68);

u32 action_helper_02161efc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02161efc, &action_helper_02161efc);

u32 action_helper_02161f08(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02161f08, &action_helper_02161f08);

void action_helper_0216a9b0(void* arg_p0) { detail::writeField<u32>(arg_p0, 0x8f8, 0x3u); }
BOTW_EXPORT(0x0216a9b0, &action_helper_0216a9b0);

u32 action_helper_02171e1c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02171e1c, &action_helper_02171e1c);

u32 action_helper_02171e28(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02171e28, &action_helper_02171e28);

u32 action_helper_02171e34(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02171e34, &action_helper_02171e34);

u32 action_helper_02174924(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02174924, &action_helper_02174924);

u32 action_helper_02174930(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02174930, &action_helper_02174930);

u32 action_helper_0217493c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0217493c, &action_helper_0217493c);

u32 action_helper_02175ab0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02175ab0, &action_helper_02175ab0);

u32 action_helper_02175abc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02175abc, &action_helper_02175abc);

u32 action_helper_02175ac8(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02175ac8, &action_helper_02175ac8);

void action_helper_02176f38(void* arg_p0, f32 arg_f0) {
    detail::writeField<f32>(arg_p0, 0x54, std::fabs(arg_f0));
}
BOTW_EXPORT(0x02176f38, &action_helper_02176f38);

u32 action_helper_0217a58c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0217a58c, &action_helper_0217a58c);

u32 action_helper_0217a598(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0217a598, &action_helper_0217a598);

u32 action_helper_0217a5a4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0217a5a4, &action_helper_0217a5a4);

u32 action_helper_0217bad4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0217bad4, &action_helper_0217bad4);

u32 action_helper_0217bae0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x54);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0217bae0, &action_helper_0217bae0);

u32 action_helper_0217baec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x58);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0217baec, &action_helper_0217baec);

u32 action_helper_02180aa0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02180aa0, &action_helper_02180aa0);

u32 action_helper_021811cc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x021811cc, &action_helper_021811cc);

f32 action_helper_02182304(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02182304, &action_helper_02182304);

u32 action_helper_02182578(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02182578, &action_helper_02182578);

u32 action_helper_02182584(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02182584, &action_helper_02182584);

f32 action_helper_021885b4() { return 1.0f; }
BOTW_EXPORT(0x021885b4, &action_helper_021885b4);

f32 action_helper_0218f7fc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x40);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0218f7fc, &action_helper_0218f7fc);

f32 action_helper_02195d78() { return 2.0f; }
BOTW_EXPORT(0x02195d78, &action_helper_02195d78);

u32 action_helper_021d7f5c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x021d7f5c, &action_helper_021d7f5c);

u32 action_helper_021d7f68(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x021d7f68, &action_helper_021d7f68);

u32 action_helper_021db548(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x021db548, &action_helper_021db548);

u32 action_helper_021db554(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x021db554, &action_helper_021db554);

u32 action_helper_021db560(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x021db560, &action_helper_021db560);

u32 action_helper_021eb304(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x021eb304, &action_helper_021eb304);

u32 action_helper_021eb310(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x021eb310, &action_helper_021eb310);

f32 action_helper_02213a70(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02213a70, &action_helper_02213a70);

f32 action_helper_022156a4() { return 1.0f; }
BOTW_EXPORT(0x022156a4, &action_helper_022156a4);

void action_helper_0221e1b4(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x03c6fe5cu, (val_1 + 0x1f8u), arg_u1);
}
BOTW_EXPORT(0x0221e1b4, &action_helper_0221e1b4);

u32 action_helper_02225444(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02225444, &action_helper_02225444);

u32 action_helper_02225450(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02225450, &action_helper_02225450);

f32 action_helper_0222569c() { return 1.0f; }
BOTW_EXPORT(0x0222569c, &action_helper_0222569c);

f32 action_helper_02225c98() { return 1.0f; }
BOTW_EXPORT(0x02225c98, &action_helper_02225c98);

f32 action_helper_02225f90() { return 1.0f; }
BOTW_EXPORT(0x02225f90, &action_helper_02225f90);

u32 action_helper_022288f8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022288f8, &action_helper_022288f8);

u32 action_helper_02229520(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02229520, &action_helper_02229520);

void action_helper_0222abf0(void* arg_p0, f32 arg_f0) {
    detail::writeField<f32>(arg_p0, 0x28, arg_f0);
    detail::writeField<f32>(arg_p0, 0x2c, arg_f0);
}
BOTW_EXPORT(0x0222abf0, &action_helper_0222abf0);

f32 action_helper_0222b5f4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0222b5f4, &action_helper_0222b5f4);

f32 action_helper_0222e4d0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0222e4d0, &action_helper_0222e4d0);

f32 action_helper_0222f964(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0222f964, &action_helper_0222f964);

f32 action_helper_02230884(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02230884, &action_helper_02230884);

f32 action_helper_0223152c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0223152c, &action_helper_0223152c);

f32 action_helper_0223a5e0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x68);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0223a5e0, &action_helper_0223a5e0);

u32 action_helper_0223cbf4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0223cbf4, &action_helper_0223cbf4);

u32 action_helper_0223cc00(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x48);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0223cc00, &action_helper_0223cc00);

f32 action_helper_0223ce90() { return 0.300000012f; }
BOTW_EXPORT(0x0223ce90, &action_helper_0223ce90);

void action_helper_022465e8(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x022465e8, &action_helper_022465e8);

void action_helper_0225280c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x037970d4u, val_1, 0x1u);
}
BOTW_EXPORT(0x0225280c, &action_helper_0225280c);

f32 action_helper_02254af4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02254af4, &action_helper_02254af4);

f32 action_helper_022564c4() { return 0.0799999982f; }
BOTW_EXPORT(0x022564c4, &action_helper_022564c4);

f32 action_helper_02256e10() { return 0.0799999982f; }
BOTW_EXPORT(0x02256e10, &action_helper_02256e10);

f32 action_helper_022573e4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x022573e4, &action_helper_022573e4);

f32 action_helper_022592ac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x022592ac, &action_helper_022592ac);

u32 action_helper_022595a0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022595a0, &action_helper_022595a0);

u32 action_helper_022595ac(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022595ac, &action_helper_022595ac);

u32 action_helper_022595b8(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x022595b8, &action_helper_022595b8);

f32 action_helper_02259640(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02259640, &action_helper_02259640);

f32 action_helper_02259984(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02259984, &action_helper_02259984);

f32 action_helper_0225d6c0() { return 2.0f; }
BOTW_EXPORT(0x0225d6c0, &action_helper_0225d6c0);

u32 action_helper_0225e270(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0225e270, &action_helper_0225e270);

u32 action_helper_0225e27c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0225e27c, &action_helper_0225e27c);

u32 action_helper_0225e288(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0225e288, &action_helper_0225e288);

f32 action_helper_02269a3c() { return 2.0f; }
BOTW_EXPORT(0x02269a3c, &action_helper_02269a3c);

f32 action_helper_0226a39c() { return 2.0f; }
BOTW_EXPORT(0x0226a39c, &action_helper_0226a39c);

void action_helper_0226b520(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x0226b520, &action_helper_0226b520);

u32 action_helper_0226c6d8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0226c6d8, &action_helper_0226c6d8);

f32 action_helper_0226d72c() { return 150.0f; }
BOTW_EXPORT(0x0226d72c, &action_helper_0226d72c);

f32 action_helper_0226e21c() { return 0.300000012f; }
BOTW_EXPORT(0x0226e21c, &action_helper_0226e21c);

f32 action_helper_0226fa44(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0226fa44, &action_helper_0226fa44);

f32 action_helper_02270408() { return 0.300000012f; }
BOTW_EXPORT(0x02270408, &action_helper_02270408);

f32 action_helper_022708d4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x022708d4, &action_helper_022708d4);

f32 action_helper_0227199c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0227199c, &action_helper_0227199c);

u32 action_helper_02274304(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x100);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02274304, &action_helper_02274304);

void action_helper_02279e6c(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02279e6c, &action_helper_02279e6c);

u32 action_helper_0227ea48() { return 0x10549fecu; }
BOTW_EXPORT(0x0227ea48, &action_helper_0227ea48);

u32 action_helper_0227ea54() { return 0x10549fecu; }
BOTW_EXPORT(0x0227ea54, &action_helper_0227ea54);

f32 action_helper_02281d30(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x68);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02281d30, &action_helper_02281d30);

f32 action_helper_022839f0() { return 0.0f; }
BOTW_EXPORT(0x022839f0, &action_helper_022839f0);

u32 action_helper_022839fc() { return 0x1057f3c4u; }
BOTW_EXPORT(0x022839fc, &action_helper_022839fc);

u32 action_helper_0229a328(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0229a328, &action_helper_0229a328);

u32 action_helper_0229a334(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0229a334, &action_helper_0229a334);

u32 action_helper_0229a340(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0229a340, &action_helper_0229a340);

u32 action_helper_0229af18(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0229af18, &action_helper_0229af18);

u32 action_helper_0229af24(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0229af24, &action_helper_0229af24);

u32 action_helper_0229af30(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0229af30, &action_helper_0229af30);

u32 action_helper_022a037c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022a037c, &action_helper_022a037c);

u32 action_helper_022a0388(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022a0388, &action_helper_022a0388);

u32 action_helper_022a0394(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x022a0394, &action_helper_022a0394);

u32 action_helper_022a20ac(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x022a20ac, &action_helper_022a20ac);

u32 action_helper_022a3b90(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022a3b90, &action_helper_022a3b90);

u32 action_helper_022a3b9c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022a3b9c, &action_helper_022a3b9c);

u32 action_helper_022a58e0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x50);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022a58e0, &action_helper_022a58e0);

f32 action_helper_022bc3d0() { return 0.977999985f; }
BOTW_EXPORT(0x022bc3d0, &action_helper_022bc3d0);

u32 action_helper_022bfb50(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
}
BOTW_EXPORT(0x022bfb50, &action_helper_022bfb50);

u32 action_helper_022c0310() { return 0x10549dd0u; }
BOTW_EXPORT(0x022c0310, &action_helper_022c0310);

u32 action_helper_022c0a0c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
}
BOTW_EXPORT(0x022c0a0c, &action_helper_022c0a0c);

u32 action_helper_022c16f0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022c16f0, &action_helper_022c16f0);

u32 action_helper_022c16fc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022c16fc, &action_helper_022c16fc);

u32 action_helper_022c1708(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x022c1708, &action_helper_022c1708);

u32 action_helper_022c19f8() { return 0x10549dd0u; }
BOTW_EXPORT(0x022c19f8, &action_helper_022c19f8);

u32 action_helper_022c22c4() { return 0x10549dd0u; }
BOTW_EXPORT(0x022c22c4, &action_helper_022c22c4);

void action_helper_022c52d8(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x022c52d8, &action_helper_022c52d8);

u32 action_helper_022c5460(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022c5460, &action_helper_022c5460);

u32 action_helper_022c546c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022c546c, &action_helper_022c546c);

void action_helper_022c550c(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x022c550c, &action_helper_022c550c);

u32 action_helper_022c58d0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022c58d0, &action_helper_022c58d0);

u32 action_helper_022c58dc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022c58dc, &action_helper_022c58dc);

u32 action_helper_022c58e8(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x022c58e8, &action_helper_022c58e8);

u32 action_helper_022c7de4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x60);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x022c7de4, &action_helper_022c7de4);

u32 action_helper_022cbf2c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022cbf2c, &action_helper_022cbf2c);

u32 action_helper_022ccc4c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022ccc4c, &action_helper_022ccc4c);

u32 action_helper_022ce4d0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022ce4d0, &action_helper_022ce4d0);

u32 action_helper_022ce4dc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022ce4dc, &action_helper_022ce4dc);

u32 action_helper_022ce564(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022ce564, &action_helper_022ce564);

u32 action_helper_022d87b8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x022d87b8, &action_helper_022d87b8);

f32 action_helper_022d87c4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x022d87c4, &action_helper_022d87c4);

u32 action_helper_022e53b4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x022e53b4, &action_helper_022e53b4);

u32 action_helper_022e53c0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x022e53c0, &action_helper_022e53c0);

u32 action_helper_022e53cc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x022e53cc, &action_helper_022e53cc);

f32 action_helper_022e5b94() { return 2.0f; }
BOTW_EXPORT(0x022e5b94, &action_helper_022e5b94);

f32 action_helper_022e5ea8() { return 30.0f; }
BOTW_EXPORT(0x022e5ea8, &action_helper_022e5ea8);

f32 action_helper_022e7138() { return 30.0f; }
BOTW_EXPORT(0x022e7138, &action_helper_022e7138);

u32 action_helper_022ef664(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022ef664, &action_helper_022ef664);

u32 action_helper_022f1cfc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022f1cfc, &action_helper_022f1cfc);

u32 action_helper_022f1d08(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x022f1d08, &action_helper_022f1d08);

f32 action_helper_022fa2fc() { return 2.0f; }
BOTW_EXPORT(0x022fa2fc, &action_helper_022fa2fc);

f32 action_helper_0230095c() { return 2.0f; }
BOTW_EXPORT(0x0230095c, &action_helper_0230095c);

f32 action_helper_02301024() { return 2.0f; }
BOTW_EXPORT(0x02301024, &action_helper_02301024);

u32 action_helper_023062b0() { return 0x10549dd0u; }
BOTW_EXPORT(0x023062b0, &action_helper_023062b0);

f32 action_helper_02307980(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02307980, &action_helper_02307980);

f32 action_helper_0230798c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0230798c, &action_helper_0230798c);

u32 action_helper_02307a30(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02307a30, &action_helper_02307a30);

u32 action_helper_02307a3c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02307a3c, &action_helper_02307a3c);

u32 action_helper_02307a48(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02307a48, &action_helper_02307a48);

u32 action_helper_023098b0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023098b0, &action_helper_023098b0);

f32 action_helper_0230a19c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0230a19c, &action_helper_0230a19c);

f32 action_helper_0230a1a8() { return 0.200000003f; }
BOTW_EXPORT(0x0230a1a8, &action_helper_0230a1a8);

void action_helper_02332288(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x28, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02332288, &action_helper_02332288);

u32 action_helper_02337a98() { return 0x10087a74u; }
BOTW_EXPORT(0x02337a98, &action_helper_02337a98);

u32 action_helper_02339574() { return 0x10087efcu; }
BOTW_EXPORT(0x02339574, &action_helper_02339574);

u32 action_helper_023456a8(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x023456a8, &action_helper_023456a8);

u32 action_helper_023456b4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x023456b4, &action_helper_023456b4);

u32 action_helper_0235d8ac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0235d8ac, &action_helper_0235d8ac);

u32 action_helper_0236cde0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0236cde0, &action_helper_0236cde0);

void action_helper_0238b930(void* arg_p0) { detail::writeField<u32>(arg_p0, 0x34, 0x1u); }
BOTW_EXPORT(0x0238b930, &action_helper_0238b930);

u32 action_helper_0238fa48(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0238fa48, &action_helper_0238fa48);

u32 action_helper_0238fa54(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0238fa54, &action_helper_0238fa54);

u32 action_helper_02390b74(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02390b74, &action_helper_02390b74);

u32 action_helper_02390b80(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02390b80, &action_helper_02390b80);

f32 action_helper_02391d60() { return 2.0f; }
BOTW_EXPORT(0x02391d60, &action_helper_02391d60);

f32 action_helper_023968ec() { return 2.0f; }
BOTW_EXPORT(0x023968ec, &action_helper_023968ec);

f32 action_helper_02398b6c() { return 0.300000012f; }
BOTW_EXPORT(0x02398b6c, &action_helper_02398b6c);

f32 action_helper_023b6758() { return 2.0f; }
BOTW_EXPORT(0x023b6758, &action_helper_023b6758);

u32 action_helper_023b7518(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
}
BOTW_EXPORT(0x023b7518, &action_helper_023b7518);

void action_helper_023b7524(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x9c, static_cast<u8>(0x2u));
}
BOTW_EXPORT(0x023b7524, &action_helper_023b7524);

u32 action_helper_023b825c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
}
BOTW_EXPORT(0x023b825c, &action_helper_023b825c);

f32 action_helper_023b8b3c() { return 2.0f; }
BOTW_EXPORT(0x023b8b3c, &action_helper_023b8b3c);

u32 action_helper_023b8ff0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023b8ff0, &action_helper_023b8ff0);

f32 action_helper_023c43d4() { return 0.0799999982f; }
BOTW_EXPORT(0x023c43d4, &action_helper_023c43d4);

f32 action_helper_023c61c4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x9c);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x023c61c4, &action_helper_023c61c4);

u32 action_helper_023c6808(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023c6808, &action_helper_023c6808);

u32 action_helper_023c857c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023c857c, &action_helper_023c857c);

u32 action_helper_023cf020(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023cf020, &action_helper_023cf020);

u32 action_helper_023d80d4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023d80d4, &action_helper_023d80d4);

u32 action_helper_023d89a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023d89a0, &action_helper_023d89a0);

u32 action_helper_023dbeac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023dbeac, &action_helper_023dbeac);

void action_helper_023dff80(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023dff80, &action_helper_023dff80);

u32 action_helper_023e59d8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x023e59d8, &action_helper_023e59d8);

u32 action_helper_023e6908(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x023e6908, &action_helper_023e6908);

u32 action_helper_023e6bdc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x023e6bdc, &action_helper_023e6bdc);

f32 action_helper_023e8828() { return 2.0f; }
BOTW_EXPORT(0x023e8828, &action_helper_023e8828);

u32 action_helper_023e90d0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x023e90d0, &action_helper_023e90d0);

u32 action_helper_023e90dc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x023e90dc, &action_helper_023e90dc);

u32 action_helper_023eb654(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x023eb654, &action_helper_023eb654);

u32 action_helper_023eb660(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x023eb660, &action_helper_023eb660);

u32 action_helper_023eb66c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x023eb66c, &action_helper_023eb66c);

void action_helper_023ebe44(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023ebe44, &action_helper_023ebe44);

void action_helper_023ec330(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023ec330, &action_helper_023ec330);

void action_helper_023ec6c8(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023ec6c8, &action_helper_023ec6c8);

void action_helper_023ecdf0(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x023ecdf0, &action_helper_023ecdf0);

u32 action_helper_023fdfec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return (val_1 + 0x1f8u);
}
BOTW_EXPORT(0x023fdfec, &action_helper_023fdfec);

u32 action_helper_023feaf4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x023feaf4, &action_helper_023feaf4);

u32 action_helper_023feb00(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x023feb00, &action_helper_023feb00);

u32 action_helper_023feb0c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x023feb0c, &action_helper_023feb0c);

void action_helper_02404b3c(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x02404b3c, &action_helper_02404b3c);

f32 action_helper_0240f864(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0240f864, &action_helper_0240f864);

void action_helper_024136b0(void* arg_p0) {
    botw::abi::call<void>(0x03794838u, arg_p0, 0x0u, 0x0u);
}
BOTW_EXPORT(0x024136b0, &action_helper_024136b0);

u32 action_helper_02414360(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02414360, &action_helper_02414360);

u32 action_helper_0241436c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0241436c, &action_helper_0241436c);

u32 action_helper_02414378(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02414378, &action_helper_02414378);

f32 action_helper_0241e398(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0241e398, &action_helper_0241e398);

void action_helper_0241f250(u32 arg_u0, u32 arg_u1, u32 arg_u2, f32 arg_f0) {
    (void)arg_u0;
    botw::abi::call<void>(0x02b738c4u, arg_u1, arg_u2, arg_f0);
}
BOTW_EXPORT(0x0241f250, &action_helper_0241f250);

u32 action_helper_0241f338(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0241f338, &action_helper_0241f338);

u32 action_helper_0241f344(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0241f344, &action_helper_0241f344);

u32 action_helper_0241f350(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0241f350, &action_helper_0241f350);

f32 action_helper_0241f7b4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x0241f7b4, &action_helper_0241f7b4);

f32 action_helper_02420108(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02420108, &action_helper_02420108);

f32 action_helper_02420374(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02420374, &action_helper_02420374);

u32 action_helper_02420f44(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02420f44, &action_helper_02420f44);

u32 action_helper_02422404(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02422404, &action_helper_02422404);

u32 action_helper_02422e1c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x02422e1c, &action_helper_02422e1c);

u32 action_helper_02424e10(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02424e10, &action_helper_02424e10);

u32 action_helper_02424e1c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x4);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02424e1c, &action_helper_02424e1c);

u32 action_helper_0242766c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x0242766c, &action_helper_0242766c);

u32 action_helper_02429620(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02429620, &action_helper_02429620);

u32 action_helper_0242962c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0242962c, &action_helper_0242962c);

u32 action_helper_02446a5c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02446a5c, &action_helper_02446a5c);

u32 action_helper_02446a68(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02446a68, &action_helper_02446a68);

u32 action_helper_02446a74(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02446a74, &action_helper_02446a74);

f32 action_helper_0244bdb8() { return 2.0f; }
BOTW_EXPORT(0x0244bdb8, &action_helper_0244bdb8);

u32 action_helper_024696dc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x024696dc, &action_helper_024696dc);

void action_helper_02b8f4ac(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02b8f4ac, &action_helper_02b8f4ac);

u32 action_helper_02b9055c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02b9055c, &action_helper_02b9055c);

u32 action_helper_02b90568(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02b90568, &action_helper_02b90568);

u32 action_helper_02b90574(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02b90574, &action_helper_02b90574);

void action_helper_02b96844(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02b96844, &action_helper_02b96844);

void action_helper_02b9b894(void* arg_p0, void* arg_p1) {
    u8 flag_1 = detail::readField<u8>(arg_p1, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(static_cast<u32>(flag_1)));
}
BOTW_EXPORT(0x02b9b894, &action_helper_02b9b894);

void action_helper_02b9e270(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02b9e270, &action_helper_02b9e270);

u32 action_helper_02ba099c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x11c);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1))));
}
BOTW_EXPORT(0x02ba099c, &action_helper_02ba099c);

u32 action_helper_02ba0b9c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x108);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02ba0b9c, &action_helper_02ba0b9c);

u32 action_helper_02ba62dc() { return 0x10549fecu; }
BOTW_EXPORT(0x02ba62dc, &action_helper_02ba62dc);

u32 action_helper_02ba62e8() { return 0x10549fecu; }
BOTW_EXPORT(0x02ba62e8, &action_helper_02ba62e8);

u32 action_helper_02ba6b08(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x11c);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(static_cast<u32>(flag_1))));
}
BOTW_EXPORT(0x02ba6b08, &action_helper_02ba6b08);

u32 action_helper_02ba6d08(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x108);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02ba6d08, &action_helper_02ba6d08);

u32 action_helper_02ba79dc() { return 0x10549fecu; }
BOTW_EXPORT(0x02ba79dc, &action_helper_02ba79dc);

u32 action_helper_02ba79e8() { return 0x10549fecu; }
BOTW_EXPORT(0x02ba79e8, &action_helper_02ba79e8);

u32 action_helper_02ba8de4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02ba8de4, &action_helper_02ba8de4);

u32 action_helper_02ba8df0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02ba8df0, &action_helper_02ba8df0);

u32 action_helper_02ba8dfc(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02ba8dfc, &action_helper_02ba8dfc);

f32 action_helper_02bb5300(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bb5300, &action_helper_02bb5300);

u32 action_helper_02bb530c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x29c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02bb530c, &action_helper_02bb530c);

u32 action_helper_02bbcb40(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x29c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02bbcb40, &action_helper_02bbcb40);

void action_helper_02bbdddc(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02bbdddc, &action_helper_02bbdddc);

u32 action_helper_02bc2238() { return 0x1057f3c4u; }
BOTW_EXPORT(0x02bc2238, &action_helper_02bc2238);

u32 action_helper_02bc2314(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02bc2314, &action_helper_02bc2314);

u32 action_helper_02bc2320(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02bc2320, &action_helper_02bc2320);

u32 action_helper_02bc232c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02bc232c, &action_helper_02bc232c);

f32 action_helper_02bc2528() { return 0.0f; }
BOTW_EXPORT(0x02bc2528, &action_helper_02bc2528);

f32 action_helper_02bc2534() { return 0.0f; }
BOTW_EXPORT(0x02bc2534, &action_helper_02bc2534);

u32 action_helper_02bc4900(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1cc);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02bc4900, &action_helper_02bc4900);

f32 action_helper_02bc4b70(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1b8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return botw::abi::call<f32>(0x02e58aacu, fval_2);
}
BOTW_EXPORT(0x02bc4b70, &action_helper_02bc4b70);

f32 action_helper_02bc4c0c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return botw::abi::call<f32>(0x02e58b1cu, fval_2);
}
BOTW_EXPORT(0x02bc4c0c, &action_helper_02bc4c0c);

f32 action_helper_02bca294(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xc0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca294, &action_helper_02bca294);

f32 action_helper_02bca2a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xc4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2a0, &action_helper_02bca2a0);

f32 action_helper_02bca2ac(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xc8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2ac, &action_helper_02bca2ac);

f32 action_helper_02bca2b8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xcc);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2b8, &action_helper_02bca2b8);

f32 action_helper_02bca2c4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2c4, &action_helper_02bca2c4);

f32 action_helper_02bca2d0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2d0, &action_helper_02bca2d0);

f32 action_helper_02bca2dc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2dc, &action_helper_02bca2dc);

f32 action_helper_02bca2e8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xdc);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2e8, &action_helper_02bca2e8);

f32 action_helper_02bca2f4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca2f4, &action_helper_02bca2f4);

f32 action_helper_02bca300(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca300, &action_helper_02bca300);

f32 action_helper_02bca30c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bca30c, &action_helper_02bca30c);

u32 action_helper_02bca318(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xec);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02bca318, &action_helper_02bca318);

f32 action_helper_02bcc274() { return 8.0f; }
BOTW_EXPORT(0x02bcc274, &action_helper_02bcc274);

f32 action_helper_02bcc280() { return 20.0f; }
BOTW_EXPORT(0x02bcc280, &action_helper_02bcc280);

f32 action_helper_02bcc28c() { return 0.870000005f; }
BOTW_EXPORT(0x02bcc28c, &action_helper_02bcc28c);

f32 action_helper_02bcc298() { return 0.879999995f; }
BOTW_EXPORT(0x02bcc298, &action_helper_02bcc298);

f32 action_helper_02bcc2a4() { return -1.0f; }
BOTW_EXPORT(0x02bcc2a4, &action_helper_02bcc2a4);

f32 action_helper_02bcc2b0() { return 1.0f; }
BOTW_EXPORT(0x02bcc2b0, &action_helper_02bcc2b0);

f32 action_helper_02bccb80(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xc4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccb80, &action_helper_02bccb80);

f32 action_helper_02bccb8c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xc8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccb8c, &action_helper_02bccb8c);

f32 action_helper_02bccb98(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xcc);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccb98, &action_helper_02bccb98);

f32 action_helper_02bccba4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccba4, &action_helper_02bccba4);

f32 action_helper_02bccbb0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccbb0, &action_helper_02bccbb0);

f32 action_helper_02bccbbc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccbbc, &action_helper_02bccbbc);

f32 action_helper_02bccbc8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xdc);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccbc8, &action_helper_02bccbc8);

f32 action_helper_02bccbd4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccbd4, &action_helper_02bccbd4);

f32 action_helper_02bccbe0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe4);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccbe0, &action_helper_02bccbe0);

f32 action_helper_02bccbec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xe8);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccbec, &action_helper_02bccbec);

f32 action_helper_02bccbf8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccbf8, &action_helper_02bccbf8);

f32 action_helper_02bccc04(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xec);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    return fval_2;
}
BOTW_EXPORT(0x02bccc04, &action_helper_02bccc04);

u32 action_helper_02bccc10(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf8);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02bccc10, &action_helper_02bccc10);

void action_helper_02bd0600(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x1ab, static_cast<u8>(0x4u));
}
BOTW_EXPORT(0x02bd0600, &action_helper_02bd0600);

f32 action_helper_02be0ce4(f32 arg_f0, f32 arg_f1, f32 arg_f2) {
    return static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(arg_f1 - arg_f0)),
                                     static_cast<f64>(arg_f2), static_cast<f64>(arg_f0)));
}
BOTW_EXPORT(0x02be0ce4, &action_helper_02be0ce4);

void action_helper_02be5f64(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02be5f64, &action_helper_02be5f64);

void action_helper_02be8b24(void* arg_p0, void* arg_p1) {
    u8 flag_1 = detail::readField<u8>(arg_p1, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(static_cast<u32>(flag_1)));
}
BOTW_EXPORT(0x02be8b24, &action_helper_02be8b24);

void action_helper_02beb5c0(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02beb5c0, &action_helper_02beb5c0);

f32 action_helper_02bedd94(void* arg_p0) {
    return botw::abi::call<f32>(0x02e58b64u, arg_p0, 0.100000001f);
}
BOTW_EXPORT(0x02bedd94, &action_helper_02bedd94);

f32 action_helper_02bedf4c(void* arg_p0) {
    return botw::abi::call<f32>(0x02e58b64u, arg_p0, 0.100000001f);
}
BOTW_EXPORT(0x02bedf4c, &action_helper_02bedf4c);

void action_helper_02bf307c(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02bf307c, &action_helper_02bf307c);

void action_helper_02bf5ac0(void* arg_p0, void* arg_p1) {
    u8 flag_1 = detail::readField<u8>(arg_p1, 0x0);
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(static_cast<u32>(flag_1)));
}
BOTW_EXPORT(0x02bf5ac0, &action_helper_02bf5ac0);

void action_helper_02bf817c(void* arg_p0) {
    detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x02bf817c, &action_helper_02bf817c);

u32 action_helper_02c64744(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x02c64744, &action_helper_02c64744);

u32 action_helper_02c64750(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x02c64750, &action_helper_02c64750);

u32 action_helper_02c6475c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x02c6475c, &action_helper_02c6475c);

u32 action_helper_02c8537c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    return static_cast<u32>(flag_2);
}
BOTW_EXPORT(0x02c8537c, &action_helper_02c8537c);

f32 action_helper_02cc7c90(f32 arg_f0, f32 arg_f1) {
    return static_cast<f32>(((static_cast<f64>(static_cast<f32>(arg_f1 - arg_f0))) >= 0.0
                                 ? (static_cast<f64>(arg_f1))
                                 : (static_cast<f64>(arg_f0))));
}
BOTW_EXPORT(0x02cc7c90, &action_helper_02cc7c90);

f32 action_helper_02cc7c9c(f32 arg_f0, f32 arg_f1) {
    return static_cast<f32>(((static_cast<f64>(static_cast<f32>(arg_f1 - arg_f0))) >= 0.0
                                 ? (static_cast<f64>(arg_f0))
                                 : (static_cast<f64>(arg_f1))));
}
BOTW_EXPORT(0x02cc7c9c, &action_helper_02cc7c9c);

u32 action_helper_031195fc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x031195fc, &action_helper_031195fc);

u32 action_helper_03119608(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    return val_2;
}
BOTW_EXPORT(0x03119608, &action_helper_03119608);

u32 action_helper_03119b64(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x03119b64, &action_helper_03119b64);

u32 action_helper_03119b70(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x03119b70, &action_helper_03119b70);

u32 action_helper_03119b7c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x03119b7c, &action_helper_03119b7c);

u32 action_helper_03261e0c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x03261e0c, &action_helper_03261e0c);

u32 action_helper_03261e18(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x03261e18, &action_helper_03261e18);

u32 action_helper_03261e24(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x03261e24, &action_helper_03261e24);

u32 action_helper_0327ef44(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x0327ef44, &action_helper_0327ef44);

u32 action_helper_0327ef50(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x0327ef50, &action_helper_0327ef50);

u32 action_helper_0327ef5c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x0327ef5c, &action_helper_0327ef5c);

void action_helper_0327fd44(void* arg_p0) { detail::writeField<u32>(arg_p0, 0x1c, 0x0u); }
BOTW_EXPORT(0x0327fd44, &action_helper_0327fd44);

u32 action_helper_03280298(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 1u) & 0x1u);
}
BOTW_EXPORT(0x03280298, &action_helper_03280298);

u32 action_helper_032802a4(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return (static_cast<u32>(flag_1) & 0x1u);
}
BOTW_EXPORT(0x032802a4, &action_helper_032802a4);

u32 action_helper_032802b0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xb);
    return ((static_cast<u32>(flag_1) >> 2u) & 0x1u);
}
BOTW_EXPORT(0x032802b0, &action_helper_032802b0);

void action_helper_032804fc(void* arg_p0) { detail::writeField<u32>(arg_p0, 0x34, 0x0u); }
BOTW_EXPORT(0x032804fc, &action_helper_032804fc);

void action_helper_032bd71c(u32 arg_u0) {
    detail::writeField<u32>(detail::globalPtr(0x10470000u), -0x2930, arg_u0);
}
BOTW_EXPORT(0x032bd71c, &action_helper_032bd71c);

u32 action_helper_032d04c4() { return 0x1054d390u; }
BOTW_EXPORT(0x032d04c4, &action_helper_032d04c4);

u32 action_helper_032d04d0() { return 0x1054d39cu; }
BOTW_EXPORT(0x032d04d0, &action_helper_032d04d0);

u32 action_helper_03324cb0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x364);
    return ((val_1 >> 6u) & 0x1u);
}
BOTW_EXPORT(0x03324cb0, &action_helper_03324cb0);

u32 action_helper_02069a8c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x2aa);
    return static_cast<u32>(flag_1);
}
BOTW_EXPORT(0x02069a8c, &action_helper_02069a8c);

void action_helper_0206e8a0(u32 arg_u0) { botw::abi::call<void>(0x0383f67cu, (arg_u0 + 0x7dcu)); }
BOTW_EXPORT(0x0206e8a0, &action_helper_0206e8a0);

u32 action_helper_02070838() { return 0x0u; }
BOTW_EXPORT(0x02070838, &action_helper_02070838);

u32 action_helper_02082404(u32 arg_u0) { return (arg_u0 + 0x80u); }
BOTW_EXPORT(0x02082404, &action_helper_02082404);

u32 action_helper_0208dcac() { return 0x1u; }
BOTW_EXPORT(0x0208dcac, &action_helper_0208dcac);

void action_helper_02090dd8(u32 arg_u0) { botw::abi::call<void>(0x020911d0u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02090dd8, &action_helper_02090dd8);

u32 action_helper_020911d0(u32 arg_u0) { return (arg_u0 + 0x1cu); }
BOTW_EXPORT(0x020911d0, &action_helper_020911d0);

void action_helper_02091474(u32 arg_u0) { botw::abi::call<void>(0x020917ecu, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02091474, &action_helper_02091474);

u32 action_helper_020917ec(u32 arg_u0) { return (arg_u0 + 0x1cu); }
BOTW_EXPORT(0x020917ec, &action_helper_020917ec);

u32 action_helper_020b8148(u32 arg_u0, u32 arg_u1) { return (arg_u0 - arg_u1); }
BOTW_EXPORT(0x020b8148, &action_helper_020b8148);

u32 action_helper_020ba43c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020ba43c, &action_helper_020ba43c);

u32 action_helper_020bed3c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020bed3c, &action_helper_020bed3c);

u32 action_helper_020bf62c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020bf62c, &action_helper_020bf62c);

u32 action_helper_020c0e58(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020c0e58, &action_helper_020c0e58);

u32 action_helper_020c35c8() { return 0x1u; }
BOTW_EXPORT(0x020c35c8, &action_helper_020c35c8);

u32 action_helper_020c5ce8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    return val_1;
}
BOTW_EXPORT(0x020c5ce8, &action_helper_020c5ce8);

u32 action_helper_020c7214(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    return val_1;
}
BOTW_EXPORT(0x020c7214, &action_helper_020c7214);

u32 action_helper_020c721c() { return 0x0u; }
BOTW_EXPORT(0x020c721c, &action_helper_020c721c);

u32 action_helper_020c81a0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    return val_1;
}
BOTW_EXPORT(0x020c81a0, &action_helper_020c81a0);

u32 action_helper_020c82e8() { return 0x1u; }
BOTW_EXPORT(0x020c82e8, &action_helper_020c82e8);

u32 action_helper_020ce60c() { return 0x1u; }
BOTW_EXPORT(0x020ce60c, &action_helper_020ce60c);

void action_helper_020dc874(u32 arg_u0) { botw::abi::call<void>(0x0327fd44u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020dc874, &action_helper_020dc874);

void action_helper_020dc87c(u32 arg_u0) { botw::abi::call<void>(0x0327fdf4u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020dc87c, &action_helper_020dc87c);

void action_helper_020dc884(u32 arg_u0) { botw::abi::call<void>(0x020dca8cu, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020dc884, &action_helper_020dc884);

u32 action_helper_020dca8c(u32 arg_u0) { return (arg_u0 + 0x2cu); }
BOTW_EXPORT(0x020dca8c, &action_helper_020dca8c);

void action_helper_020dccd0(u32 arg_u0) { botw::abi::call<void>(0x0327fd44u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020dccd0, &action_helper_020dccd0);

void action_helper_020dccd8(u32 arg_u0) { botw::abi::call<void>(0x0327fdf4u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020dccd8, &action_helper_020dccd8);

void action_helper_020dcce0(u32 arg_u0) { botw::abi::call<void>(0x020dd270u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020dcce0, &action_helper_020dcce0);

void action_helper_020dd0cc(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::abi::call<void>(0x030e0270u, arg_u1);
}
BOTW_EXPORT(0x020dd0cc, &action_helper_020dd0cc);

void action_helper_020dd0d4(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    botw::abi::call<void>(0x030e2888u, arg_u1);
}
BOTW_EXPORT(0x020dd0d4, &action_helper_020dd0d4);

u32 action_helper_020dd270(u32 arg_u0) { return (arg_u0 + 0x2cu); }
BOTW_EXPORT(0x020dd270, &action_helper_020dd270);

void action_helper_020dd8f4(u32 arg_u0) { botw::abi::call<void>(0x020ddcccu, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x020dd8f4, &action_helper_020dd8f4);

u32 action_helper_020ddccc(u32 arg_u0) { return (arg_u0 + 0x1cu); }
BOTW_EXPORT(0x020ddccc, &action_helper_020ddccc);

u32 action_helper_020de114() { return 0x0u; }
BOTW_EXPORT(0x020de114, &action_helper_020de114);

u32 action_helper_020de11c() { return 0x0u; }
BOTW_EXPORT(0x020de11c, &action_helper_020de11c);

u32 action_helper_020de124() { return 0x0u; }
BOTW_EXPORT(0x020de124, &action_helper_020de124);

u32 action_helper_020de12c() { return 0x0u; }
BOTW_EXPORT(0x020de12c, &action_helper_020de12c);

u32 action_helper_020de134(u32 arg_u0) { return (arg_u0 + 0xcu); }
BOTW_EXPORT(0x020de134, &action_helper_020de134);

u32 action_helper_020deeb8() { return 0x0u; }
BOTW_EXPORT(0x020deeb8, &action_helper_020deeb8);

u32 action_helper_020df004() { return 0x0u; }
BOTW_EXPORT(0x020df004, &action_helper_020df004);

u32 action_helper_020dfc3c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020dfc3c, &action_helper_020dfc3c);

u32 action_helper_020e25e4() { return 0x0u; }
BOTW_EXPORT(0x020e25e4, &action_helper_020e25e4);

u32 action_helper_020e8314() { return 0x0u; }
BOTW_EXPORT(0x020e8314, &action_helper_020e8314);

u32 action_helper_020ea340() { return 0x0u; }
BOTW_EXPORT(0x020ea340, &action_helper_020ea340);

void action_helper_020eb284(u32 arg_u0) { botw::abi::call<void>(0x03670228u, (arg_u0 + 0x14u)); }
BOTW_EXPORT(0x020eb284, &action_helper_020eb284);

u32 action_helper_020ef04c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020ef04c, &action_helper_020ef04c);

u32 action_helper_020f0a6c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020f0a6c, &action_helper_020f0a6c);

u32 action_helper_020f1e9c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020f1e9c, &action_helper_020f1e9c);

u32 action_helper_020f2e48() { return 0x1u; }
BOTW_EXPORT(0x020f2e48, &action_helper_020f2e48);

u32 action_helper_020f2e50(u32 arg_u0) { return (arg_u0 + 0x20u); }
BOTW_EXPORT(0x020f2e50, &action_helper_020f2e50);

u32 action_helper_020f3820(u32 arg_u0) { return (arg_u0 + 0xbcu); }
BOTW_EXPORT(0x020f3820, &action_helper_020f3820);

u32 action_helper_020f6cf4() { return 0x0u; }
BOTW_EXPORT(0x020f6cf4, &action_helper_020f6cf4);

u32 action_helper_020f6cfc() { return 0x0u; }
BOTW_EXPORT(0x020f6cfc, &action_helper_020f6cfc);

u32 action_helper_020f6d10() { return 0x1u; }
BOTW_EXPORT(0x020f6d10, &action_helper_020f6d10);

u32 action_helper_020f7420(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x020f7420, &action_helper_020f7420);

u32 action_helper_020fce64() { return 0x0u; }
BOTW_EXPORT(0x020fce64, &action_helper_020fce64);

u32 action_helper_020fce6c() { return 0x0u; }
BOTW_EXPORT(0x020fce6c, &action_helper_020fce6c);

u32 action_helper_020fce74() { return 0x1u; }
BOTW_EXPORT(0x020fce74, &action_helper_020fce74);

u32 action_helper_020fce7c() { return 0x0u; }
BOTW_EXPORT(0x020fce7c, &action_helper_020fce7c);

u32 action_helper_020fce84() { return 0x0u; }
BOTW_EXPORT(0x020fce84, &action_helper_020fce84);

u32 action_helper_020fce8c() { return 0x1u; }
BOTW_EXPORT(0x020fce8c, &action_helper_020fce8c);

u32 action_helper_020fce98() { return 0x0u; }
BOTW_EXPORT(0x020fce98, &action_helper_020fce98);

u32 action_helper_020fcea0() { return 0x0u; }
BOTW_EXPORT(0x020fcea0, &action_helper_020fcea0);

u32 action_helper_020fcea8() { return 0x1u; }
BOTW_EXPORT(0x020fcea8, &action_helper_020fcea8);

u32 action_helper_020fceb0() { return 0x0u; }
BOTW_EXPORT(0x020fceb0, &action_helper_020fceb0);

u32 action_helper_020fced0() { return 0x0u; }
BOTW_EXPORT(0x020fced0, &action_helper_020fced0);

u32 action_helper_020fced8() { return 0x1u; }
BOTW_EXPORT(0x020fced8, &action_helper_020fced8);

u32 action_helper_020fcee0() { return 0x0u; }
BOTW_EXPORT(0x020fcee0, &action_helper_020fcee0);

void action_helper_021019f4(void* arg_p0, f32 arg_f0) {
    detail::writeField<f32>(arg_p0, 0x58, arg_f0);
}
BOTW_EXPORT(0x021019f4, &action_helper_021019f4);

u32 action_helper_021063d0() { return 0x0u; }
BOTW_EXPORT(0x021063d0, &action_helper_021063d0);

u32 action_helper_021063d8() { return 0x0u; }
BOTW_EXPORT(0x021063d8, &action_helper_021063d8);

u32 action_helper_0210a20c() { return 0x1u; }
BOTW_EXPORT(0x0210a20c, &action_helper_0210a20c);

u32 action_helper_0210bbc0() { return 0x0u; }
BOTW_EXPORT(0x0210bbc0, &action_helper_0210bbc0);

u32 action_helper_0210bbc8() { return 0x0u; }
BOTW_EXPORT(0x0210bbc8, &action_helper_0210bbc8);

u32 action_helper_0210bbd0() { return 0x1u; }
BOTW_EXPORT(0x0210bbd0, &action_helper_0210bbd0);

u32 action_helper_0210bbd8() { return 0x0u; }
BOTW_EXPORT(0x0210bbd8, &action_helper_0210bbd8);

u32 action_helper_0210bbe0() { return 0x0u; }
BOTW_EXPORT(0x0210bbe0, &action_helper_0210bbe0);

u32 action_helper_0210bbe8() { return 0x1u; }
BOTW_EXPORT(0x0210bbe8, &action_helper_0210bbe8);

u32 action_helper_0210bbf4() { return 0x0u; }
BOTW_EXPORT(0x0210bbf4, &action_helper_0210bbf4);

u32 action_helper_0210bbfc() { return 0x0u; }
BOTW_EXPORT(0x0210bbfc, &action_helper_0210bbfc);

u32 action_helper_0210bc04() { return 0x1u; }
BOTW_EXPORT(0x0210bc04, &action_helper_0210bc04);

u32 action_helper_0210bc0c() { return 0x0u; }
BOTW_EXPORT(0x0210bc0c, &action_helper_0210bc0c);

u32 action_helper_0210bc2c() { return 0x0u; }
BOTW_EXPORT(0x0210bc2c, &action_helper_0210bc2c);

u32 action_helper_0210bdc4() { return 0x1u; }
BOTW_EXPORT(0x0210bdc4, &action_helper_0210bdc4);

u32 action_helper_0210dbb0() { return 0x0u; }
BOTW_EXPORT(0x0210dbb0, &action_helper_0210dbb0);

u32 action_helper_0210dbb8() { return 0x0u; }
BOTW_EXPORT(0x0210dbb8, &action_helper_0210dbb8);

u32 action_helper_0210dbc0() { return 0x1u; }
BOTW_EXPORT(0x0210dbc0, &action_helper_0210dbc0);

u32 action_helper_0210dbc8() { return 0x0u; }
BOTW_EXPORT(0x0210dbc8, &action_helper_0210dbc8);

u32 action_helper_0210dbd0() { return 0x0u; }
BOTW_EXPORT(0x0210dbd0, &action_helper_0210dbd0);

u32 action_helper_0210dbd8() { return 0x1u; }
BOTW_EXPORT(0x0210dbd8, &action_helper_0210dbd8);

u32 action_helper_0210dbe4() { return 0x0u; }
BOTW_EXPORT(0x0210dbe4, &action_helper_0210dbe4);

u32 action_helper_0210dbec() { return 0x0u; }
BOTW_EXPORT(0x0210dbec, &action_helper_0210dbec);

u32 action_helper_0210dbf4() { return 0x1u; }
BOTW_EXPORT(0x0210dbf4, &action_helper_0210dbf4);

u32 action_helper_0210dbfc() { return 0x0u; }
BOTW_EXPORT(0x0210dbfc, &action_helper_0210dbfc);

u32 action_helper_0210dc1c() { return 0x0u; }
BOTW_EXPORT(0x0210dc1c, &action_helper_0210dc1c);

u32 action_helper_0210dc24() { return 0x1u; }
BOTW_EXPORT(0x0210dc24, &action_helper_0210dc24);

u32 action_helper_0211023c() { return 0x0u; }
BOTW_EXPORT(0x0211023c, &action_helper_0211023c);

u32 action_helper_02110244() { return 0x0u; }
BOTW_EXPORT(0x02110244, &action_helper_02110244);

u32 action_helper_0211024c() { return 0x1u; }
BOTW_EXPORT(0x0211024c, &action_helper_0211024c);

u32 action_helper_02110254() { return 0x0u; }
BOTW_EXPORT(0x02110254, &action_helper_02110254);

u32 action_helper_0211025c() { return 0x0u; }
BOTW_EXPORT(0x0211025c, &action_helper_0211025c);

u32 action_helper_02110264() { return 0x1u; }
BOTW_EXPORT(0x02110264, &action_helper_02110264);

u32 action_helper_02110270() { return 0x0u; }
BOTW_EXPORT(0x02110270, &action_helper_02110270);

u32 action_helper_02110278() { return 0x0u; }
BOTW_EXPORT(0x02110278, &action_helper_02110278);

u32 action_helper_02110280() { return 0x1u; }
BOTW_EXPORT(0x02110280, &action_helper_02110280);

u32 action_helper_02110288() { return 0x0u; }
BOTW_EXPORT(0x02110288, &action_helper_02110288);

u32 action_helper_021102a8() { return 0x0u; }
BOTW_EXPORT(0x021102a8, &action_helper_021102a8);

u32 action_helper_02110440() { return 0x1u; }
BOTW_EXPORT(0x02110440, &action_helper_02110440);

u32 action_helper_02112388() { return 0x2u; }
BOTW_EXPORT(0x02112388, &action_helper_02112388);

f32 action_helper_02112914(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x34);
    return fval_1;
}
BOTW_EXPORT(0x02112914, &action_helper_02112914);

u32 action_helper_02112ae0(u32 arg_u0) { return (arg_u0 + 0x50u); }
BOTW_EXPORT(0x02112ae0, &action_helper_02112ae0);

u32 action_helper_02112ae8(u32 arg_u0) { return (arg_u0 + 0x48u); }
BOTW_EXPORT(0x02112ae8, &action_helper_02112ae8);

u32 action_helper_02112af0() { return 0xffffffffu; }
BOTW_EXPORT(0x02112af0, &action_helper_02112af0);

u32 action_helper_021161a8(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x021161a8, &action_helper_021161a8);

u32 action_helper_021161b0(u32 arg_u0) { return (arg_u0 + 0x1cu); }
BOTW_EXPORT(0x021161b0, &action_helper_021161b0);

u32 action_helper_021161b8(u32 arg_u0) { return (arg_u0 + 0x28u); }
BOTW_EXPORT(0x021161b8, &action_helper_021161b8);

u32 action_helper_02118ff4() { return 0x0u; }
BOTW_EXPORT(0x02118ff4, &action_helper_02118ff4);

u32 action_helper_02118ffc() { return 0x0u; }
BOTW_EXPORT(0x02118ffc, &action_helper_02118ffc);

u32 action_helper_02119004() { return 0x1u; }
BOTW_EXPORT(0x02119004, &action_helper_02119004);

u32 action_helper_0211900c() { return 0x1u; }
BOTW_EXPORT(0x0211900c, &action_helper_0211900c);

u32 action_helper_02119014() { return 0x0u; }
BOTW_EXPORT(0x02119014, &action_helper_02119014);

u32 action_helper_0211901c() { return 0x0u; }
BOTW_EXPORT(0x0211901c, &action_helper_0211901c);

u32 action_helper_02119024() { return 0x1u; }
BOTW_EXPORT(0x02119024, &action_helper_02119024);

u32 action_helper_02119030() { return 0x0u; }
BOTW_EXPORT(0x02119030, &action_helper_02119030);

u32 action_helper_02119038() { return 0x0u; }
BOTW_EXPORT(0x02119038, &action_helper_02119038);

u32 action_helper_02119040() { return 0x1u; }
BOTW_EXPORT(0x02119040, &action_helper_02119040);

u32 action_helper_02119048() { return 0x0u; }
BOTW_EXPORT(0x02119048, &action_helper_02119048);

u32 action_helper_02119068() { return 0x0u; }
BOTW_EXPORT(0x02119068, &action_helper_02119068);

u32 action_helper_02119070() { return 0x1u; }
BOTW_EXPORT(0x02119070, &action_helper_02119070);

u32 action_helper_0211bfb4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xcc);
    return val_1;
}
BOTW_EXPORT(0x0211bfb4, &action_helper_0211bfb4);

u32 action_helper_0211cad4(u32 arg_u0) { return (arg_u0 + 0x20u); }
BOTW_EXPORT(0x0211cad4, &action_helper_0211cad4);

u32 action_helper_0211cca0() { return 0x4u; }
BOTW_EXPORT(0x0211cca0, &action_helper_0211cca0);

f32 action_helper_0212e88c(f32 arg_f0) { return static_cast<f32>(arg_f0 * arg_f0); }
BOTW_EXPORT(0x0212e88c, &action_helper_0212e88c);

void action_helper_02131160(u32 arg_u0) { botw::abi::call<void>(0x0327fd44u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02131160, &action_helper_02131160);

void action_helper_02131168(u32 arg_u0) { botw::abi::call<void>(0x0327fdf4u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02131168, &action_helper_02131168);

void action_helper_02131170(u32 arg_u0) { botw::abi::call<void>(0x02131414u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02131170, &action_helper_02131170);

u32 action_helper_02131414(u32 arg_u0) { return (arg_u0 + 0x2cu); }
BOTW_EXPORT(0x02131414, &action_helper_02131414);

u32 action_helper_02131440() { return 0x0u; }
BOTW_EXPORT(0x02131440, &action_helper_02131440);

u32 action_helper_02131448() { return 0x0u; }
BOTW_EXPORT(0x02131448, &action_helper_02131448);

u32 action_helper_02131450() { return 0x1u; }
BOTW_EXPORT(0x02131450, &action_helper_02131450);

u32 action_helper_02131458() { return 0x0u; }
BOTW_EXPORT(0x02131458, &action_helper_02131458);

u32 action_helper_02131460() { return 0x1u; }
BOTW_EXPORT(0x02131460, &action_helper_02131460);

u32 action_helper_0213146c() { return 0x0u; }
BOTW_EXPORT(0x0213146c, &action_helper_0213146c);

u32 action_helper_02131474() { return 0x0u; }
BOTW_EXPORT(0x02131474, &action_helper_02131474);

u32 action_helper_0213147c() { return 0x1u; }
BOTW_EXPORT(0x0213147c, &action_helper_0213147c);

u32 action_helper_02131484() { return 0x0u; }
BOTW_EXPORT(0x02131484, &action_helper_02131484);

u32 action_helper_021314a4() { return 0x0u; }
BOTW_EXPORT(0x021314a4, &action_helper_021314a4);

u32 action_helper_021314ac() { return 0x1u; }
BOTW_EXPORT(0x021314ac, &action_helper_021314ac);

u32 action_helper_021314b4(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x021314b4, &action_helper_021314b4);

u32 action_helper_02132704() { return 0x1u; }
BOTW_EXPORT(0x02132704, &action_helper_02132704);

u32 action_helper_02133d1c(u32 arg_u0) { return (arg_u0 + 0x38u); }
BOTW_EXPORT(0x02133d1c, &action_helper_02133d1c);

u32 action_helper_02133d34() { return 0x1u; }
BOTW_EXPORT(0x02133d34, &action_helper_02133d34);

u32 action_helper_02133ff0(u32 arg_u0) { return (arg_u0 + 0x38u); }
BOTW_EXPORT(0x02133ff0, &action_helper_02133ff0);

u32 action_helper_02134008() { return 0x1u; }
BOTW_EXPORT(0x02134008, &action_helper_02134008);

u32 action_helper_0213b9dc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return val_1;
}
BOTW_EXPORT(0x0213b9dc, &action_helper_0213b9dc);

void action_helper_02148974(u32 arg_u0) { botw::abi::call<void>(0x02148b8cu, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02148974, &action_helper_02148974);

u32 action_helper_02148b8c(u32 arg_u0) { return (arg_u0 + 0x1cu); }
BOTW_EXPORT(0x02148b8c, &action_helper_02148b8c);

u32 action_helper_0214bdb0() { return 0x1u; }
BOTW_EXPORT(0x0214bdb0, &action_helper_0214bdb0);

u32 action_helper_0214fa70(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x0214fa70, &action_helper_0214fa70);

u32 action_helper_0215a0d0() { return 0x1u; }
BOTW_EXPORT(0x0215a0d0, &action_helper_0215a0d0);

u32 action_helper_02160b08() { return 0x0u; }
BOTW_EXPORT(0x02160b08, &action_helper_02160b08);

u32 action_helper_02161e98() { return 0x1u; }
BOTW_EXPORT(0x02161e98, &action_helper_02161e98);

u32 action_helper_02161f14() { return 0x0u; }
BOTW_EXPORT(0x02161f14, &action_helper_02161f14);

u32 action_helper_02161f1c() { return 0x0u; }
BOTW_EXPORT(0x02161f1c, &action_helper_02161f1c);

u32 action_helper_02161f24() { return 0x1u; }
BOTW_EXPORT(0x02161f24, &action_helper_02161f24);

u32 action_helper_02161f2c() { return 0x0u; }
BOTW_EXPORT(0x02161f2c, &action_helper_02161f2c);

u32 action_helper_02161f34() { return 0x0u; }
BOTW_EXPORT(0x02161f34, &action_helper_02161f34);

u32 action_helper_02161f3c() { return 0x1u; }
BOTW_EXPORT(0x02161f3c, &action_helper_02161f3c);

u32 action_helper_02161f48() { return 0x0u; }
BOTW_EXPORT(0x02161f48, &action_helper_02161f48);

u32 action_helper_02161f50() { return 0x0u; }
BOTW_EXPORT(0x02161f50, &action_helper_02161f50);

u32 action_helper_02161f58() { return 0x1u; }
BOTW_EXPORT(0x02161f58, &action_helper_02161f58);

u32 action_helper_02161f60() { return 0x0u; }
BOTW_EXPORT(0x02161f60, &action_helper_02161f60);

u32 action_helper_02161f80() { return 0x0u; }
BOTW_EXPORT(0x02161f80, &action_helper_02161f80);

u32 action_helper_02161f88() { return 0x1u; }
BOTW_EXPORT(0x02161f88, &action_helper_02161f88);

u32 action_helper_0216efa8() { return 0x0u; }
BOTW_EXPORT(0x0216efa8, &action_helper_0216efa8);

u32 action_helper_0216f8f4() { return 0x0u; }
BOTW_EXPORT(0x0216f8f4, &action_helper_0216f8f4);

u32 action_helper_02171e40() { return 0x0u; }
BOTW_EXPORT(0x02171e40, &action_helper_02171e40);

u32 action_helper_02171e48() { return 0x0u; }
BOTW_EXPORT(0x02171e48, &action_helper_02171e48);

u32 action_helper_02171e50() { return 0x1u; }
BOTW_EXPORT(0x02171e50, &action_helper_02171e50);

u32 action_helper_02171e58() { return 0x0u; }
BOTW_EXPORT(0x02171e58, &action_helper_02171e58);

u32 action_helper_02171e60() { return 0x0u; }
BOTW_EXPORT(0x02171e60, &action_helper_02171e60);

u32 action_helper_02171e68() { return 0x1u; }
BOTW_EXPORT(0x02171e68, &action_helper_02171e68);

u32 action_helper_02171e74() { return 0x0u; }
BOTW_EXPORT(0x02171e74, &action_helper_02171e74);

u32 action_helper_02171e7c() { return 0x0u; }
BOTW_EXPORT(0x02171e7c, &action_helper_02171e7c);

u32 action_helper_02171e84() { return 0x1u; }
BOTW_EXPORT(0x02171e84, &action_helper_02171e84);

u32 action_helper_02171e8c() { return 0x0u; }
BOTW_EXPORT(0x02171e8c, &action_helper_02171e8c);

u32 action_helper_02171eac() { return 0x0u; }
BOTW_EXPORT(0x02171eac, &action_helper_02171eac);

u32 action_helper_02171eb4() { return 0x1u; }
BOTW_EXPORT(0x02171eb4, &action_helper_02171eb4);

u32 action_helper_02174948() { return 0x0u; }
BOTW_EXPORT(0x02174948, &action_helper_02174948);

u32 action_helper_02174950() { return 0x0u; }
BOTW_EXPORT(0x02174950, &action_helper_02174950);

u32 action_helper_02174958() { return 0x1u; }
BOTW_EXPORT(0x02174958, &action_helper_02174958);

u32 action_helper_02174960() { return 0x0u; }
BOTW_EXPORT(0x02174960, &action_helper_02174960);

u32 action_helper_02174968() { return 0x0u; }
BOTW_EXPORT(0x02174968, &action_helper_02174968);

u32 action_helper_02174970() { return 0x1u; }
BOTW_EXPORT(0x02174970, &action_helper_02174970);

u32 action_helper_0217497c() { return 0x0u; }
BOTW_EXPORT(0x0217497c, &action_helper_0217497c);

u32 action_helper_02174984() { return 0x0u; }
BOTW_EXPORT(0x02174984, &action_helper_02174984);

u32 action_helper_0217498c() { return 0x1u; }
BOTW_EXPORT(0x0217498c, &action_helper_0217498c);

u32 action_helper_02174994() { return 0x0u; }
BOTW_EXPORT(0x02174994, &action_helper_02174994);

u32 action_helper_021749b4() { return 0x0u; }
BOTW_EXPORT(0x021749b4, &action_helper_021749b4);

u32 action_helper_021749bc() { return 0x1u; }
BOTW_EXPORT(0x021749bc, &action_helper_021749bc);

u32 action_helper_02175ad4() { return 0x0u; }
BOTW_EXPORT(0x02175ad4, &action_helper_02175ad4);

u32 action_helper_02175adc() { return 0x0u; }
BOTW_EXPORT(0x02175adc, &action_helper_02175adc);

u32 action_helper_02175ae4() { return 0x1u; }
BOTW_EXPORT(0x02175ae4, &action_helper_02175ae4);

u32 action_helper_02175aec() { return 0x0u; }
BOTW_EXPORT(0x02175aec, &action_helper_02175aec);

u32 action_helper_02175af4() { return 0x0u; }
BOTW_EXPORT(0x02175af4, &action_helper_02175af4);

u32 action_helper_02175afc() { return 0x1u; }
BOTW_EXPORT(0x02175afc, &action_helper_02175afc);

u32 action_helper_02175b08() { return 0x0u; }
BOTW_EXPORT(0x02175b08, &action_helper_02175b08);

u32 action_helper_02175b10() { return 0x0u; }
BOTW_EXPORT(0x02175b10, &action_helper_02175b10);

u32 action_helper_02175b18() { return 0x1u; }
BOTW_EXPORT(0x02175b18, &action_helper_02175b18);

u32 action_helper_02175b20() { return 0x0u; }
BOTW_EXPORT(0x02175b20, &action_helper_02175b20);

u32 action_helper_02175b40() { return 0x0u; }
BOTW_EXPORT(0x02175b40, &action_helper_02175b40);

u32 action_helper_02175cd8() { return 0x1u; }
BOTW_EXPORT(0x02175cd8, &action_helper_02175cd8);

u32 action_helper_0217a5b0() { return 0x0u; }
BOTW_EXPORT(0x0217a5b0, &action_helper_0217a5b0);

u32 action_helper_0217a5b8() { return 0x0u; }
BOTW_EXPORT(0x0217a5b8, &action_helper_0217a5b8);

u32 action_helper_0217a5c0() { return 0x1u; }
BOTW_EXPORT(0x0217a5c0, &action_helper_0217a5c0);

u32 action_helper_0217a5c8() { return 0x0u; }
BOTW_EXPORT(0x0217a5c8, &action_helper_0217a5c8);

u32 action_helper_0217a5d0() { return 0x0u; }
BOTW_EXPORT(0x0217a5d0, &action_helper_0217a5d0);

u32 action_helper_0217a5d8() { return 0x1u; }
BOTW_EXPORT(0x0217a5d8, &action_helper_0217a5d8);

u32 action_helper_0217a5e4() { return 0x0u; }
BOTW_EXPORT(0x0217a5e4, &action_helper_0217a5e4);

u32 action_helper_0217a5ec() { return 0x0u; }
BOTW_EXPORT(0x0217a5ec, &action_helper_0217a5ec);

u32 action_helper_0217a5f4() { return 0x1u; }
BOTW_EXPORT(0x0217a5f4, &action_helper_0217a5f4);

u32 action_helper_0217a5fc() { return 0x0u; }
BOTW_EXPORT(0x0217a5fc, &action_helper_0217a5fc);

u32 action_helper_0217a61c() { return 0x0u; }
BOTW_EXPORT(0x0217a61c, &action_helper_0217a61c);

u32 action_helper_0217a624() { return 0x1u; }
BOTW_EXPORT(0x0217a624, &action_helper_0217a624);

u32 action_helper_0218233c(u32 arg_u0) { return (arg_u0 + 0x28u); }
BOTW_EXPORT(0x0218233c, &action_helper_0218233c);

u32 action_helper_02182570() { return 0x2000u; }
BOTW_EXPORT(0x02182570, &action_helper_02182570);

u32 action_helper_02182590() { return 0xffffffffu; }
BOTW_EXPORT(0x02182590, &action_helper_02182590);

void action_helper_02183388(u32 arg_u0) { botw::abi::call<void>(0x02183660u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x02183388, &action_helper_02183388);

u32 action_helper_02183660(u32 arg_u0) { return (arg_u0 + 0x3cu); }
BOTW_EXPORT(0x02183660, &action_helper_02183660);

u32 action_helper_02183700() { return 0x0u; }
BOTW_EXPORT(0x02183700, &action_helper_02183700);

u32 action_helper_02185be4() { return 0x0u; }
BOTW_EXPORT(0x02185be4, &action_helper_02185be4);

u32 action_helper_0218645c(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x0218645c, &action_helper_0218645c);

u32 action_helper_02186468(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x02186468, &action_helper_02186468);

u32 action_helper_02187740() { return 0x0u; }
BOTW_EXPORT(0x02187740, &action_helper_02187740);

u32 action_helper_02187fbc(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x02187fbc, &action_helper_02187fbc);

u32 action_helper_02188818() { return 0x0u; }
BOTW_EXPORT(0x02188818, &action_helper_02188818);

u32 action_helper_02188820(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x02188820, &action_helper_02188820);

u32 action_helper_021cdd18(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x021cdd18, &action_helper_021cdd18);

void action_helper_021d0a30(void* arg_p0, u32 arg_u1) {
    detail::writeField<u8>(arg_p0, 0x18, static_cast<u8>(arg_u1));
}
BOTW_EXPORT(0x021d0a30, &action_helper_021d0a30);

u32 action_helper_021d0d20(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x02de0730u, val_1);
}
BOTW_EXPORT(0x021d0d20, &action_helper_021d0d20);

u32 action_helper_021d1d9c() { return 0x0u; }
BOTW_EXPORT(0x021d1d9c, &action_helper_021d1d9c);

u32 action_helper_021d7f74() { return 0x0u; }
BOTW_EXPORT(0x021d7f74, &action_helper_021d7f74);

u32 action_helper_021d7f7c() { return 0x0u; }
BOTW_EXPORT(0x021d7f7c, &action_helper_021d7f7c);

u32 action_helper_021d7f84() { return 0x1u; }
BOTW_EXPORT(0x021d7f84, &action_helper_021d7f84);

u32 action_helper_021d7f8c() { return 0x0u; }
BOTW_EXPORT(0x021d7f8c, &action_helper_021d7f8c);

u32 action_helper_021d7f94() { return 0x0u; }
BOTW_EXPORT(0x021d7f94, &action_helper_021d7f94);

u32 action_helper_021d7f9c() { return 0x1u; }
BOTW_EXPORT(0x021d7f9c, &action_helper_021d7f9c);

u32 action_helper_021d7fa8() { return 0x0u; }
BOTW_EXPORT(0x021d7fa8, &action_helper_021d7fa8);

u32 action_helper_021d7fb0() { return 0x0u; }
BOTW_EXPORT(0x021d7fb0, &action_helper_021d7fb0);

u32 action_helper_021d7fb8() { return 0x1u; }
BOTW_EXPORT(0x021d7fb8, &action_helper_021d7fb8);

u32 action_helper_021d7fc0() { return 0x0u; }
BOTW_EXPORT(0x021d7fc0, &action_helper_021d7fc0);

u32 action_helper_021d7fe0() { return 0x0u; }
BOTW_EXPORT(0x021d7fe0, &action_helper_021d7fe0);

u32 action_helper_021d7fe8() { return 0x1u; }
BOTW_EXPORT(0x021d7fe8, &action_helper_021d7fe8);

u32 action_helper_021da624() { return 0x1u; }
BOTW_EXPORT(0x021da624, &action_helper_021da624);

u32 action_helper_021dac5c() { return 0x0u; }
BOTW_EXPORT(0x021dac5c, &action_helper_021dac5c);

u32 action_helper_021db56c() { return 0x0u; }
BOTW_EXPORT(0x021db56c, &action_helper_021db56c);

u32 action_helper_021db574() { return 0x0u; }
BOTW_EXPORT(0x021db574, &action_helper_021db574);

u32 action_helper_021db57c() { return 0x1u; }
BOTW_EXPORT(0x021db57c, &action_helper_021db57c);

u32 action_helper_021db584() { return 0x0u; }
BOTW_EXPORT(0x021db584, &action_helper_021db584);

u32 action_helper_021db58c() { return 0x0u; }
BOTW_EXPORT(0x021db58c, &action_helper_021db58c);

u32 action_helper_021db594() { return 0x1u; }
BOTW_EXPORT(0x021db594, &action_helper_021db594);

u32 action_helper_021db5a0() { return 0x0u; }
BOTW_EXPORT(0x021db5a0, &action_helper_021db5a0);

u32 action_helper_021db5a8() { return 0x0u; }
BOTW_EXPORT(0x021db5a8, &action_helper_021db5a8);

u32 action_helper_021db5b0() { return 0x1u; }
BOTW_EXPORT(0x021db5b0, &action_helper_021db5b0);

u32 action_helper_021db5b8() { return 0x0u; }
BOTW_EXPORT(0x021db5b8, &action_helper_021db5b8);

u32 action_helper_021db5d8() { return 0x0u; }
BOTW_EXPORT(0x021db5d8, &action_helper_021db5d8);

u32 action_helper_021db770() { return 0x1u; }
BOTW_EXPORT(0x021db770, &action_helper_021db770);

u32 action_helper_021dd068() { return 0x0u; }
BOTW_EXPORT(0x021dd068, &action_helper_021dd068);

u32 action_helper_021e54fc() { return 0x1u; }
BOTW_EXPORT(0x021e54fc, &action_helper_021e54fc);

u32 action_helper_021e74c0() { return 0x1u; }
BOTW_EXPORT(0x021e74c0, &action_helper_021e74c0);

u32 action_helper_021e7978() { return 0x1u; }
BOTW_EXPORT(0x021e7978, &action_helper_021e7978);

u32 action_helper_021eb31c() { return 0x0u; }
BOTW_EXPORT(0x021eb31c, &action_helper_021eb31c);

u32 action_helper_021eb324() { return 0x0u; }
BOTW_EXPORT(0x021eb324, &action_helper_021eb324);

u32 action_helper_021eb32c() { return 0x1u; }
BOTW_EXPORT(0x021eb32c, &action_helper_021eb32c);

u32 action_helper_021eb334() { return 0x0u; }
BOTW_EXPORT(0x021eb334, &action_helper_021eb334);

u32 action_helper_021eb33c() { return 0x0u; }
BOTW_EXPORT(0x021eb33c, &action_helper_021eb33c);

u32 action_helper_021eb344() { return 0x1u; }
BOTW_EXPORT(0x021eb344, &action_helper_021eb344);

u32 action_helper_021eb350() { return 0x0u; }
BOTW_EXPORT(0x021eb350, &action_helper_021eb350);

u32 action_helper_021eb358() { return 0x0u; }
BOTW_EXPORT(0x021eb358, &action_helper_021eb358);

u32 action_helper_021eb360() { return 0x1u; }
BOTW_EXPORT(0x021eb360, &action_helper_021eb360);

u32 action_helper_021eb368() { return 0x0u; }
BOTW_EXPORT(0x021eb368, &action_helper_021eb368);

u32 action_helper_021eb388() { return 0x0u; }
BOTW_EXPORT(0x021eb388, &action_helper_021eb388);

u32 action_helper_021eb390() { return 0x1u; }
BOTW_EXPORT(0x021eb390, &action_helper_021eb390);

u32 action_helper_021eb454() { return 0x0u; }
BOTW_EXPORT(0x021eb454, &action_helper_021eb454);

u32 action_helper_021eda84() { return 0x0u; }
BOTW_EXPORT(0x021eda84, &action_helper_021eda84);

u32 action_helper_021f9cb8() { return 0x1u; }
BOTW_EXPORT(0x021f9cb8, &action_helper_021f9cb8);

u32 action_helper_021fb8e0(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xa8);
    return static_cast<u32>(flag_1);
}
BOTW_EXPORT(0x021fb8e0, &action_helper_021fb8e0);

u32 action_helper_02202d38() { return 0x1u; }
BOTW_EXPORT(0x02202d38, &action_helper_02202d38);

u32 action_helper_022090c0(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x022090c0, &action_helper_022090c0);

u32 action_helper_0220d544() { return 0x0u; }
BOTW_EXPORT(0x0220d544, &action_helper_0220d544);

u32 action_helper_02210ce0() { return 0x1u; }
BOTW_EXPORT(0x02210ce0, &action_helper_02210ce0);

u32 action_helper_02210e70() { return 0x0u; }
BOTW_EXPORT(0x02210e70, &action_helper_02210e70);

u32 action_helper_02216d4c() { return 0x1u; }
BOTW_EXPORT(0x02216d4c, &action_helper_02216d4c);

u32 action_helper_02217124() { return 0x1u; }
BOTW_EXPORT(0x02217124, &action_helper_02217124);

u32 action_helper_022180d4() { return 0x1u; }
BOTW_EXPORT(0x022180d4, &action_helper_022180d4);

u32 action_helper_02218400() { return 0x1u; }
BOTW_EXPORT(0x02218400, &action_helper_02218400);

u32 action_helper_0222545c() { return 0x1u; }
BOTW_EXPORT(0x0222545c, &action_helper_0222545c);

u32 action_helper_02225474() { return 0x1u; }
BOTW_EXPORT(0x02225474, &action_helper_02225474);

u32 action_helper_02225c90() { return 0x0u; }
BOTW_EXPORT(0x02225c90, &action_helper_02225c90);

u32 action_helper_02227b08() { return 0x1u; }
BOTW_EXPORT(0x02227b08, &action_helper_02227b08);

void action_helper_02227ee4(u32 arg_u0) { botw::abi::call<void>(0x02b7f35cu, (arg_u0 + 0x10u)); }
BOTW_EXPORT(0x02227ee4, &action_helper_02227ee4);

u32 action_helper_02228fa0() { return 0x0u; }
BOTW_EXPORT(0x02228fa0, &action_helper_02228fa0);

u32 action_helper_0222b5e4() { return 0x1u; }
BOTW_EXPORT(0x0222b5e4, &action_helper_0222b5e4);

u32 action_helper_0222b5ec() { return 0x0u; }
BOTW_EXPORT(0x0222b5ec, &action_helper_0222b5ec);

u32 action_helper_0222e4c8() { return 0x0u; }
BOTW_EXPORT(0x0222e4c8, &action_helper_0222e4c8);

u32 action_helper_0222ef9c() { return 0x0u; }
BOTW_EXPORT(0x0222ef9c, &action_helper_0222ef9c);

f32 action_helper_0222f0e4(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0xac);
    return fval_1;
}
BOTW_EXPORT(0x0222f0e4, &action_helper_0222f0e4);

u32 action_helper_0222f95c() { return 0x0u; }
BOTW_EXPORT(0x0222f95c, &action_helper_0222f95c);

u32 action_helper_0223087c() { return 0x0u; }
BOTW_EXPORT(0x0223087c, &action_helper_0223087c);

u32 action_helper_02231524() { return 0x0u; }
BOTW_EXPORT(0x02231524, &action_helper_02231524);

u32 action_helper_0223e5b0(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x0223e5b0, &action_helper_0223e5b0);

u32 action_helper_022465e0() { return 0x1u; }
BOTW_EXPORT(0x022465e0, &action_helper_022465e0);

u32 action_helper_02247c44(u32 arg_u0) { return (arg_u0 + 0x24u); }
BOTW_EXPORT(0x02247c44, &action_helper_02247c44);

u32 action_helper_0224af2c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    return val_1;
}
BOTW_EXPORT(0x0224af2c, &action_helper_0224af2c);

u32 action_helper_0224c5b8() { return 0x1u; }
BOTW_EXPORT(0x0224c5b8, &action_helper_0224c5b8);

u32 action_helper_0225116c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return botw::abi::call<u32>(0x029586f0u, val_1);
}
BOTW_EXPORT(0x0225116c, &action_helper_0225116c);

u32 action_helper_022595c4() { return 0x0u; }
BOTW_EXPORT(0x022595c4, &action_helper_022595c4);

u32 action_helper_022595cc() { return 0x0u; }
BOTW_EXPORT(0x022595cc, &action_helper_022595cc);

u32 action_helper_022595d4() { return 0x1u; }
BOTW_EXPORT(0x022595d4, &action_helper_022595d4);

u32 action_helper_022595dc() { return 0x0u; }
BOTW_EXPORT(0x022595dc, &action_helper_022595dc);

u32 action_helper_022595e4() { return 0x0u; }
BOTW_EXPORT(0x022595e4, &action_helper_022595e4);

u32 action_helper_022595ec() { return 0x1u; }
BOTW_EXPORT(0x022595ec, &action_helper_022595ec);

u32 action_helper_022595f8() { return 0x0u; }
BOTW_EXPORT(0x022595f8, &action_helper_022595f8);

u32 action_helper_02259600() { return 0x0u; }
BOTW_EXPORT(0x02259600, &action_helper_02259600);

u32 action_helper_02259608() { return 0x1u; }
BOTW_EXPORT(0x02259608, &action_helper_02259608);

u32 action_helper_02259610() { return 0x0u; }
BOTW_EXPORT(0x02259610, &action_helper_02259610);

u32 action_helper_02259630() { return 0x0u; }
BOTW_EXPORT(0x02259630, &action_helper_02259630);

u32 action_helper_02259638() { return 0x1u; }
BOTW_EXPORT(0x02259638, &action_helper_02259638);

u32 action_helper_0225e208() { return 0x1u; }
BOTW_EXPORT(0x0225e208, &action_helper_0225e208);

u32 action_helper_0225e294() { return 0x0u; }
BOTW_EXPORT(0x0225e294, &action_helper_0225e294);

u32 action_helper_0225e29c() { return 0x0u; }
BOTW_EXPORT(0x0225e29c, &action_helper_0225e29c);

u32 action_helper_0225e2a4() { return 0x1u; }
BOTW_EXPORT(0x0225e2a4, &action_helper_0225e2a4);

u32 action_helper_0225e2ac() { return 0x0u; }
BOTW_EXPORT(0x0225e2ac, &action_helper_0225e2ac);

u32 action_helper_0225e2b4() { return 0x0u; }
BOTW_EXPORT(0x0225e2b4, &action_helper_0225e2b4);

u32 action_helper_0225e2bc() { return 0x1u; }
BOTW_EXPORT(0x0225e2bc, &action_helper_0225e2bc);

u32 action_helper_0225e2c8() { return 0x0u; }
BOTW_EXPORT(0x0225e2c8, &action_helper_0225e2c8);

u32 action_helper_0225e2d0() { return 0x0u; }
BOTW_EXPORT(0x0225e2d0, &action_helper_0225e2d0);

u32 action_helper_0225e2d8() { return 0x1u; }
BOTW_EXPORT(0x0225e2d8, &action_helper_0225e2d8);

u32 action_helper_0225e2e0() { return 0x0u; }
BOTW_EXPORT(0x0225e2e0, &action_helper_0225e2e0);

u32 action_helper_0225e300() { return 0x0u; }
BOTW_EXPORT(0x0225e300, &action_helper_0225e300);

u32 action_helper_0225e308() { return 0x1u; }
BOTW_EXPORT(0x0225e308, &action_helper_0225e308);

void action_helper_0225ead4(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x02b2d218u, (arg_u0 + 0x1b0u), arg_u1);
}
BOTW_EXPORT(0x0225ead4, &action_helper_0225ead4);

void action_helper_0225eadc(u32 arg_u0) { botw::abi::call<void>(0x02b2d26cu, (arg_u0 + 0x1b0u)); }
BOTW_EXPORT(0x0225eadc, &action_helper_0225eadc);

void action_helper_0225eebc(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x02b2cf68u, (arg_u0 + 0x1b0u), arg_u1);
}
BOTW_EXPORT(0x0225eebc, &action_helper_0225eebc);

void action_helper_0225eec4(u32 arg_u0) { botw::abi::call<void>(0x02b2d0e0u, (arg_u0 + 0x1b0u)); }
BOTW_EXPORT(0x0225eec4, &action_helper_0225eec4);

u32 action_helper_022639d4(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x022639d4, &action_helper_022639d4);

u32 action_helper_0226927c() { return 0x1u; }
BOTW_EXPORT(0x0226927c, &action_helper_0226927c);

u32 action_helper_0226973c() { return 0x1u; }
BOTW_EXPORT(0x0226973c, &action_helper_0226973c);

u32 action_helper_0226a09c() { return 0x1u; }
BOTW_EXPORT(0x0226a09c, &action_helper_0226a09c);

u32 action_helper_0226b518() { return 0x1u; }
BOTW_EXPORT(0x0226b518, &action_helper_0226b518);

void action_helper_0226d2c0(void* arg_p0, f32 arg_f0) {
    detail::writeField<f32>(arg_p0, 0xd4, arg_f0);
}
BOTW_EXPORT(0x0226d2c0, &action_helper_0226d2c0);

u32 action_helper_0226fa3c() { return 0x1u; }
BOTW_EXPORT(0x0226fa3c, &action_helper_0226fa3c);

u32 action_helper_02271140() { return 0xffffffffu; }
BOTW_EXPORT(0x02271140, &action_helper_02271140);

u32 action_helper_02271ed0() { return 0x1u; }
BOTW_EXPORT(0x02271ed0, &action_helper_02271ed0);

f32 action_helper_022740f8(void* arg_p0) {
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x34);
    return fval_1;
}
BOTW_EXPORT(0x022740f8, &action_helper_022740f8);

u32 action_helper_02277dac(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x02277dac, &action_helper_02277dac);

u32 action_helper_022799a8() { return 0x1u; }
BOTW_EXPORT(0x022799a8, &action_helper_022799a8);

u32 action_helper_02279e64() { return 0x1u; }
BOTW_EXPORT(0x02279e64, &action_helper_02279e64);

u32 action_helper_0227ab8c(u32 arg_u0) { return (arg_u0 + 0x38u); }
BOTW_EXPORT(0x0227ab8c, &action_helper_0227ab8c);

u32 action_helper_0227aba4() { return 0x1u; }
BOTW_EXPORT(0x0227aba4, &action_helper_0227aba4);

u32 action_helper_0227cc48() { return 0x1u; }
BOTW_EXPORT(0x0227cc48, &action_helper_0227cc48);

u32 action_helper_0227ea60(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x0227ea60, &action_helper_0227ea60);

u32 action_helper_02281d3c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x6c);
    return val_1;
}
BOTW_EXPORT(0x02281d3c, &action_helper_02281d3c);

u32 action_helper_02289ccc(u32 arg_u0, void* arg_p1) {
    (void)arg_u0;
    u8 flag_1 = detail::readField<u8>(arg_p1, 0x1b8);
    return static_cast<u32>(flag_1);
}
BOTW_EXPORT(0x02289ccc, &action_helper_02289ccc);

u32 action_helper_02294a50(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    return val_1;
}
BOTW_EXPORT(0x02294a50, &action_helper_02294a50);

u32 action_helper_022970f0() { return 0x0u; }
BOTW_EXPORT(0x022970f0, &action_helper_022970f0);

u32 action_helper_02297638(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x02297638, &action_helper_02297638);

u32 action_helper_02297c00(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x02297c00, &action_helper_02297c00);

u32 action_helper_022980cc() { return 0x1u; }
BOTW_EXPORT(0x022980cc, &action_helper_022980cc);

u32 action_helper_022988a4() { return 0x0u; }
BOTW_EXPORT(0x022988a4, &action_helper_022988a4);

u32 action_helper_022988ac() { return 0x0u; }
BOTW_EXPORT(0x022988ac, &action_helper_022988ac);

u32 action_helper_022988b4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    return val_1;
}
BOTW_EXPORT(0x022988b4, &action_helper_022988b4);

u32 action_helper_02299e2c() { return 0x0u; }
BOTW_EXPORT(0x02299e2c, &action_helper_02299e2c);

u32 action_helper_02299e34(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x02299e34, &action_helper_02299e34);

u32 action_helper_0229a34c() { return 0x0u; }
BOTW_EXPORT(0x0229a34c, &action_helper_0229a34c);

u32 action_helper_0229a354() { return 0x0u; }
BOTW_EXPORT(0x0229a354, &action_helper_0229a354);

u32 action_helper_0229a35c() { return 0x1u; }
BOTW_EXPORT(0x0229a35c, &action_helper_0229a35c);

u32 action_helper_0229a364() { return 0x0u; }
BOTW_EXPORT(0x0229a364, &action_helper_0229a364);

u32 action_helper_0229a36c() { return 0x0u; }
BOTW_EXPORT(0x0229a36c, &action_helper_0229a36c);

u32 action_helper_0229a374() { return 0x1u; }
BOTW_EXPORT(0x0229a374, &action_helper_0229a374);

u32 action_helper_0229a380() { return 0x0u; }
BOTW_EXPORT(0x0229a380, &action_helper_0229a380);

u32 action_helper_0229a388() { return 0x0u; }
BOTW_EXPORT(0x0229a388, &action_helper_0229a388);

u32 action_helper_0229a390() { return 0x1u; }
BOTW_EXPORT(0x0229a390, &action_helper_0229a390);

u32 action_helper_0229a398() { return 0x0u; }
BOTW_EXPORT(0x0229a398, &action_helper_0229a398);

u32 action_helper_0229a3b8() { return 0x0u; }
BOTW_EXPORT(0x0229a3b8, &action_helper_0229a3b8);

u32 action_helper_0229a3c0() { return 0x1u; }
BOTW_EXPORT(0x0229a3c0, &action_helper_0229a3c0);

u32 action_helper_0229ac90() { return 0x0u; }
BOTW_EXPORT(0x0229ac90, &action_helper_0229ac90);

u32 action_helper_0229af3c() { return 0x0u; }
BOTW_EXPORT(0x0229af3c, &action_helper_0229af3c);

u32 action_helper_0229af44() { return 0x0u; }
BOTW_EXPORT(0x0229af44, &action_helper_0229af44);

u32 action_helper_0229af4c() { return 0x1u; }
BOTW_EXPORT(0x0229af4c, &action_helper_0229af4c);

u32 action_helper_0229af54() { return 0x0u; }
BOTW_EXPORT(0x0229af54, &action_helper_0229af54);

u32 action_helper_0229af5c() { return 0x0u; }
BOTW_EXPORT(0x0229af5c, &action_helper_0229af5c);

u32 action_helper_0229af64() { return 0x1u; }
BOTW_EXPORT(0x0229af64, &action_helper_0229af64);

u32 action_helper_0229af70() { return 0x0u; }
BOTW_EXPORT(0x0229af70, &action_helper_0229af70);

u32 action_helper_0229af78() { return 0x0u; }
BOTW_EXPORT(0x0229af78, &action_helper_0229af78);

u32 action_helper_0229af80() { return 0x1u; }
BOTW_EXPORT(0x0229af80, &action_helper_0229af80);

u32 action_helper_0229af88() { return 0x0u; }
BOTW_EXPORT(0x0229af88, &action_helper_0229af88);

u32 action_helper_0229afa8() { return 0x0u; }
BOTW_EXPORT(0x0229afa8, &action_helper_0229afa8);

u32 action_helper_0229afb0() { return 0x1u; }
BOTW_EXPORT(0x0229afb0, &action_helper_0229afb0);

u32 action_helper_0229b17c() { return 0x0u; }
BOTW_EXPORT(0x0229b17c, &action_helper_0229b17c);

u32 action_helper_0229b184() { return 0x0u; }
BOTW_EXPORT(0x0229b184, &action_helper_0229b184);

u32 action_helper_0229b18c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    return val_1;
}
BOTW_EXPORT(0x0229b18c, &action_helper_0229b18c);

u32 action_helper_0229c538() { return 0x0u; }
BOTW_EXPORT(0x0229c538, &action_helper_0229c538);

u32 action_helper_0229caa4() { return 0x0u; }
BOTW_EXPORT(0x0229caa4, &action_helper_0229caa4);

u32 action_helper_0229caac(u32 arg_u0) { return (arg_u0 + 0x10u); }
BOTW_EXPORT(0x0229caac, &action_helper_0229caac);

u32 action_helper_022a03a0() { return 0x0u; }
BOTW_EXPORT(0x022a03a0, &action_helper_022a03a0);

u32 action_helper_022a03a8() { return 0x0u; }
BOTW_EXPORT(0x022a03a8, &action_helper_022a03a8);

u32 action_helper_022a03b0() { return 0x1u; }
BOTW_EXPORT(0x022a03b0, &action_helper_022a03b0);

u32 action_helper_022a03b8() { return 0x0u; }
BOTW_EXPORT(0x022a03b8, &action_helper_022a03b8);

u32 action_helper_022a03c0() { return 0x0u; }
BOTW_EXPORT(0x022a03c0, &action_helper_022a03c0);

u32 action_helper_022a03c8() { return 0x1u; }
BOTW_EXPORT(0x022a03c8, &action_helper_022a03c8);

u32 action_helper_022a03d4() { return 0x0u; }
BOTW_EXPORT(0x022a03d4, &action_helper_022a03d4);

u32 action_helper_022a03dc() { return 0x0u; }
BOTW_EXPORT(0x022a03dc, &action_helper_022a03dc);

u32 action_helper_022a03e4() { return 0x1u; }
BOTW_EXPORT(0x022a03e4, &action_helper_022a03e4);

u32 action_helper_022a03ec() { return 0x0u; }
BOTW_EXPORT(0x022a03ec, &action_helper_022a03ec);

u32 action_helper_022a040c() { return 0x0u; }
BOTW_EXPORT(0x022a040c, &action_helper_022a040c);

u32 action_helper_022a0414() { return 0x1u; }
BOTW_EXPORT(0x022a0414, &action_helper_022a0414);

u32 action_helper_022a1108() { return 0x1u; }
BOTW_EXPORT(0x022a1108, &action_helper_022a1108);

u32 action_helper_022a20b8() { return 0x0u; }
BOTW_EXPORT(0x022a20b8, &action_helper_022a20b8);

u32 action_helper_022a20c0() { return 0x0u; }
BOTW_EXPORT(0x022a20c0, &action_helper_022a20c0);

u32 action_helper_022a20c8() { return 0x1u; }
BOTW_EXPORT(0x022a20c8, &action_helper_022a20c8);

u32 action_helper_022a20d0() { return 0x0u; }
BOTW_EXPORT(0x022a20d0, &action_helper_022a20d0);

u32 action_helper_022a20d8() { return 0x0u; }
BOTW_EXPORT(0x022a20d8, &action_helper_022a20d8);

u32 action_helper_022a20e0() { return 0x1u; }
BOTW_EXPORT(0x022a20e0, &action_helper_022a20e0);

u32 action_helper_022a20ec() { return 0x0u; }
BOTW_EXPORT(0x022a20ec, &action_helper_022a20ec);

u32 action_helper_022a20f4() { return 0x0u; }
BOTW_EXPORT(0x022a20f4, &action_helper_022a20f4);

u32 action_helper_022a20fc() { return 0x1u; }
BOTW_EXPORT(0x022a20fc, &action_helper_022a20fc);

u32 action_helper_022a2104() { return 0x0u; }
BOTW_EXPORT(0x022a2104, &action_helper_022a2104);

u32 action_helper_022a2124() { return 0x0u; }
BOTW_EXPORT(0x022a2124, &action_helper_022a2124);

u32 action_helper_022a212c() { return 0x1u; }
BOTW_EXPORT(0x022a212c, &action_helper_022a212c);

u32 action_helper_022a3ba8() { return 0x1u; }
BOTW_EXPORT(0x022a3ba8, &action_helper_022a3ba8);

u32 action_helper_022a3bc0() { return 0x1u; }
BOTW_EXPORT(0x022a3bc0, &action_helper_022a3bc0);

u32 action_helper_022a5fcc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    return val_1;
}
BOTW_EXPORT(0x022a5fcc, &action_helper_022a5fcc);

u32 action_helper_022a5fd4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x3c);
    return val_1;
}
BOTW_EXPORT(0x022a5fd4, &action_helper_022a5fd4);

u32 action_helper_022c1714() { return 0x0u; }
BOTW_EXPORT(0x022c1714, &action_helper_022c1714);

u32 action_helper_022c171c() { return 0x0u; }
BOTW_EXPORT(0x022c171c, &action_helper_022c171c);

u32 action_helper_022c1724() { return 0x1u; }
BOTW_EXPORT(0x022c1724, &action_helper_022c1724);

u32 action_helper_022c172c() { return 0x0u; }
BOTW_EXPORT(0x022c172c, &action_helper_022c172c);

u32 action_helper_022c1734() { return 0x0u; }
BOTW_EXPORT(0x022c1734, &action_helper_022c1734);

u32 action_helper_022c173c() { return 0x1u; }
BOTW_EXPORT(0x022c173c, &action_helper_022c173c);

u32 action_helper_022c1748() { return 0x0u; }
BOTW_EXPORT(0x022c1748, &action_helper_022c1748);

u32 action_helper_022c1750() { return 0x0u; }
BOTW_EXPORT(0x022c1750, &action_helper_022c1750);

u32 action_helper_022c1758() { return 0x1u; }
BOTW_EXPORT(0x022c1758, &action_helper_022c1758);

u32 action_helper_022c1760() { return 0x0u; }
BOTW_EXPORT(0x022c1760, &action_helper_022c1760);

u32 action_helper_022c1780() { return 0x0u; }
BOTW_EXPORT(0x022c1780, &action_helper_022c1780);

u32 action_helper_022c1918() { return 0x1u; }
BOTW_EXPORT(0x022c1918, &action_helper_022c1918);

u32 action_helper_022c19dc() { return 0x1u; }
BOTW_EXPORT(0x022c19dc, &action_helper_022c19dc);

u32 action_helper_022c19e4() { return 0x1u; }
BOTW_EXPORT(0x022c19e4, &action_helper_022c19e4);

u32 action_helper_022c19ec() { return 0x1u; }
BOTW_EXPORT(0x022c19ec, &action_helper_022c19ec);

u32 action_helper_022c22ac() { return 0x1u; }
BOTW_EXPORT(0x022c22ac, &action_helper_022c22ac);

u32 action_helper_022c22b4() { return 0x1u; }
BOTW_EXPORT(0x022c22b4, &action_helper_022c22b4);

u32 action_helper_022c22bc() { return 0x1u; }
BOTW_EXPORT(0x022c22bc, &action_helper_022c22bc);

u32 action_helper_022c52d0() { return 0x1u; }
BOTW_EXPORT(0x022c52d0, &action_helper_022c52d0);

u32 action_helper_022c5478() { return 0x0u; }
BOTW_EXPORT(0x022c5478, &action_helper_022c5478);

u32 action_helper_022c5480() { return 0x0u; }
BOTW_EXPORT(0x022c5480, &action_helper_022c5480);

u32 action_helper_022c5488() { return 0x1u; }
BOTW_EXPORT(0x022c5488, &action_helper_022c5488);

u32 action_helper_022c5490() { return 0x1u; }
BOTW_EXPORT(0x022c5490, &action_helper_022c5490);

u32 action_helper_022c549c() { return 0x0u; }
BOTW_EXPORT(0x022c549c, &action_helper_022c549c);

u32 action_helper_022c54a4() { return 0x0u; }
BOTW_EXPORT(0x022c54a4, &action_helper_022c54a4);

u32 action_helper_022c54ac() { return 0x1u; }
BOTW_EXPORT(0x022c54ac, &action_helper_022c54ac);

u32 action_helper_022c54b8() { return 0x0u; }
BOTW_EXPORT(0x022c54b8, &action_helper_022c54b8);

u32 action_helper_022c54c0() { return 0x0u; }
BOTW_EXPORT(0x022c54c0, &action_helper_022c54c0);

u32 action_helper_022c54c8() { return 0x1u; }
BOTW_EXPORT(0x022c54c8, &action_helper_022c54c8);

u32 action_helper_022c54d0() { return 0x0u; }
BOTW_EXPORT(0x022c54d0, &action_helper_022c54d0);

u32 action_helper_022c54f0() { return 0x0u; }
BOTW_EXPORT(0x022c54f0, &action_helper_022c54f0);

u32 action_helper_022c54f8() { return 0x1u; }
BOTW_EXPORT(0x022c54f8, &action_helper_022c54f8);

u32 action_helper_022c5504() { return 0x1u; }
BOTW_EXPORT(0x022c5504, &action_helper_022c5504);

u32 action_helper_022c5658() { return 0x1u; }
BOTW_EXPORT(0x022c5658, &action_helper_022c5658);

u32 action_helper_022c58f4() { return 0x0u; }
BOTW_EXPORT(0x022c58f4, &action_helper_022c58f4);

u32 action_helper_022c58fc() { return 0x0u; }
BOTW_EXPORT(0x022c58fc, &action_helper_022c58fc);

u32 action_helper_022c5904() { return 0x1u; }
BOTW_EXPORT(0x022c5904, &action_helper_022c5904);

u32 action_helper_022c590c() { return 0x0u; }
BOTW_EXPORT(0x022c590c, &action_helper_022c590c);

u32 action_helper_022c5914() { return 0x0u; }
BOTW_EXPORT(0x022c5914, &action_helper_022c5914);

u32 action_helper_022c591c() { return 0x1u; }
BOTW_EXPORT(0x022c591c, &action_helper_022c591c);

u32 action_helper_022c5928() { return 0x0u; }
BOTW_EXPORT(0x022c5928, &action_helper_022c5928);

u32 action_helper_022c5930() { return 0x0u; }
BOTW_EXPORT(0x022c5930, &action_helper_022c5930);

u32 action_helper_022c5938() { return 0x1u; }
BOTW_EXPORT(0x022c5938, &action_helper_022c5938);

u32 action_helper_022c5940() { return 0x0u; }
BOTW_EXPORT(0x022c5940, &action_helper_022c5940);

u32 action_helper_022c5960() { return 0x0u; }
BOTW_EXPORT(0x022c5960, &action_helper_022c5960);
} // namespace uking::action
