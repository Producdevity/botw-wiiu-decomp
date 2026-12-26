// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_0227e9e0(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x84, 0x1006b8b8u);
        botw::abi::call<void>(0x03177798u, arg_p0);
        botw::abi::call<void>(0x03176280u, detail::addOffset(arg_p0, 0x10), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x0227e9e0, &action_helper_0227e9e0);

void action_helper_022a1e88(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02443aa4u, (arg_u0 + 0x24u), 0x2u);
        if (arg_u0 == 0x0u) {
        } else {
            botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022a1e88, &action_helper_022a1e88);

void action_helper_022b4ac0(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0420cd64u, arg_u0, 0x8u, 0x8u, 0x22b4a80u, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022b4ac0, &action_helper_022b4ac0);

void action_helper_022c1150(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x2c);
        botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_3 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(arg_p0, 0x5c));
    }
}
BOTW_EXPORT(0x022c1150, &action_helper_022c1150);

void action_helper_023770cc(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0420cd64u, arg_u0, 0x4u, 0x8u, 0x23770b8u, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x023770cc, &action_helper_023770cc);

void action_helper_023b74b0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        f32 fval_3 = detail::readField<f32>(arg_p0, 0x28);
        botw::abi::call<void>(0x03448b44u, res_2, static_cast<f32>(fval_3 * 30.0f));
        botw::abi::call<void>(0x02b63230u, res_2, detail::addOffset(arg_p0, 0x7c));
    }
}
BOTW_EXPORT(0x023b74b0, &action_helper_023b74b0);

void action_helper_023c5304(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd0);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (!(static_cast<u32>(flag_3) == static_cast<u32>(gflag_2))) {
        u8 flag_4 = detail::readField<u8>(arg_p0, 0xde);
        if (!(static_cast<u32>(flag_4) == 0x0u)) {
            u32 res_5 = botw::abi::call<u32>(0x0383f578u, detail::addOffset(arg_p0, 0x104), 0x1u);
            if (!(res_5 == 0x0u)) {
                botw::abi::call<void>(0x0383f67cu, detail::addOffset(arg_p0, 0x104));
            }
        }
    }
}
BOTW_EXPORT(0x023c5304, &action_helper_023c5304);

void action_helper_023d6ef0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_1, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x44);
}
BOTW_EXPORT(0x023d6ef0, &action_helper_023d6ef0);

void action_helper_023dae9c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u8>(stack_buf.ptr(), 0x30, static_cast<u8>(0x0u));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, 0xffffffffu);
    detail::writeField<f32>(stack_buf.ptr(), 0x14, 1.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1u);
    detail::writeField<u8>(stack_buf.ptr(), 0x1c, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x0u);
    detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1u);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, 0x1u);
    botw::abi::call<void>(0x0294cbccu, val_1, 0x0u, detail::addOffset(stack_buf.ptr(), 0x8));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x44);
}
BOTW_EXPORT(0x023dae9c, &action_helper_023dae9c);

void action_helper_02407520(void* arg_p0, void* arg_p1, u32 arg_u2, u32 arg_u3) {
    detail::vcallAt<void>(arg_p1, 0x1c, 0xdc, arg_u2);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02959f64u, arg_u3, val_2, arg_p1);
}
BOTW_EXPORT(0x02407520, &action_helper_02407520);

void action_helper_02411500(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!(arg_u0 == 0x0u)) {
            botw::abi::call<void>(0x02b61568u, (arg_u0 + 0x2cu), 0x2u);
            botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02411500, &action_helper_02411500);

void action_helper_02b9b334(void* arg_p0) {
    f32 fres_1 = botw::abi::call<f32>(0x02b98940u, arg_p0);
    f32 fres_2 = botw::abi::call<f32>(0x02c037e4u, detail::addOffset(arg_p0, 0x10), 0.600000024f);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x100);
    detail::writeField<f32>(
        arg_p0, 0x100,
        static_cast<f32>(std::fma(static_cast<f64>(static_cast<f32>(fres_1 - fval_3)),
                                  static_cast<f64>(fres_2), static_cast<f64>(fval_3))));
}
BOTW_EXPORT(0x02b9b334, &action_helper_02b9b334);

void action_helper_02bd638c(void* arg_p0) {
    botw::abi::call<void>(0x02dbc4c8u, detail::addOffset(arg_p0, 0x28));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(arg_p0, 0x104));
    detail::writeField<f32>(arg_p0, 0x114, 0.0f);
    detail::writeField<f32>(arg_p0, 0x118, 0.0f);
    detail::writeField<f32>(arg_p0, 0x110, 0.0f);
    u32 res_3 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(arg_p0, 0x10));
    if (!(res_3 == 0x0u)) {
        u16 hval_4 = detail::readField<u16>(detail::globalPtr(res_3), 0xcac);
        detail::writeField<u16>(detail::globalPtr(res_3), 0xcac,
                                static_cast<u16>((static_cast<u32>(hval_4) & 0xfffffffeu)));
    }
}
BOTW_EXPORT(0x02bd638c, &action_helper_02bd638c);

u32 action_helper_02bd6408(u32 arg_u0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x02bd63f4u, arg_u0, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 res_3 = botw::abi::call<u32>(0x0378daccu, (arg_u0 + 0x104u),
                                     detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378dc60u, (arg_u0 + 0x104u), detail::addOffset(stack_buf.ptr(), 0x8));
    botw::abi::call<void>(0x0378da14u, detail::addOffset(stack_buf.ptr(), 0x8));
    return ((res_3 ^ 0x1u) & 0xffu);
}
BOTW_EXPORT(0x02bd6408, &action_helper_02bd6408);

void action_helper_02cc7dc0(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0420cd64u, arg_u0, 0x5u, 0x8u, 0x2cc7b58u, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02cc7dc0, &action_helper_02cc7dc0);

void action_helper_02ccc7c8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02d82148u, val_1);
    u32 mval_3 = 0u;
    if (res_2 == 0x0u) {
        mval_3 = 0x101d7694u;
    } else {
        mval_3 = 0x101d7684u;
    }
    u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02d4ad40u, val_4, mval_3, 0x1u, -1.0f);
}
BOTW_EXPORT(0x02ccc7c8, &action_helper_02ccc7c8);

void action_helper_03264e04(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x10263910u);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029a650u);
    u32 res_1 = botw::abi::call<u32>(0x03bb14f0u, arg_p0);
    u32 res_2 =
        botw::abi::call<u32>(0x03ba868cu, res_1, arg_u1, detail::addOffset(stack_buf.ptr(), 0x8));
    detail::writeField<u32>(arg_p0, 0x24, res_2);
    detail::writeField<u8>(arg_p0, 0x28, static_cast<u8>(0x0u));
}
BOTW_EXPORT(0x03264e04, &action_helper_03264e04);

void action_helper_032c9d94(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x2cu), 0x2u);
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0xcu), 0x2u);
        botw::abi::call<void>(0x0378da14u, arg_u0);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x032c9d94, &action_helper_032c9d94);

void action_helper_032ccf94(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x2cu), 0x2u);
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0xcu), 0x2u);
        botw::abi::call<void>(0x0378da14u, arg_u0);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x032ccf94, &action_helper_032ccf94);

void action_helper_032ce604(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x2cu), 0x2u);
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0xcu), 0x2u);
        botw::abi::call<void>(0x0378da14u, arg_u0);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x032ce604, &action_helper_032ce604);

void action_helper_032d03d0(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x2cu), 0x2u);
        botw::abi::call<void>(0x039883bcu, (arg_u0 + 0xcu), 0x2u);
        botw::abi::call<void>(0x0378da14u, arg_u0);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x032d03d0, &action_helper_032d03d0);

void action_helper_020b9610(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x38c);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x020b907cu, arg_p0, val_2);
        botw::abi::call<void>(0x020b91e4u, arg_p0, val_2);
        botw::abi::call<void>(0x020b9410u, arg_p0, val_2);
    }
}
BOTW_EXPORT(0x020b9610, &action_helper_020b9610);

u32 action_helper_020ba2bc(void* arg_p0) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0200c00cu, detail::addOffset(arg_p0, 0x8), 0x3u, 0x8u, 0x20ba27cu);
        detail::writeField<u32>(arg_p0, 0x4, 0x0u);
        detail::writeField<u32>(arg_p0, 0x0, 0x0u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x20u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x0200c00cu, (res_1 + 0x8u), 0x3u, 0x8u, 0x20ba27cu);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x4, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x0u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x020ba2bc, &action_helper_020ba2bc);

u32 action_helper_020dd8fc(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u1), 0x4);
    if (!(val_1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3000007u);
        u32 res_2 = botw::abi::call<u32>(0x030e0414u, arg_u1);
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03799f3cu, val_3, res_2, detail::addOffset(stack_buf.ptr(), 0x8),
                              0x0u, 0x1u);
    }
    return 0x0u;
}
BOTW_EXPORT(0x020dd8fc, &action_helper_020dd8fc);

void action_helper_020ef054(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x1cu));
        botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x10u));
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x020ef054, &action_helper_020ef054);

void action_helper_020f0a74(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x1cu));
        botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x10u));
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x020f0a74, &action_helper_020f0a74);

void action_helper_020f1ea4(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x1cu));
        botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x10u));
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x020f1ea4, &action_helper_020f1ea4);

u32 action_helper_0210da34(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x020f44ccu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10023644u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x78u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x020f44ccu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x10023644u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x0210da34, &action_helper_0210da34);

u32 action_helper_0210dad4(u32 arg_u0, u32 arg_u1) {
    (void)arg_u0;
    u32 res_1 = botw::abi::call<u32>(0x03396390u, (arg_u1 + 0x4u));
    if (res_1 != 0x0u) {
        return 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x033976b4u, (arg_u1 + 0x4u));
        if (res_2 == 0x0u) {
            return 0x0u;
        } else {
            return 0x1u;
        }
    }
}
BOTW_EXPORT(0x0210dad4, &action_helper_0210dad4);

u32 action_helper_0214897c(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(detail::globalPtr(arg_u1), 0x4);
    if (!(val_1 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x800000bu);
        auto* receiver = botw::abi::call<void*>(0x030e0414u, arg_u1);
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x03799f3cu, val_3, receiver, detail::addOffset(stack_buf.ptr(), 0x8),
                              0x0u, 0x1u);
    }
    return 0x0u;
}
BOTW_EXPORT(0x0214897c, &action_helper_0214897c);

u32 action_helper_02161de0(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x023455c0u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1003252cu);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x18u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x023455c0u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x1003252cu);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x02161de0, &action_helper_02161de0);

u32 action_helper_02171c8c(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x02175ddcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1003559cu);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x80u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x02175ddcu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x1003559cu);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x02171c8c, &action_helper_02171c8c);

void action_helper_02176ed4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x50);
    u32 res_3 = botw::abi::call<u32>(0x0339a278u, val_1);
    f32 fmv_6 = 0.0f;
    if (res_3 == 0x0u) {
        fmv_6 = fval_2;
    } else {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x30);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
        fmv_6 = static_cast<f32>(fval_2 * fval_5);
    }
    detail::writeField<f32>(arg_p0, 0x4c, fmv_6);
}
BOTW_EXPORT(0x02176ed4, &action_helper_02176ed4);

u32 action_helper_021d7d38(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x021d80fcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x10047f88u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x50u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x021d80fcu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x10047f88u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x021d7d38, &action_helper_021d7d38);

u32 action_helper_021d8784(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1b5c4u, val_1, 0x0u);
    u32 mval_5 = 0u;
    if (res_2 != 0x0u) {
        mval_5 = 0x1u;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = 0x1u;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    return (mval_5 & 0xffu);
}
BOTW_EXPORT(0x021d8784, &action_helper_021d8784);

f32 action_helper_0221646c() {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02b62774u);
    if (res_1 != 0x0u) {
        f32 fmv_2 = 0.0f;
        if (!(static_cast<f64>(0.0500000007f) > static_cast<f64>(0.00100000005f))) {
            fmv_2 = 1.0f;
        } else {
            fmv_2 = static_cast<f32>(1.0f / 0.0500000007f);
        }
        return fmv_2;
    } else {
        (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
        return 1.0f;
    }
}
BOTW_EXPORT(0x0221646c, &action_helper_0221646c);

f32 action_helper_0221dd74(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x28);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fmv_9 = 0.0f;
    if (static_cast<u32>(flag_2) == 0x0u) {
        fmv_9 = fval_4;
    } else {
        u32 val_5 = detail::readField<u32>(arg_p0, 0x10);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        f32 fres_8 = botw::abi::call<f32>(0x02b6c000u, val_6, val_7);
        fmv_9 = static_cast<f32>(fval_4 + fres_8);
    }
    return fmv_9;
}
BOTW_EXPORT(0x0221dd74, &action_helper_0221dd74);

f32 action_helper_0221ddd8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x2c);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x24);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fmv_9 = 0.0f;
    if (static_cast<u32>(flag_2) == 0x0u) {
        fmv_9 = fval_4;
    } else {
        u32 val_5 = detail::readField<u32>(arg_p0, 0x10);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        f32 fres_8 = botw::abi::call<f32>(0x02b6c000u, val_6, val_7);
        fmv_9 = static_cast<f32>(fval_4 + fres_8);
    }
    return fmv_9;
}
BOTW_EXPORT(0x0221ddd8, &action_helper_0221ddd8);

u32 action_helper_02294cf4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xf0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_1);
    u32 val_2 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 mval_5 = 0u;
    if (static_cast<s32>(val_2) < static_cast<s32>(0x4u)) {
        mval_5 = 0x0u;
    } else {
        f32 fres_3 = detail::vcallAt<f32>(arg_p0, 0xfc, 0x64);
        u32 mval_4 = 0u;
        if (!(static_cast<f64>(fres_3) > static_cast<f64>(0.0f))) {
            mval_4 = 0x0u;
        } else {
            mval_4 = 0x1u;
        }
        mval_5 = mval_4;
    }
    return (mval_5 & 0xffu);
}
BOTW_EXPORT(0x02294cf4, &action_helper_02294cf4);

u32 action_helper_0229a1e8(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x022988bcu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1006ea60u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x28u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x022988bcu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x1006ea60u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x0229a1e8, &action_helper_0229a1e8);

u32 action_helper_022a2578(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1b5c4u, val_1, 0x0u);
    u32 mval_5 = 0u;
    if (res_2 != 0x0u) {
        mval_5 = 0x1u;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
        u32 mval_4 = 0u;
        if (res_3 != 0x0u) {
            mval_4 = 0x1u;
        } else {
            mval_4 = 0x0u;
        }
        mval_5 = mval_4;
    }
    return (mval_5 & 0xffu);
}
BOTW_EXPORT(0x022a2578, &action_helper_022a2578);

u32 action_helper_022c5338(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x022c4680u, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x100754e8u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x5cu);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x022c4680u, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x100754e8u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x022c5338, &action_helper_022c5338);

void action_helper_02306c54(void* arg_p0) {
    detail::vcallAt<void>(arg_p0, 0xc, 0x104);
    detail::vcallAt<void>(arg_p0, 0xc, 0x10c);
    u32 res_3 = botw::abi::call<u32>(0x02306a44u, arg_p0);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x030ea2ccu, arg_p0);
    }
}
BOTW_EXPORT(0x02306c54, &action_helper_02306c54);

u32 action_helper_023455c0(void* arg_p0, u32 arg_u1) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x023fe8ecu, arg_p0, arg_u1);
        detail::writeField<u32>(arg_p0, 0xc, 0x1008adf0u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x18u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x023fe8ecu, res_1, arg_u1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0x1008adf0u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x023455c0, &action_helper_023455c0);

void action_helper_023b5394(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x70u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x2c);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x30);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x34);
    botw::abi::call<void>(0x03c7006cu, detail::addOffset(stack_buf.ptr(), 0x38), fval_2, fval_3,
                          fval_4);
    botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x38), arg_u1);
}
BOTW_EXPORT(0x023b5394, &action_helper_023b5394);

void action_helper_02400e78(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x28, 0x1c, detail::addOffset(arg_p0, 0x24));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
    detail::writeField<u32>(arg_p0, 0x2c, 0x2u);
}
BOTW_EXPORT(0x02400e78, &action_helper_02400e78);

void action_helper_02420ddc(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02421c94u, arg_p0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x4);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x5c);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x60);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_2 + fval_4));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_3 + fval_5));
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(res_1), 0x8);
    f32 fval_7 = detail::readField<f32>(arg_p0, 0x64);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(arg_p0, 0x50, val_8);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_6 + fval_7));
    u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(arg_p0, 0x54, val_9);
    detail::writeField<u32>(arg_p0, 0x58, val_10);
}
BOTW_EXPORT(0x02420ddc, &action_helper_02420ddc);

void action_helper_02b9e358(void* arg_p0) {
    botw::abi::call<void>(0x02b9e27cu, arg_p0);
    botw::abi::call<void>(0x02b9e328u, arg_p0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x54);
    u32 val_3 = detail::readField<u32>(arg_p0, 0xb4);
    detail::writeField<f32>(arg_p0, 0x48, fval_2);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x58);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x50);
    detail::writeField<f32>(arg_p0, 0x4c, fval_4);
    detail::writeField<f32>(arg_p0, 0x44, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fval_7 = detail::readField<f32>(arg_p0, 0x5c);
    detail::writeField<f32>(arg_p0, 0x48,
                            static_cast<f32>(static_cast<f32>(fval_2 + fval_6) + fval_7));
}
BOTW_EXPORT(0x02b9e358, &action_helper_02b9e358);

void action_helper_02b9e5c8(void* arg_p0) {
    botw::abi::call<void>(0x02b9e27cu, arg_p0);
    botw::abi::call<void>(0x02b9e558u, arg_p0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x54);
    u32 val_3 = detail::readField<u32>(arg_p0, 0xb4);
    detail::writeField<f32>(arg_p0, 0x48, fval_2);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x58);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x50);
    detail::writeField<f32>(arg_p0, 0x4c, fval_4);
    detail::writeField<f32>(arg_p0, 0x44, fval_5);
    f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
    f32 fval_7 = detail::readField<f32>(arg_p0, 0x5c);
    detail::writeField<f32>(arg_p0, 0x48,
                            static_cast<f32>(static_cast<f32>(fval_2 + fval_6) + fval_7));
}
BOTW_EXPORT(0x02b9e5c8, &action_helper_02b9e5c8);

f32 action_helper_02bb0200(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x216);
    if (static_cast<u32>(flag_1) != 0x0u) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x1ec);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        if (static_cast<u32>(flag_1) != 0x1u) {
            return (-std::fabs(fval_3));
        } else {
            return std::fabs(fval_3);
        }
    } else {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x208);
        u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x1ec);
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
        if (static_cast<u32>(flag_5) == 0x0u) {
            return static_cast<f32>(1.0f * fval_7);
        } else {
            return static_cast<f32>(-1.0f * fval_7);
        }
    }
}
BOTW_EXPORT(0x02bb0200, &action_helper_02bb0200);

void action_helper_02be66ac(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10549dd0u);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dd4u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_1);
    botw::abi::call<void>(0x02be665cu, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(arg_p0, 0x7c, fval_5);
    detail::writeField<f32>(arg_p0, 0x74, fval_4);
    detail::writeField<f32>(arg_p0, 0x78, fval_6);
}
BOTW_EXPORT(0x02be66ac, &action_helper_02be66ac);

void action_helper_02bf38b0(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x10549dd0u);
    u32 gval_2 = detail::readGlobal<u32>(0x10549dd4u);
    u32 gval_3 = detail::readGlobal<u32>(0x10549dd8u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_2);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, gval_3);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, gval_1);
    botw::abi::call<void>(0x02bf37c0u, arg_p0, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_4 = detail::readField<f32>(stack_buf.ptr(), 0x8);
    f32 fval_5 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(arg_p0, 0x7c, fval_5);
    detail::writeField<f32>(arg_p0, 0x74, fval_4);
    detail::writeField<f32>(arg_p0, 0x78, fval_6);
}
BOTW_EXPORT(0x02bf38b0, &action_helper_02bf38b0);

void action_helper_0207da30() {
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4670,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x466c, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x1049b99cu), 0x4, 0x10263910u);
    detail::writeField<u32>(detail::globalPtr(0x1049b99cu), 0x0, 0x1000e3e0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4674, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4668, 0x8004efu);
}
BOTW_EXPORT(0x0207da30, &action_helper_0207da30);

u32 action_helper_020ba320(void* arg_p0) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0200c00cu, detail::addOffset(arg_p0, 0x4), 0x1u, 0x8u, 0x20ba27cu);
        detail::writeField<u32>(arg_p0, 0x0, 0x0u);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x0200c00cu, (res_1 + 0x4u), 0x1u, 0x8u, 0x20ba27cu);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x0, 0x0u);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x020ba320, &action_helper_020ba320);

void action_helper_020dc658() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1ac8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1ac0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1acc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1ab8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1ad0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1ad4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1ac4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1abc, 3.40282347e+38f);
}
BOTW_EXPORT(0x020dc658, &action_helper_020dc658);

void action_helper_020eb6a0() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1554, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1568,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1558, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1560, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x155c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x156c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x1550, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x1564, 3.40282347e+38f);
}
BOTW_EXPORT(0x020eb6a0, &action_helper_020eb6a0);

void action_helper_0210b7f8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b616f0u, detail::addOffset(arg_p0, 0x8c), val_1);
    u32 res_3 = botw::abi::call<u32>(0x02b61950u, detail::addOffset(arg_p0, 0x8c), val_1);
    botw::abi::call<void>(0x02b616bcu, detail::addOffset(arg_p0, 0x8c), res_3);
    botw::abi::call<void>(0x02b1512cu, detail::addOffset(arg_p0, 0x94));
}
BOTW_EXPORT(0x0210b7f8, &action_helper_0210b7f8);

void action_helper_0210c518(void* arg_p0) {
    botw::abi::call<void>(0x0210daa0u, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x80);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    if (!(!(static_cast<f64>(fval_3) < static_cast<f64>(1.0f)))) {
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_5 = botw::abi::call<u32>(0x037966a8u, val_4);
        if (!(res_5 == 0x0u)) {
            u32 val_6 = detail::readField<u32>(arg_p0, 0x80);
            f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
            botw::abi::call<void>(0x02b74344u, res_5, fval_7);
        }
    }
}
BOTW_EXPORT(0x0210c518, &action_helper_0210c518);

void action_helper_0210f534(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        botw::abi::call<void>(0x02b61568u, (arg_u0 + 0x9cu), 0x2u);
        botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0210f534, &action_helper_0210f534);

void action_helper_02133df4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
    u32 mval_5 = 0u;
    if (val_2 == 0x0u) {
        mval_5 = val_1;
    } else {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x13u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0xfu);
        botw::abi::call<void>(0x03487618u, val_2, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        u32 val_4 = detail::readField<u32>(arg_p0, 0x0);
        mval_5 = val_4;
    }
    botw::abi::call<void>(0x02c1a5fcu, mval_5);
}
BOTW_EXPORT(0x02133df4, &action_helper_02133df4);

void action_helper_0214ea44() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2364, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x236c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2360, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2374, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x235c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2358, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x2368, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x2370, 3.40282347e+38f);
}
BOTW_EXPORT(0x0214ea44, &action_helper_0214ea44);

void action_helper_021619a4() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31e8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x31f0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31e4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31f8, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31e0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31dc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), 0x31ec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), 0x31f4, 3.40282347e+38f);
}
BOTW_EXPORT(0x021619a4, &action_helper_021619a4);

void action_helper_021835c0(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x38);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!(val_2 != 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3000016u);
        auto* receiver = botw::abi::call<void*>(0x030e0414u, arg_u1);
        botw::abi::call<void>(0x030e9a28u, arg_p0, receiver,
                              detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    }
}
BOTW_EXPORT(0x021835c0, &action_helper_021835c0);

u32 action_helper_021c65e4() {
    u32 res_1 = botw::abi::call<u32>(0x02e17fa8u, 0x0u);
    u32 res_2 = botw::abi::call<u32>(0x02e18f44u, 0x0u);
    u32 mval_3 = 0u;
    if (static_cast<s32>(res_1) <= static_cast<s32>(res_2)) {
        mval_3 = 0x0u;
    } else {
        botw::abi::call<void>(0x02e18f54u, res_1, 0x0u);
        mval_3 = 0x1u;
    }
    return mval_3;
}
BOTW_EXPORT(0x021c65e4, &action_helper_021c65e4);

u32 action_helper_021f0a80(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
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
    u32 res_8 = botw::abi::call<u32>(0x03191c58u, detail::addOffset(stack_buf.ptr(), 0x14));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
    return ((res_8 ^ 0x1u) & 0xffu);
}
BOTW_EXPORT(0x021f0a80, &action_helper_021f0a80);

void action_helper_021fde0c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x425c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4254,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4260, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x424c, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4264, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4268, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x4258, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x4250, 3.40282347e+38f);
}
BOTW_EXPORT(0x021fde0c, &action_helper_021fde0c);

u32 action_helper_0220de2c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02c1b6c0u, val_1, 0x0u);
    u32 mval_6 = 0u;
    if (res_2 != 0x0u) {
        mval_6 = 0x1u;
    } else {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_4 = botw::abi::call<u32>(0x029586f0u, val_3);
        u32 mval_5 = 0u;
        if (res_4 != 0x0u) {
            mval_5 = 0x1u;
        } else {
            mval_5 = 0x0u;
        }
        mval_6 = mval_5;
    }
    return (mval_6 & 0xffu);
}
BOTW_EXPORT(0x0220de2c, &action_helper_0220de2c);

void action_helper_0222ee9c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b70, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b68,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b74, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b60, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b78, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b7c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), -0x1b6c, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), -0x1b64, 3.40282347e+38f);
}
BOTW_EXPORT(0x0222ee9c, &action_helper_0222ee9c);

void action_helper_0226a544() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13a4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x13ac,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13a0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13b4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x139c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x1398, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x13a8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x13b0, 3.40282347e+38f);
}
BOTW_EXPORT(0x0226a544, &action_helper_0226a544);

u32 action_helper_02294844(u32 arg_u0, u32 arg_u1) {
    u32 res_1 = botw::abi::call<u32>(0x033a7b88u, arg_u0, arg_u1);
    if (res_1 == 0x0u) {
        return 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0314eeacu, arg_u1);
        if (res_2 != 0x0u) {
            return 0x1u;
        } else {
            return 0x0u;
        }
    }
}
BOTW_EXPORT(0x02294844, &action_helper_02294844);

u32 action_helper_0229b340(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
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
    u32 res_8 = botw::abi::call<u32>(0x03191c58u, detail::addOffset(stack_buf.ptr(), 0x14));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
    return ((res_8 ^ 0x1u) & 0xffu);
}
BOTW_EXPORT(0x0229b340, &action_helper_0229b340);

u32 action_helper_022ccad0(u32 arg_u0) {
    u32 res_1 = botw::abi::call<u32>(0x03191c58u, (arg_u0 + 0x58u));
    u32 mval_4 = 0u;
    if (res_1 == 0x0u) {
        mval_4 = 0x1u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x022cc4a0u, arg_u0, (arg_u0 + 0x58u));
        u32 mval_3 = 0u;
        if (res_2 != 0x0u) {
            mval_3 = 0x1u;
        } else {
            mval_3 = 0x0u;
        }
        mval_4 = mval_3;
    }
    return (mval_4 & 0xffu);
}
BOTW_EXPORT(0x022ccad0, &action_helper_022ccad0);

void action_helper_022e072c() {
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51dc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x51e4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51d8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51ec, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51d4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51d0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x51e0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x51e8, 3.40282347e+38f);
}
BOTW_EXPORT(0x022e072c, &action_helper_022e072c);

void action_helper_0236c5e8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        botw::abi::call<void>(0x0344c45cu, res_2);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x3u);
        botw::abi::call<void>(0x0344a898u, res_2, detail::addOffset(stack_buf.ptr(), 0x8));
        botw::abi::call<void>(0x0344e9e0u, res_2, 0x0u);
    }
}
BOTW_EXPORT(0x0236c5e8, &action_helper_0236c5e8);

void action_helper_02371ab8() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36f0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x36e8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36f4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36e0, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36f8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36fc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x36ec, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x36e4, 3.40282347e+38f);
}
BOTW_EXPORT(0x02371ab8, &action_helper_02371ab8);

void action_helper_02384900(void* arg_p0, void* arg_p1, u32 arg_u2) {
    botw::abi::call<void>(0x023846d8u, arg_p0, arg_u2);
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    detail::writeField<u32>(arg_p1, 0x34, arg_u2);
    detail::writeField<u32>(arg_p1, 0x3c, val_1);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x1c);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
    detail::writeField<u8>(arg_p1, 0x31, static_cast<u8>(static_cast<u32>(flag_3)));
}
BOTW_EXPORT(0x02384900, &action_helper_02384900);

u32 action_helper_0238c578(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, arg_p0, 0u, 0u);
    u32 mval_4 = 0u;
    if (res_1 == 0x0u) {
        mval_4 = 0x0u;
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0238c4f8u, arg_p0);
        u32 mval_3 = 0u;
        if (res_2 == 0x0u) {
            mval_3 = 0x0u;
        } else {
            mval_3 = 0x1u;
        }
        mval_4 = mval_3;
    }
    return (mval_4 & 0xffu);
}
BOTW_EXPORT(0x0238c578, &action_helper_0238c578);

u32 action_helper_023afc64(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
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
    u32 res_8 = botw::abi::call<u32>(0x03191c58u, detail::addOffset(stack_buf.ptr(), 0x14));
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
    return ((res_8 ^ 0x1u) & 0xffu);
}
BOTW_EXPORT(0x023afc64, &action_helper_023afc64);

u32 action_helper_023c1920(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x10);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x18);
    u8 flag_5 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    u8 flag_6 = detail::readField<u8>(detail::globalPtr(val_4), 0x0);
    u32 mval_7 = 0u;
    if (static_cast<u32>(flag_2) == 0x0u) {
        mval_7 = 0x0u;
    } else {
        mval_7 = 0x2u;
    }
    u32 val_8 = detail::readField<u32>(arg_p0, 0x1c);
    u8 flag_9 = detail::readField<u8>(detail::globalPtr(val_8), 0x0);
    u32 mval_10 = 0u;
    if (static_cast<u32>(flag_6) == 0x0u) {
        mval_10 = 0x0u;
    } else {
        mval_10 = 0x4u;
    }
    u32 mval_11 = 0u;
    if (static_cast<u32>(flag_9) == 0x0u) {
        mval_11 = 0x0u;
    } else {
        mval_11 = 0x8u;
    }
    return (((static_cast<u32>(flag_5) | mval_7) | mval_10) | mval_11);
}
BOTW_EXPORT(0x023c1920, &action_helper_023c1920);

void action_helper_023c2f68(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
    if (static_cast<u32>(flag_2) == 0x0u) {
        botw::abi::call<void>(0x0339a080u, val_3);
        return;
    } else {
        botw::abi::call<void>(0x0339a0c4u, val_3);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        botw::abi::call<void>(0x0339a1a0u, val_5);
        return;
    }
}
BOTW_EXPORT(0x023c2f68, &action_helper_023c2f68);

void action_helper_023cee14(void* arg_p0, void* arg_p1) {
    u32 res_1 = botw::abi::call<u32>(0x023cecb8u, arg_p0, arg_p1);
    detail::writeField<u8>(arg_p0, 0x11c, static_cast<u8>(res_1));
    if (!(res_1 != 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x204);
        detail::writeField<f32>(arg_p1, 0x0, fval_3);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x214);
        detail::writeField<f32>(arg_p1, 0x4, fval_4);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x224);
        detail::writeField<f32>(arg_p1, 0x8, fval_5);
    }
}
BOTW_EXPORT(0x023cee14, &action_helper_023cee14);

void action_helper_02404a4c(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x64, 0x1c, detail::addOffset(arg_p0, 0x60));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x5c);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x60);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_2, 0x0u, 0x0u, val_3, -1.0f);
}
BOTW_EXPORT(0x02404a4c, &action_helper_02404a4c);

void action_helper_024187b0() {
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5e6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c5e60u), 0x4, 0x10263910u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x5e70, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5e68, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c5e60u), 0x0, 0x100ae7b8u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x5e74, 0x8004efu);
}
BOTW_EXPORT(0x024187b0, &action_helper_024187b0);

void action_helper_02424c38(void* arg_p0) {
    botw::abi::call<void>(0x023fe96cu, arg_p0);
    detail::vcallWithThis<void>(arg_p0, 0x20, 0x4c, detail::addOffset(arg_p0, 0x18));
    u32 res_3 = botw::abi::call<u32>(0x03794838u, arg_p0, 0u, 0u);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x030ea2ccu, arg_p0);
    }
}
BOTW_EXPORT(0x02424c38, &action_helper_02424c38);

void action_helper_0242de48() {
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a64, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6a6c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a60, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a74, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a5c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a58, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x6a68, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x6a70, 3.40282347e+38f);
}
BOTW_EXPORT(0x0242de48, &action_helper_0242de48);

void action_helper_02430008(void* arg_p0) {
    botw::abi::call<void>(0x0242ffe8u, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (!(res_3 == 0x0u)) {
        botw::abi::call<void>(0x02b63230u, res_3, detail::addOffset(arg_p0, 0x6c));
        botw::abi::call<void>(0x0344a3e8u, res_3, 0x1u);
    }
}
BOTW_EXPORT(0x02430008, &action_helper_02430008);

void action_helper_02458da8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x4);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_1), 0x8);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_2 * 0.0174532924f));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_3 * 0.0174532924f));
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_4 * 0.0174532924f));
    botw::abi::call<void>(0x0243f28cu, detail::addOffset(arg_p0, 0x18),
                          detail::addOffset(arg_p0, 0x48), detail::addOffset(stack_buf.ptr(), 0x8),
                          val_5);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x24);
}
BOTW_EXPORT(0x02458da8, &action_helper_02458da8);

u32 action_helper_02b8f39c(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u8>(detail::globalPtr(res_1), 0x0, static_cast<u8>(0x0u));
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u8>(detail::globalPtr(res_2), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u8>(detail::globalPtr(res_3), 0x0, static_cast<u8>(0x0u));
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02b8f39c, &action_helper_02b8f39c);

void action_helper_02b904fc(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x14, 0x101b2958u);
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(arg_p0, 0x4), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x02b904fc, &action_helper_02b904fc);

u32 action_helper_02b963d8(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u8>(detail::globalPtr(res_1), 0x0, static_cast<u8>(0x0u));
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u8>(detail::globalPtr(res_2), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u8>(detail::globalPtr(res_3), 0x0, static_cast<u8>(0x0u));
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02b963d8, &action_helper_02b963d8);

u32 action_helper_02b9e004(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u8>(detail::globalPtr(res_1), 0x0, static_cast<u8>(0x0u));
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u8>(detail::globalPtr(res_2), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u8>(detail::globalPtr(res_3), 0x0, static_cast<u8>(0x0u));
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02b9e004, &action_helper_02b9e004);

void action_helper_02bafa84(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x217);
    if (static_cast<u32>(flag_1) != 0x0u) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x031f6990u, val_2);
        botw::abi::call<void>(0x0378dc60u, arg_u1, res_3);
    } else {
        u32 gval_4 = detail::readGlobal<u32>(0x1046407cu);
        botw::abi::call<void>(0x0378dc60u, arg_u1, (gval_4 + 0x74u));
    }
}
BOTW_EXPORT(0x02bafa84, &action_helper_02bafa84);

u32 action_helper_02bbdb54(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u8>(detail::globalPtr(res_1), 0x0, static_cast<u8>(0x0u));
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u8>(detail::globalPtr(res_2), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u8>(detail::globalPtr(res_3), 0x0, static_cast<u8>(0x0u));
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02bbdb54, &action_helper_02bbdb54);

void action_helper_02bbf510() {
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x18d8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x18ec,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x18dc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x18e4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x18e0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x18f0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x18d4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x18e8, 3.40282347e+38f);
}
BOTW_EXPORT(0x02bbf510, &action_helper_02bbf510);

f32 action_helper_02bc6a70(f32 arg_f0, f32 arg_f1, f32 arg_f2) {
    f32 fres_1 = botw::abi::call<f32>(0x04210340u, arg_f1);
    return static_cast<f32>(static_cast<f32>(arg_f0 / fres_1) - arg_f2);
}
BOTW_EXPORT(0x02bc6a70, &action_helper_02bc6a70);

u32 action_helper_02be5bc8(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u8>(detail::globalPtr(res_1), 0x0, static_cast<u8>(0x0u));
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u8>(detail::globalPtr(res_2), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u8>(detail::globalPtr(res_3), 0x0, static_cast<u8>(0x0u));
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02be5bc8, &action_helper_02be5bc8);

u32 action_helper_02bf2cc4(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u8>(detail::globalPtr(res_1), 0x0, static_cast<u8>(0x0u));
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u8>(detail::globalPtr(res_2), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u8>(detail::globalPtr(res_3), 0x0, static_cast<u8>(0x0u));
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02bf2cc4, &action_helper_02bf2cc4);

u32 action_helper_02bf7fc8(void* arg_p0) {
    u32 mval_4 = 0u;
    if (arg_p0 != nullptr) {
        if (arg_p0 != nullptr) {
            detail::writeField<u8>(arg_p0, 0x0, static_cast<u8>(0x0u));
        } else {
            u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x1u);
            if (!(res_1 == 0x0u)) {
                detail::writeField<u8>(detail::globalPtr(res_1), 0x0, static_cast<u8>(0x0u));
            }
        }
        mval_4 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_2 = botw::abi::call<u32>(0x0308e578u, 0x1u);
        if (!(res_2 == 0x0u)) {
            if (res_2 != 0x0u) {
                detail::writeField<u8>(detail::globalPtr(res_2), 0x0, static_cast<u8>(0x0u));
            } else {
                u32 res_3 = botw::abi::call<u32>(0x0308e578u, 0x1u);
                if (!(res_3 == 0x0u)) {
                    detail::writeField<u8>(detail::globalPtr(res_3), 0x0, static_cast<u8>(0x0u));
                }
            }
        }
        mval_4 = res_2;
    }
    return mval_4;
}
BOTW_EXPORT(0x02bf7fc8, &action_helper_02bf7fc8);

void action_helper_0326d28c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    if (!(((val_1 >> 1u) & 0x1u) != 0x0u)) {
        u32 res_2 = botw::abi::call<u32>(0x0341d98cu, arg_p0);
        u32 res_3 = botw::abi::call<u32>(0x036af5c0u, res_2, 0x9u, 0x9u);
        u32 res_4 = botw::abi::call<u32>(0x0341d98cu, res_3);
        botw::abi::call<void>(0x036aad30u, res_4);
        botw::abi::call<void>(0x03417cc4u, 0x1u);
        u32 val_6 = detail::readField<u32>(arg_p0, 0x20);
        detail::writeField<u32>(arg_p0, 0x20, (val_6 | 0x2u));
    }
}
BOTW_EXPORT(0x0326d28c, &action_helper_0326d28c);

void action_helper_0327eee4(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x18, 0x1029e914u);
        botw::abi::call<void>(0x030eb73cu, detail::addOffset(arg_p0, 0x4), 0x2u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x0327eee4, &action_helper_0327eee4);

void action_helper_034fd0a8(void* arg_p0, u32 arg_u1) {
    if (!(arg_p0 == nullptr)) {
        detail::writeField<u32>(arg_p0, 0x18, 0x102d0d98u);
        botw::abi::call<void>(0x037e58bcu, arg_p0, 0x0u);
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_p0);
        }
    }
}
BOTW_EXPORT(0x034fd0a8, &action_helper_034fd0a8);

void action_helper_020f2ae0(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x1c, 0x1c, detail::addOffset(arg_p0, 0x18));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020f2ae0, &action_helper_020f2ae0);

void action_helper_020fd338(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x8c, 0x1c, detail::addOffset(arg_p0, 0x88));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x88);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fd338, &action_helper_020fd338);

void action_helper_020fd394(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x94, 0x1c, detail::addOffset(arg_p0, 0x90));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x90);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fd394, &action_helper_020fd394);

void action_helper_020fd3f0(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x9c, 0x1c, detail::addOffset(arg_p0, 0x98));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x98);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fd3f0, &action_helper_020fd3f0);

void action_helper_020fd44c(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0xa4, 0x1c, detail::addOffset(arg_p0, 0xa0));
    u32 val_1 = detail::readField<u32>(arg_p0, 0xa0);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x020fd44c, &action_helper_020fd44c);

void action_helper_02100ad0(void* arg_p0) {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, arg_p0, 0u, 0u);
    if (!(res_1 == 0x0u)) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x88);
        u8 gflag_3 = detail::readGlobal<u8>(0x10263a00u);
        u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_2), 0x0);
        if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_3))) {
            botw::abi::call<void>(0x030ea2ccu, arg_p0);
        }
    }
}
BOTW_EXPORT(0x02100ad0, &action_helper_02100ad0);

void action_helper_02106c10(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    botw::abi::call<void>(0x02106a18u, arg_p0);
    u32 val_1 = detail::readField<u32>(arg_p0, 0x14);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
    detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_2 ^ 0x80000000u));
    f64 dval_3 = detail::readField<f64>(stack_buf.ptr(), 0x8);
    detail::writeField<f32>(arg_p0, 0x5c, static_cast<f32>((dval_3 - 4503601774854144.0)));
}
BOTW_EXPORT(0x02106c10, &action_helper_02106c10);

void action_helper_02134d98(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x20, 0x1c, detail::addOffset(arg_p0, 0x1c));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02134d98, &action_helper_02134d98);

void action_helper_0216701c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x18);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x037940ecu, detail::addOffset(arg_p0, 0x88), fval_2);
    botw::abi::call<void>(0x03793fccu, detail::addOffset(arg_p0, 0x88));
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x037966a8u, val_5);
    if (!(res_6 == 0x0u)) {
        u32 val_7 = detail::readField<u32>(arg_p0, 0x18);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
        botw::abi::call<void>(0x02b744a0u, res_6, fval_8);
    }
}
BOTW_EXPORT(0x0216701c, &action_helper_0216701c);

void action_helper_0217dc70(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x20, 0x1c, detail::addOffset(arg_p0, 0x1c));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x1c);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0217dc70, &action_helper_0217dc70);

u32 action_helper_0218018c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x02b62bc8u, val_1);
    u32 mval_5 = 0u;
    if (res_2 == 0x0u) {
        mval_5 = 0x0u;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0x1c, 0x4c, 0x0u);
        u32 mval_4 = 0u;
        if (res_3 == 0x0u) {
            mval_4 = 0x0u;
        } else {
            mval_4 = 0x1u;
        }
        mval_5 = mval_4;
    }
    return (mval_5 & 0xffu);
}
BOTW_EXPORT(0x0218018c, &action_helper_0218018c);

void action_helper_0218e3d4(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x24, 0x1c, detail::addOffset(arg_p0, 0x20));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x20);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0218e3d4, &action_helper_0218e3d4);

void action_helper_021d59cc(void* arg_p0) {
    botw::abi::call<void>(0x021d83a0u, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
    if (res_3 != 0x0u) {
        botw::abi::call<void>(0x021d58f0u, arg_p0, res_3);
        return;
    } else {
        botw::abi::call<void>(0x030ea2e0u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x021d59cc, &action_helper_021d59cc);

u32 action_helper_022001d8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0xe8, 0x32c);
    u32 mval_4 = 0u;
    if (res_2 == 0x0u) {
        mval_4 = 0x1057f3c4u;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x031271f0u, res_2, detail::addOffset(arg_p0, 0x30));
        mval_4 = res_3;
    }
    return mval_4;
}
BOTW_EXPORT(0x022001d8, &action_helper_022001d8);

void action_helper_022329cc(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!((arg_u0 + 0x4u) == 0x0u)) {
            botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022329cc, &action_helper_022329cc);

void action_helper_02256398(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!((arg_u0 + 0x4u) == 0x0u)) {
            botw::abi::call<void>(0x039883bcu, (arg_u0 + 0x1cu), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x02256398, &action_helper_02256398);

void action_helper_0225e1ac(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!(arg_u0 == 0x0u)) {
            botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x0225e1ac, &action_helper_0225e1ac);

void action_helper_02268ca4(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x2c, 0x1c, detail::addOffset(arg_p0, 0x28));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02268ca4, &action_helper_02268ca4);

void action_helper_0227b444(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x78, 0x1c, detail::addOffset(arg_p0, 0x74));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x74);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0227b444, &action_helper_0227b444);

void action_helper_0227b4dc(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x80, 0x1c, detail::addOffset(arg_p0, 0x7c));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0227b4dc, &action_helper_0227b4dc);

void action_helper_0227b538(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x88, 0x1c, detail::addOffset(arg_p0, 0x84));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x84);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0227b538, &action_helper_0227b538);

void action_helper_022c0158(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x74, 0x1c, detail::addOffset(arg_p0, 0x70));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x70);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022c0158, &action_helper_022c0158);

void action_helper_022c01b4(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x7c, 0x1c, detail::addOffset(arg_p0, 0x78));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x78);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022c01b4, &action_helper_022c01b4);

void action_helper_022c0210(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x84, 0x1c, detail::addOffset(arg_p0, 0x80));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x80);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022c0210, &action_helper_022c0210);

void action_helper_022c1ec4(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x80, 0x1c, detail::addOffset(arg_p0, 0x7c));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x7c);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022c1ec4, &action_helper_022c1ec4);

void action_helper_022c1f20(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x88, 0x1c, detail::addOffset(arg_p0, 0x84));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x84);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022c1f20, &action_helper_022c1f20);

void action_helper_022c1f7c(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x90, 0x1c, detail::addOffset(arg_p0, 0x8c));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x8c);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x022c1f7c, &action_helper_022c1f7c);

void action_helper_022c5660(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!(arg_u0 == 0x0u)) {
            botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x022c5660, &action_helper_022c5660);

u32 action_helper_022c5b38(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x444);
    u8 flag_3 = detail::readField<u8>(detail::globalPtr(val_2), 0x6);
    u32 mval_7 = 0u;
    if ((static_cast<u32>(flag_3) & 0x6u) != 0x0u) {
        mval_7 = 0x1u;
    } else {
        u32 gval_4 = detail::readGlobal<u32>(0x1047be88u);
        u32 res_5 = botw::abi::call<u32>(0x03677224u, gval_4);
        u32 mval_6 = 0u;
        if (res_5 != 0x0u) {
            mval_6 = 0x1u;
        } else {
            mval_6 = 0x0u;
        }
        mval_7 = mval_6;
    }
    return (((mval_7) == 0u ? 32u : static_cast<u32>(__builtin_clz(mval_7))) >> 5u);
}
BOTW_EXPORT(0x022c5b38, &action_helper_022c5b38);

void action_helper_02305354(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x78, 0x1c, detail::addOffset(arg_p0, 0x74));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x74);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02305354, &action_helper_02305354);

void action_helper_0230868c(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x7c, 0x1c, detail::addOffset(arg_p0, 0x78));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x78);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0230868c, &action_helper_0230868c);

void action_helper_0232fea4(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x48, 0x1c, detail::addOffset(arg_p0, 0x44));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x1u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x0232fea4, &action_helper_0232fea4);

void action_helper_023b04f4(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x34, 0x1c, detail::addOffset(arg_p0, 0x30));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x30);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023b04f4, &action_helper_023b04f4);

void action_helper_023b9760(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x2c, 0x1c, detail::addOffset(arg_p0, 0x28));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x023b9760, &action_helper_023b9760);

void action_helper_023e8da4(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!(arg_u0 == 0x0u)) {
            botw::abi::call<void>(0x030eb73cu, (arg_u0 + 0x4u), 0x2u);
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x023e8da4, &action_helper_023e8da4);

void action_helper_023ebce8(void* arg_p0, u32 arg_u1) {
    detail::vcallAt<void>(arg_p0, 0xc, 0x134);
    botw::abi::call<void>(0x022c539cu, arg_p0, arg_u1);
    u8 flag_2 = detail::readField<u8>(arg_p0, 0xb);
    detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_2) | 0x4u)));
}
BOTW_EXPORT(0x023ebce8, &action_helper_023ebce8);

void action_helper_023f062c(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        if (arg_u1 == 0x0u) {
            botw::abi::call<void>(0x0344a37cu, res_2, 1.0f);
        } else {
            botw::abi::call<void>(0x0344a37cu, res_2, 0.00999999978f);
        }
    }
}
BOTW_EXPORT(0x023f062c, &action_helper_023f062c);

void action_helper_02426418(u32 arg_u0, u32 arg_u1, u32 arg_u2, u32 arg_u3) {
    botw::abi::call<void>(0x02426388u, arg_u0);
    botw::abi::call<void>(0x0339e0c0u, arg_u1, arg_u2);
    botw::abi::call<void>(0x0339e1a4u, arg_u1, arg_u3);
}
BOTW_EXPORT(0x02426418, &action_helper_02426418);

void action_helper_02429cc8(void* arg_p0) {
    detail::vcallWithThis<void>(arg_p0, 0x48, 0x1c, detail::addOffset(arg_p0, 0x44));
    u32 val_1 = detail::readField<u32>(arg_p0, 0x44);
    botw::abi::call<void>(0x037946f0u, arg_p0, val_1, 0x0u, 0x0u, 0x0u, -1.0f);
}
BOTW_EXPORT(0x02429cc8, &action_helper_02429cc8);

f32 action_helper_02b9e2cc(void* arg_p0) {
    const u32 res_1 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(arg_p0, 0x10));
    if (res_1 == 0u)
        return 0.0f;

    const f32 difference = detail::readField<f32>(detail::globalPtr(res_1), 0x7d8) -
                           detail::readField<f32>(detail::globalPtr(res_1), 0x9ac);
    return difference * (-difference >= 0.0f ? 1.0f : 0.75f);
}
BOTW_EXPORT(0x02b9e2cc, &action_helper_02b9e2cc);

void action_helper_02beb88c(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p0, 0x24);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x28);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x18);
    f32 fval_4 = detail::readField<f32>(arg_p0, 0x1c);
    f32 fval_5 = detail::readField<f32>(arg_p0, 0x2c);
    detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_1 - fval_3));
    detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_2 - fval_4));
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    f32 fval_7 = detail::readField<f32>(arg_p0, 0x20);
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_6);
    f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_8);
    f32 fval_10 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_5 - fval_7));
    u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(arg_p1, 0x0, fval_10);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_11);
    f32 fval_12 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
    detail::writeField<f32>(arg_p1, 0x4, fval_9);
    detail::writeField<f32>(arg_p1, 0x8, fval_12);
}
BOTW_EXPORT(0x02beb88c, &action_helper_02beb88c);

void action_helper_02bebde0(void* arg_p0) {
    f32 fres_1 = botw::abi::call<f32>(0x02e551b0u, arg_p0);
    if (!(static_cast<f64>(fres_1) < static_cast<f64>(0.0f))) {
        f32 fmv_2 = 0.0f;
        if (!(static_cast<f64>(fres_1) > static_cast<f64>(1.0f))) {
            fmv_2 = fres_1;
        } else {
            fmv_2 = 1.0f;
        }
        detail::writeField<f32>(arg_p0, 0xd0, fmv_2);
    } else {
        detail::writeField<f32>(arg_p0, 0xd0, 0.0f);
    }
}
BOTW_EXPORT(0x02bebde0, &action_helper_02bebde0);

void action_helper_02caf2c0(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x0378da88u, (val_1 + 0xa5cu));
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        u8 flag_4 = detail::readField<u8>(arg_p0, 0x39);
        botw::abi::call<void>(0x02d52714u, val_3, static_cast<u32>(flag_4), 0x1u, 0x10549dd0u,
                              (val_3 + 0xa5cu), 0x10549dd0u);
    }
}
BOTW_EXPORT(0x02caf2c0, &action_helper_02caf2c0);

void action_helper_020fb39c(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0xd0);
    if (val_1 != 0xffffffffu) {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_2);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x02b744a0u, res_3, 0.100000001f);
        }
        return;
    } else {
        botw::abi::call<void>(0x020fc1b8u, arg_p0);
        (void)detail::readField<u32>(stack_buf.ptr(), 0xc);
        return;
    }
}
BOTW_EXPORT(0x020fb39c, &action_helper_020fb39c);

void action_helper_0210fee4(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b616f0u, detail::addOffset(arg_p0, 0x9c), val_1);
    u32 res_3 = botw::abi::call<u32>(0x02b61950u, detail::addOffset(arg_p0, 0x9c), val_1);
    botw::abi::call<void>(0x02b616bcu, detail::addOffset(arg_p0, 0x9c), res_3);
}
BOTW_EXPORT(0x0210fee4, &action_helper_0210fee4);

void action_helper_0213fb04(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x03799d7cu, val_1, 0x0u);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x5c);
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x180);
        f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        botw::abi::call<void>(0x03199194u, res_2, static_cast<f32>(fval_4 * fval_5));
    }
    detail::writeField<u8>(arg_p0, 0xe4, static_cast<u8>(0x1u));
}
BOTW_EXPORT(0x0213fb04, &action_helper_0213fb04);

void action_helper_021402f8(u32 arg_u0, u32 arg_u1) {
    if (!(arg_u0 == 0x0u)) {
        if (!(arg_u0 == 0x0u)) {
            botw::abi::call<void>(0x0378da14u, (arg_u0 + 0x4u));
        }
        if (!((arg_u1 & 0x1u) == 0x0u)) {
            botw::abi::call<void>(0x0308e6d0u, arg_u0);
        }
    }
}
BOTW_EXPORT(0x021402f8, &action_helper_021402f8);

void action_helper_021db090(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x02b616f0u, detail::addOffset(arg_p0, 0x84), val_1);
    u32 res_3 = botw::abi::call<u32>(0x02b61950u, detail::addOffset(arg_p0, 0x84), val_1);
    botw::abi::call<void>(0x02b616bcu, detail::addOffset(arg_p0, 0x84), res_3);
}
BOTW_EXPORT(0x021db090, &action_helper_021db090);

void action_helper_022c3974(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    if (!(val_1 == 0x0u)) {
        botw::abi::call<void>(0x02b6659cu, detail::addOffset(stack_buf.ptr(), 0x8), val_1);
        u32 res_3 = botw::abi::call<u32>(0x037966a8u, val_1);
        if (!(res_3 == 0x0u)) {
            botw::abi::call<void>(0x02b744a0u, res_3, 0.100000001f);
        }
    }
}
BOTW_EXPORT(0x022c3974, &action_helper_022c3974);

void action_helper_022e6948(void* arg_p0) {
    botw::abi::call<void>(0x022e6390u, arg_p0,
                          static_cast<u32>(detail::readField<u8>(arg_p0, 0x98)));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0x30c);
    if (!(res_3 == 0x0u)) {
        u32 val_4 = detail::readField<u32>(detail::globalPtr(res_3), 0x8);
        detail::writeField<u32>(detail::globalPtr(res_3), 0x8, (val_4 & 0xffffffdfu));
    }
}
BOTW_EXPORT(0x022e6948, &action_helper_022e6948);

void action_helper_02358ad8(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x3a0);
    if (!(val_2 == 0x0u)) {
        botw::abi::call<void>(0x034c0988u, val_2);
    }
    u32 res_4 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_4 == 0x0u)) {
        botw::abi::call<void>(0x0344bafcu, res_4);
    }
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_1), 0x364);
    detail::writeField<u32>(detail::globalPtr(val_1), 0x364, (val_5 & 0xffffffefu));
}
BOTW_EXPORT(0x02358ad8, &action_helper_02358ad8);

void action_helper_0238a14c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x54);
    if (!(static_cast<u32>(flag_2) == 0x3u)) {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x64);
        if (!((val_3 & 0x1u) != 0x0u)) {
            botw::abi::call<void>(0x0238a0d4u, arg_p0);
            botw::abi::call<void>(0x03796ed8u, val_1);
            botw::abi::call<void>(0x0378a24cu, val_1, 0x0u);
        }
    }
}
BOTW_EXPORT(0x0238a14c, &action_helper_0238a14c);

void action_helper_02405e74(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    botw::abi::call<void>(0x02b6001cu, arg_u1, 0x0u, 0x0u, 0x0u, 0x0u,
                          detail::readField<f32>(detail::globalPtr(val_1), 0x0));
    botw::abi::call<void>(0x02b6030cu, arg_u1, 0x10549de8u);
}
BOTW_EXPORT(0x02405e74, &action_helper_02405e74);

void action_helper_02408560(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x24);
    botw::abi::call<void>(0x02b6001cu, arg_u1, 0x0u, 0x0u, 0x0u, 0x0u,
                          detail::readField<f32>(detail::globalPtr(val_1), 0x0));
    botw::abi::call<void>(0x02b604c4u, arg_u1, 0x10549de8u);
}
BOTW_EXPORT(0x02408560, &action_helper_02408560);

u32 action_helper_02408c40(void* arg_p0) {
    u32 mval_2 = 0u;
    if (arg_p0 != nullptr) {
        botw::abi::call<void>(0x0378c550u, arg_p0);
        detail::writeField<u32>(arg_p0, 0x8, 0x0u);
        detail::writeField<u32>(arg_p0, 0xc, 0xffffffffu);
        mval_2 = detail::guestAddrOf(arg_p0);
    } else {
        u32 res_1 = botw::abi::call<u32>(0x0308e578u, 0x10u);
        if (!(res_1 == 0x0u)) {
            botw::abi::call<void>(0x0378c550u, res_1);
            detail::writeField<u32>(detail::globalPtr(res_1), 0x8, 0x0u);
            detail::writeField<u32>(detail::globalPtr(res_1), 0xc, 0xffffffffu);
        }
        mval_2 = res_1;
    }
    return mval_2;
}
BOTW_EXPORT(0x02408c40, &action_helper_02408c40);

void action_helper_02423080(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (!(res_2 == 0x0u)) {
        u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
        const u32 result = botw::abi::call<u32>(0x0294e940u, val_3);
        botw::abi::call<void>(0x0344b8e4u, res_2, result);
    }
}
BOTW_EXPORT(0x02423080, &action_helper_02423080);

void action_helper_024231d4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    botw::abi::call<void>(0x037985e0u, val_1, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x3a0);
    if (!(val_3 == 0x0u)) {
        f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x274);
        botw::abi::call<void>(0x034bfe18u, val_3, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u,
                              0x0u, fval_4);
    }
}
BOTW_EXPORT(0x024231d4, &action_helper_024231d4);

u32 action_helper_02b966c0(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0xbc);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0xc0);
    if (!(static_cast<f64>(fval_1) < static_cast<f64>(fval_2))) {
        f32 fmv_4 = 0.0f;
        if (!(static_cast<f64>(fval_1) > static_cast<f64>(fval_3))) {
            fmv_4 = fval_1;
        } else {
            fmv_4 = fval_3;
        }
        f32 fres_5 = botw::abi::call<f32>(0x02e5527cu, arg_p0, fmv_4);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_5);
    } else {
        f32 fres_6 = botw::abi::call<f32>(0x02e5527cu, arg_p0, fval_2);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_6);
    }
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return val_8;
}
BOTW_EXPORT(0x02b966c0, &action_helper_02b966c0);

void action_helper_02bd2820(u32 arg_u0) {
    u32 res_1 = botw::abi::call<u32>(0x02bd107cu, arg_u0);
    if (res_1 == 0x0u) {
        botw::abi::call<void>(0x02bd2750u, arg_u0, (arg_u0 + 0xccu));
        return;
    } else {
        botw::abi::call<void>(0x02bd03dcu, arg_u0, (arg_u0 + 0xccu));
        return;
    }
}
BOTW_EXPORT(0x02bd2820, &action_helper_02bd2820);

u32 action_helper_02be5e3c(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x164);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x168);
    if (!(static_cast<f64>(fval_1) < static_cast<f64>(fval_2))) {
        f32 fmv_4 = 0.0f;
        if (!(static_cast<f64>(fval_1) > static_cast<f64>(fval_3))) {
            fmv_4 = fval_1;
        } else {
            fmv_4 = fval_3;
        }
        f32 fres_5 = botw::abi::call<f32>(0x02e5527cu, arg_p0, fmv_4);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_5);
    } else {
        f32 fres_6 = botw::abi::call<f32>(0x02e5527cu, arg_p0, fval_2);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_6);
    }
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return val_8;
}
BOTW_EXPORT(0x02be5e3c, &action_helper_02be5e3c);

void action_helper_02be6158(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x100);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fres_3 = botw::abi::call<f32>(0x02e58b64u, arg_p0, fval_2);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x104);
    detail::writeField<f32>(arg_p0, 0x180, fres_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    f32 fmv_6 = 0.0f;
    if (!(static_cast<f64>(fval_5) < static_cast<f64>(0.00999999978f))) {
        fmv_6 = fval_5;
    } else {
        fmv_6 = 0.00999999978f;
    }
    detail::writeField<f32>(arg_p0, 0x184, fmv_6);
}
BOTW_EXPORT(0x02be6158, &action_helper_02be6158);

void action_helper_02beb568(void* arg_p0) {
    botw::abi::call<void>(0x02beb504u, arg_p0);
    botw::abi::call<void>(0x02beb54cu, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x150);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    f32 fmv_4 = 0.0f;
    if (static_cast<f64>(fval_3) > static_cast<f64>(0.0f)) {
        fmv_4 = fval_3;
    } else {
        fmv_4 = 0.00999999978f;
    }
    detail::writeField<f32>(arg_p0, 0x164, fmv_4);
}
BOTW_EXPORT(0x02beb568, &action_helper_02beb568);

u32 action_helper_02bf2f54(void* arg_p0, void* arg_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x0);
    f32 fval_2 = detail::readField<f32>(arg_p0, 0x180);
    f32 fval_3 = detail::readField<f32>(arg_p0, 0x184);
    if (!(static_cast<f64>(fval_1) < static_cast<f64>(fval_2))) {
        f32 fmv_4 = 0.0f;
        if (!(static_cast<f64>(fval_1) > static_cast<f64>(fval_3))) {
            fmv_4 = fval_1;
        } else {
            fmv_4 = fval_3;
        }
        f32 fres_5 = botw::abi::call<f32>(0x02e5527cu, arg_p0, fmv_4);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_5);
    } else {
        f32 fres_6 = botw::abi::call<f32>(0x02e5527cu, arg_p0, fval_2);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_6);
    }
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    (void)detail::readField<u32>(stack_buf.ptr(), 0x14);
    return val_8;
}
BOTW_EXPORT(0x02bf2f54, &action_helper_02bf2f54);

void action_helper_02bf3270(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x108);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fres_3 = botw::abi::call<f32>(0x02e58b64u, arg_p0, fval_2);
    u32 val_4 = detail::readField<u32>(arg_p0, 0x10c);
    detail::writeField<f32>(arg_p0, 0x19c, fres_3);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(val_4), 0x0);
    f32 fmv_6 = 0.0f;
    if (!(static_cast<f64>(fval_5) < static_cast<f64>(0.00999999978f))) {
        fmv_6 = fval_5;
    } else {
        fmv_6 = 0.00999999978f;
    }
    detail::writeField<f32>(arg_p0, 0x1a0, fmv_6);
}
BOTW_EXPORT(0x02bf3270, &action_helper_02bf3270);

void action_helper_02cd4e94(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x24);
        u32 res_4 = botw::abi::call<u32>(0x03456f94u, val_3);
        detail::writeField<f32>(detail::globalPtr(res_4), 0x8, -1.0f);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x2c);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<f32>(detail::globalPtr(res_4), 0xc, fval_6);
    }
}
BOTW_EXPORT(0x02cd4e94, &action_helper_02cd4e94);

void action_helper_02cd4eec(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    if (res_2 == 0x0u) {
    } else {
        u32 val_3 = detail::readField<u32>(detail::globalPtr(res_2), 0x24);
        u32 res_4 = botw::abi::call<u32>(0x03456f94u, val_3);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x24);
        f32 fval_6 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<f32>(detail::globalPtr(res_4), 0x8, fval_6);
        u32 val_7 = detail::readField<u32>(arg_p0, 0x28);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_7), 0x0);
        detail::writeField<f32>(detail::globalPtr(res_4), 0xc, fval_8);
    }
}
BOTW_EXPORT(0x02cd4eec, &action_helper_02cd4eec);

void action_helper_02067530(void* arg_p0) {
    botw::abi::call<void>(0x037924b4u, detail::addOffset(arg_p0, 0x3c));
    u32 res_1 = botw::abi::call<u32>(0x0379253cu, detail::addOffset(arg_p0, 0x3c), 0.0f);
    if (!(res_1 == 0x0u)) {
        u8 flag_2 = detail::readField<u8>(arg_p0, 0xb);
        detail::writeField<u8>(arg_p0, 0xb, static_cast<u8>((static_cast<u32>(flag_2) | 0x4u)));
    }
}
BOTW_EXPORT(0x02067530, &action_helper_02067530);

void action_helper_0206ba8c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x51d0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x51cc,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x51bf, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x51c4, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x51c0, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x51c8, 3.40282347e+38f);
}
BOTW_EXPORT(0x0206ba8c, &action_helper_0206ba8c);

void action_helper_0206c20c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x51bc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x51b8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x51ab, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x51b0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x51ac, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x51b4, 3.40282347e+38f);
}
BOTW_EXPORT(0x0206c20c, &action_helper_0206c20c);

void action_helper_02070744() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4eb8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4eb4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x4ea7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4eac, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x4ea8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4eb0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02070744, &action_helper_02070744);

void action_helper_02077b80() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4880, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x487c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x486f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x4874, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x4870, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x4878, 3.40282347e+38f);
}
BOTW_EXPORT(0x02077b80, &action_helper_02077b80);

void action_helper_02082470() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3f78, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3f74,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3f67, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3f6c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3f68, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3f70, 3.40282347e+38f);
}
BOTW_EXPORT(0x02082470, &action_helper_02082470);

void action_helper_02083078() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3cb4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3cb0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3ca3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3ca8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3ca4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3cac, 3.40282347e+38f);
}
BOTW_EXPORT(0x02083078, &action_helper_02083078);

void action_helper_02083824() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3ca0, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3c9c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3c8f, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3c94, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3c90, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3c98, 3.40282347e+38f);
}
BOTW_EXPORT(0x02083824, &action_helper_02083824);

void action_helper_020865a8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3b38, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3b34,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3b27, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3b2c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3b28, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3b30, 3.40282347e+38f);
}
BOTW_EXPORT(0x020865a8, &action_helper_020865a8);

void action_helper_02086978() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3b24, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3b20,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3b13, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3b18, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3b14, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3b1c, 3.40282347e+38f);
}
BOTW_EXPORT(0x02086978, &action_helper_02086978);

void action_helper_02086c9c() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3b10, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3b0c,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3aff, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3b04, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3b00, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3b08, 3.40282347e+38f);
}
BOTW_EXPORT(0x02086c9c, &action_helper_02086c9c);

void action_helper_020875d8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3afc, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3af8,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3aeb, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3af0, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3aec, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3af4, 3.40282347e+38f);
}
BOTW_EXPORT(0x020875d8, &action_helper_020875d8);

void action_helper_02087aa8() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3ae8, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3ae4,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3ad7, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3adc, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3ad8, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3ae0, 3.40282347e+38f);
}
BOTW_EXPORT(0x02087aa8, &action_helper_02087aa8);

void action_helper_02088844() {
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3ac4, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3ac0,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3ab3, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104a0000u), -0x3ab8, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104a0000u), -0x3ab4, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(0x104a0000u), -0x3abc, 3.40282347e+38f);
}
BOTW_EXPORT(0x02088844, &action_helper_02088844);
} // namespace uking::action
