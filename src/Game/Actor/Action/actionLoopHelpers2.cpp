// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void action_helper_022c539c(void* arg_p0) { botw::abi::call<void>(0x022c4950u, arg_p0); }
BOTW_EXPORT(0x022c539c, &action_helper_022c539c);

bool action_helper_022ce3c0(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x0211bb9cu, arg_p0, heap);
}
BOTW_EXPORT(0x022ce3c0, &action_helper_022ce3c0);

void action_helper_022ce464(void* arg_p0) { botw::abi::call<void>(0x0211bedcu, arg_p0); }
BOTW_EXPORT(0x022ce464, &action_helper_022ce464);

void action_helper_022ce468(void* arg_p0) { botw::abi::call<void>(0x0211bf18u, arg_p0); }
BOTW_EXPORT(0x022ce468, &action_helper_022ce468);

void action_helper_0230a68c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6508, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x6500, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x650c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x6504,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x230af04u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008111cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1008111cu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1008111cu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10081148u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10081148u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10081148u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x230af04u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x100811c4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x100811c4u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x100811c4u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10081154u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10081154u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10081154u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x230af04u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10081084u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10081084u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10081084u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x100810acu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x100810acu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x100810acu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x230af04u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10081160u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10081160u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10081160u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1008106cu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1008106cu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1008106cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x230af04u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x100810bcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x100810bcu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x100810bcu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x100810e4u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x100810e4u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x100810e4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x230af04u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x100810f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x100810f0u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x100810f0u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10081078u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10081078u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10081078u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0230a68c, &action_helper_0230a68c);

void action_helper_02314668() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x7560, static_cast<u8>(0x0u));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x755c, 0x8004efu);
    detail::writeField<u8>(detail::globalPtr(0x104b0000u), 0x7561, static_cast<u8>(0xfeu));
    detail::writeField<u32>(detail::globalPtr(0x104b0000u), 0x7550, 0x0u);
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7554,
                            detail::bitsToFloat(0x7f800000u));
    detail::writeField<f32>(detail::globalPtr(0x104b0000u), 0x7558, 3.40282347e+38f);
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x23150c0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10083198u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10083198u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x0u;
            u32 lval_6 = 0x10083198u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_6 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_5;
        }
        u32 val_10 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_10);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_12 = detail::readGlobal<u8>(0x100831c4u);
        u32 mval_17 = 0u;
        if (static_cast<u32>(gflag_12) == 0x0u) {
            mval_17 = 0x0u;
        } else {
            u32 lval_13 = 0x100831c4u;
            u32 lval_14 = 0x0u;
            while (true) {
                u8 flag_15 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_15) != 0x0u) {
                    lval_13 = (lval_13 + 0x1u);
                    lval_14 = (lval_14 + 0x1u);
                    continue;
                } else {
                    lval_13 = (lval_13 + 0x1u);
                    lval_14 = (lval_14 + 0x1u);
                    break;
                }
            }
            mval_17 = lval_14;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x100831c4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_17);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_21 = detail::readGlobal<u32>(0x1048692cu);
    if (!(gval_21 != 0x0u)) {
        u32 gval_22 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_22 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x23150c0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10083240u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_24 = detail::readGlobal<u8>(0x10083240u);
        u32 mval_30 = 0u;
        if (static_cast<u32>(gflag_24) == 0x0u) {
            mval_30 = 0x0u;
        } else {
            u32 lval_25 = 0x10083240u;
            u32 lval_26 = 0x0u;
            while (true) {
                u8 flag_28 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_28) != 0x0u) {
                    lval_25 = (lval_25 + 0x1u);
                    lval_26 = (lval_26 + 0x1u);
                    continue;
                } else {
                    lval_25 = (lval_25 + 0x1u);
                    lval_26 = (lval_26 + 0x1u);
                    break;
                }
            }
            mval_30 = lval_26;
        }
        u32 val_31 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_30);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_30);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_31);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_33 = detail::readGlobal<u8>(0x100831d0u);
        u32 mval_37 = 0u;
        if (static_cast<u32>(gflag_33) == 0x0u) {
            mval_37 = 0x0u;
        } else {
            u32 lval_34 = 0x0u;
            u32 lval_35 = 0x100831d0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_35 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_34 = (lval_34 + 0x1u);
                    lval_35 = (lval_35 + 0x1u);
                    continue;
                } else {
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_37 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x100831d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_37);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_38 = detail::readGlobal<u32>(0x1048699cu);
    if (!(gval_38 != 0x0u)) {
        u32 gval_39 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_39 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x23150c0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10083100u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_41 = detail::readGlobal<u8>(0x10083100u);
        u32 mval_46 = 0u;
        if (static_cast<u32>(gflag_41) == 0x0u) {
            mval_46 = 0x0u;
        } else {
            u32 lval_42 = 0x0u;
            u32 lval_43 = 0x10083100u;
            while (true) {
                u8 flag_45 = detail::readGuest<u8>((lval_43 + 0x1u));
                if (static_cast<u32>(flag_45) != 0x0u) {
                    lval_42 = (lval_42 + 0x1u);
                    lval_43 = (lval_43 + 0x1u);
                    continue;
                } else {
                    lval_42 = (lval_42 + 0x1u);
                    lval_43 = (lval_43 + 0x1u);
                    break;
                }
            }
            mval_46 = lval_42;
        }
        u32 val_48 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_46);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_46);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_48);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_50 = detail::readGlobal<u8>(0x10083128u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_50) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_51 = 0x0u;
            u32 lval_52 = 0x10083128u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_52 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_51 = (lval_51 + 0x1u);
                    lval_52 = (lval_52 + 0x1u);
                    continue;
                } else {
                    lval_51 = (lval_51 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_51;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10083128u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_56 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_56 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_57 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (gval_57 != 0x0u) {
        } else {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x23150c0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100831dcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x100831dcu);
        u32 mval_65 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_65 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x100831dcu;
            while (true) {
                u8 flag_64 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_64) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_65 = lval_62;
        }
        u32 val_66 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_65);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_65);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_66);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_68 = detail::readGlobal<u8>(0x100830e8u);
        u32 mval_72 = 0u;
        if (static_cast<u32>(gflag_68) == 0x0u) {
            mval_72 = 0x0u;
        } else {
            u32 lval_69 = 0x0u;
            u32 lval_70 = 0x100830e8u;
            while (true) {
                u8 flag_71 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_71) != 0x0u) {
                    lval_69 = (lval_69 + 0x1u);
                    lval_70 = (lval_70 + 0x1u);
                    continue;
                } else {
                    lval_69 = (lval_69 + 0x1u);
                    break;
                }
            }
            mval_72 = lval_69;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x100830e8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_72);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
    }
    u32 gval_73 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_73 != 0x0u)) {
        u32 gval_74 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_74 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x23150c0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10083138u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_76 = detail::readGlobal<u8>(0x10083138u);
        u32 mval_80 = 0u;
        if (static_cast<u32>(gflag_76) == 0x0u) {
            mval_80 = 0x0u;
        } else {
            u32 lval_77 = 0x0u;
            u32 lval_78 = 0x10083138u;
            while (true) {
                u8 flag_79 = detail::readGuest<u8>((lval_78 + 0x1u));
                if (static_cast<u32>(flag_79) != 0x0u) {
                    lval_77 = (lval_77 + 0x1u);
                    lval_78 = (lval_78 + 0x1u);
                    continue;
                } else {
                    lval_77 = (lval_77 + 0x1u);
                    break;
                }
            }
            mval_80 = lval_77;
        }
        u32 val_81 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_80);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_80);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_81);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_83 = detail::readGlobal<u8>(0x10083160u);
        u32 mval_87 = 0u;
        if (static_cast<u32>(gflag_83) == 0x0u) {
            mval_87 = 0x0u;
        } else {
            u32 lval_84 = 0x0u;
            u32 lval_85 = 0x10083160u;
            while (true) {
                u8 flag_86 = detail::readGuest<u8>((lval_85 + 0x1u));
                if (static_cast<u32>(flag_86) != 0x0u) {
                    lval_84 = (lval_84 + 0x1u);
                    lval_85 = (lval_85 + 0x1u);
                    continue;
                } else {
                    lval_84 = (lval_84 + 0x1u);
                    break;
                }
            }
            mval_87 = lval_84;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10083160u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_87);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_88 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_88 != 0x0u)) {
        u32 gval_89 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_89 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x23150c0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1008316cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_91 = detail::readGlobal<u8>(0x1008316cu);
        u32 mval_95 = 0u;
        if (static_cast<u32>(gflag_91) == 0x0u) {
            mval_95 = 0x0u;
        } else {
            u32 lval_92 = 0x0u;
            u32 lval_93 = 0x1008316cu;
            while (true) {
                u8 flag_94 = detail::readGuest<u8>((lval_93 + 0x1u));
                if (static_cast<u32>(flag_94) != 0x0u) {
                    lval_92 = (lval_92 + 0x1u);
                    lval_93 = (lval_93 + 0x1u);
                    continue;
                } else {
                    lval_92 = (lval_92 + 0x1u);
                    break;
                }
            }
            mval_95 = lval_92;
        }
        u32 val_96 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_95);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_95);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_96);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_97 = detail::readGlobal<u8>(0x100830f4u);
        u32 mval_101 = 0u;
        if (static_cast<u32>(gflag_97) == 0x0u) {
            mval_101 = 0x0u;
        } else {
            u32 lval_98 = 0x0u;
            u32 lval_99 = 0x100830f4u;
            while (true) {
                u8 flag_100 = detail::readGuest<u8>((lval_99 + 0x1u));
                if (static_cast<u32>(flag_100) != 0x0u) {
                    lval_98 = (lval_98 + 0x1u);
                    lval_99 = (lval_99 + 0x1u);
                    continue;
                } else {
                    lval_98 = (lval_98 + 0x1u);
                    break;
                }
            }
            mval_101 = lval_98;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x100830f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_101);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02314668, &action_helper_02314668);

void action_helper_023389fc() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6700, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x6708, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x66fc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x6704,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x2339534u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10087f08u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10087f08u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10087f08u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10087f34u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10087f34u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10087f34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x2339534u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10087fb0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10087fb0u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10087fb0u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10087f40u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10087f40u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10087f40u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x2339534u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10087e64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10087e64u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10087e64u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10087e8cu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10087e8cu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10087e8cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x2339534u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10087f4cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10087f4cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10087f4cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10087e4cu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10087e4cu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10087e4cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x2339534u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10087e9cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10087e9cu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10087e9cu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10087ec4u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10087ec4u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10087ec4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x2339534u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10087ed0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10087ed0u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10087ed0u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10087e58u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10087e58u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10087e58u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x023389fc, &action_helper_023389fc);

u32 action_helper_0233d4a0(u32 arg_u0, void* arg_p1, u32 arg_u2) {
    (void)arg_u0;
    u32 val_1 = detail::readField<u32>(arg_p1, 0x0);
    u32 val_2 = detail::readField<u32>(arg_p1, 0x8);
    if (val_2 == (val_2 + ((val_1 << 2u) & 0xfffffffcu))) {
        return (val_2 + ((val_1 << 2u) & 0xfffffffcu));
    } else {
        (void)arg_u2;
        u32 lval_4 = ((val_1 << 2u) & 0xfffffffcu);
        (void)lval_4;
        u32 lval_5 = val_2;
        while (true) {
            u32 val_6 = detail::readField<u32>(detail::globalPtr(lval_5), 0x0);
            u32 res_7 = botw::abi::call<u32>(0x0378daccu, val_6, arg_u2);
            if (res_7 == 0x0u) {
                u32 val_8 = detail::readField<u32>(arg_p1, 0x0);
                u32 val_9 = detail::readField<u32>(arg_p1, 0x8);
                if ((lval_5 + 0x4u) != (val_9 + ((val_8 << 2u) & 0xfffffffcu))) {
                    lval_4 = ((val_8 << 2u) & 0xfffffffcu);
                    lval_5 = (lval_5 + 0x4u);
                    continue;
                } else {
                    return (val_9 + ((val_8 << 2u) & 0xfffffffcu));
                }
            } else {
                return lval_5;
            }
        }
    }
}
BOTW_EXPORT(0x0233d4a0, &action_helper_0233d4a0);

u32 action_helper_0233d548(void* arg_p0, u32 arg_u1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x10);
    if (static_cast<s32>(0x0u) >= static_cast<s32>(val_1)) {
        return 0x0u;
    } else {
        u32 lval_2 = val_1;
        u32 lval_3 = 0x0u;
        u32 lval_4 = 0x0u;
        while (true) {
            u32 mval_7 = 0u;
            if (lval_3 >= lval_2) {
                mval_7 = 0x0u;
            } else {
                u32 val_5 = detail::readField<u32>(arg_p0, 0x18);
                u32 val_6 = detail::readGuest<u32>(val_5 + lval_4);
                mval_7 = val_6;
            }
            u32 res_8 = botw::abi::call<u32>(0x0378daccu, mval_7, arg_u1);
            if (res_8 == 0x0u) {
                u32 val_9 = detail::readField<u32>(arg_p0, 0x10);
                if (static_cast<s32>((lval_3 + 0x1u)) < static_cast<s32>(val_9)) {
                    lval_2 = val_9;
                    lval_3 = (lval_3 + 0x1u);
                    lval_4 = (lval_4 + 0x4u);
                    continue;
                } else {
                    return 0x0u;
                }
            } else {
                return 0x1u;
            }
        }
    }
}
BOTW_EXPORT(0x0233d548, &action_helper_0233d548);

void action_helper_02357f60(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0xb8u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (val_2 == 0x0u) {
        return;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x02357a90u, arg_p0);
        if (res_3 == 0x0u) {
            return;
        } else {
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x500);
            if (val_4 == 0x0u) {
                return;
            } else {
                f32 fres_5 = detail::vcallAt<f32>(arg_p0, 0xc, 0x104);
                botw::abi::call<void>(0x03712e18u, val_2, detail::addOffset(stack_buf.ptr(), 0x38),
                                      0x1u, fres_5);
                detail::copyWords(detail::addOffset(stack_buf.ptr(), 0x68),
                                  detail::addOffset(arg_p0, 0x40), 12u);
                botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x68),
                                      detail::addOffset(stack_buf.ptr(), 0x38),
                                      detail::addOffset(stack_buf.ptr(), 0x8));
                u32 res_17 = botw::abi::call<u32>(0x037966a8u, val_1);
                u32 val_18 = detail::readField<u32>(detail::globalPtr(val_1), 0xf4);
                if (res_17 == 0x0u) {
                    if (val_18 == 0x0u) {
                        botw::abi::call<void>(0x03798598u, val_1,
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        return;
                    } else {
                        botw::abi::call<void>(0x03489708u, val_18, 0x10549dd0u, 1.1920929e-07f);
                        botw::abi::call<void>(0x03489868u, val_18, 0x10549dd0u, 1.1920929e-07f);
                        detail::vcallAt<void>(detail::globalPtr(val_1), 0xe8, 0x2ac,
                                              detail::addOffset(stack_buf.ptr(), 0x8), 0x1u, 0x0u);
                        botw::abi::call<void>(0x037b4ddcu, val_1);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x0344ae90u, res_17, 0x10549dd0u);
                    botw::abi::call<void>(0x0344afc8u, res_17, 0x10549dd0u);
                    detail::vcallAt<void>(detail::globalPtr(val_1), 0xe8, 0x2ac,
                                          detail::addOffset(stack_buf.ptr(), 0x8), 0x1u, 0x0u);
                    botw::abi::call<void>(0x037b4ddcu, val_1);
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02357f60, &action_helper_02357f60);

bool action_helper_0235b010(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x02357a88u, arg_p0, heap);
}
BOTW_EXPORT(0x0235b010, &action_helper_0235b010);

void action_helper_0235b1dc() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4a34, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4a3c, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x4a30, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x4a38,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x235bc6cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1008e114u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1008e114u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1008e114u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1008e140u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1008e140u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1008e140u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x235bc6cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1008e1bcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1008e1bcu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1008e1bcu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1008e14cu);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1008e14cu;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1008e14cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x235bc6cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1008e07cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1008e07cu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1008e07cu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1008e0a4u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1008e0a4u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1008e0a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x235bc6cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1008e158u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1008e158u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1008e158u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1008e064u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1008e064u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1008e064u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x235bc6cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1008e0b4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1008e0b4u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1008e0b4u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1008e0dcu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1008e0dcu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1008e0dcu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x235bc6cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1008e0e8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1008e0e8u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1008e0e8u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1008e070u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1008e070u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1008e070u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0235b1dc, &action_helper_0235b1dc);

void action_helper_0235c78c(u32 arg_u0) { botw::abi::call<void>(0x020de3e0u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x0235c78c, &action_helper_0235c78c);

void action_helper_0235c794(u32 arg_u0) { botw::abi::call<void>(0x020de408u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x0235c794, &action_helper_0235c794);

void action_helper_02367ebc(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u8 gflag_2 = detail::readGlobal<u8>(0x10263a00u);
    u32 val_3 = detail::readField<u32>(detail::addOffset(arg_p0, 0x3c), 0x0);
    u8 flag_4 = detail::readField<u8>(detail::globalPtr(val_3), 0x0);
    if (!(static_cast<u32>(flag_4) == static_cast<u32>(gflag_2))) {
        f32 fres_5 = botw::abi::call<f32>(0x02c19c50u, val_1, detail::addOffset(arg_p0, 0x3c));
        if (static_cast<s32>(0x1u) < static_cast<s32>(0x3u)) {
            u32 lval_6 = val_1;
            u32 lval_7 = 0x1u;
            u32 lval_8 = detail::guestAddrOf(detail::addOffset(arg_p0, 0x44));
            u32 lval_9 = detail::guestAddrOf(detail::addOffset(arg_p0, 0x3c));
            u32 lval_10 = static_cast<u32>(gflag_2);
            f32 flval_11 = fres_5;
            (void)flval_11;
            while (true) {
                u32 mval_13 = 0u;
                if (lval_7 >= 0x3u) {
                    mval_13 = lval_9;
                } else {
                    mval_13 = lval_8;
                }
                u32 val_14 = detail::readField<u32>(detail::globalPtr(mval_13), 0x0);
                u8 flag_15 = detail::readField<u8>(detail::globalPtr(val_14), 0x0);
                if (static_cast<u32>(flag_15) == lval_10) {
                    break;
                } else {
                    f32 fres_16 = botw::abi::call<f32>(0x02c19c50u, lval_6, mval_13);
                    if (static_cast<s32>((lval_7 + 0x1u)) < static_cast<s32>(0x3u)) {
                        lval_7 = (lval_7 + 0x1u);
                        lval_8 = (lval_8 + 0x8u);
                        flval_11 = fres_16;
                        continue;
                    } else {
                        flval_11 = fres_16;
                        break;
                    }
                }
            }
        } else {
        }
    }
}
BOTW_EXPORT(0x02367ebc, &action_helper_02367ebc);

void action_helper_0237d644(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            f32 fval_3 = detail::readField<f32>(arg_p0, 0x34);
            if (static_cast<f64>(fval_3) > static_cast<f64>(1.1920929e-07f)) {
                return;
            } else {
                while (true) {
                    u32 res_4 = botw::abi::call<u32>(0x0237cb48u, arg_p0);
                    if (!(res_4 == 0x0u)) {
                        botw::abi::call<void>(0x0237d1bcu, arg_p0, res_4);
                    }
                    u32 res_6 = botw::abi::call<u32>(0x0237cad0u, arg_p0);
                    if (static_cast<s32>(res_6) > static_cast<s32>(0x0u)) {
                        u32 val_7 = detail::readField<u32>(arg_p0, 0x14);
                        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_7), 0x0);
                        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x43300000u);
                        detail::writeField<u32>(stack_buf.ptr(), 0xc, (val_8 ^ 0x80000000u));
                        f64 dval_9 = detail::readField<f64>(stack_buf.ptr(), 0x8);
                        detail::writeField<f32>(arg_p0, 0x38,
                                                static_cast<f32>((dval_9 - 4503601774854144.0)));
                        detail::writeField<f32>(arg_p0, 0x34,
                                                static_cast<f32>((dval_9 - 4503601774854144.0)));
                        detail::writeField<f32>(arg_p0, 0x3c, -1.0f);
                        if (!(static_cast<f64>(static_cast<f32>((dval_9 - 4503601774854144.0))) >
                              static_cast<f64>(1.1920929e-07f))) {
                            continue;
                        } else {
                            return;
                        }
                    } else {
                        botw::abi::call<void>(0x030ea2ccu, arg_p0);
                        return;
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x0237d644, &action_helper_0237d644);

void action_helper_02384b44() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2ae4, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2aec, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2ae0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2ae8,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x23854ccu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10094cacu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10094cacu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10094cacu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10094cd8u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10094cd8u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10094cd8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x23854ccu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10094d88u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10094d88u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10094d88u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10094ce4u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10094ce4u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10094ce4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x23854ccu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10094cf0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10094cf0u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10094cf0u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10094d18u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10094d18u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10094d18u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x23854ccu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10094e1cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10094e1cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10094e1cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10094c94u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10094c94u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10094c94u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x23854ccu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10094d28u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10094d28u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10094d28u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10094d50u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10094d50u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10094d50u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x23854ccu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10094d5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10094d5cu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10094d5cu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10094ca0u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10094ca0u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10094ca0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02384b44, &action_helper_02384b44);

void action_helper_02385900() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2ad4, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2adc, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0x2ad0, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0x2ad8,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x2386174u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10095040u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10095040u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10095040u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1009506cu);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1009506cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1009506cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x2386174u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1009511cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1009511cu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1009511cu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10095078u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10095078u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10095078u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x2386174u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10095084u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10095084u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10095084u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x100950acu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x100950acu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x100950acu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x2386174u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100951b0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x100951b0u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x100951b0u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10095028u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10095028u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10095028u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x2386174u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x100950bcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x100950bcu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x100950bcu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x100950e4u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x100950e4u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x100950e4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x2386174u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x100950f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x100950f0u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x100950f0u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10095034u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10095034u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10095034u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02385900, &action_helper_02385900);

void action_helper_0238c2e8(void* arg_p0) { botw::abi::call<void>(0x0238c164u, arg_p0); }
BOTW_EXPORT(0x0238c2e8, &action_helper_0238c2e8);

u32 action_helper_0238c4c8(void* arg_p0) { return botw::abi::call<u32>(0x0238c46cu, arg_p0); }
BOTW_EXPORT(0x0238c4c8, &action_helper_0238c4c8);

void action_helper_0238c4f4(void* arg_p0) { botw::abi::call<void>(0x0238c164u, arg_p0); }
BOTW_EXPORT(0x0238c4f4, &action_helper_0238c4f4);

u32 action_helper_0238eda0(void* arg_p0, void* arg_p1, u32 arg_u2) {
    botw::GuestLocal<detail::LocalStorage<0xa0u>> stack_buf{};
    if (arg_p1 != nullptr) {
        u32 val_1 = detail::readField<u32>(arg_p1, 0x330);
        detail::copyWords(detail::addOffset(stack_buf.ptr(), 0x8), detail::globalPtr(val_1 + 0x34u),
                          12u);
        botw::abi::call<void>(0x03c6ff74u, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x38));
        u32 val_11 = detail::readField<u32>(arg_p0, 0x0);
        detail::copyWords(detail::addOffset(stack_buf.ptr(), 0x68),
                          detail::globalPtr(val_11 + 0x1f8u), 12u);
        botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x68), arg_u2);
        return 0x1u;
    } else {
        return 0x0u;
    }
}
BOTW_EXPORT(0x0238eda0, &action_helper_0238eda0);

void action_helper_0239e2e0() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xfd0, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xfd8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), -0xfcc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), -0xfd4,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x239eb54u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10099a78u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10099a78u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10099a78u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10099aa4u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10099aa4u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10099aa4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x239eb54u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10099b54u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10099b54u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10099b54u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10099ab0u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10099ab0u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10099ab0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x239eb54u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10099abcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10099abcu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10099abcu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10099ae4u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10099ae4u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10099ae4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x239eb54u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10099be8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10099be8u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10099be8u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10099a60u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10099a60u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10099a60u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x239eb54u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10099af4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10099af4u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10099af4u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10099b1cu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10099b1cu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10099b1cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x239eb54u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10099b28u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10099b28u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10099b28u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10099a6cu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10099a6cu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10099a6cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0239e2e0, &action_helper_0239e2e0);

void action_helper_023b6554(void* arg_p0) { botw::abi::call<void>(0x022f90a4u, arg_p0); }
BOTW_EXPORT(0x023b6554, &action_helper_023b6554);

void action_helper_023c03fc(void* arg_p0, u32 arg_u1) {
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x100a0cc0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x100a0cd4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100a0cfcu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x100a0ce8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x100a0cb8u);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10263910u);
        u32 val_3 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
        u32 res_4 =
            botw::abi::call<u32>(0x03985f28u, val_3, detail::addOffset(stack_buf.ptr(), 0x1c));
        detail::writeField<u32>(stack_buf.ptr(), 0x54, res_4);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, res_4);
        u32 res_5 = botw::abi::call<u32>(0x023c030cu, arg_p0, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, res_5);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10263910u);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
        u32 res_7 =
            botw::abi::call<u32>(0x03985f28u, val_6, detail::addOffset(stack_buf.ptr(), 0x24));
        u32 res_8 = botw::abi::call<u32>(0x023c030cu, arg_p0, 0x1u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, res_8);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10263910u);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
        u32 res_10 =
            botw::abi::call<u32>(0x03985f28u, val_9, detail::addOffset(stack_buf.ptr(), 0x2c));
        u32 res_11 = botw::abi::call<u32>(0x023c030cu, arg_p0, 0x2u);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, res_11);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10263910u);
        u32 val_12 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
        u32 res_13 =
            botw::abi::call<u32>(0x03985f28u, val_12, detail::addOffset(stack_buf.ptr(), 0x34));
        u32 res_14 = botw::abi::call<u32>(0x023c030cu, arg_p0, 0x3u);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, res_14);
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x10263910u);
        u32 val_15 = detail::readField<u32>(detail::globalPtr(val_1), 0x330);
        u32 res_16 =
            botw::abi::call<u32>(0x03985f28u, val_15, detail::addOffset(stack_buf.ptr(), 0x3c));
        detail::writeField<u32>(stack_buf.ptr(), 0xc, res_7);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, res_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, res_16);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, res_10);
        botw::abi::call<void>(0x037114d0u, val_2, 0x0u);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_2), 0x98);
        f32 fres_20 = botw::abi::call<f32>(0x03718858u, val_19,
                                           detail::addOffset(stack_buf.ptr(), 0x8), 0x0u, 0x1u);
        u32 lval_21 = 0x3u;
        u32 lval_22 = 0x0u;
        u32 lval_23 = 0x4u;
        u32 lval_24 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x44));
        u32 lval_25 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xc));
        f32 flval_26 = fres_20;
        while (true) {
            f32 fmv_57 = 0.0f;
            if ((arg_u1 & (((lval_22) & 0x20u) ? 0u : ((0x1u) << ((lval_22) & 0x1fu)))) == 0x0u) {
                fmv_57 = flval_26;
            } else {
                u32 val_41 = detail::readField<u32>(detail::globalPtr(val_2), 0x98);
                botw::abi::call<void>(0x03718858u, val_41, lval_25, 0x3u, 0x1u);
                botw::abi::call<void>(0x037114d0u, val_2, lval_21);
                u32 val_44 = detail::readField<u32>(detail::globalPtr(val_2), 0x94);
                u32 val_45 = detail::readField<u32>(detail::globalPtr(val_2), 0x98);
                u32 mval_46 = 0u;
                if (lval_21 >= val_44) {
                    mval_46 = val_45;
                } else {
                    mval_46 = (val_45 + static_cast<u32>(static_cast<s32>(lval_21) * 52));
                }
                botw::abi::call<void>(0x03718858u, mval_46, detail::addOffset(stack_buf.ptr(), 0x8),
                                      0x3u, 0x1u);
                u32 val_48 = detail::readField<u32>(detail::globalPtr(val_2), 0x94);
                u32 val_49 = detail::readField<u32>(detail::globalPtr(val_2), 0x98);
                u32 mval_50 = 0u;
                if (lval_21 >= val_48) {
                    mval_50 = val_49;
                } else {
                    mval_50 = (val_49 + static_cast<u32>(static_cast<s32>(lval_21) * 52));
                }
                botw::abi::call<void>(0x03718858u, mval_50, lval_25, 0x0u, 0x1u);
                u32 val_51 = detail::readField<u32>(detail::globalPtr(lval_24), 0x0);
                botw::abi::call<void>(0x037946f0u, arg_p0, val_51, 0x1u, (lval_22 + 0x3u), 0x0u,
                                      -1.0f);
                u32 val_53 = detail::readField<u32>(detail::globalPtr(val_2), 0x94);
                u32 val_54 = detail::readField<u32>(detail::globalPtr(val_2), 0x98);
                u32 mval_55 = 0u;
                if (lval_21 >= val_53) {
                    mval_55 = val_54;
                } else {
                    mval_55 = (val_54 + static_cast<u32>(static_cast<s32>(lval_21) * 52));
                }
                f32 fres_56 = botw::abi::call<f32>(0x03717e4cu, mval_55, 0x0u);
                fmv_57 = fres_56;
            }
            if ((lval_23 - 0x1u) != 0x0u) {
                lval_21 = (lval_21 + 0x1u);
                lval_22 = (lval_22 + 0x1u);
                lval_23 = (lval_23 - 0x1u);
                lval_24 = (lval_24 + 0x4u);
                lval_25 = (lval_25 + 0x4u);
                flval_26 = fmv_57;
                continue;
            } else {
                flval_26 = fmv_57;
                break;
            }
        }
        (void)detail::readField<u32>(detail::globalPtr(val_2), 0x94);
        u32 val_59 = detail::readField<u32>(detail::globalPtr(val_2), 0x98);
        botw::abi::call<void>(0x03717e4cu, val_59, 0x0u);
    }
}
BOTW_EXPORT(0x023c03fc, &action_helper_023c03fc);

void action_helper_023c0df8(void* arg_p0) {
    u32 lval_1 = 0x4u;
    u32 lval_2 = 0x3u;
    while (true) {
        u32 val_18 = detail::readField<u32>(arg_p0, 0x0);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x394);
        botw::abi::call<void>(0x0370d910u, val_19, lval_2, 0x0u, 0x1u);
        if ((lval_1 - 0x1u) != 0x0u) {
            lval_1 = (lval_1 - 0x1u);
            lval_2 = (lval_2 + 0x1u);
            continue;
        } else {
            break;
        }
    }
    u32 val_21 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0x394);
    botw::abi::call<void>(0x0370e02cu, val_22);
}
BOTW_EXPORT(0x023c0df8, &action_helper_023c0df8);

void action_helper_023cd7e8(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x38c);
    if (!(val_2 == 0x0u)) {
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0xffffffffu);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x101b139cu);
        u32 res_3 = botw::abi::call<u32>(0x03180344u, (val_2 + 0x4u),
                                         detail::addOffset(stack_buf.ptr(), 0x8));
        if (res_3 == 0x0u) {
        } else {
            (void)0x100a0000u;
            u32 lval_5 = res_3;
            u32 lval_6 = 0x0u;
            u32 lval_7 = 0x0u;
            while (true) {
                u32 res_20 = botw::abi::call<u32>(0x0378db34u, (lval_5 + 0x4u));
                u32 mval_27 = 0u;
                u32 mval_28 = 0u;
                if (res_20 == 0x0u) {
                    mval_27 = lval_6;
                    mval_28 = lval_7;
                } else {
                    u32 val_21 = detail::readField<u32>(detail::globalPtr((lval_5 + 0x4u)), 0x4);
                    u32 mval_25 = 0u;
                    u32 mval_26 = 0u;
                    if (val_21 == lval_7) {
                        mval_25 = lval_6;
                        mval_26 = lval_7;
                    } else {
                        u32 mval_23 = 0u;
                        u32 mval_24 = 0u;
                        if (lval_6 >= 0x2u) {
                            mval_23 = lval_6;
                            mval_24 = lval_7;
                        } else {
                            botw::abi::call<void>(0x023cd4a8u, arg_p0, (lval_5 + 0x4u), 1.0f);
                            mval_23 = (lval_6 + 0x1u);
                            mval_24 = val_21;
                        }
                        mval_25 = mval_23;
                        mval_26 = mval_24;
                    }
                    mval_27 = mval_25;
                    mval_28 = mval_26;
                }
                u32 res_29 = botw::abi::call<u32>(0x03180344u, (val_2 + 0x4u),
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                if (res_29 != 0x0u) {
                    lval_5 = res_29;
                    lval_6 = mval_27;
                    lval_7 = mval_28;
                    continue;
                } else {
                    lval_5 = res_29;
                    break;
                }
            }
        }
        botw::abi::call<void>(0x03180688u, detail::addOffset(stack_buf.ptr(), 0x8), 0x0u);
    }
}
BOTW_EXPORT(0x023cd7e8, &action_helper_023cd7e8);

f32 action_helper_023cee74(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x11c);
    if (static_cast<u32>(flag_1) == 0x0u) {
        return botw::abi::call<f32>(0x023c61c4u, arg_p0);
    } else {
        u32 val_2 = detail::readField<u32>(arg_p0, 0x118);
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
        return fval_3;
    }
}
BOTW_EXPORT(0x023cee74, &action_helper_023cee74);

u32 action_helper_023e5060(void* arg_p0) {
    u32 gval_1 = detail::readGlobal<u32>(0x104867bcu);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    if (!(gval_1 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x104867bcu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x104867b8u), 0x0, 0x100a5fc4u);
    }
    if (val_2 == 0x0u) {
        return 0x10549fecu;
    } else {
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0xe8, 0xc, 0x104867b8u);
        if (res_3 == 0x0u) {
            return 0x10549fecu;
        } else {
            if (val_2 != 0x0u) {
                u32 lval_4 = 0x0u;
                u32 lval_5 = 0x3u;
                u32 lval_6 = 0x0u;
                while (true) {
                    if (lval_4 >= 0x3u) {
                        u32 res_8 = botw::abi::call<u32>(0x031271f0u, (val_2 + 0xbf0u),
                                                         detail::addOffset(arg_p0, 0xa4));
                        u32 res_9 = botw::abi::call<u32>(0x0378da88u, res_8);
                        if (res_9 == 0x0u) {
                            if ((lval_5 - 0x1u) != 0x0u) {
                                lval_4 = (lval_4 + 0x1u);
                                lval_5 = (lval_5 - 0x1u);
                                lval_6 = (lval_6 + 0x2cu);
                                continue;
                            } else {
                                return detail::guestAddrOf(detail::addOffset(arg_p0, 0xa4));
                            }
                        } else {
                            u32 res_10 = botw::abi::call<u32>(0x0378db34u, res_8);
                            if (res_10 != 0x0u) {
                                if ((lval_5 - 0x1u) != 0x0u) {
                                    lval_4 = (lval_4 + 0x1u);
                                    lval_5 = (lval_5 - 0x1u);
                                    lval_6 = (lval_6 + 0x2cu);
                                    continue;
                                } else {
                                    return detail::guestAddrOf(detail::addOffset(arg_p0, 0xa4));
                                }
                            } else {
                                break;
                            }
                        }
                    } else {
                        u32 res_11 = botw::abi::call<u32>(
                            0x031271f0u, (val_2 + 0xbf0u),
                            (detail::guestAddrOf(detail::addOffset(arg_p0, 0xa4)) + lval_6));
                        u32 res_12 = botw::abi::call<u32>(0x0378da88u, res_11);
                        if (res_12 == 0x0u) {
                            if ((lval_5 - 0x1u) != 0x0u) {
                                lval_4 = (lval_4 + 0x1u);
                                lval_5 = (lval_5 - 0x1u);
                                lval_6 = (lval_6 + 0x2cu);
                                continue;
                            } else {
                                return detail::guestAddrOf(detail::addOffset(arg_p0, 0xa4));
                            }
                        } else {
                            u32 res_13 = botw::abi::call<u32>(0x0378db34u, res_11);
                            if (res_13 != 0x0u) {
                                if ((lval_5 - 0x1u) != 0x0u) {
                                    lval_4 = (lval_4 + 0x1u);
                                    lval_5 = (lval_5 - 0x1u);
                                    lval_6 = (lval_6 + 0x2cu);
                                    continue;
                                } else {
                                    return detail::guestAddrOf(detail::addOffset(arg_p0, 0xa4));
                                }
                            } else {
                                break;
                            }
                        }
                    }
                }
                u32 mval_14 = 0u;
                if (lval_4 >= 0x3u) {
                    mval_14 = detail::guestAddrOf(detail::addOffset(arg_p0, 0xa4));
                } else {
                    mval_14 = (detail::guestAddrOf(detail::addOffset(arg_p0, 0xa4)) + lval_6);
                }
                return mval_14;
            } else {
                return 0x10549fecu;
            }
        }
    }
}
BOTW_EXPORT(0x023e5060, &action_helper_023e5060);

u32 action_helper_023e665c(void* arg_p0, void* arg_p1, void* arg_p2) {
    (void)arg_p0;
    botw::GuestLocal<detail::LocalStorage<0x150u>> stack_buf{};
    detail::writeField<u32>(stack_buf.ptr(), 0x30, 0xfu);
    botw::abi::call<void>(0x034cc1f8u, detail::addOffset(stack_buf.ptr(), 0x6c), 0x0u,
                          detail::addOffset(stack_buf.ptr(), 0x30));
    detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x8u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x6c),
                          detail::addOffset(stack_buf.ptr(), 0x34));
    detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x6u);
    botw::abi::call<void>(0x034c9b4cu, detail::addOffset(stack_buf.ptr(), 0x6c),
                          detail::addOffset(stack_buf.ptr(), 0x38));
    u32 val_4 = detail::readField<u32>(arg_p2, 0x8);
    u32 val_5 = detail::readField<u32>(arg_p2, 0x0);
    u32 val_6 = detail::readField<u32>(arg_p2, 0x4);
    detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_4);
    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_6);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x28);
    detail::writeField<f32>(stack_buf.ptr(), 0x3c, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x1c, -1.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x18, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x40, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0x44, 2.0f);
    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_5);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, static_cast<f32>(fval_7 + 5.0f));
    if (detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x3c)) != 0xfffffff4u) {
        if (detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x48)) != 0x0u) {
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x48), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x48), 0x0, 0.0f);
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x48), 0x8, -2.0f);
        } else {
            u32 res_8 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_8 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_8), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_8), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_8), 0x8, -2.0f);
            }
        }
    } else {
        u32 res_9 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_9 == 0x0u)) {
            if (res_9 != 0x0u) {
                detail::writeField<f32>(detail::globalPtr(res_9), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_9), 0x0, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_9), 0x8, -2.0f);
            } else {
                u32 res_10 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_10 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_10), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_10), 0x0, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_10), 0x8, -2.0f);
                }
            }
        }
    }
    if (detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x3c)) != 0xffffffe8u) {
        if (detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x54)) != 0x0u) {
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x54), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x54), 0x0, 2.0f);
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x54), 0x8, 0.0f);
        } else {
            u32 res_11 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_11 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_11), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_11), 0x0, 2.0f);
                detail::writeField<f32>(detail::globalPtr(res_11), 0x8, 0.0f);
            }
        }
    } else {
        u32 res_12 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_12 == 0x0u)) {
            if (res_12 != 0x0u) {
                detail::writeField<f32>(detail::globalPtr(res_12), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_12), 0x0, 2.0f);
                detail::writeField<f32>(detail::globalPtr(res_12), 0x8, 0.0f);
            } else {
                u32 res_13 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_13 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x0, 2.0f);
                    detail::writeField<f32>(detail::globalPtr(res_13), 0x8, 0.0f);
                }
            }
        }
    }
    if (detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x3c)) != 0xffffffdcu) {
        if (detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x60)) != 0x0u) {
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x60), 0x4, 0.0f);
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x60), 0x0, -2.0f);
            detail::writeField<f32>(detail::addOffset(stack_buf.ptr(), 0x60), 0x8, 0.0f);
        } else {
            u32 res_14 = botw::abi::call<u32>(0x0308e578u, 0xcu);
            if (!(res_14 == 0x0u)) {
                detail::writeField<f32>(detail::globalPtr(res_14), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_14), 0x0, -2.0f);
                detail::writeField<f32>(detail::globalPtr(res_14), 0x8, 0.0f);
            }
        }
    } else {
        u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0xcu);
        if (!(res_15 == 0x0u)) {
            if (res_15 != 0x0u) {
                detail::writeField<f32>(detail::globalPtr(res_15), 0x4, 0.0f);
                detail::writeField<f32>(detail::globalPtr(res_15), 0x0, -2.0f);
                detail::writeField<f32>(detail::globalPtr(res_15), 0x8, 0.0f);
            } else {
                u32 res_16 = botw::abi::call<u32>(0x0308e578u, 0xcu);
                if (!(res_16 == 0x0u)) {
                    detail::writeField<f32>(detail::globalPtr(res_16), 0x4, 0.0f);
                    detail::writeField<f32>(detail::globalPtr(res_16), 0x0, -2.0f);
                    detail::writeField<f32>(detail::globalPtr(res_16), 0x8, 0.0f);
                }
            }
        }
    }
    detail::writeField<u32>(arg_p1, 0x0, 0x0u);
    (void)0x100a0000u;
    u32 lval_18 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x30));
    u32 lval_19 = 0x4u;
    u32 lval_20 = 0x0u;
    u32 lval_21 = 0x0u;
    while (true) {
        u32 val_35 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        u32 val_36 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_35);
        f32 fval_37 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        u32 val_38 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        f32 fval_39 = detail::readField<f32>(detail::globalPtr(lval_18), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_36);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_38);
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_41 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_42 = detail::readField<f32>(detail::globalPtr(lval_18), 0xc);
        f32 fval_43 = detail::readField<f32>(detail::globalPtr(lval_18), 0x10);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, static_cast<f32>(fval_37 + fval_39));
        detail::writeField<f32>(stack_buf.ptr(), 0x8, static_cast<f32>(fval_40 + fval_42));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, static_cast<f32>(fval_41 + fval_43));
        botw::abi::call<void>(0x034c9e7cu, detail::addOffset(stack_buf.ptr(), 0x6c),
                              detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x18), 10.0f);
        u32 res_45 =
            botw::abi::call<u32>(0x034cc2ccu, detail::addOffset(stack_buf.ptr(), 0x6c), 0x0u);
        u32 mval_51 = 0u;
        if (res_45 == 0x0u) {
            mval_51 = lval_21;
        } else {
            u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0xc4);
            detail::writeField<u32>(stack_buf.ptr(), 0x14, (val_46 & 0x3fu));
            u32 val_47 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            u32 mval_50 = 0u;
            if (val_47 == 0x8u) {
                mval_50 = lval_21;
            } else {
                u32 val_48 = detail::readField<u32>(arg_p1, 0x0);
                detail::writeField<u32>(
                    arg_p1, 0x0,
                    (val_48 | (((lval_20) & 0x20u) ? 0u : ((0x1u) << ((lval_20) & 0x1fu)))));
                mval_50 = (lval_21 + 0x1u);
            }
            mval_51 = mval_50;
        }
        if ((lval_19 - 0x1u) != 0x0u) {
            lval_18 = (lval_18 + 0xcu);
            lval_19 = (lval_19 - 0x1u);
            lval_20 = (lval_20 + 0x1u);
            lval_21 = mval_51;
            continue;
        } else {
            lval_21 = mval_51;
            break;
        }
    }
    botw::abi::call<void>(0x034cc278u, detail::addOffset(stack_buf.ptr(), 0x6c), 0x2u);
    return lval_21;
}
BOTW_EXPORT(0x023e665c, &action_helper_023e665c);

void action_helper_023e7adc(void* arg_p0) { botw::abi::call<void>(0x023e6be8u, arg_p0, 0x1u); }
BOTW_EXPORT(0x023e7adc, &action_helper_023e7adc);

void action_helper_023e8e08(void* arg_p0) { botw::abi::call<void>(0x020ff8c8u, arg_p0); }
BOTW_EXPORT(0x023e8e08, &action_helper_023e8e08);

void action_helper_023e8e0c(void* arg_p0) { botw::abi::call<void>(0x020ff980u, arg_p0); }
BOTW_EXPORT(0x023e8e0c, &action_helper_023e8e0c);

void action_helper_023e8e10(void* arg_p0) { botw::abi::call<void>(0x02100918u, arg_p0); }
BOTW_EXPORT(0x023e8e10, &action_helper_023e8e10);

bool action_helper_02413dcc(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x02412794u, arg_p0, heap);
}
BOTW_EXPORT(0x02413dcc, &action_helper_02413dcc);

void action_helper_02413dd0(void* arg_p0) { botw::abi::call<void>(0x02412798u, arg_p0); }
BOTW_EXPORT(0x02413dd0, &action_helper_02413dd0);

void action_helper_02414138(void* arg_p0) { botw::abi::call<void>(0x02412c50u, arg_p0); }
BOTW_EXPORT(0x02414138, &action_helper_02414138);

void action_helper_024187ac(void* arg_p0) { botw::abi::call<void>(0x0241857cu, arg_p0); }
BOTW_EXPORT(0x024187ac, &action_helper_024187ac);

void action_helper_02419bac(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u32 mval_4 = 0u;
    if (res_2 == 0x0u) {
        mval_4 = res_2;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0344a078u, res_2);
        mval_4 = res_3;
    }
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x02c19614u, mval_4);
    detail::vcallAt<void>(detail::globalPtr(res_6), 0x4, 0x1c);
    u32 res_9 = botw::abi::call<u32>(0x037a7ef0u, val_5,
                                     detail::readField<u32>(detail::globalPtr(res_6), 0x0));
    u32 mval_11 = 0u;
    if (res_9 == 0x0u) {
        mval_11 = res_9;
    } else {
        u32 res_10 = botw::abi::call<u32>(0x034a9b38u, res_9);
        mval_11 = res_10;
    }
    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_13 = botw::abi::call<u32>(0x02c1961cu, mval_11);
    detail::vcallAt<void>(detail::globalPtr(res_13), 0x4, 0x1c);
    u32 res_16 = botw::abi::call<u32>(0x037a7ef0u, val_12,
                                      detail::readField<u32>(detail::globalPtr(res_13), 0x0));
    if (!(res_16 == 0x0u)) {
        u32 res_17 = botw::abi::call<u32>(0x034a9b90u, res_16, 0x1u);
        detail::writeField<u8>(arg_p0, 0x20, static_cast<u8>((res_17 ^ 0x1u)));
        f32 fres_18 = botw::abi::call<f32>(0x034a9b38u, res_16);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(res_16), 0xc);
        if (static_cast<s32>(0x0u) >= static_cast<s32>(val_19)) {
        } else {
            u32 lval_20 = val_19;
            u32 lval_21 = 0x0u;
            u32 lval_22 = 0x0u;
            f32 flval_23 = fres_18;
            while (true) {
                u32 mval_27 = 0u;
                if (lval_21 >= lval_20) {
                    mval_27 = 0x0u;
                } else {
                    u32 val_25 = detail::readField<u32>(detail::globalPtr(res_16), 0x14);
                    u32 val_26 = detail::readGuest<u32>(val_25 + lval_22);
                    mval_27 = val_26;
                }
                u32 mval_30 = 0u;
                f32 fmv_31 = 0.0f;
                if (mval_27 == 0x0u) {
                    mval_30 = lval_20;
                    fmv_31 = flval_23;
                } else {
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x13u);
                    f32 fres_28 = botw::abi::call<f32>(0x03487360u, mval_27,
                                                       detail::addOffset(stack_buf.ptr(), 0x8));
                    u32 val_29 = detail::readField<u32>(detail::globalPtr(res_16), 0xc);
                    mval_30 = val_29;
                    fmv_31 = fres_28;
                }
                if (static_cast<s32>((lval_21 + 0x1u)) < static_cast<s32>(mval_30)) {
                    lval_20 = mval_30;
                    lval_21 = (lval_21 + 0x1u);
                    lval_22 = (lval_22 + 0x4u);
                    flval_23 = fmv_31;
                    continue;
                } else {
                    flval_23 = fmv_31;
                    break;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02419bac, &action_helper_02419bac);

void action_helper_02419f60(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_2 = botw::abi::call<u32>(0x037966a8u, val_1);
    u32 mval_4 = 0u;
    if (res_2 == 0x0u) {
        mval_4 = res_2;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x0344a064u, res_2);
        mval_4 = res_3;
    }
    u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_6 = botw::abi::call<u32>(0x02c19614u, mval_4);
    detail::vcallAt<void>(detail::globalPtr(res_6), 0x4, 0x1c);
    u32 res_9 = botw::abi::call<u32>(0x037a7ef0u, val_5,
                                     detail::readField<u32>(detail::globalPtr(res_6), 0x0));
    u32 mval_11 = 0u;
    if (res_9 == 0x0u) {
        mval_11 = res_9;
    } else {
        u32 res_10 = botw::abi::call<u32>(0x034a9ae0u, res_9);
        mval_11 = res_10;
    }
    u32 val_12 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_13 = botw::abi::call<u32>(0x02c1961cu, mval_11);
    detail::vcallAt<void>(detail::globalPtr(res_13), 0x4, 0x1c);
    u32 res_16 = botw::abi::call<u32>(0x037a7ef0u, val_12,
                                      detail::readField<u32>(detail::globalPtr(res_13), 0x0));
    if (!(res_16 == 0x0u)) {
        u8 flag_17 = detail::readField<u8>(arg_p0, 0x20);
        if (!(static_cast<u32>(flag_17) == 0x0u)) {
            f32 fres_18 = botw::abi::call<f32>(0x034a9ae0u, res_16);
            u32 val_19 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x3a0);
            if (val_20 == 0x0u) {
            } else {
                u32 val_21 = detail::readField<u32>(detail::globalPtr(res_16), 0xc);
                if (static_cast<s32>(0x0u) >= static_cast<s32>(val_21)) {
                } else {
                    u32 lval_22 = val_21;
                    u32 lval_23 = 0x0u;
                    u32 lval_24 = 0x0u;
                    f32 flval_25 = fres_18;
                    while (true) {
                        u32 mval_29 = 0u;
                        if (lval_24 >= lval_22) {
                            mval_29 = 0x0u;
                        } else {
                            u32 val_27 = detail::readField<u32>(detail::globalPtr(res_16), 0x14);
                            u32 val_28 = detail::readGuest<u32>(val_27 + lval_23);
                            mval_29 = val_28;
                        }
                        u32 mval_32 = 0u;
                        f32 fmv_33 = 0.0f;
                        if (mval_29 == 0x0u) {
                            mval_32 = lval_22;
                            fmv_33 = flval_25;
                        } else {
                            f32 fres_30 = botw::abi::call<f32>(0x034c1264u, val_20, mval_29);
                            u32 val_31 = detail::readField<u32>(detail::globalPtr(res_16), 0xc);
                            mval_32 = val_31;
                            fmv_33 = fres_30;
                        }
                        if (static_cast<s32>((lval_24 + 0x1u)) < static_cast<s32>(mval_32)) {
                            lval_22 = mval_32;
                            lval_23 = (lval_23 + 0x4u);
                            lval_24 = (lval_24 + 0x1u);
                            flval_25 = fmv_33;
                            continue;
                        } else {
                            flval_25 = fmv_33;
                            break;
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02419f60, &action_helper_02419f60);

bool action_helper_02420274(void* arg_p0, void* heap) {
    return botw::abi::call<bool>(0x0241e5b8u, arg_p0, heap);
}
BOTW_EXPORT(0x02420274, &action_helper_02420274);

void action_helper_024202c8(void* arg_p0) { botw::abi::call<void>(0x0241e7d0u, arg_p0); }
BOTW_EXPORT(0x024202c8, &action_helper_024202c8);

void action_helper_024202cc(void* arg_p0) { botw::abi::call<void>(0x0241ef84u, arg_p0); }
BOTW_EXPORT(0x024202cc, &action_helper_024202cc);

void action_helper_024223f8(void* arg_p0) { botw::abi::call<void>(0x02421c94u, arg_p0); }
BOTW_EXPORT(0x024223f8, &action_helper_024223f8);

void action_helper_024223fc(void* arg_p0) { botw::abi::call<void>(0x02421c94u, arg_p0); }
BOTW_EXPORT(0x024223fc, &action_helper_024223fc);

void action_helper_02422400(void* arg_p0) { botw::abi::call<void>(0x02421c94u, arg_p0); }
BOTW_EXPORT(0x02422400, &action_helper_02422400);

void action_helper_02422cf8(void* arg_p0) { botw::abi::call<void>(0x02421c94u, arg_p0); }
BOTW_EXPORT(0x02422cf8, &action_helper_02422cf8);

void action_helper_02424c98(void* arg_p0) { botw::abi::call<void>(0x023fec98u, arg_p0); }
BOTW_EXPORT(0x02424c98, &action_helper_02424c98);

void action_helper_02427208(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    botw::abi::call<void>(0x0236c5e8u, arg_p0);
    u32 val_2 = detail::readField<u32>(arg_p0, 0x0);
    u32 res_3 = botw::abi::call<u32>(0x03798d08u, val_2);
    if (!(res_3 == 0x0u)) {
        u32 gval_4 = detail::readGlobal<u32>(0x10485ce0u);
        u32 val_5 = detail::readField<u32>(arg_p0, 0x0);
        if (!(gval_4 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10485ce0u), 0x0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x10485ce4u), 0x0, 0x100b1b14u);
        }
        if (!(val_5 == 0x0u)) {
            u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_5), 0xe8, 0xc, 0x10485ce4u);
            if (!(res_6 == 0x0u)) {
                if (!(val_5 == 0x0u)) {
                    u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x550);
                    if (!(val_7 == 0x0u)) {
                        botw::abi::call<void>(0x02b0b674u, val_7);
                    }
                    u32 val_8 = detail::readField<u32>(arg_p0, 0xac);
                    u32 val_9 = detail::readField<u32>(detail::globalPtr(res_3), 0x14);
                    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_8), 0x0);
                    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_10);
                    u32 val_11 = detail::readField<u32>(detail::globalPtr(val_8), 0x4);
                    detail::writeField<u32>(stack_buf.ptr(), 0xc, val_11);
                    u32 val_12 = detail::readField<u32>(detail::globalPtr(val_8), 0x8);
                    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_12);
                    f32 fval_13 = detail::readField<f32>(detail::globalPtr(val_5), 0x268);
                    f32 fval_14 = detail::readField<f32>(detail::globalPtr(val_5), 0x26c);
                    detail::writeField<f32>(stack_buf.ptr(), 0x14,
                                            static_cast<f32>(fval_13 * 30.0f));
                    detail::writeField<f32>(stack_buf.ptr(), 0x18,
                                            static_cast<f32>(fval_14 * 30.0f));
                    f32 fval_15 = detail::readField<f32>(detail::globalPtr(val_5), 0x270);
                    u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x14);
                    u32 val_17 = detail::readField<u32>(stack_buf.ptr(), 0x18);
                    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
                    detail::writeField<u32>(stack_buf.ptr(), 0x24, val_17);
                    detail::writeField<u32>(stack_buf.ptr(), 0x20, val_16);
                    detail::writeField<f32>(stack_buf.ptr(), 0x1c,
                                            static_cast<f32>(fval_15 * 30.0f));
                    u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
                    detail::writeField<u32>(stack_buf.ptr(), 0x28, val_18);
                    u32 val_19 = detail::readField<u32>(detail::globalPtr(res_3), 0x18);
                    u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
                    botw::abi::call<void>(0x03489868u, val_20,
                                          detail::addOffset(stack_buf.ptr(), 0x20), 1.1920929e-07f);
                    if (!(static_cast<s32>(val_9) <= static_cast<s32>(0x0u))) {
                        u32 lval_21 = 0x0u;
                        u32 lval_22 = val_9;
                        u32 lval_23 = 0x0u;
                        while (true) {
                            u32 val_26 = detail::readField<u32>(detail::globalPtr(res_3), 0x14);
                            u32 val_27 = detail::readField<u32>(detail::globalPtr(res_3), 0x18);
                            u32 mval_28 = 0u;
                            if (lval_23 >= val_26) {
                                mval_28 = val_27;
                            } else {
                                mval_28 = (val_27 + lval_21);
                            }
                            u32 val_29 = detail::readField<u32>(detail::globalPtr(mval_28), 0x0);
                            botw::abi::call<void>(0x03489708u, val_29,
                                                  detail::addOffset(stack_buf.ptr(), 0x8),
                                                  1.1920929e-07f);
                            if ((lval_22 - 0x1u) != 0x0u) {
                                lval_21 = (lval_21 + 0x4u);
                                lval_22 = (lval_22 - 0x1u);
                                lval_23 = (lval_23 + 0x1u);
                                continue;
                            } else {
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}
BOTW_EXPORT(0x02427208, &action_helper_02427208);

void action_helper_02428ffc(void* arg_p0) { botw::abi::call<void>(0x023fec98u, arg_p0); }
BOTW_EXPORT(0x02428ffc, &action_helper_02428ffc);

void action_helper_0242a694(void* arg_p0) { botw::abi::call<void>(0x023fec98u, arg_p0); }
BOTW_EXPORT(0x0242a694, &action_helper_0242a694);

void action_helper_0243e12c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x74f8,
                            detail::bitsToFloat(0x7f800000u));
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x104c0000u), 0x74fc, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x7500, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x104c0000u), 0x74f4, 0x0u);
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x243f24cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x100b578cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x100b578cu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x100b578cu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x100b57b8u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x100b57b8u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x100b57b8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x243f24cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x100b5834u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x100b5834u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x100b5834u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x100b57c4u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x100b57c4u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x100b57c4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x243f24cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x100b56f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x100b56f4u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x100b56f4u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x100b571cu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x100b571cu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x100b571cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x243f24cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x100b57d0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x100b57d0u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x100b57d0u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x100b56acu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x100b56acu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x100b56acu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x243f24cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x100b572cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x100b572cu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x100b572cu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x100b5754u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x100b5754u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x100b5754u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x243f24cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x100b5760u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x100b5760u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x100b5760u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x100b56e8u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x100b56e8u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x100b56e8u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0243e12c, &action_helper_0243e12c);

void action_helper_02462654(void* arg_p0, void* arg_p1) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x58);
    f32 fval_2 = detail::readField<f32>(arg_p1, 0x8);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    botw::abi::call<void>(0x0245af14u, arg_p0, fval_3, fval_2);
}
BOTW_EXPORT(0x02462654, &action_helper_02462654);

void action_helper_02b8f6a0(void* arg_p0) { botw::abi::call<void>(0x02b8f654u, arg_p0); }
BOTW_EXPORT(0x02b8f6a0, &action_helper_02b8f6a0);

void action_helper_02b91838(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x200);
    if (static_cast<u32>(flag_1) == 0x1u) {
        botw::abi::call<void>(0x02b917fcu, arg_p0);
        return;
    } else {
        botw::abi::call<void>(0x02b916e8u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x02b91838, &action_helper_02b91838);

void action_helper_02b96b68(void* arg_p0) { botw::abi::call<void>(0x02b96b28u, arg_p0); }
BOTW_EXPORT(0x02b96b68, &action_helper_02b96b68);

void action_helper_02b9ee4c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0xd1);
    if (static_cast<u32>(flag_1) < 0x1u) {
        botw::abi::call<void>(0x02b9e6f4u, arg_p0);
        return;
    } else {
        if (static_cast<u32>(flag_1) == 0x1u) {
            botw::abi::call<void>(0x02b9e95cu, arg_p0);
            return;
        } else {
            if (static_cast<u32>(flag_1) == 0x2u) {
                botw::abi::call<void>(0x02b9ebb0u, arg_p0);
                return;
            } else {
                return;
            }
        }
    }
}
BOTW_EXPORT(0x02b9ee4c, &action_helper_02b9ee4c);

void action_helper_02ba0ba8() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x1dd8, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x1de0, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x1dd4, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x1ddc,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x2ba1b2cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b3c2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x101b3c2cu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x101b3c2cu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x101b3c58u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x101b3c58u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x101b3c58u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x2ba1b2cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x101b3cd4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x101b3cd4u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x101b3cd4u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x101b3c64u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x101b3c64u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x101b3c64u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x2ba1b2cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x101b3b94u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x101b3b94u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x101b3b94u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x101b3bbcu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x101b3bbcu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x101b3bbcu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x2ba1b2cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x101b3c70u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x101b3c70u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x101b3c70u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x101b3b7cu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x101b3b7cu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x101b3b7cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x2ba1b2cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x101b3bccu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x101b3bccu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x101b3bccu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x101b3bf4u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x101b3bf4u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x101b3bf4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x2ba1b2cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x101b3c00u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x101b3c00u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x101b3c00u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x101b3b88u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x101b3b88u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x101b3b88u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02ba0ba8, &action_helper_02ba0ba8);

void action_helper_02ba94cc() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x1c1c, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x1c24, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x1c18, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x1c20,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x2baa09cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b5500u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x101b5500u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x101b5500u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x101b552cu);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x101b552cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x101b552cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x2baa09cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x101b55a8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x101b55a8u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x101b55a8u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x101b5538u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x101b5538u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x101b5538u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x2baa09cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x101b5468u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x101b5468u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x101b5468u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x101b5490u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x101b5490u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x101b5490u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x2baa09cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x101b5544u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x101b5544u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x101b5544u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x101b5450u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x101b5450u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x101b5450u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x2baa09cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x101b54a0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x101b54a0u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x101b54a0u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x101b54c8u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x101b54c8u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x101b54c8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x2baa09cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x101b54d4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x101b54d4u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x101b54d4u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x101b545cu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x101b545cu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x101b545cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02ba94cc, &action_helper_02ba94cc);

void action_helper_02bab4b0() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x1aac, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x1ab4, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10510000u), -0x1aa8, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x10510000u), -0x1ab0,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x2bac264u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101b5d70u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x101b5d70u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x101b5d70u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x101b5d9cu);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x101b5d9cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x101b5d9cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x2bac264u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x101b5e18u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x101b5e18u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x101b5e18u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x101b5da8u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x101b5da8u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x101b5da8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x2bac264u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x101b5cd8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x101b5cd8u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x101b5cd8u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x101b5d00u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x101b5d00u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x101b5d00u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x2bac264u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x101b5db4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x101b5db4u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x101b5db4u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x101b5cc0u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x101b5cc0u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x101b5cc0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x2bac264u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x101b5d10u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x101b5d10u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x101b5d10u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x101b5d38u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x101b5d38u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x101b5d38u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x2bac264u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x101b5d44u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x101b5d44u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x101b5d44u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x101b5cccu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x101b5cccu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x101b5cccu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02bab4b0, &action_helper_02bab4b0);

void action_helper_02bbdfec(u32 arg_u0) {
    u32 val_1 = detail::readField<u32>(detail::globalPtr(((arg_u0 + 0x80u) + 0x0u)), 0x70);
    if (!(val_1 == 0x0u)) {
        if (0x0u >= 0x3u) {
            botw::abi::call<void>(0x02e579c4u, (arg_u0 + 0x80u));
        } else {
            botw::abi::call<void>(0x02e579c4u, ((arg_u0 + 0x80u) + 0x0u));
        }
    }
    if (static_cast<s32>(0x1u) < static_cast<s32>(0x3u)) {
        u32 lval_5 = 0x74u;
        u32 lval_6 = 0x74u;
        u32 lval_7 = 0x1u;
        u32 lval_8 = (arg_u0 + 0x80u);
        while (true) {
            u32 mval_11 = 0u;
            u32 mval_12 = 0u;
            if (lval_7 >= 0x3u) {
                mval_11 = lval_8;
                mval_12 = lval_5;
            } else {
                mval_11 = (lval_8 + lval_6);
                mval_12 = lval_6;
            }
            u32 val_13 = detail::readField<u32>(detail::globalPtr(mval_11), 0x70);
            if (!(val_13 == 0x0u)) {
                if (lval_7 >= 0x3u) {
                    botw::abi::call<void>(0x02e579c4u, lval_8);
                } else {
                    botw::abi::call<void>(0x02e579c4u, (lval_8 + mval_12));
                }
            }
            if (static_cast<s32>((lval_7 + 0x1u)) < static_cast<s32>(0x3u)) {
                lval_5 = (mval_12 + 0x74u);
                lval_6 = (lval_6 + 0x74u);
                lval_7 = (lval_7 + 0x1u);
                continue;
            } else {
                break;
            }
        }
    }
}
BOTW_EXPORT(0x02bbdfec, &action_helper_02bbdfec);

void action_helper_02bd0480(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x168);
    botw::abi::call<void>(0x02bd0448u, arg_p0, detail::addOffset(arg_p0, 0xbc), val_1);
}
BOTW_EXPORT(0x02bd0480, &action_helper_02bd0480);

void action_helper_02bd048c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x168);
    botw::abi::call<void>(0x02bd0448u, arg_p0, detail::addOffset(arg_p0, 0xcc), val_1);
}
BOTW_EXPORT(0x02bd048c, &action_helper_02bd048c);

u32 action_helper_02bd04b0(u32 arg_u0) {
    return botw::abi::call<u32>(0x02bd0498u, (arg_u0 + 0x1a8u), 0x2u);
}
BOTW_EXPORT(0x02bd04b0, &action_helper_02bd04b0);

void action_helper_02bd06cc(u32 arg_u0) {
    botw::abi::call<void>(0x02bd060cu, arg_u0, (arg_u0 + 0x54u));
}
BOTW_EXPORT(0x02bd06cc, &action_helper_02bd06cc);

void action_helper_02bd0868(u32 arg_u0) {
    botw::abi::call<void>(0x02bd06d4u, arg_u0, (arg_u0 + 0x60u));
}
BOTW_EXPORT(0x02bd0868, &action_helper_02bd0868);

void action_helper_02bd09c4(u32 arg_u0) {
    botw::abi::call<void>(0x02bd0870u, arg_u0, (arg_u0 + 0x64u));
}
BOTW_EXPORT(0x02bd09c4, &action_helper_02bd09c4);

void action_helper_02bd17ec(u32 arg_u0) {
    botw::abi::call<void>(0x02bd17bcu, arg_u0, (arg_u0 + 0x40u));
}
BOTW_EXPORT(0x02bd17ec, &action_helper_02bd17ec);

void action_helper_02bd196c(u32 arg_u0) {
    botw::abi::call<void>(0x02bd1910u, arg_u0, (arg_u0 + 0x48u));
}
BOTW_EXPORT(0x02bd196c, &action_helper_02bd196c);

void action_helper_02bd1f6c(u32 arg_u0) {
    botw::abi::call<void>(0x02bd1e54u, arg_u0, (arg_u0 + 0x3cu));
}
BOTW_EXPORT(0x02bd1f6c, &action_helper_02bd1f6c);

void action_helper_02bd1fd8(u32 arg_u0) {
    botw::abi::call<void>(0x02bd1f74u, arg_u0, (arg_u0 + 0x44u));
}
BOTW_EXPORT(0x02bd1fd8, &action_helper_02bd1fd8);

void action_helper_02bd2004(u32 arg_u0) {
    botw::abi::call<void>(0x02bd1fe0u, arg_u0, (arg_u0 + 0x68u));
}
BOTW_EXPORT(0x02bd2004, &action_helper_02bd2004);

void action_helper_02bd261c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x1ab);
    if (static_cast<u32>(flag_1) < 0x1u) {
        botw::abi::call<void>(0x02bd207cu, arg_p0);
        return;
    } else {
        if (static_cast<u32>(flag_1) == 0x1u) {
            botw::abi::call<void>(0x02bd22fcu, arg_p0);
            return;
        } else {
            if (static_cast<u32>(flag_1) < 0x3u) {
                botw::abi::call<void>(0x02bd25d4u, arg_p0);
                return;
            } else {
                if (static_cast<u32>(flag_1) == 0x3u) {
                    botw::abi::call<void>(0x02bd25d8u, arg_p0);
                    return;
                } else {
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bd261c, &action_helper_02bd261c);

void action_helper_02bd2818(u32 arg_u0) {
    botw::abi::call<void>(0x02bd2750u, arg_u0, (arg_u0 + 0xbcu));
}
BOTW_EXPORT(0x02bd2818, &action_helper_02bd2818);

u32 action_helper_02bd3b0c(u32 arg_u0, void* arg_p1, f32 arg_f0, f32 arg_f1) {
    (void)arg_f0;
    (void)arg_f1;
    f32 fval_1 = detail::readField<f32>(arg_p1, 0x0);
    return botw::abi::call<u32>(0x02034490u, arg_u0, fval_1, (arg_f1 * arg_f0));
}
BOTW_EXPORT(0x02bd3b0c, &action_helper_02bd3b0c);

void action_helper_02bd3c98(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x88);
    botw::abi::call<void>(0x02bd3c60u, arg_p0, detail::addOffset(arg_p0, 0x34), val_1);
}
BOTW_EXPORT(0x02bd3c98, &action_helper_02bd3c98);

void action_helper_02bd43f4(u32 arg_u0) {
    botw::abi::call<void>(0x02bd432cu, arg_u0, (arg_u0 + 0x34u));
}
BOTW_EXPORT(0x02bd43f4, &action_helper_02bd43f4);

void action_helper_02bd90f4(void* arg_p0, u32 arg_u1) {
    botw::abi::call<void>(0x02bd8ea4u, arg_p0, arg_u1, 1.0f);
}
BOTW_EXPORT(0x02bd90f4, &action_helper_02bd90f4);

void action_helper_02bd9100(void* arg_p0, u32 arg_u1) {
    botw::abi::call<void>(0x02bd8ea4u, arg_p0, arg_u1, 0.5f);
}
BOTW_EXPORT(0x02bd9100, &action_helper_02bd9100);

void action_helper_02bd910c(void* arg_p0, u32 arg_u1) {
    botw::abi::call<void>(0x02bd8ea4u, arg_p0, arg_u1, 0.0f);
}
BOTW_EXPORT(0x02bd910c, &action_helper_02bd910c);

void action_helper_02bde684(void* arg_p0, u32 arg_u1) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x3a0);
    if (static_cast<u32>(flag_1) < 0x1u) {
        botw::abi::call<void>(0x02bde44cu, arg_p0, arg_u1);
        return;
    } else {
        if (static_cast<u32>(flag_1) == 0x1u) {
            botw::abi::call<void>(0x02bde4ecu, arg_p0, arg_u1);
            return;
        } else {
            if (static_cast<u32>(flag_1) < 0x3u) {
                botw::abi::call<void>(0x02bde600u, arg_p0, arg_u1);
                return;
            } else {
                if (static_cast<u32>(flag_1) == 0x3u) {
                    botw::abi::call<void>(0x02bde4ecu, arg_p0, arg_u1);
                    return;
                } else {
                    return;
                }
            }
        }
    }
}
BOTW_EXPORT(0x02bde684, &action_helper_02bde684);

void action_helper_02bed26c(void* arg_p0) {
    u8 flag_1 = detail::readField<u8>(arg_p0, 0x169);
    if (static_cast<u32>(flag_1) != 0x0u) {
        if (static_cast<u32>(flag_1) != 0x1u) {
            if (static_cast<u32>(flag_1) != 0x2u) {
                if (static_cast<u32>(flag_1) != 0x3u) {
                    botw::abi::call<void>(0x02bed16cu, arg_p0);
                    return;
                } else {
                    botw::abi::call<void>(0x02becf0cu, arg_p0);
                    return;
                }
            } else {
                botw::abi::call<void>(0x02becbbcu, arg_p0);
                return;
            }
        } else {
            botw::abi::call<void>(0x02becb4cu, arg_p0);
            return;
        }
    } else {
        botw::abi::call<void>(0x02bec778u, arg_p0);
        return;
    }
}
BOTW_EXPORT(0x02bed26c, &action_helper_02bed26c);

void action_helper_02bf8b1c(void* arg_p0) {
    u32 val_1 = detail::readField<u32>(arg_p0, 0x28);
    if (val_1 == 0x1u) {
        botw::abi::call<void>(0x02bf87ccu, arg_p0);
        return;
    } else {
        if (val_1 == 0x2u) {
            botw::abi::call<void>(0x02bf8808u, arg_p0);
            return;
        } else {
            botw::abi::call<void>(0x02bf8468u, arg_p0);
            return;
        }
    }
}
BOTW_EXPORT(0x02bf8b1c, &action_helper_02bf8b1c);

void action_helper_02ccbe6c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10520000u), -0x2c38, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x10520000u), -0x2c40, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10520000u), -0x2c34, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x10520000u), -0x2c3c,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x2ccc6e4u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x101d7398u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x101d7398u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x101d7398u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x101d73c4u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x101d73c4u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x101d73c4u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x2ccc6e4u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x101d7440u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x101d7440u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x101d7440u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x101d73d0u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x101d73d0u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x101d73d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x2ccc6e4u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x101d7300u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x101d7300u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x101d7300u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x101d7328u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x101d7328u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x101d7328u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x2ccc6e4u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x101d73dcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x101d73dcu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x101d73dcu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x101d72e8u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x101d72e8u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x101d72e8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x2ccc6e4u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x101d7338u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x101d7338u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x101d7338u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x101d7360u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x101d7360u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x101d7360u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x2ccc6e4u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x101d736cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x101d736cu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x101d736cu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x101d72f4u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x101d72f4u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x101d72f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x02ccbe6c, &action_helper_02ccbe6c);

void action_helper_031137e4() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4ec0, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4ec8, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4ebc, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4ec4,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x3114238u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10281670u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10281670u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10281670u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1028169cu);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1028169cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1028169cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x3114238u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10281718u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10281718u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10281718u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x102816a8u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x102816a8u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x102816a8u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x3114238u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x102815d8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x102815d8u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x102815d8u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10281600u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10281600u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10281600u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x3114238u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x102816b4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x102816b4u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x102816b4u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x102815c0u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x102815c0u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x102815c0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x3114238u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10281610u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10281610u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10281610u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10281638u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10281638u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10281638u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x3114238u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10281644u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10281644u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10281644u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x102815ccu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x102815ccu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x102815ccu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x031137e4, &action_helper_031137e4);

void action_helper_03115870() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4e90, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4e98, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4e8c, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4e94,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x31162b8u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10281f00u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10281f00u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10281f00u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10281f2cu);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10281f2cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10281f2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x31162b8u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10281fa8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10281fa8u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10281fa8u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10281f38u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10281f38u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10281f38u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x31162b8u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10281e68u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10281e68u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10281e68u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10281e90u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10281e90u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10281e90u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x31162b8u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10281f44u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10281f44u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10281f44u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10281e50u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10281e50u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10281e50u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x31162b8u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10281ea0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10281ea0u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10281ea0u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x10281ec8u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x10281ec8u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x10281ec8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x31162b8u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10281ed4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10281ed4u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10281ed4u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10281e5cu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10281e5cu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10281e5cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x03115870, &action_helper_03115870);

void action_helper_031197a4(void* arg_p0) {
    botw::GuestLocal<detail::LocalStorage<0xf0u>> stack_buf{};
    u32 res_1 = detail::vcallAt<u32>(arg_p0, 0xc, 0x2c);
    if (res_1 != 0x0u) {
        return;
    } else {
        u32 res_2 = detail::vcallAt<u32>(arg_p0, 0xc, 0x24);
        if (res_2 != 0x0u) {
            return;
        } else {
            u32 val_3 = detail::readField<u32>(arg_p0, 0x0);
            u32 val_4 = detail::readField<u32>(detail::globalPtr(val_3), 0x394);
            if (val_4 != 0x0u) {
                u8 flag_5 = detail::readField<u8>(arg_p0, 0x10);
                if (static_cast<u32>(flag_5) == 0x0u) {
                    detail::vcallAt<void>(arg_p0, 0xc, 0x104, val_4, val_3,
                                          static_cast<u32>(flag_5));
                    const u32 slot = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
                    const u32 seq_bank = detail::vcallAt<u32>(arg_p0, 0xc, 0x124);
                    u32 res_9 = botw::abi::call<u32>(0x03794838u, arg_p0, slot, seq_bank);
                    if (!(res_9 == 0x0u)) {
                        botw::abi::call<void>(0x030ea2ccu, arg_p0);
                    }
                } else {
                    u32 val_10 = detail::readField<u32>(detail::globalPtr(val_3), 0x500);
                    if (val_10 == 0x0u) {
                        const u32 slot = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
                        const u32 seq_bank = detail::vcallAt<u32>(arg_p0, 0xc, 0x124);
                        u32 res_13 = botw::abi::call<u32>(0x03794838u, arg_p0, slot, seq_bank);
                        if (!(res_13 == 0x0u)) {
                            botw::abi::call<void>(0x030ea2ccu, arg_p0);
                        }
                    } else {
                        f32 fres_14 = detail::vcallAt<f32>(arg_p0, 0xc, 0x114);
                        botw::abi::call<void>(0x03712e18u, val_4,
                                              detail::addOffset(stack_buf.ptr(), 0x38), 0x1u,
                                              fres_14);
                        detail::vcallWithThis<void>(
                            arg_p0, 0xc, 0x10c, detail::addOffset(stack_buf.ptr(), 0x98), arg_p0);
                        detail::copyWords(detail::addOffset(stack_buf.ptr(), 0x68),
                                          detail::addOffset(stack_buf.ptr(), 0x98), 12u);
                        botw::abi::call<void>(0x03c6fe90u, detail::addOffset(stack_buf.ptr(), 0x68),
                                              detail::addOffset(stack_buf.ptr(), 0x38),
                                              detail::addOffset(stack_buf.ptr(), 0x8));
                        u32 res_25 = botw::abi::call<u32>(0x037966a8u, val_3);
                        u32 val_26 = detail::readField<u32>(detail::globalPtr(val_3), 0xf4);
                        if (res_25 == 0x0u) {
                            if (val_26 == 0x0u) {
                                botw::abi::call<void>(0x03798598u, val_3,
                                                      detail::addOffset(stack_buf.ptr(), 0x8));
                                const u32 slot = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
                                const u32 seq_bank = detail::vcallAt<u32>(arg_p0, 0xc, 0x124);
                                u32 res_30 =
                                    botw::abi::call<u32>(0x03794838u, arg_p0, slot, seq_bank);
                                if (!(res_30 == 0x0u)) {
                                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                                }
                            } else {
                                botw::abi::call<void>(0x03489708u, val_26, 0x10549dd0u,
                                                      1.1920929e-07f);
                                botw::abi::call<void>(0x03489868u, val_26, 0x10549dd0u,
                                                      1.1920929e-07f);
                                botw::abi::call<void>(0x03486cd4u, val_26,
                                                      detail::addOffset(stack_buf.ptr(), 0x8),
                                                      0x1u);
                                const u32 slot = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
                                const u32 seq_bank = detail::vcallAt<u32>(arg_p0, 0xc, 0x124);
                                u32 res_35 =
                                    botw::abi::call<u32>(0x03794838u, arg_p0, slot, seq_bank);
                                if (!(res_35 == 0x0u)) {
                                    botw::abi::call<void>(0x030ea2ccu, arg_p0);
                                }
                            }
                        } else {
                            botw::abi::call<void>(0x0344ae90u, res_25, 0x10549dd0u);
                            botw::abi::call<void>(0x0344afc8u, res_25, 0x10549dd0u);
                            botw::abi::call<void>(0x0344b964u, res_25,
                                                  detail::addOffset(stack_buf.ptr(), 0x8));
                            const u32 slot = detail::vcallAt<u32>(arg_p0, 0xc, 0x11c);
                            const u32 seq_bank = detail::vcallAt<u32>(arg_p0, 0xc, 0x124);
                            u32 res_41 = botw::abi::call<u32>(0x03794838u, arg_p0, slot, seq_bank);
                            if (!(res_41 == 0x0u)) {
                                botw::abi::call<void>(0x030ea2ccu, arg_p0);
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
    }
}
BOTW_EXPORT(0x031197a4, &action_helper_031197a4);

void action_helper_0311cc4c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4dfc,
                            detail::bitsToFloat(0x7f800000u));
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4df8, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4df4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4e00, 0x0u);
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x311d674u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x102830e8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x102830e8u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x102830e8u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10283114u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10283114u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10283114u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x311d674u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x10283190u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x10283190u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x10283190u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x10283120u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x10283120u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x10283120u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x311d674u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x10283050u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x10283050u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x10283050u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x10283078u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x10283078u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x10283078u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x311d674u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1028312cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1028312cu);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1028312cu;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10283008u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10283008u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10283008u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x311d674u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x10283088u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x10283088u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x10283088u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x102830b0u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x102830b0u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x102830b0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x311d674u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x102830bcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x102830bcu);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x102830bcu;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x10283044u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x10283044u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x10283044u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0311cc4c, &action_helper_0311cc4c);

void action_helper_0311dd0c() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4dec,
                            detail::bitsToFloat(0x7f800000u));
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x4de8, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4de4, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x4df0, 0x0u);
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x311e734u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x10283454u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x10283454u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x10283454u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x10283480u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x10283480u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x10283480u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x311e734u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x102834fcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x102834fcu);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x102834fcu;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1028348cu);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1028348cu;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1028348cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x311e734u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x102833bcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x102833bcu);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x102833bcu;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x102833e4u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x102833e4u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x102833e4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x311e734u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x10283498u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x10283498u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x10283498u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x10283374u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x10283374u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x10283374u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x311e734u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x102833f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x102833f4u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x102833f4u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1028341cu);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1028341cu;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1028341cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x311e734u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x10283428u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x10283428u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x10283428u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x102833b0u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x102833b0u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x102833b0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0311dd0c, &action_helper_0311dd0c);

void action_helper_0326c778() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x364c,
                            detail::bitsToFloat(0x7f800000u));
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x3648, 3.40282347e+38f);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x3644, 0x8004efu);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x3650, 0x0u);
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x326d1a0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029b810u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1029b810u);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1029b810u;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1029b83cu);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1029b83cu;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1029b83cu);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x326d1a0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1029b8b8u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1029b8b8u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1029b8b8u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1029b848u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1029b848u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1029b848u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x326d1a0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1029b778u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1029b778u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1029b778u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1029b7a0u);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1029b7a0u;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1029b7a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x326d1a0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1029b854u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1029b854u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1029b854u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1029b748u);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1029b748u;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1029b748u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x326d1a0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1029b7b0u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1029b7b0u);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1029b7b0u;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1029b7d8u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1029b7d8u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1029b7d8u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x326d1a0u);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1029b7e4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1029b7e4u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1029b7e4u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1029b76cu);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1029b76cu;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1029b76cu);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0326c778, &action_helper_0326c778);

void action_helper_0326da40() {
    botw::GuestLocal<detail::LocalStorage<0x118u>> stack_buf{};
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x3638, 3.40282347e+38f);
    u32 gval_1 = detail::readGlobal<u32>(0x104868fcu);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x3640, 0x0u);
    detail::writeField<u32>(detail::globalPtr(0x10550000u), -0x3634, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(0x10550000u), -0x363c,
                            detail::bitsToFloat(0x7f800000u));
    if (gval_1 != 0x0u) {
    } else {
        u32 gval_2 = detail::readGlobal<u32>(0x10486900u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x68fc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x0u);
        if (!(gval_2 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6900, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486904u, 0x5u, 0x8u, 0x326e65cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x10, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, 0x10486904u);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, 0x1029bb3cu);
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, 0x1048692cu);
        u8 gflag_4 = detail::readGlobal<u8>(0x1029bb3cu);
        u32 mval_8 = 0u;
        if (static_cast<u32>(gflag_4) == 0x0u) {
            mval_8 = 0x0u;
        } else {
            u32 lval_5 = 0x1029bb3cu;
            u32 lval_6 = 0x0u;
            while (true) {
                u8 flag_7 = detail::readGuest<u8>((lval_5 + 0x1u));
                if (static_cast<u32>(flag_7) != 0x0u) {
                    lval_5 = (lval_5 + 0x1u);
                    lval_6 = (lval_6 + 0x1u);
                    continue;
                } else {
                    lval_6 = (lval_6 + 0x1u);
                    break;
                }
            }
            mval_8 = lval_6;
        }
        u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x8);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd4, mval_8);
        detail::writeField<u32>(stack_buf.ptr(), 0xd0, val_9);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa0),
                              detail::addOffset(stack_buf.ptr(), 0xd0));
        u8 gflag_11 = detail::readGlobal<u8>(0x1029bb68u);
        u32 mval_15 = 0u;
        if (static_cast<u32>(gflag_11) == 0x0u) {
            mval_15 = 0x0u;
        } else {
            u32 lval_12 = 0x0u;
            u32 lval_13 = 0x1029bb68u;
            while (true) {
                u8 flag_14 = detail::readGuest<u8>((lval_13 + 0x1u));
                if (static_cast<u32>(flag_14) != 0x0u) {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    continue;
                } else {
                    lval_12 = (lval_12 + 0x1u);
                    lval_13 = (lval_13 + 0x1u);
                    break;
                }
            }
            mval_15 = lval_12;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x0, 0x1029bb68u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x8, 0x10486904u);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0x4, mval_15);
        detail::writeField<u32>(detail::globalPtr(0x10499cf4u), 0xc, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, 0x1048692cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x10486904u);
    }
    u32 gval_20 = detail::readGlobal<u32>(0x1048692cu);
    if (gval_20 != 0x0u) {
    } else {
        u32 gval_21 = detail::readGlobal<u32>(0x10486930u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x692c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x0u);
        if (!(gval_21 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6930, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486934u, 0xdu, 0x8u, 0x326e65cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x28, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, 0x10486934u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, 0x1029bbe4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xac, 0x1048699cu);
        u8 gflag_23 = detail::readGlobal<u8>(0x1029bbe4u);
        u32 mval_28 = 0u;
        if (static_cast<u32>(gflag_23) == 0x0u) {
            mval_28 = 0x0u;
        } else {
            u32 lval_24 = 0x0u;
            u32 lval_25 = 0x1029bbe4u;
            while (true) {
                u8 flag_27 = detail::readGuest<u8>((lval_25 + 0x1u));
                if (static_cast<u32>(flag_27) != 0x0u) {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    continue;
                } else {
                    lval_24 = (lval_24 + 0x1u);
                    lval_25 = (lval_25 + 0x1u);
                    break;
                }
            }
            mval_28 = lval_24;
        }
        u32 val_30 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xdc, mval_28);
        detail::writeField<u32>(stack_buf.ptr(), 0xd8, val_30);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xa8),
                              detail::addOffset(stack_buf.ptr(), 0xd8));
        u8 gflag_32 = detail::readGlobal<u8>(0x1029bb74u);
        u32 mval_38 = 0u;
        if (static_cast<u32>(gflag_32) == 0x0u) {
            mval_38 = 0x0u;
        } else {
            u32 lval_33 = 0x1029bb74u;
            u32 lval_34 = 0x0u;
            while (true) {
                u8 flag_36 = detail::readGuest<u8>((lval_33 + 0x1u));
                if (static_cast<u32>(flag_36) != 0x0u) {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    continue;
                } else {
                    lval_33 = (lval_33 + 0x1u);
                    lval_34 = (lval_34 + 0x1u);
                    break;
                }
            }
            mval_38 = lval_34;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x0, 0x1029bb74u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x8, 0x10486934u);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0x4, mval_38);
        detail::writeField<u32>(detail::globalPtr(0x10499d04u), 0xc, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, 0x1048699cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, 0x10486934u);
    }
    u32 gval_40 = detail::readGlobal<u32>(0x1048699cu);
    if (gval_40 != 0x0u) {
    } else {
        u32 gval_41 = detail::readGlobal<u32>(0x104869a0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x699c, 0x1u);
        if (!(gval_41 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69a0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869a4u, 0x5u, 0x8u, 0x326e65cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x40, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb0, 0x104869a4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x44, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x38, 0x1029baa4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb4, 0x104869ccu);
        u8 gflag_43 = detail::readGlobal<u8>(0x1029baa4u);
        u32 mval_48 = 0u;
        if (static_cast<u32>(gflag_43) == 0x0u) {
            mval_48 = 0x0u;
        } else {
            u32 lval_44 = 0x0u;
            u32 lval_45 = 0x1029baa4u;
            while (true) {
                u8 flag_47 = detail::readGuest<u8>((lval_45 + 0x1u));
                if (static_cast<u32>(flag_47) != 0x0u) {
                    lval_44 = (lval_44 + 0x1u);
                    lval_45 = (lval_45 + 0x1u);
                    continue;
                } else {
                    lval_44 = (lval_44 + 0x1u);
                    break;
                }
            }
            mval_48 = lval_44;
        }
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x3c, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe4, mval_48);
        detail::writeField<u32>(stack_buf.ptr(), 0xe0, val_49);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0xe0));
        u8 gflag_51 = detail::readGlobal<u8>(0x1029baccu);
        u32 mval_55 = 0u;
        if (static_cast<u32>(gflag_51) == 0x0u) {
            mval_55 = 0x0u;
        } else {
            u32 lval_52 = 0x0u;
            u32 lval_53 = 0x1029baccu;
            while (true) {
                u8 flag_54 = detail::readGuest<u8>((lval_53 + 0x1u));
                if (static_cast<u32>(flag_54) != 0x0u) {
                    lval_52 = (lval_52 + 0x1u);
                    lval_53 = (lval_53 + 0x1u);
                    continue;
                } else {
                    lval_52 = (lval_52 + 0x1u);
                    break;
                }
            }
            mval_55 = lval_52;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x0, 0x1029baccu);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x8, 0x104869a4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0x4, mval_55);
        detail::writeField<u32>(detail::globalPtr(0x10499d14u), 0xc, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x4c, 0x104869ccu);
        detail::writeField<u32>(stack_buf.ptr(), 0x48, 0x104869a4u);
    }
    u32 gval_57 = detail::readGlobal<u32>(0x104869ccu);
    if (!(gval_57 != 0x0u)) {
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69cc, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x0u);
        u32 gval_58 = detail::readGlobal<u32>(0x104869d0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x0u);
        if (!(gval_58 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x0, 0x0u);
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69d0, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x8, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0xc, 0x3u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x4, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x14, 0x1u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x18, 0x2u);
            detail::writeField<u32>(detail::globalPtr(0x104869d4u), 0x10, 0x0u);
        }
        u32 gval_59 = detail::readGlobal<u32>(0x104869f0u);
        if (!(gval_59 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x69f0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x104869f4u, 0x7u, 0x8u, 0x326e65cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x58, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0xb8, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, 0x1029bb80u);
        detail::writeField<u32>(stack_buf.ptr(), 0xbc, 0x10486a2cu);
        u8 gflag_61 = detail::readGlobal<u8>(0x1029bb80u);
        u32 mval_66 = 0u;
        if (static_cast<u32>(gflag_61) == 0x0u) {
            mval_66 = 0x0u;
        } else {
            u32 lval_62 = 0x0u;
            u32 lval_63 = 0x1029bb80u;
            while (true) {
                u8 flag_65 = detail::readGuest<u8>((lval_63 + 0x1u));
                if (static_cast<u32>(flag_65) != 0x0u) {
                    lval_62 = (lval_62 + 0x1u);
                    lval_63 = (lval_63 + 0x1u);
                    continue;
                } else {
                    lval_62 = (lval_62 + 0x1u);
                    break;
                }
            }
            mval_66 = lval_62;
        }
        u32 val_67 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xec, mval_66);
        detail::writeField<u32>(stack_buf.ptr(), 0xe8, val_67);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xb8),
                              detail::addOffset(stack_buf.ptr(), 0xe8));
        u8 gflag_69 = detail::readGlobal<u8>(0x1029ba8cu);
        u32 mval_73 = 0u;
        if (static_cast<u32>(gflag_69) == 0x0u) {
            mval_73 = 0x0u;
        } else {
            u32 lval_70 = 0x1029ba8cu;
            u32 lval_71 = 0x0u;
            while (true) {
                u8 flag_72 = detail::readGuest<u8>((lval_70 + 0x1u));
                if (static_cast<u32>(flag_72) != 0x0u) {
                    lval_70 = (lval_70 + 0x1u);
                    lval_71 = (lval_71 + 0x1u);
                    continue;
                } else {
                    lval_71 = (lval_71 + 0x1u);
                    break;
                }
            }
            mval_73 = lval_71;
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x60, 0x104869f4u);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, 0x10486a2cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, 0x104869f0u);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x0, 0x1029ba8cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x4, mval_73);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0xc, 0x10486a2cu);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x10, 0x104869d4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x8, 0x104869f4u);
        detail::writeField<u32>(detail::globalPtr(0x10499d24u), 0x14, 0x104869f0u);
    }
    u32 gval_74 = detail::readGlobal<u32>(0x10486a2cu);
    if (!(gval_74 != 0x0u)) {
        u32 gval_75 = detail::readGlobal<u32>(0x10486a30u);
        detail::writeField<u32>(detail::globalPtr(0x10480000u), 0x6a2c, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x0u);
        if (!(gval_75 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a30u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a34u, 0x5u, 0x8u, 0x326e65cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x78, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc0, 0x10486a34u);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, 0x1029badcu);
        detail::writeField<u32>(stack_buf.ptr(), 0xc4, 0x10486a5cu);
        u8 gflag_77 = detail::readGlobal<u8>(0x1029badcu);
        u32 mval_81 = 0u;
        if (static_cast<u32>(gflag_77) == 0x0u) {
            mval_81 = 0x0u;
        } else {
            u32 lval_78 = 0x0u;
            u32 lval_79 = 0x1029badcu;
            while (true) {
                u8 flag_80 = detail::readGuest<u8>((lval_79 + 0x1u));
                if (static_cast<u32>(flag_80) != 0x0u) {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    continue;
                } else {
                    lval_78 = (lval_78 + 0x1u);
                    lval_79 = (lval_79 + 0x1u);
                    break;
                }
            }
            mval_81 = lval_78;
        }
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x70);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf4, mval_81);
        detail::writeField<u32>(stack_buf.ptr(), 0xf0, val_83);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc0),
                              detail::addOffset(stack_buf.ptr(), 0xf0));
        u8 gflag_85 = detail::readGlobal<u8>(0x1029bb04u);
        u32 mval_89 = 0u;
        if (static_cast<u32>(gflag_85) == 0x0u) {
            mval_89 = 0x0u;
        } else {
            u32 lval_86 = 0x0u;
            u32 lval_87 = 0x1029bb04u;
            while (true) {
                u8 flag_88 = detail::readGuest<u8>((lval_87 + 0x1u));
                if (static_cast<u32>(flag_88) != 0x0u) {
                    lval_86 = (lval_86 + 0x1u);
                    lval_87 = (lval_87 + 0x1u);
                    continue;
                } else {
                    lval_86 = (lval_86 + 0x1u);
                    break;
                }
            }
            mval_89 = lval_86;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x0, 0x1029bb04u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x8, 0x10486a34u);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0x4, mval_89);
        detail::writeField<u32>(detail::globalPtr(0x10499cd4u), 0xc, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x84, 0x10486a5cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x80, 0x10486a34u);
    }
    u32 gval_90 = detail::readGlobal<u32>(0x10486a5cu);
    if (!(gval_90 != 0x0u)) {
        u32 gval_91 = detail::readGlobal<u32>(0x10486a60u);
        detail::writeField<u32>(detail::globalPtr(0x10486a5cu), 0x0, 0x1u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x0u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x0u);
        if (!(gval_91 != 0x0u)) {
            detail::writeField<u32>(detail::globalPtr(0x10486a60u), 0x0, 0x1u);
            botw::abi::call<void>(0x0420cbd8u, 0x10486a64u, 0x5u, 0x8u, 0x326e65cu);
        }
        detail::writeField<u32>(stack_buf.ptr(), 0x90, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0xc8, 0x10486a64u);
        detail::writeField<u32>(stack_buf.ptr(), 0x94, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x88, 0x1029bb10u);
        detail::writeField<u32>(stack_buf.ptr(), 0xcc, 0x10486a8cu);
        u8 gflag_93 = detail::readGlobal<u8>(0x1029bb10u);
        u32 mval_97 = 0u;
        if (static_cast<u32>(gflag_93) == 0x0u) {
            mval_97 = 0x0u;
        } else {
            u32 lval_94 = 0x0u;
            u32 lval_95 = 0x1029bb10u;
            while (true) {
                u8 flag_96 = detail::readGuest<u8>((lval_95 + 0x1u));
                if (static_cast<u32>(flag_96) != 0x0u) {
                    lval_94 = (lval_94 + 0x1u);
                    lval_95 = (lval_95 + 0x1u);
                    continue;
                } else {
                    lval_94 = (lval_94 + 0x1u);
                    break;
                }
            }
            mval_97 = lval_94;
        }
        u32 val_98 = detail::readField<u32>(stack_buf.ptr(), 0x88);
        detail::writeField<u32>(stack_buf.ptr(), 0x8c, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xfc, mval_97);
        detail::writeField<u32>(stack_buf.ptr(), 0xf8, val_98);
        botw::abi::call<void>(0x03c6d9acu, detail::addOffset(stack_buf.ptr(), 0xc8),
                              detail::addOffset(stack_buf.ptr(), 0xf8));
        u8 gflag_99 = detail::readGlobal<u8>(0x1029ba98u);
        u32 mval_103 = 0u;
        if (static_cast<u32>(gflag_99) == 0x0u) {
            mval_103 = 0x0u;
        } else {
            u32 lval_100 = 0x0u;
            u32 lval_101 = 0x1029ba98u;
            while (true) {
                u8 flag_102 = detail::readGuest<u8>((lval_101 + 0x1u));
                if (static_cast<u32>(flag_102) != 0x0u) {
                    lval_100 = (lval_100 + 0x1u);
                    lval_101 = (lval_101 + 0x1u);
                    continue;
                } else {
                    lval_100 = (lval_100 + 0x1u);
                    break;
                }
            }
            mval_103 = lval_100;
        }
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x0, 0x1029ba98u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x8, 0x10486a64u);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0x4, mval_103);
        detail::writeField<u32>(detail::globalPtr(0x10499ce4u), 0xc, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, 0x10486a8cu);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, 0x10486a64u);
    }
}
BOTW_EXPORT(0x0326da40, &action_helper_0326da40);

void action_helper_0327f210(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x0327f188u, (arg_u0 - 0x10u), arg_u1);
}
BOTW_EXPORT(0x0327f210, &action_helper_0327f210);

void action_helper_0327fd50(u32 arg_u0) { botw::abi::call<void>(0x0327fd44u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x0327fd50, &action_helper_0327fd50);

void action_helper_0327fe80(u32 arg_u0) { botw::abi::call<void>(0x0327fdf4u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x0327fe80, &action_helper_0327fe80);

void action_helper_03280508(u32 arg_u0) { botw::abi::call<void>(0x032804fcu, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x03280508, &action_helper_03280508);

void action_helper_03280638(u32 arg_u0) { botw::abi::call<void>(0x03280510u, (arg_u0 - 0x10u)); }
BOTW_EXPORT(0x03280638, &action_helper_03280638);

void action_helper_03280be0(u32 arg_u0, u32 arg_u1) {
    botw::abi::call<void>(0x03280b9cu, (arg_u0 - 0x10u), arg_u1);
}
BOTW_EXPORT(0x03280be0, &action_helper_03280be0);

void action_helper_0338f6a8(void* arg_p0) { botw::abi::call<void>(0x0338f680u, arg_p0); }
BOTW_EXPORT(0x0338f6a8, &action_helper_0338f6a8);

} // namespace uking::action
