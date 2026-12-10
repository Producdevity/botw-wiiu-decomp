// Dual-mode Wii U / native layout.
#include "Game/Actor/Action/actionGuestHelpers.h"
namespace uking::action {

ksys::act::ai::ActionBase* action_helper_02b97aa4(void* param_p0, void* param_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x180);
    u32 val_2 = detail::readField<u32>(param_p0, 0x184);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
    u32 mval_5 = 0u;
    if (static_cast<f64>(fval_3) == static_cast<f64>(fval_4)) {
        detail::writeField<f32>(param_p1, 0x0, fval_3);
        mval_5 = detail::guestAddrOf(param_p0);
    } else {
        f32 fres_6 = botw::abi::call<f32>(0x02e5527cu);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fres_6);
        u32 res_7 =
            botw::abi::call<u32>(0x02b966c0u, param_p0, detail::addOffset(stack_buf.ptr(), 0xc));
        detail::writeField<u32>(stack_buf.ptr(), 0x8, res_7);
        f32 fval_8 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        botw::abi::call<void>(0x02b96758u, param_p0, fval_8);
        f32 fres_10 = botw::abi::call<f32>(0x02b979b0u, param_p0);
        detail::writeField<f32>(param_p1, 0x0, fres_10);
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_5);
}
BOTW_EXPORT(0x02b97aa4, &action_helper_02b97aa4);

ksys::act::ai::ActionBase* action_helper_02b9a028(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x1bc);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x0);
    if (!((val_2 < 0x2u))) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    detail::writeField<u8>(param_p0, 0x1e2, static_cast<u8>(val_2));
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02b9a028, &action_helper_02b9a028);

ksys::act::ai::ActionBase* action_helper_02b9ad50(void* param_p0) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x1e6);
    u32 val_2 = (0x1u - static_cast<u32>(flag_1));
    u32 val_3 = (~(val_2) + val_2 + static_cast<u32>((static_cast<u32>(flag_1) <= 0x1u)));
    u32 val_4 = (0u - val_3);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x02b9ad50, &action_helper_02b9ad50);

ksys::act::ai::ActionBase* action_helper_02b9b244() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e5c1a8u);
}
BOTW_EXPORT(0x02b9b244, &action_helper_02b9b244);

ksys::act::ai::ActionBase* action_helper_02b9deac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b9deac, &action_helper_02b9deac);

ksys::act::ai::ActionBase* action_helper_02b9deb8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b9deb8, &action_helper_02b9deb8);

ksys::act::ai::ActionBase* action_helper_02b9dec0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b9dec0, &action_helper_02b9dec0);

ksys::act::ai::ActionBase* action_helper_02b9e40c(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x0);
    u32 val_2 = (param_u1 & 0xffu);
    u32 val_3 = (static_cast<u32>(flag_1) & val_2);
    u32 val_4 = (val_3 + 0xffffffffu);
    u32 val_5 =
        (~(val_4) + val_3 + static_cast<u32>(((static_cast<u64>(val_3) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x02b9e40c, &action_helper_02b9e40c);

ksys::act::ai::ActionBase* action_helper_02b9e62c() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e5c0fcu);
}
BOTW_EXPORT(0x02b9e62c, &action_helper_02b9e62c);

ksys::act::ai::ActionBase* action_helper_02b9ee74(void* param_p0, u32 param_u1, u32 param_u2,
                                                  void* param_p3, void* param_p4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_p3;
    (void)param_p4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x110u>> stack_buf{};
    botw::abi::call<void>(0x02b9e1fcu, param_p0);
    u32 res_2 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10));
    u32 mval_3 = res_2;
    if (!((static_cast<s32>(res_2) == 0))) {
        f32 ps0_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x550);
        f32 ps1_5 = detail::readField<f32>(detail::globalPtr(res_2), 0x554);
        f32 ps0_6 = detail::readField<f32>(detail::globalPtr(res_2), 0x55c);
        f32 ps1_7 = detail::readField<f32>(detail::globalPtr(res_2), 0x560);
        f32 ps0_8 = static_cast<f32>(static_cast<f64>(ps0_4) - static_cast<f64>(ps0_6));
        f32 ps1_9 = static_cast<f32>(static_cast<f64>(ps1_5) - static_cast<f64>(ps1_7));
        detail::writeField<f32>(stack_buf.ptr(), 0x38, ps0_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, ps1_9);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_2), 0x558);
        f32 fval_11 = detail::readField<f32>(detail::globalPtr(res_2), 0x564);
        u32 val_12 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        f32 fval_13 = static_cast<f32>(static_cast<f64>(fval_10) - static_cast<f64>(fval_11));
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_12);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_13);
        u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_14);
        u32 val_16 = (res_2 + 0x550u);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_15);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0xb0),
                              detail::addOffset(stack_buf.ptr(), 0x24));
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0xb4);
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0xb0);
        u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0xb8);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_19);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_20);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_18);
        botw::abi::call<void>(0x02b9e434u, param_p0);
        botw::abi::call<void>(0x02b9e5c8u, param_p0);
        u8 flag_23 = detail::readField<u8>(param_p0, 0xd1);
        botw::abi::call<void>(0x02b9e630u, param_p0);
        u8 flag_25 = detail::readField<u8>(param_p0, 0xd1);
        if (!((static_cast<u32>(flag_23) == static_cast<u32>(flag_25)))) {
            botw::abi::call<void>(0x02b9ee4cu, param_p0);
        }
        botw::abi::call<void>(0x02c113dcu, detail::addOffset(param_p0, 0x80));
        f32 fval_31 = detail::readField<f32>(param_p0, 0x90);
        u32 gval_32 = detail::readGlobal<u32>(0x10549db0u);
        u32 val_33 = (0x10550000u + 0xffff9db0u);
        u32 val_34 = detail::readField<u32>(detail::globalPtr(val_33), 0x4);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, gval_32);
        f32 fval_35 = static_cast<f32>(static_cast<f64>(1.0f) - static_cast<f64>(fval_31));
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_34);
        botw::abi::call<void>(0x02e58d1cu, detail::addOffset(stack_buf.ptr(), 0x30));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, 0.0f);
        u32 res_37 =
            botw::abi::call<u32>(0x0379241cu, detail::addOffset(stack_buf.ptr(), 0x20), 1.0f);
        u8 flag_38 = detail::readField<u8>(param_p0, 0xd1);
        f32 fval_39 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        if (static_cast<u32>(flag_38) < 0x2u) {
            f32 fval_62 = detail::readField<f32>(param_p0, 0xbc);
            f32 fres_63 = botw::abi::call<f32>(0x02e5527cu, fval_62);
            detail::writeField<f32>(param_p0, 0x60, fres_63);
        } else {
            if (!(!((static_cast<u32>(flag_38) == 0x2u)))) {
                f32 fres_66 = botw::abi::call<f32>(0x02e5f0a4u, res_37);
                f32 fres_67 = botw::abi::call<f32>(0x02e5c254u, fres_66);
                u32 val_68 = detail::readField<u32>(param_p0, 0xa8);
                f32 fval_69 =
                    static_cast<f32>(static_cast<f64>(fres_66) * static_cast<f64>(fres_67));
                f32 fval_70 = detail::readField<f32>(detail::globalPtr(val_68), 0x0);
                f32 fval_71 =
                    static_cast<f32>(static_cast<f64>(fval_69) * static_cast<f64>(fval_70));
                f32 fval_72 = detail::readField<f32>(stack_buf.ptr(), 0x34);
                f32 fval_73 =
                    static_cast<f32>(static_cast<f64>(fval_71) * static_cast<f64>(fval_72));
                f32 fval_74 = detail::readField<f32>(param_p0, 0x60);
                f32 fval_75 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_73), static_cast<f64>(fval_39),
                                              static_cast<f64>(fval_74)));
                f32 fres_76 = botw::abi::call<f32>(0x02e5527cu, fval_75);
                f32 fval_77 = detail::readField<f32>(param_p0, 0xc0);
                f32 fval_78 = detail::readField<f32>(param_p0, 0xc4);
                detail::writeField<f32>(param_p0, 0x60, fres_76);
                if (!((static_cast<f64>(fres_76) < static_cast<f64>(fval_77)))) {
                    f32 fmv_101 = fres_76;
                    if (!(!((static_cast<f64>(fres_76) > static_cast<f64>(fval_78))))) {
                        fmv_101 = fval_78;
                    }
                    f32 fres_102 = botw::abi::call<f32>(0x02e5527cu, fmv_101);
                    detail::writeField<f32>(param_p0, 0x60, fres_102);
                } else {
                    f32 fres_103 = botw::abi::call<f32>(0x02e5527cu, fval_77);
                    detail::writeField<f32>(param_p0, 0x60, fres_103);
                }
            }
        }
        f32 fval_104 = detail::readField<f32>(param_p0, 0x64);
        f32 fval_105 = static_cast<f32>(static_cast<f64>(fval_104) * static_cast<f64>(fval_35));
        f32 fres_106 = botw::abi::call<f32>(0x02e5527cu, fval_105);
        f32 fval_107 = detail::readField<f32>(param_p0, 0x60);
        f32 fval_108 = static_cast<f32>(static_cast<f64>(fval_107) + static_cast<f64>(fres_106));
        f32 fres_109 = botw::abi::call<f32>(0x02e5527cu, fval_108);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fres_109);
        botw::abi::call<void>(0x02e58aacu, fres_109);
        f32 fres_111 = botw::abi::call<f32>(0x02e5527cu);
        u8 flag_112 = detail::readField<u8>(param_p0, 0xd1);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fres_111);
        if (static_cast<u32>(flag_112) < 0x2u) {
            botw::abi::call<void>(0x02e551e0u, fres_111);
            f32 fres_136 = botw::abi::call<f32>(0x02c037e4u);
            f32 fval_137 = detail::readField<f32>(param_p0, 0x68);
            f32 fval_138 = detail::readField<f32>(param_p0, 0x98);
            f32 fval_139 =
                static_cast<f32>(static_cast<f64>(fval_138) - static_cast<f64>(fval_137));
            f32 fres_140 = botw::abi::call<f32>(0x02e5527cu, fval_139);
            f32 fval_141 =
                static_cast<f32>(static_cast<f64>(fres_140) * static_cast<f64>(fres_136));
            f32 fres_142 = botw::abi::call<f32>(0x02e5527cu, fval_141);
            f32 fval_143 = detail::readField<f32>(param_p0, 0x68);
            f32 fval_144 =
                static_cast<f32>(static_cast<f64>(fval_143) + static_cast<f64>(fres_142));
            f32 fres_145 = botw::abi::call<f32>(0x02e5527cu, fval_144);
            detail::writeField<f32>(param_p0, 0x68, fres_145);
        } else {
            if (!(!((static_cast<u32>(flag_112) == 0x2u)))) {
                f32 fres_147 = botw::abi::call<f32>(0x02e5f0b0u, fres_111);
                f32 fres_148 = botw::abi::call<f32>(0x02e5c2c4u, fres_147);
                u32 val_149 = detail::readField<u32>(param_p0, 0xac);
                f32 fval_150 =
                    static_cast<f32>(static_cast<f64>(fres_147) * static_cast<f64>(fres_148));
                f32 fval_151 = detail::readField<f32>(detail::globalPtr(val_149), 0x0);
                f32 fval_152 =
                    static_cast<f32>(static_cast<f64>(fval_150) * static_cast<f64>(fval_151));
                f32 fval_153 = detail::readField<f32>(stack_buf.ptr(), 0x30);
                f32 fval_154 =
                    static_cast<f32>(static_cast<f64>(fval_152) * static_cast<f64>(fval_153));
                f32 fval_155 = detail::readField<f32>(param_p0, 0x68);
                f32 fval_156 =
                    static_cast<f32>(std::fma(static_cast<f64>(fval_154), static_cast<f64>(fval_39),
                                              static_cast<f64>(fval_155)));
                f32 fres_157 = botw::abi::call<f32>(0x02e5527cu, fval_156);
                detail::writeField<f32>(param_p0, 0x68, fres_157);
            }
        }
        f32 fval_158 = detail::readField<f32>(param_p0, 0x6c);
        f32 fval_159 = static_cast<f32>(static_cast<f64>(fval_158) * static_cast<f64>(fval_35));
        f32 fres_160 = botw::abi::call<f32>(0x02e5527cu, fval_159);
        f32 fval_161 = detail::readField<f32>(param_p0, 0x68);
        f32 fval_162 = static_cast<f32>(static_cast<f64>(fval_161) + static_cast<f64>(fres_160));
        f32 fres_163 = botw::abi::call<f32>(0x02e5527cu, fval_162);
        f32 fval_164 = detail::readField<f32>(param_p0, 0xc8);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fres_163);
        detail::writeField<f32>(param_p0, 0x70, fval_164);
        f32 fval_165 = detail::readField<f32>(detail::globalPtr(val_16), 0x464);
        f32 fval_166 = detail::readField<f32>(param_p0, 0x74);
        f32 fmv_167 = fval_164;
        if (!(!((static_cast<f64>(fval_165) > static_cast<f64>(0.0f))))) {
            f32 fval_168 =
                static_cast<f32>(static_cast<f64>(fval_165) * static_cast<f64>(0.33333334f));
            f32 fval_169 =
                static_cast<f32>(static_cast<f64>(fval_164) * static_cast<f64>(fval_168));
            detail::writeField<f32>(param_p0, 0x70, fval_169);
            fmv_167 = fval_169;
        }
        f32 fval_170 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_166), static_cast<f64>(fval_35), static_cast<f64>(fmv_167)));
        f32 fres_171 = botw::abi::call<f32>(0x02e58b1cu, fval_170);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fres_171);
        botw::abi::call<void>(0x02e551ecu, fres_171);
        f32 fres_173 = botw::abi::call<f32>(0x02c037e4u);
        f32 ps0_174 = detail::readField<f32>(param_p0, 0x44);
        f32 ps1_175 = detail::readField<f32>(param_p0, 0x48);
        f32 ps0_176 = detail::readField<f32>(param_p0, 0x28);
        f32 ps1_177 = detail::readField<f32>(param_p0, 0x2c);
        f32 fval_178 = detail::readField<f32>(param_p0, 0x30);
        f32 ps0_179 = static_cast<f32>(static_cast<f64>(ps0_174) - static_cast<f64>(ps0_176));
        f32 ps1_180 = static_cast<f32>(static_cast<f64>(ps1_175) - static_cast<f64>(ps1_177));
        detail::writeField<f32>(stack_buf.ptr(), 0x44, ps0_179);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, ps1_180);
        u32 val_181 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        f32 fval_182 = detail::readField<f32>(param_p0, 0x4c);
        u32 val_183 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0xa8, val_183);
        f32 fval_184 = static_cast<f32>(static_cast<f64>(fval_182) - static_cast<f64>(fval_178));
        detail::writeField<u32>(stack_buf.ptr(), 0xa4, val_181);
        f32 ps0_185 = detail::readField<f32>(stack_buf.ptr(), 0xa4);
        f32 ps1_186 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_184);
        u32 val_187 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        f32 ps0_188 = static_cast<f32>(static_cast<f64>(ps0_185) * static_cast<f64>(fres_173));
        f32 ps1_189 = static_cast<f32>(static_cast<f64>(ps1_186) * static_cast<f64>(fres_173));
        detail::writeField<u32>(stack_buf.ptr(), 0xac, val_187);
        f32 fval_190 = detail::readField<f32>(stack_buf.ptr(), 0xac);
        detail::writeField<f32>(stack_buf.ptr(), 0x50, ps0_188);
        detail::writeField<f32>(stack_buf.ptr(), 0x54, ps1_189);
        u32 val_191 = detail::readField<u32>(stack_buf.ptr(), 0x54);
        u32 val_192 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        f32 fval_193 = static_cast<f32>(static_cast<f64>(fval_190) * static_cast<f64>(fres_173));
        detail::writeField<u32>(stack_buf.ptr(), 0x9c, val_191);
        detail::writeField<u32>(stack_buf.ptr(), 0x98, val_192);
        detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_193);
        u32 val_194 = detail::readField<u32>(stack_buf.ptr(), 0x58);
        f32 ps0_195 = detail::readField<f32>(stack_buf.ptr(), 0x98);
        f32 ps1_196 = detail::readField<f32>(stack_buf.ptr(), 0x9c);
        detail::writeField<u32>(stack_buf.ptr(), 0xa0, val_194);
        f32 fval_197 = detail::readField<f32>(stack_buf.ptr(), 0xa0);
        f32 ps0_198 = static_cast<f32>(static_cast<f64>(ps0_176) + static_cast<f64>(ps0_195));
        f32 ps1_199 = static_cast<f32>(static_cast<f64>(ps1_177) + static_cast<f64>(ps1_196));
        f32 fval_200 = static_cast<f32>(static_cast<f64>(fval_178) + static_cast<f64>(fval_197));
        detail::writeField<f32>(param_p0, 0x28, ps0_198);
        detail::writeField<f32>(param_p0, 0x2c, ps1_199);
        f32 ps0_201 = detail::readField<f32>(param_p0, 0x34);
        f32 ps1_202 = detail::readField<f32>(param_p0, 0x38);
        detail::writeField<f32>(param_p0, 0x30, fval_200);
        f32 ps0_203 = static_cast<f32>(static_cast<f64>(ps0_201) * static_cast<f64>(fval_35));
        f32 ps1_204 = static_cast<f32>(static_cast<f64>(ps1_202) * static_cast<f64>(fval_35));
        f32 fval_205 = detail::readField<f32>(param_p0, 0x3c);
        detail::writeField<f32>(stack_buf.ptr(), 0x5c, ps0_203);
        detail::writeField<f32>(stack_buf.ptr(), 0x60, ps1_204);
        u32 val_206 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
        f32 fval_207 = static_cast<f32>(static_cast<f64>(fval_205) * static_cast<f64>(fval_35));
        u32 val_208 = detail::readField<u32>(stack_buf.ptr(), 0x60);
        detail::writeField<u32>(stack_buf.ptr(), 0x8, val_206);
        detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_207);
        u32 val_209 = detail::readField<u32>(stack_buf.ptr(), 0x64);
        detail::writeField<u32>(stack_buf.ptr(), 0xc, val_208);
        detail::writeField<u32>(stack_buf.ptr(), 0x10, val_209);
        f32 fres_210 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_211 = detail::readField<f32>(param_p0, 0x40);
        f32 fval_212 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        if (static_cast<f64>(fval_211) < static_cast<f64>(fres_210)) {
            f32 fval_217 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_218 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_219 =
                static_cast<f32>(static_cast<f64>(fval_217) * static_cast<f64>(fval_217));
            f32 fval_220 =
                static_cast<f32>(std::fma(static_cast<f64>(fval_218), static_cast<f64>(fval_218),
                                          static_cast<f64>(fval_219)));
            f32 fval_221 =
                static_cast<f32>(std::fma(static_cast<f64>(fval_212), static_cast<f64>(fval_212),
                                          static_cast<f64>(fval_220)));
            f32 fval_222 = detail::readField<f32>(param_p0, 0x40);
            if (static_cast<f64>(fval_221) > static_cast<f64>(0.0f)) {
                f64 dval_225 = (1.0 / std::sqrt(static_cast<f64>(fval_221)));
                f32 fval_226 = static_cast<f32>(dval_225 * dval_225);
                f32 fval_227 = static_cast<f32>(dval_225 * static_cast<f64>(fval_222));
                f32 fval_228 = static_cast<f32>(-std::fma(static_cast<f64>(fval_226),
                                                          static_cast<f64>(fval_221),
                                                          -(static_cast<f64>(3.0f))));
                f32 fval_229 =
                    static_cast<f32>(static_cast<f64>(fval_227) * static_cast<f64>(0.5f));
                f32 fval_230 =
                    static_cast<f32>(static_cast<f64>(fval_228) * static_cast<f64>(fval_229));
                f32 ps0_231 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_232 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_233 = detail::readField<f32>(stack_buf.ptr(), 0x10);
                f32 ps0_234 =
                    static_cast<f32>(static_cast<f64>(ps0_231) * static_cast<f64>(fval_230));
                f32 ps1_235 =
                    static_cast<f32>(static_cast<f64>(ps1_232) * static_cast<f64>(fval_230));
                f32 ps0_236 = detail::readField<f32>(param_p0, 0x28);
                f32 ps1_237 = detail::readField<f32>(param_p0, 0x2c);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_234);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_235);
                f32 ps0_238 =
                    static_cast<f32>(static_cast<f64>(ps0_236) + static_cast<f64>(ps0_234));
                f32 ps1_239 =
                    static_cast<f32>(static_cast<f64>(ps1_237) + static_cast<f64>(ps1_235));
                detail::writeField<f32>(stack_buf.ptr(), 0x68, ps0_238);
                detail::writeField<f32>(stack_buf.ptr(), 0x6c, ps1_239);
                u32 val_240 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
                f32 fval_241 =
                    static_cast<f32>(static_cast<f64>(fval_233) * static_cast<f64>(fval_230));
                f32 fval_242 = detail::readField<f32>(param_p0, 0x30);
                u32 val_243 = detail::readField<u32>(stack_buf.ptr(), 0x68);
                f32 fval_244 =
                    static_cast<f32>(static_cast<f64>(fval_242) + static_cast<f64>(fval_241));
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_241);
                detail::writeField<u32>(stack_buf.ptr(), 0x80, val_243);
                detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_244);
                u32 val_245 = detail::readField<u32>(stack_buf.ptr(), 0x70);
                detail::writeField<u32>(stack_buf.ptr(), 0x84, val_240);
                detail::writeField<u32>(stack_buf.ptr(), 0x88, val_245);
            } else {
                f32 ps0_246 = detail::readField<f32>(param_p0, 0x28);
                f32 ps1_247 = detail::readField<f32>(param_p0, 0x2c);
                f32 ps0_248 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                f32 ps1_249 = detail::readField<f32>(stack_buf.ptr(), 0xc);
                f32 fval_250 = detail::readField<f32>(param_p0, 0x30);
                f32 ps0_251 =
                    static_cast<f32>(static_cast<f64>(ps0_246) + static_cast<f64>(ps0_248));
                f32 ps1_252 =
                    static_cast<f32>(static_cast<f64>(ps1_247) + static_cast<f64>(ps1_249));
                detail::writeField<f32>(stack_buf.ptr(), 0x68, ps0_251);
                detail::writeField<f32>(stack_buf.ptr(), 0x6c, ps1_252);
                u32 val_253 = detail::readField<u32>(stack_buf.ptr(), 0x68);
                f32 fval_254 =
                    static_cast<f32>(static_cast<f64>(fval_250) + static_cast<f64>(fval_212));
                u32 val_255 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
                detail::writeField<u32>(stack_buf.ptr(), 0x80, val_253);
                detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_254);
                u32 val_256 = detail::readField<u32>(stack_buf.ptr(), 0x70);
                detail::writeField<u32>(stack_buf.ptr(), 0x84, val_255);
                detail::writeField<u32>(stack_buf.ptr(), 0x88, val_256);
            }
        } else {
            f32 ps0_257 = detail::readField<f32>(param_p0, 0x28);
            f32 ps1_258 = detail::readField<f32>(param_p0, 0x2c);
            f32 ps0_259 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 ps1_260 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            f32 fval_261 = detail::readField<f32>(param_p0, 0x30);
            f32 ps0_262 = static_cast<f32>(static_cast<f64>(ps0_257) + static_cast<f64>(ps0_259));
            f32 ps1_263 = static_cast<f32>(static_cast<f64>(ps1_258) + static_cast<f64>(ps1_260));
            detail::writeField<f32>(stack_buf.ptr(), 0x68, ps0_262);
            detail::writeField<f32>(stack_buf.ptr(), 0x6c, ps1_263);
            u32 val_264 = detail::readField<u32>(stack_buf.ptr(), 0x68);
            f32 fval_265 =
                static_cast<f32>(static_cast<f64>(fval_261) + static_cast<f64>(fval_212));
            u32 val_266 = detail::readField<u32>(stack_buf.ptr(), 0x6c);
            detail::writeField<u32>(stack_buf.ptr(), 0x80, val_264);
            detail::writeField<f32>(stack_buf.ptr(), 0x70, fval_265);
            u32 val_267 = detail::readField<u32>(stack_buf.ptr(), 0x70);
            detail::writeField<u32>(stack_buf.ptr(), 0x84, val_266);
            detail::writeField<u32>(stack_buf.ptr(), 0x88, val_267);
        }
        f32 fval_268 = detail::readField<f32>(stack_buf.ptr(), 0x80);
        detail::writeField<f32>(detail::globalPtr(val_16), 0xc, fval_268);
        f32 fval_269 = detail::readField<f32>(stack_buf.ptr(), 0x84);
        detail::writeField<f32>(detail::globalPtr(val_16), 0x10, fval_269);
        f32 fval_270 = detail::readField<f32>(stack_buf.ptr(), 0x88);
        detail::writeField<f32>(detail::globalPtr(val_16), 0x14, fval_270);
        botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x8c),
                              detail::addOffset(stack_buf.ptr(), 0x14));
        f32 ps0_272 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
        f32 ps1_273 = detail::readField<f32>(stack_buf.ptr(), 0x90);
        f32 ps0_274 = detail::readField<f32>(detail::globalPtr(val_16), 0xc);
        f32 ps1_275 = detail::readField<f32>(detail::globalPtr(val_16), 0x10);
        f32 fval_276 = detail::readField<f32>(stack_buf.ptr(), 0x94);
        f32 ps0_277 = static_cast<f32>(static_cast<f64>(ps0_274) + static_cast<f64>(ps0_272));
        f32 ps1_278 = static_cast<f32>(static_cast<f64>(ps1_275) + static_cast<f64>(ps1_273));
        detail::writeField<f32>(stack_buf.ptr(), 0x74, ps0_277);
        detail::writeField<f32>(stack_buf.ptr(), 0x78, ps1_278);
        f32 fval_279 = detail::readField<f32>(detail::globalPtr(val_16), 0x14);
        u32 val_280 = detail::readField<u32>(stack_buf.ptr(), 0x74);
        f32 fval_281 = static_cast<f32>(static_cast<f64>(fval_279) + static_cast<f64>(fval_276));
        u32 val_282 = detail::readField<u32>(stack_buf.ptr(), 0x78);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_280);
        f32 fval_283 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(stack_buf.ptr(), 0x7c, fval_281);
        u32 val_284 = detail::readField<u32>(stack_buf.ptr(), 0x7c);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_282);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_284);
        detail::writeField<f32>(detail::globalPtr(val_16), 0x0, fval_283);
        f32 fval_285 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(detail::globalPtr(val_16), 0x4, fval_285);
        f32 fval_286 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(detail::globalPtr(val_16), 0x8, fval_286);
        f32 fval_287 = detail::readField<f32>(param_p0, 0xcc);
        f32 fval_288 = detail::readField<f32>(param_p0, 0x7c);
        f32 fval_289 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_288), static_cast<f64>(fval_35), static_cast<f64>(fval_287)));
        detail::writeField<f32>(param_p0, 0x78, fval_287);
        f32 fres_290 = botw::abi::call<f32>(0x02e58b34u, fval_289);
        detail::writeField<f32>(detail::globalPtr(val_16), 0x24, fres_290);
        u32 res_291 = botw::abi::call<u32>(0x02c091a4u, res_2);
        mval_3 = res_291;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_3);
}
BOTW_EXPORT(0x02b9ee74, &action_helper_02b9ee74);

ksys::act::ai::ActionBase* action_helper_02b9f55c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050e0c4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050e0c0u, 0x0u);
    detail::writeGuest<f32>(0x1050e104u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffe104u);
    detail::writeGuest<u32>(0x1050e0ccu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e0d4u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffe0d4u);
    detail::writeGuest<f32>(0x1050e0c8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050e120u, 1.0f);
    detail::writeGuest<f32>(0x1050e114u, 1.0f);
    detail::writeGuest<f32>(0x1050e13cu, 0.0f);
    detail::writeGuest<f32>(0x1050e138u, 0.0f);
    detail::writeGuest<f32>(0x1050e0ecu, 0.0f);
    detail::writeGuest<f32>(0x1050e12cu, 1.0f);
    detail::writeGuest<f32>(0x1050e134u, 1.0f);
    detail::writeGuest<f32>(0x1050e128u, 1.0f);
    detail::writeGuest<f32>(0x1050e0e8u, 0.0f);
    detail::writeGuest<f32>(0x1050e124u, 1.0f);
    detail::writeGuest<u8>(0x1050e0d1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050e11cu, 1.0f);
    detail::writeGuest<f32>(0x1050e118u, 1.0f);
    detail::writeGuest<f32>(0x1050e0e4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050e0d0u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050e100u, 1.0f);
    detail::writeGuest<f32>(0x1050e0fcu, 0.5f);
    detail::writeGuest<f32>(0x1050e0f8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050e144u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffe144u);
    detail::writeGuest<f32>(0x1050e0f4u, 0.5f);
    detail::writeGuest<f32>(0x1050e130u, 0.5f);
    detail::writeGuest<f32>(0x1050e0f0u, 0.5f);
    detail::writeGuest<f32>(0x1050e180u, 1.0f);
    detail::writeGuest<f32>(0x1050e154u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffe154u);
    detail::writeGuest<f32>(0x1050e1a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050e1b4u, 1.0f);
    u32 val_5 = (0x10510000u + 0xffffe1b4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050e140u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e170u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050e164u, 0.0f);
    detail::writeGuest<f32>(0x1050e1dcu, 1.0f);
    detail::writeGuest<f32>(0x1050e1d8u, 1.0f);
    detail::writeGuest<f32>(0x1050e1d4u, 0.0f);
    detail::writeGuest<f32>(0x1050e1e4u, 0.0f);
    u32 val_6 = (0x10510000u + 0xffffe1e4u);
    detail::writeGuest<f32>(0x1050e19cu, 0.0f);
    detail::writeGuest<f32>(0x1050e168u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050e16cu, 0.0f);
    detail::writeGuest<f32>(0x1050e190u, 0.5f);
    detail::writeGuest<f32>(0x1050e198u, 1.0f);
    detail::writeGuest<f32>(0x1050e1fcu, 0.0f);
    detail::writeGuest<f32>(0x1050e194u, 1.0f);
    detail::writeGuest<f32>(0x1050e174u, 0.0f);
    detail::writeGuest<f32>(0x1050e178u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e1acu, 0.0f);
    detail::writeGuest<f32>(0x1050e1a8u, 1.0f);
    detail::writeGuest<f32>(0x1050e1a4u, 1.0f);
    detail::writeGuest<f32>(0x1050e1b0u, 0.5f);
    detail::writeGuest<f32>(0x1050e17cu, 1.0f);
    detail::writeGuest<f32>(0x1050e1f8u, 0.0f);
    detail::writeGuest<f32>(0x1050e1f4u, 0.0f);
    detail::writeGuest<f32>(0x1050e184u, 0.0f);
    detail::writeGuest<f32>(0x1050e18cu, 1.0f);
    detail::writeGuest<f32>(0x1050e200u, 0.0f);
    detail::writeGuest<f32>(0x1050e1d0u, 0.5f);
    detail::writeGuest<f32>(0x1050e204u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xffffe204u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e188u, 0.0f);
    detail::writeGuest<f32>(0x1050e1ccu, 1.0f);
    detail::writeGuest<f32>(0x1050e1c8u, 0.0f);
    detail::writeGuest<f32>(0x1050e1c4u, 1.0f);
    detail::writeGuest<f32>(0x1050e1e0u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02b9f55c, &action_helper_02b9f55c);

ksys::act::ai::ActionBase* action_helper_02b9f8a8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02b9f8a8, &action_helper_02b9f8a8);

ksys::act::ai::ActionBase* action_helper_02b9f8b0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b9f8b0, &action_helper_02b9f8b0);

ksys::act::ai::ActionBase* action_helper_02b9f9b4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02b9f9b4, &action_helper_02b9f9b4);

ksys::act::ai::ActionBase* action_helper_02ba09cc(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x10cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02ba09cc, &action_helper_02ba09cc);

ksys::act::ai::ActionBase* action_helper_02ba09d4(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x114u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02ba09d4, &action_helper_02ba09d4);

ksys::act::ai::ActionBase* action_helper_02ba09dc(void* param_p0) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x11d);
    return detail::globalPtr<ksys::act::ai::ActionBase>(static_cast<u32>(flag_1));
}
BOTW_EXPORT(0x02ba09dc, &action_helper_02ba09dc);

ksys::act::ai::ActionBase* action_helper_02ba09e4(void* param_p0) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x11e);
    return detail::globalPtr<ksys::act::ai::ActionBase>(static_cast<u32>(flag_1));
}
BOTW_EXPORT(0x02ba09e4, &action_helper_02ba09e4);

ksys::act::ai::ActionBase* action_helper_02ba1b6c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba1b6c, &action_helper_02ba1b6c);

ksys::act::ai::ActionBase* action_helper_02ba1b74() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba1b74, &action_helper_02ba1b74);

ksys::act::ai::ActionBase* action_helper_02ba1b7c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba1b7c, &action_helper_02ba1b7c);

ksys::act::ai::ActionBase* action_helper_02ba1b8c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba1b8c, &action_helper_02ba1b8c);

ksys::act::ai::ActionBase* action_helper_02ba62c8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba62c8, &action_helper_02ba62c8);

ksys::act::ai::ActionBase* action_helper_02ba62d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x02ba62d0, &action_helper_02ba62d0);

ksys::act::ai::ActionBase* action_helper_02ba62f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x3u);
}
BOTW_EXPORT(0x02ba62f4, &action_helper_02ba62f4);

ksys::act::ai::ActionBase* action_helper_02ba6300() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x3u);
}
BOTW_EXPORT(0x02ba6300, &action_helper_02ba6300);

ksys::act::ai::ActionBase* action_helper_02ba630c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba630c, &action_helper_02ba630c);

ksys::act::ai::ActionBase* action_helper_02ba6b38(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x10cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02ba6b38, &action_helper_02ba6b38);

ksys::act::ai::ActionBase* action_helper_02ba6b40(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x114u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02ba6b40, &action_helper_02ba6b40);

ksys::act::ai::ActionBase* action_helper_02ba6b48(void* param_p0) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x11d);
    return detail::globalPtr<ksys::act::ai::ActionBase>(static_cast<u32>(flag_1));
}
BOTW_EXPORT(0x02ba6b48, &action_helper_02ba6b48);

ksys::act::ai::ActionBase* action_helper_02ba6b50(void* param_p0) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x11e);
    return detail::globalPtr<ksys::act::ai::ActionBase>(static_cast<u32>(flag_1));
}
BOTW_EXPORT(0x02ba6b50, &action_helper_02ba6b50);

ksys::act::ai::ActionBase* action_helper_02ba75d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba75d0, &action_helper_02ba75d0);

ksys::act::ai::ActionBase* action_helper_02ba75d8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba75d8, &action_helper_02ba75d8);

ksys::act::ai::ActionBase* action_helper_02ba75e0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba75e0, &action_helper_02ba75e0);

ksys::act::ai::ActionBase* action_helper_02ba75e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba75e8, &action_helper_02ba75e8);

ksys::act::ai::ActionBase* action_helper_02ba79b8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba79b8, &action_helper_02ba79b8);

ksys::act::ai::ActionBase* action_helper_02ba79c0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba79c0, &action_helper_02ba79c0);

ksys::act::ai::ActionBase* action_helper_02ba79c8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba79c8, &action_helper_02ba79c8);

ksys::act::ai::ActionBase* action_helper_02ba79d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x02ba79d0, &action_helper_02ba79d0);

ksys::act::ai::ActionBase* action_helper_02ba79f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x3u);
}
BOTW_EXPORT(0x02ba79f4, &action_helper_02ba79f4);

ksys::act::ai::ActionBase* action_helper_02ba7a00() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x3u);
}
BOTW_EXPORT(0x02ba7a00, &action_helper_02ba7a00);

ksys::act::ai::ActionBase* action_helper_02ba8190(u32 param_u0, u32 param_u1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<u32>(0x1050e270u, 0x0u);
    detail::writeGuest<f32>(0x1050e2a8u, 0.5f);
    detail::writeGuest<f32>(0x1050e2b0u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffe2b0u);
    detail::writeGuest<f32>(0x1050e2a4u, 0.5f);
    detail::writeGuest<f32>(0x1050e278u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e2e4u, 0.0f);
    detail::writeGuest<f32>(0x1050e2e0u, 1.0f);
    detail::writeGuest<f32>(0x1050e2e8u, 0.0f);
    detail::writeGuest<f32>(0x1050e29cu, 0.5f);
    detail::writeGuest<f32>(0x1050e2a0u, 0.5f);
    detail::writeGuest<f32>(0x1050e2acu, 1.0f);
    detail::writeGuest<f32>(0x1050e298u, 0.0f);
    detail::writeGuest<f32>(0x1050e290u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e288u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050e294u, 0.0f);
    detail::writeGuest<f32>(0x1050e2dcu, 0.5f);
    detail::writeGuest<f32>(0x1050e274u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x1050e280u, 0.0f);
    detail::writeGuest<f32>(0x1050e2d8u, 1.0f);
    detail::writeGuest<f32>(0x1050e2d4u, 1.0f);
    detail::writeGuest<f32>(0x1050e284u, 0.0f);
    detail::writeGuest<f32>(0x1050e2ccu, 1.0f);
    detail::writeGuest<f32>(0x1050e2f0u, 1.0f);
    u32 val_2 = (0x10510000u + 0xffffe2f0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1050e28cu, 1.0f);
    detail::writeGuest<u32>(0x1050e27cu, 0x8004efu);
    detail::writeGuest<f32>(0x1050e2c0u, 1.0f);
    detail::writeGuest<f32>(0x1050e300u, 0.0f);
    u32 val_3 = (0x10510000u + 0xffffe300u);
    detail::writeGuest<f32>(0x1050e2d0u, 1.0f);
    detail::writeGuest<f32>(0x1050e2c8u, 1.0f);
    detail::writeGuest<f32>(0x1050e2c4u, 1.0f);
    detail::writeGuest<f32>(0x1050e2ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050e374u, 0.0f);
    detail::writeGuest<f32>(0x1050e370u, 1.0f);
    detail::writeGuest<f32>(0x1050e32cu, 1.0f);
    detail::writeGuest<f32>(0x1050e328u, 1.0f);
    detail::writeGuest<f32>(0x1050e324u, 0.0f);
    detail::writeGuest<f32>(0x1050e35cu, 0.5f);
    detail::writeGuest<f32>(0x1050e320u, 0.0f);
    detail::writeGuest<f32>(0x1050e33cu, 0.5f);
    detail::writeGuest<f32>(0x1050e310u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffe310u);
    detail::writeGuest<f32>(0x1050e360u, 1.0f);
    u32 val_5 = (0x10510000u + 0xffffe360u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e330u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050e350u, 1.0f);
    detail::writeGuest<f32>(0x1050e354u, 1.0f);
    detail::writeGuest<f32>(0x1050e358u, 0.0f);
    detail::writeGuest<f32>(0x1050e380u, 0.0f);
    u32 val_6 = (0x10510000u + 0xffffe380u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050e334u, 0.0f);
    detail::writeGuest<f32>(0x1050e338u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050e378u, 1.0f);
    detail::writeGuest<f32>(0x1050e3a0u, 0.0f);
    u32 val_7 = (0x10510000u + 0xffffe3a0u);
    detail::writeGuest<f32>(0x1050e3b8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e3b4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e3b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e34cu, 1.0f);
    detail::writeGuest<f32>(0x1050e344u, 1.0f);
    detail::writeGuest<f32>(0x1050e348u, 0.0f);
    detail::writeGuest<f32>(0x1050e340u, 1.0f);
    detail::writeGuest<f32>(0x1050e390u, 0.0f);
    u32 val_8 = (0x10510000u + 0xffffe390u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050e37cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ba8190, &action_helper_02ba8190);

ksys::act::ai::ActionBase* action_helper_02ba86d8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba86d8, &action_helper_02ba86d8);

ksys::act::ai::ActionBase* action_helper_02ba86e0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba86e0, &action_helper_02ba86e0);

ksys::act::ai::ActionBase* action_helper_02ba86e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba86e8, &action_helper_02ba86e8);

ksys::act::ai::ActionBase* action_helper_02ba86f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba86f0, &action_helper_02ba86f0);

ksys::act::ai::ActionBase* action_helper_02ba8c70(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10));
    if (!((static_cast<s32>(res_1) == 0))) {
        botw::abi::call<void>(0x02c097f4u, res_1);
    }
    u32 val_3 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_3), 0x15c);
    u32 res_5 = detail::vcallAt<u32>(param_p0, 0xc, 0x15c);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_5);
}
BOTW_EXPORT(0x02ba8c70, &action_helper_02ba8c70);

ksys::act::ai::ActionBase* action_helper_02ba8e08() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e08, &action_helper_02ba8e08);

ksys::act::ai::ActionBase* action_helper_02ba8e10() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e10, &action_helper_02ba8e10);

ksys::act::ai::ActionBase* action_helper_02ba8e18() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba8e18, &action_helper_02ba8e18);

ksys::act::ai::ActionBase* action_helper_02ba8e20() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e20, &action_helper_02ba8e20);

ksys::act::ai::ActionBase* action_helper_02ba8e28() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e28, &action_helper_02ba8e28);

ksys::act::ai::ActionBase* action_helper_02ba8e30() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba8e30, &action_helper_02ba8e30);

ksys::act::ai::ActionBase* action_helper_02ba8e3c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e3c, &action_helper_02ba8e3c);

ksys::act::ai::ActionBase* action_helper_02ba8e44() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e44, &action_helper_02ba8e44);

ksys::act::ai::ActionBase* action_helper_02ba8e4c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba8e4c, &action_helper_02ba8e4c);

ksys::act::ai::ActionBase* action_helper_02ba8e54() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e54, &action_helper_02ba8e54);

ksys::act::ai::ActionBase* action_helper_02ba8e74() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02ba8e74, &action_helper_02ba8e74);

ksys::act::ai::ActionBase* action_helper_02ba8e7c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba8e7c, &action_helper_02ba8e7c);

ksys::act::ai::ActionBase* action_helper_02ba8e84() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba8e84, &action_helper_02ba8e84);

ksys::act::ai::ActionBase* action_helper_02ba8e8c(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048fbf8u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x1048fbf8u, 0x1u);
        detail::writeGuest<u32>(0x10490558u, 0x101b5280u);
    }
    if (!((param_u1 == 0x10490558u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x1048fbdcu);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x1048fbdcu, 0x1u);
            detail::writeGuest<u32>(0x10490534u, 0x101b5270u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10490534u))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x101b5260u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x101b0000u + 0x5250u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02ba8e8c, &action_helper_02ba8e8c);

ksys::act::ai::ActionBase* action_helper_02ba8f88() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba8f88, &action_helper_02ba8f88);

ksys::act::ai::ActionBase* action_helper_02ba8fa0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02ba8fa0, &action_helper_02ba8fa0);

ksys::act::ai::ActionBase* action_helper_02baa684(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050e3f0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050e3ecu, 0x0u);
    detail::writeGuest<f32>(0x1050e430u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffe430u);
    detail::writeGuest<u32>(0x1050e3f8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e400u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffe400u);
    detail::writeGuest<f32>(0x1050e3f4u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050e44cu, 1.0f);
    detail::writeGuest<f32>(0x1050e440u, 1.0f);
    detail::writeGuest<f32>(0x1050e468u, 0.0f);
    detail::writeGuest<f32>(0x1050e464u, 0.0f);
    detail::writeGuest<f32>(0x1050e418u, 0.0f);
    detail::writeGuest<f32>(0x1050e458u, 1.0f);
    detail::writeGuest<f32>(0x1050e460u, 1.0f);
    detail::writeGuest<f32>(0x1050e454u, 1.0f);
    detail::writeGuest<f32>(0x1050e414u, 0.0f);
    detail::writeGuest<f32>(0x1050e450u, 1.0f);
    detail::writeGuest<u8>(0x1050e3fdu, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050e448u, 1.0f);
    detail::writeGuest<f32>(0x1050e444u, 1.0f);
    detail::writeGuest<f32>(0x1050e410u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050e3fcu, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050e42cu, 1.0f);
    detail::writeGuest<f32>(0x1050e428u, 0.5f);
    detail::writeGuest<f32>(0x1050e424u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050e470u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffe470u);
    detail::writeGuest<f32>(0x1050e420u, 0.5f);
    detail::writeGuest<f32>(0x1050e45cu, 0.5f);
    detail::writeGuest<f32>(0x1050e41cu, 0.5f);
    detail::writeGuest<f32>(0x1050e4acu, 1.0f);
    detail::writeGuest<f32>(0x1050e480u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffe480u);
    detail::writeGuest<f32>(0x1050e4ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050e4e0u, 1.0f);
    u32 val_5 = (0x10510000u + 0xffffe4e0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050e46cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e49cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050e490u, 0.0f);
    detail::writeGuest<f32>(0x1050e508u, 1.0f);
    detail::writeGuest<f32>(0x1050e504u, 1.0f);
    detail::writeGuest<f32>(0x1050e500u, 0.0f);
    detail::writeGuest<f32>(0x1050e510u, 0.0f);
    u32 val_6 = (0x10510000u + 0xffffe510u);
    detail::writeGuest<f32>(0x1050e4c8u, 0.0f);
    detail::writeGuest<f32>(0x1050e494u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050e498u, 0.0f);
    detail::writeGuest<f32>(0x1050e4bcu, 0.5f);
    detail::writeGuest<f32>(0x1050e4c4u, 1.0f);
    detail::writeGuest<f32>(0x1050e528u, 0.0f);
    detail::writeGuest<f32>(0x1050e4c0u, 1.0f);
    detail::writeGuest<f32>(0x1050e4a0u, 0.0f);
    detail::writeGuest<f32>(0x1050e4a4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e4d8u, 0.0f);
    detail::writeGuest<f32>(0x1050e4d4u, 1.0f);
    detail::writeGuest<f32>(0x1050e4d0u, 1.0f);
    detail::writeGuest<f32>(0x1050e4dcu, 0.5f);
    detail::writeGuest<f32>(0x1050e4a8u, 1.0f);
    detail::writeGuest<f32>(0x1050e524u, 0.0f);
    detail::writeGuest<f32>(0x1050e520u, 0.0f);
    detail::writeGuest<f32>(0x1050e4b0u, 0.0f);
    detail::writeGuest<f32>(0x1050e4b8u, 1.0f);
    detail::writeGuest<f32>(0x1050e52cu, 0.0f);
    detail::writeGuest<f32>(0x1050e4fcu, 0.5f);
    detail::writeGuest<f32>(0x1050e530u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xffffe530u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e4b4u, 0.0f);
    detail::writeGuest<f32>(0x1050e4f8u, 1.0f);
    detail::writeGuest<f32>(0x1050e4f4u, 0.0f);
    detail::writeGuest<f32>(0x1050e4f0u, 1.0f);
    detail::writeGuest<f32>(0x1050e50cu, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02baa684, &action_helper_02baa684);

ksys::act::ai::ActionBase* action_helper_02baa9e0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baa9e0, &action_helper_02baa9e0);

ksys::act::ai::ActionBase* action_helper_02baa9e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baa9e8, &action_helper_02baa9e8);

ksys::act::ai::ActionBase* action_helper_02baa9f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baa9f4, &action_helper_02baa9f4);

ksys::act::ai::ActionBase* action_helper_02baabac() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x030ea2ccu);
}
BOTW_EXPORT(0x02baabac, &action_helper_02baabac);

ksys::act::ai::ActionBase* action_helper_02baad98() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baad98, &action_helper_02baad98);

ksys::act::ai::ActionBase* action_helper_02baada0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baada0, &action_helper_02baada0);

ksys::act::ai::ActionBase* action_helper_02baadb0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baadb0, &action_helper_02baadb0);

ksys::act::ai::ActionBase* action_helper_02bac2a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bac2a4, &action_helper_02bac2a4);

ksys::act::ai::ActionBase* action_helper_02bac2ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bac2ac, &action_helper_02bac2ac);

ksys::act::ai::ActionBase* action_helper_02bac2b8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bac2b8, &action_helper_02bac2b8);

ksys::act::ai::ActionBase* action_helper_02baf5c8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baf5c8, &action_helper_02baf5c8);

ksys::act::ai::ActionBase* action_helper_02baf5d0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baf5d0, &action_helper_02baf5d0);

ksys::act::ai::ActionBase* action_helper_02baf5dc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02baf5dc, &action_helper_02baf5dc);

ksys::act::ai::ActionBase* action_helper_02bafbec(u32 param_u0, void* param_p1, void* param_p2) {
    u32 val_1 = detail::readField<u32>(param_p1, 0x0);
    u32 val_2 = (val_1 & 0xffu);
    u32 mval_3 = val_2;
    if (!((val_1 < 0x3u))) {
        mval_3 = 0x1u;
    }
    detail::writeField<u8>(param_p2, 0x0, static_cast<u8>(mval_3));
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02bafbec, &action_helper_02bafbec);

ksys::act::ai::ActionBase* action_helper_02bb0058(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x1d0);
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
    if (!((static_cast<f64>(fval_2) < static_cast<f64>(0.01f)))) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02bb0058, &action_helper_02bb0058);

ksys::act::ai::ActionBase* action_helper_02bb01c0(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x204);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(static_cast<u32>(flag_2)) == 0) {
        u32 val_3 = detail::readField<u32>(param_p0, 0x1e8);
        (void)detail::readField<f32>(detail::globalPtr(val_3), 0x0);
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    } else {
        u32 val_6 = detail::readField<u32>(param_p0, 0x1e8);
        (void)detail::readField<f32>(detail::globalPtr(val_6), 0x0);
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
}
BOTW_EXPORT(0x02bb01c0, &action_helper_02bb01c0);

ksys::act::ai::ActionBase* action_helper_02bb1bc0(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4) {
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10), param_u1,
                                     param_u2, param_u3, param_p4);
    u32 mval_2 = res_1;
    if (!((static_cast<s32>(res_1) == 0))) {
        f32 ps0_3 = detail::readField<f32>(param_p0, 0x60);
        f32 ps1_4 = detail::readField<f32>(param_p0, 0x64);
        f32 ps0_5 = detail::readField<f32>(param_p0, 0x6c);
        f32 ps1_6 = detail::readField<f32>(param_p0, 0x70);
        f32 fval_7 = detail::readField<f32>(param_p0, 0x68);
        f32 ps0_8 = static_cast<f32>(static_cast<f64>(ps0_3) - static_cast<f64>(ps0_5));
        f32 ps1_9 = static_cast<f32>(static_cast<f64>(ps1_4) - static_cast<f64>(ps1_6));
        f32 fval_10 = detail::readField<f32>(param_p0, 0x74);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, ps0_8);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, ps1_9);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x2c);
        f32 fval_12 = static_cast<f32>(static_cast<f64>(fval_7) - static_cast<f64>(fval_10));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x30);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_11);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_12);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_13);
        u32 val_15 = (res_1 + 0x550u);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_14);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x68),
                              detail::addOffset(stack_buf.ptr(), 0x20));
        f32 fval_17 = detail::readField<f32>(param_p0, 0x18c);
        f32 fval_18 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        f32 fval_19 = detail::readField<f32>(param_p0, 0x194);
        f32 fval_20 = static_cast<f32>(static_cast<f64>(fval_18) - static_cast<f64>(fval_17));
        f32 fval_21 = detail::readField<f32>(param_p0, 0x190);
        f32 fval_22 = detail::readField<f32>(param_p0, 0x1b8);
        f32 fval_23 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        f32 fval_24 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_20), static_cast<f64>(fval_22), static_cast<f64>(fval_17)));
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_21);
        f32 fval_25 = static_cast<f32>(static_cast<f64>(fval_23) - static_cast<f64>(fval_21));
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_19);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_24);
        f32 fres_26 = botw::abi::call<f32>(0x02e5527cu, fval_25);
        f32 fval_27 = detail::readField<f32>(param_p0, 0x1b8);
        f32 fval_28 = static_cast<f32>(static_cast<f64>(fres_26) * static_cast<f64>(fval_27));
        f32 fres_29 = botw::abi::call<f32>(0x02e5527cu, fval_28);
        f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_31 = static_cast<f32>(static_cast<f64>(fval_30) + static_cast<f64>(fres_29));
        f32 fres_32 = botw::abi::call<f32>(0x02e5527cu, fval_31);
        f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x70);
        f32 fval_34 = detail::readField<f32>(param_p0, 0x194);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fres_32);
        f32 fval_35 = static_cast<f32>(static_cast<f64>(fval_33) - static_cast<f64>(fval_34));
        f32 fres_36 = botw::abi::call<f32>(0x02e5527cu, fval_35);
        f32 fval_37 = detail::readField<f32>(param_p0, 0x1b8);
        f32 fval_38 = static_cast<f32>(static_cast<f64>(fres_36) * static_cast<f64>(fval_37));
        f32 fres_39 = botw::abi::call<f32>(0x02e5527cu, fval_38);
        f32 fval_40 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_41 = static_cast<f32>(static_cast<f64>(fval_40) + static_cast<f64>(fres_39));
        f32 fres_42 = botw::abi::call<f32>(0x02e5527cu, fval_41);
        f32 ps0_43 = detail::readField<f32>(param_p0, 0x6c);
        f32 ps1_44 = detail::readField<f32>(param_p0, 0x70);
        f32 ps0_45 = detail::readField<f32>(param_p0, 0x34);
        f32 ps1_46 = detail::readField<f32>(param_p0, 0x38);
        f32 fval_47 = detail::readField<f32>(param_p0, 0x3c);
        f32 ps0_48 = static_cast<f32>(static_cast<f64>(ps0_43) - static_cast<f64>(ps0_45));
        f32 ps1_49 = static_cast<f32>(static_cast<f64>(ps1_44) - static_cast<f64>(ps1_46));
        f32 fval_50 = detail::readField<f32>(param_p0, 0x1b8);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, ps0_48);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, ps1_49);
        u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        f32 fval_52 = detail::readField<f32>(param_p0, 0x74);
        u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        f32 fval_54 = static_cast<f32>(static_cast<f64>(fval_52) - static_cast<f64>(fval_47));
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_51);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_53);
        f32 ps0_55 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        f32 ps1_56 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_54);
        u32 val_57 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        f32 ps0_58 = static_cast<f32>(static_cast<f64>(ps0_55) * static_cast<f64>(fval_50));
        f32 ps1_59 = static_cast<f32>(static_cast<f64>(ps1_56) * static_cast<f64>(fval_50));
        detail::writeField<f32>(stack_buf.ptr(), 0x44, ps0_58);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, ps1_59);
        u32 val_60 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_57);
        f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        u32 val_62 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        detail::writeField<u32>(stack_buf.ptr(), 0x74, val_60);
        f32 fval_63 = static_cast<f32>(static_cast<f64>(fval_61) * static_cast<f64>(fval_50));
        detail::writeField<u32>(stack_buf.ptr(), 0x78, val_62);
        f32 ps0_64 = detail::readField<f32>(stack_buf.ptr(), 0x74);
        f32 ps1_65 = detail::readField<f32>(stack_buf.ptr(), 0x78);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fres_42);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_63);
        f32 ps0_66 = static_cast<f32>(static_cast<f64>(ps0_45) + static_cast<f64>(ps0_64));
        f32 ps1_67 = static_cast<f32>(static_cast<f64>(ps1_46) + static_cast<f64>(ps1_65));
        u32 val_68 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        detail::writeField<f32>(stack_buf.ptr(), 0x50, ps0_66);
        detail::writeField<f32>(stack_buf.ptr(), 0x54, ps1_67);
        u32 val_69 = detail::readField<u32>(stack_buf.ptr(), 0x54);
        detail::writeField<u32>(stack_buf.ptr(), 0x7c, val_68);
        f32 fval_70 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
        u32 val_71 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        f32 fval_72 = static_cast<f32>(static_cast<f64>(fval_47) + static_cast<f64>(fval_70));
        detail::writeField<u32>(stack_buf.ptr(), 0x24, val_69);
        detail::writeField<u32>(stack_buf.ptr(), 0x20, val_71);
        detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_72);
        u32 val_73 = detail::readField<u32>(stack_buf.ptr(), 0x58);
        f32 fval_74 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_73);
        detail::writeField<f32>(detail::globalPtr(val_15), 0xc, fval_74);
        f32 fval_75 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        detail::writeField<f32>(detail::globalPtr(val_15), 0x10, fval_75);
        f32 fval_76 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(detail::globalPtr(val_15), 0x14, fval_76);
        u32 res_77 = botw::abi::call<u32>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x80),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
        f32 ps0_78 = detail::readField<f32>(stack_buf.ptr(), 0x80);
        f32 ps1_79 = detail::readField<f32>(stack_buf.ptr(), 0x84);
        f32 ps0_80 = detail::readField<f32>(detail::globalPtr(val_15), 0xc);
        f32 ps1_81 = detail::readField<f32>(detail::globalPtr(val_15), 0x10);
        f32 fval_82 = detail::readField<f32>(stack_buf.ptr(), 0x88);
        f32 ps0_83 = static_cast<f32>(static_cast<f64>(ps0_80) + static_cast<f64>(ps0_78));
        f32 ps1_84 = static_cast<f32>(static_cast<f64>(ps1_81) + static_cast<f64>(ps1_79));
        detail::writeField<f32>(stack_buf.ptr(), 0x5c, ps0_83);
        detail::writeField<f32>(stack_buf.ptr(), 0x60, ps1_84);
        u32 val_85 = detail::readField<u32>(stack_buf.ptr(), 0x60);
        f32 fval_86 = detail::readField<f32>(detail::globalPtr(val_15), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x18, val_85);
        f32 fval_87 = static_cast<f32>(static_cast<f64>(fval_86) + static_cast<f64>(fval_82));
        u32 val_88 = detail::readField<u32>(stack_buf.ptr(), 0x5c);
        detail::writeField<f32>(stack_buf.ptr(), 0x64, fval_87);
        u32 val_89 = detail::readField<u32>(stack_buf.ptr(), 0x64);
        detail::writeField<u32>(stack_buf.ptr(), 0x14, val_88);
        f32 fval_90 = detail::readField<f32>(stack_buf.ptr(), 0x14);
        detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_89);
        detail::writeField<f32>(detail::globalPtr(val_15), 0x0, fval_90);
        f32 fval_91 = detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(detail::globalPtr(val_15), 0x4, fval_91);
        f32 fval_92 = detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(detail::globalPtr(val_15), 0x8, fval_92);
        f32 fval_93 = detail::readField<f32>(param_p0, 0x84);
        f32 fval_94 = detail::readField<f32>(param_p0, 0x4c);
        f32 fval_95 = static_cast<f32>(static_cast<f64>(fval_93) - static_cast<f64>(fval_94));
        f32 fval_96 = detail::readField<f32>(param_p0, 0x1b8);
        f32 fval_97 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_95), static_cast<f64>(fval_96), static_cast<f64>(fval_94)));
        detail::writeField<f32>(detail::globalPtr(val_15), 0x24, fval_97);
        mval_2 = res_77;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x02bb1bc0, &action_helper_02bb1bc0);

ksys::act::ai::ActionBase* action_helper_02bb1dec(void* param_p0) {
    u32 res_1 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(param_p0, 0x10));
    if (!((static_cast<s32>(res_1) == 0))) {
        u32 val_2 = (res_1 + 0x550u);
        u32 res_3 =
            botw::abi::call<u32>(0x02e597c4u, val_2, detail::addOffset(param_p0, 0x98), 0x0u);
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    }
}
BOTW_EXPORT(0x02bb1dec, &action_helper_02bb1dec);

ksys::act::ai::ActionBase* action_helper_02bb2284(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x200);
    u8 flag_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x0);
    if (static_cast<s32>(static_cast<u32>(flag_2)) == 0) {
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02bb212cu, param_p0);
}
BOTW_EXPORT(0x02bb2284, &action_helper_02bb2284);

ksys::act::ai::ActionBase* action_helper_02bb3474(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050e590u, 0.0f);
    u32 val_1 = (0x10510000u + 0xffffe590u);
    detail::writeGuest<f32>(0x1050e584u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1050e58cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1050e580u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050e588u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050e5b0u, 0.5f);
    u32 val_2 = (0x10510000u + 0xffffe5b0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1050e58du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1050e5a0u, 0.0f);
    u32 val_3 = (0x10510000u + 0xffffe5a0u);
    detail::writeGuest<f32>(0x1050e5ccu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050e5dcu, 1.0f);
    detail::writeGuest<f32>(0x1050e604u, 0.0f);
    detail::writeGuest<f32>(0x1050e600u, 1.0f);
    detail::writeGuest<f32>(0x1050e5ecu, 0.5f);
    detail::writeGuest<u32>(0x1050e57cu, 0x0u);
    detail::writeGuest<f32>(0x1050e608u, 0.0f);
    detail::writeGuest<f32>(0x1050e60cu, 0.5f);
    detail::writeGuest<f32>(0x1050e630u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffe630u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e5e0u, 1.0f);
    detail::writeGuest<f32>(0x1050e5d8u, 1.0f);
    detail::writeGuest<f32>(0x1050e640u, 0.0f);
    u32 val_5 = (0x10510000u + 0xffffe640u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e614u, 1.0f);
    detail::writeGuest<f32>(0x1050e618u, 0.0f);
    detail::writeGuest<f32>(0x1050e5e4u, 1.0f);
    detail::writeGuest<f32>(0x1050e5e8u, 1.0f);
    detail::writeGuest<f32>(0x1050e5d0u, 1.0f);
    detail::writeGuest<f32>(0x1050e5d4u, 1.0f);
    detail::writeGuest<f32>(0x1050e5c8u, 0.5f);
    detail::writeGuest<f32>(0x1050e61cu, 1.0f);
    detail::writeGuest<f32>(0x1050e5c4u, 0.5f);
    detail::writeGuest<f32>(0x1050e5fcu, 1.0f);
    detail::writeGuest<f32>(0x1050e5f0u, 1.0f);
    detail::writeGuest<f32>(0x1050e5f8u, 0.0f);
    detail::writeGuest<f32>(0x1050e610u, 0.0f);
    detail::writeGuest<f32>(0x1050e5f4u, 0.0f);
    detail::writeGuest<f32>(0x1050e620u, 0.0f);
    u32 val_6 = (0x10510000u + 0xffffe620u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050e650u, 1.0f);
    u32 val_7 = (0x10510000u + 0xffffe650u);
    detail::writeGuest<f32>(0x1050e5c0u, 0.5f);
    detail::writeGuest<f32>(0x1050e69cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e6a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050e6b0u, 0.0f);
    u32 val_8 = (0x10510000u + 0xffffe6b0u);
    detail::writeGuest<f32>(0x1050e68cu, 0.5f);
    detail::writeGuest<f32>(0x1050e6c8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e680u, 1.0f);
    detail::writeGuest<f32>(0x1050e684u, 0.0f);
    detail::writeGuest<f32>(0x1050e688u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050e6c4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e6c0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1050e6a4u, 1.0f);
    detail::writeGuest<f32>(0x1050e6a0u, 0.0f);
    detail::writeGuest<f32>(0x1050e6acu, 0.5f);
    detail::writeGuest<f32>(0x1050e66cu, 0.5f);
    detail::writeGuest<f32>(0x1050e660u, 1.0f);
    detail::writeGuest<f32>(0x1050e664u, 1.0f);
    detail::writeGuest<f32>(0x1050e668u, 0.0f);
    detail::writeGuest<f32>(0x1050e698u, 1.0f);
    detail::writeGuest<f32>(0x1050e694u, 1.0f);
    detail::writeGuest<f32>(0x1050e690u, 0.0f);
    detail::writeGuest<f32>(0x1050e67cu, 1.0f);
    detail::writeGuest<f32>(0x1050e670u, 1.0f);
    detail::writeGuest<f32>(0x1050e678u, 1.0f);
    detail::writeGuest<f32>(0x1050e674u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02bb3474, &action_helper_02bb3474);

ksys::act::ai::ActionBase* action_helper_02bb3d54() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bb3d54, &action_helper_02bb3d54);

ksys::act::ai::ActionBase* action_helper_02bb3d5c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bb3d5c, &action_helper_02bb3d5c);

ksys::act::ai::ActionBase* action_helper_02bb3d64() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bb3d64, &action_helper_02bb3d64);

ksys::act::ai::ActionBase* action_helper_02bb5420(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x4);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    detail::vcallAt<void>(param_p0, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(param_p0, 0x0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x02bb5420, &action_helper_02bb5420);

ksys::act::ai::ActionBase* action_helper_02bb5dec() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bb5dec, &action_helper_02bb5dec);

ksys::act::ai::ActionBase* action_helper_02bb5df4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bb5df4, &action_helper_02bb5df4);

ksys::act::ai::ActionBase* action_helper_02bb5e00() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bb5e00, &action_helper_02bb5e00);

ksys::act::ai::ActionBase* action_helper_02bb5e08(u32 param_u0, u32 param_u1) {
    if (!((static_cast<s32>(param_u1) == 0))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    u32 val_1 = (param_u1 << 5u);
    u32 val_2 = (param_u0 + val_1);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_2);
}
BOTW_EXPORT(0x02bb5e08, &action_helper_02bb5e08);

ksys::act::ai::ActionBase* action_helper_02bbb0cc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bbb0cc, &action_helper_02bbb0cc);

ksys::act::ai::ActionBase* action_helper_02bbcc54(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x4);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    detail::vcallAt<void>(param_p0, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(param_p0, 0x0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_4);
}
BOTW_EXPORT(0x02bbcc54, &action_helper_02bbcc54);

ksys::act::ai::ActionBase* action_helper_02bbd9a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bbd9a4, &action_helper_02bbd9a4);

ksys::act::ai::ActionBase* action_helper_02bbd9ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bbd9ac, &action_helper_02bbd9ac);

ksys::act::ai::ActionBase* action_helper_02bbd9b8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bbd9b8, &action_helper_02bbd9b8);

ksys::act::ai::ActionBase* action_helper_02bbd9c0(u32 param_u0, u32 param_u1) {
    if (!((static_cast<s32>(param_u1) == 0))) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    u32 val_1 = (param_u1 << 5u);
    u32 val_2 = (param_u0 + val_1);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_2);
}
BOTW_EXPORT(0x02bbd9c0, &action_helper_02bbd9c0);

ksys::act::ai::ActionBase* action_helper_02bbde98(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x0);
    u32 val_2 = (param_u1 & 0xffu);
    u32 val_3 = (static_cast<u32>(flag_1) & val_2);
    u32 val_4 = (val_3 + 0xffffffffu);
    u32 val_5 =
        (~(val_4) + val_3 + static_cast<u32>(((static_cast<u64>(val_3) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x02bbde98, &action_helper_02bbde98);

ksys::act::ai::ActionBase* action_helper_02bc00e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc00e8, &action_helper_02bc00e8);

ksys::act::ai::ActionBase* action_helper_02bc00f0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc00f0, &action_helper_02bc00f0);

ksys::act::ai::ActionBase* action_helper_02bc00f8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc00f8, &action_helper_02bc00f8);

ksys::act::ai::ActionBase* action_helper_02bc17a8(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    u32 mval_1 = 0u;
    if (!((static_cast<s32>(detail::guestAddrOf(param_p0)) == 0))) {
        botw::abi::call<void>(0x02ba8bf0u, param_p0, param_u1);
        u32 val_3 = (0x101c0000u + 0xffff80f4u);
        detail::writeField<u32>(param_p0, 0xc, 0x101b7f14u);
        detail::writeField<u32>(param_p0, 0x14, val_3);
        u32 gval_4 = detail::readGlobal<u32>(0x10549dd0u);
        u32 val_5 = (0x10550000u + 0xffff9dd0u);
        detail::writeField<u32>(param_p0, 0x28, gval_4);
        u32 val_6 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
        detail::writeField<u32>(param_p0, 0x2c, val_6);
        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
        detail::writeField<u32>(param_p0, 0x30, val_7);
        u32 val_8 = detail::readField<u32>(detail::globalPtr(val_5), 0x0);
        detail::writeField<u32>(param_p0, 0x34, val_8);
        u32 val_9 = detail::readField<u32>(detail::globalPtr(val_5), 0x4);
        detail::writeField<u32>(param_p0, 0x38, val_9);
        u32 val_10 = detail::readField<u32>(detail::globalPtr(val_5), 0x8);
        detail::writeField<u32>(param_p0, 0x3c, val_10);
        f32 fres_11 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(param_p0, 0x40, fres_11);
        f32 fres_12 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(param_p0, 0x44, fres_12);
        f32 fres_13 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(param_p0, 0x48, fres_13);
        f32 fres_14 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
        detail::writeField<f32>(param_p0, 0x50, 0.0f);
        detail::writeField<f32>(param_p0, 0x64, 0.0f);
        detail::writeField<f32>(param_p0, 0x58, 0.0f);
        detail::writeField<u8>(param_p0, 0x6c, static_cast<u8>(0x0u));
        detail::writeField<u8>(param_p0, 0x6d, static_cast<u8>(0x1u));
        detail::writeField<u32>(param_p0, 0x68, 0x0u);
        detail::writeField<f32>(param_p0, 0x60, 0.0f);
        detail::writeField<f32>(param_p0, 0x5c, 0.0f);
        detail::writeField<f32>(param_p0, 0x4c, fres_14);
        detail::writeField<f32>(param_p0, 0x54, 0.0f);
        mval_1 = detail::guestAddrOf(param_p0);
    } else {
        u32 res_15 = botw::abi::call<u32>(0x0308e578u, 0x70u);
        if (!((static_cast<s32>(res_15) == 0))) {
            botw::abi::call<void>(0x02ba8bf0u, res_15, param_u1);
            u32 val_17 = (0x101c0000u + 0xffff80f4u);
            detail::writeField<u32>(detail::globalPtr(res_15), 0xc, 0x101b7f14u);
            detail::writeField<u32>(detail::globalPtr(res_15), 0x14, val_17);
            u32 gval_18 = detail::readGlobal<u32>(0x10549dd0u);
            u32 val_19 = (0x10550000u + 0xffff9dd0u);
            detail::writeField<u32>(detail::globalPtr(res_15), 0x28, gval_18);
            u32 val_20 = detail::readField<u32>(detail::globalPtr(val_19), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_15), 0x2c, val_20);
            u32 val_21 = detail::readField<u32>(detail::globalPtr(val_19), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_15), 0x30, val_21);
            u32 val_22 = detail::readField<u32>(detail::globalPtr(val_19), 0x0);
            detail::writeField<u32>(detail::globalPtr(res_15), 0x34, val_22);
            u32 val_23 = detail::readField<u32>(detail::globalPtr(val_19), 0x4);
            detail::writeField<u32>(detail::globalPtr(res_15), 0x38, val_23);
            u32 val_24 = detail::readField<u32>(detail::globalPtr(val_19), 0x8);
            detail::writeField<u32>(detail::globalPtr(res_15), 0x3c, val_24);
            f32 fres_25 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x40, fres_25);
            f32 fres_26 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x44, fres_26);
            f32 fres_27 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x48, fres_27);
            f32 fres_28 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x50, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x64, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x58, 0.0f);
            detail::writeField<u8>(detail::globalPtr(res_15), 0x6c, static_cast<u8>(0x0u));
            detail::writeField<u8>(detail::globalPtr(res_15), 0x6d, static_cast<u8>(0x1u));
            detail::writeField<u32>(detail::globalPtr(res_15), 0x68, 0x0u);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x60, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x5c, 0.0f);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x4c, fres_28);
            detail::writeField<f32>(detail::globalPtr(res_15), 0x54, 0.0f);
        }
        mval_1 = res_15;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_1);
}
BOTW_EXPORT(0x02bc17a8, &action_helper_02bc17a8);

ksys::act::ai::ActionBase* action_helper_02bc1914(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    (void)detail::readField<u32>(detail::globalPtr(val_1), 0x194);
    detail::vcallAt<void>(param_p0, 0xc, 0x194);
    u32 res_4 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10));
    u32 mval_5 = res_4;
    if (!((static_cast<s32>(res_4) == 0))) {
        u8 flag_6 = detail::readField<u8>(detail::globalPtr(res_4), 0xcce);
        u32 val_7 = detail::readField<u32>(param_p0, 0xc);
        u32 val_8 = (res_4 + 0xc7cu);
        (void)detail::readField<u32>(detail::globalPtr(val_7), 0x1dc);
        u32 mval_10 = val_8;
        if (!(!((static_cast<u32>(flag_6) < 0x2u)))) {
            u32 val_11 = static_cast<u32>(static_cast<s32>(static_cast<u32>(flag_6)) * 12);
            u32 val_12 = (val_8 + val_11);
            mval_10 = val_12;
        }
        u32 res_13 = detail::vcallAt<u32>(param_p0, 0xc, 0x1dc);
        u32 res_14 = botw::abi::call<u32>(0x0378dc60u, mval_10, res_13);
        mval_5 = res_14;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_5);
}
BOTW_EXPORT(0x02bc1914, &action_helper_02bc1914);

ksys::act::ai::ActionBase* action_helper_02bc2338() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc2338, &action_helper_02bc2338);

ksys::act::ai::ActionBase* action_helper_02bc2340() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc2340, &action_helper_02bc2340);

ksys::act::ai::ActionBase* action_helper_02bc2348() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc2348, &action_helper_02bc2348);

ksys::act::ai::ActionBase* action_helper_02bc2350() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc2350, &action_helper_02bc2350);

ksys::act::ai::ActionBase* action_helper_02bc2358() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc2358, &action_helper_02bc2358);

ksys::act::ai::ActionBase* action_helper_02bc2360() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc2360, &action_helper_02bc2360);

ksys::act::ai::ActionBase* action_helper_02bc236c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc236c, &action_helper_02bc236c);

ksys::act::ai::ActionBase* action_helper_02bc2374() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc2374, &action_helper_02bc2374);

ksys::act::ai::ActionBase* action_helper_02bc237c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc237c, &action_helper_02bc237c);

ksys::act::ai::ActionBase* action_helper_02bc2384() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc2384, &action_helper_02bc2384);

ksys::act::ai::ActionBase* action_helper_02bc23a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc23a4, &action_helper_02bc23a4);

ksys::act::ai::ActionBase* action_helper_02bc23ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc23ac, &action_helper_02bc23ac);

ksys::act::ai::ActionBase* action_helper_02bc23b4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc23b4, &action_helper_02bc23b4);

ksys::act::ai::ActionBase* action_helper_02bc23bc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc23bc, &action_helper_02bc23bc);

ksys::act::ai::ActionBase* action_helper_02bc23cc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc23cc, &action_helper_02bc23cc);

ksys::act::ai::ActionBase* action_helper_02bc23d4(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048fc58u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        u32 val_2 = (0x101b0000u + 0x7ee8u);
        detail::writeGuest<u32>(0x1048fc58u, 0x1u);
        detail::writeGuest<u32>(0x104905bcu, val_2);
    }
    if (!((param_u1 == 0x104905bcu))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048fbf8u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            detail::writeGuest<u32>(0x1048fbf8u, 0x1u);
            detail::writeGuest<u32>(0x10490558u, 0x101b7ed8u);
        }
        u32 mval_4 = 0u;
        if (!((param_u1 == 0x10490558u))) {
            u32 gval_5 = detail::readGlobal<u32>(0x1048fbdcu);
            if (!(!((static_cast<s32>(gval_5) == 0)))) {
                detail::writeGuest<u32>(0x1048fbdcu, 0x1u);
                detail::writeGuest<u32>(0x10490534u, 0x101b7ec8u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10490534u))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed4u);
                u32 val_8 = (0x10480000u + 0x5ed4u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x101b0000u + 0x7eb8u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d3cu, val_9);
                }
                u32 mval_10 = 0u;
                if (!((param_u1 == 0x10486d3cu))) {
                    u32 gval_11 = detail::readGlobal<u32>(0x10485ed0u);
                    u32 val_12 = (0x10480000u + 0x5ed0u);
                    if (!(!((static_cast<s32>(gval_11) == 0)))) {
                        detail::writeField<u32>(detail::globalPtr(val_12), 0x0, 0x1u);
                        detail::writeGuest<u32>(0x10486d38u, 0x101b7ea8u);
                    }
                    u32 val_13 = (param_u1 ^ 0x10486d38u);
                    u32 val_14 = detail::countLeadingZeros(val_13);
                    u32 val_15 = ((val_14 >> 5u) & 0xffu);
                    mval_10 = val_15;
                } else {
                    mval_10 = 0x1u;
                }
                mval_6 = mval_10;
            } else {
                mval_6 = 0x1u;
            }
            u32 val_16 = (mval_6 & 0xffu);
            mval_4 = val_16;
        } else {
            mval_4 = 0x1u;
        }
        u32 val_17 = (mval_4 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_17);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02bc23d4, &action_helper_02bc23d4);

ksys::act::ai::ActionBase* action_helper_02bc2518() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc2518, &action_helper_02bc2518);

ksys::act::ai::ActionBase* action_helper_02bc380c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x02bc380c, &action_helper_02bc380c);

ksys::act::ai::ActionBase* action_helper_02bc3814() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x02bc3814, &action_helper_02bc3814);

ksys::act::ai::ActionBase* action_helper_02bc381c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc381c, &action_helper_02bc381c);

ksys::act::ai::ActionBase* action_helper_02bc4ab8(void* param_p0) {
    botw::abi::call<void>(0x02c113dcu, detail::addOffset(param_p0, 0x18c));
    u32 res_2 = botw::abi::call<u32>(0x02bc2fe4u, param_p0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
}
BOTW_EXPORT(0x02bc4ab8, &action_helper_02bc4ab8);

ksys::act::ai::ActionBase* action_helper_02bc4b7c(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
    f32 fres_1 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fres_1);
    f32 fres_2 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
    u32 val_3 = detail::readField<u32>(param_p0, 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fres_2);
    (void)detail::readField<u32>(detail::globalPtr(val_3), 0x1c4);
    detail::vcallAt<void>(param_p0, 0xc, 0x1c4, detail::addOffset(stack_buf.ptr(), 0x8), fres_2);
    u32 val_6 = detail::readField<u32>(param_p0, 0x1bc);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_6), 0x0);
    f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_7) + static_cast<f64>(fval_8));
    u32 res_10 = botw::abi::call<u32>(0x02e5527cu, fval_9);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_10);
}
BOTW_EXPORT(0x02bc4b7c, &action_helper_02bc4b7c);

ksys::act::ai::ActionBase* action_helper_02bc5ab8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc5ab8, &action_helper_02bc5ab8);

ksys::act::ai::ActionBase* action_helper_02bc5ac0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc5ac0, &action_helper_02bc5ac0);

ksys::act::ai::ActionBase* action_helper_02bc5acc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc5acc, &action_helper_02bc5acc);

ksys::act::ai::ActionBase* action_helper_02bc5c98() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc5c98, &action_helper_02bc5c98);

ksys::act::ai::ActionBase* action_helper_02bc6590() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc6590, &action_helper_02bc6590);

ksys::act::ai::ActionBase* action_helper_02bc65a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc65a4, &action_helper_02bc65a4);

ksys::act::ai::ActionBase* action_helper_02bc65ac() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc65ac, &action_helper_02bc65ac);

ksys::act::ai::ActionBase* action_helper_02bc6c4c(u32 param_u0, void* param_p1, void* param_p2,
                                                  u32 param_u3, u32 param_u4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(param_p2, 0x0);
    f32 fval_2 = detail::readField<f32>(param_p2, 0x8);
    f32 mfv_3 = 0.0f;
    f32 mfv_11 = 0.0f;
    if (!((static_cast<f64>(fval_1) == static_cast<f64>(0.0f)))) {
        f32 fval_26 = static_cast<f32>(static_cast<f64>(fval_2) * static_cast<f64>(fval_2));
        f32 fval_27 = static_cast<f32>(std::fma(static_cast<f64>(fval_1), static_cast<f64>(fval_1),
                                                static_cast<f64>(fval_26)));
        f32 fval_28 = detail::readField<f32>(param_p2, 0x4);
        f32 mfv_29 = 0.0f;
        f32 mfv_37 = 0.0f;
        if (static_cast<f64>(fval_27) > static_cast<f64>(0.0f)) {
            f64 dval_52 = (1.0 / std::sqrt(static_cast<f64>(fval_27)));
            f32 fval_53 = static_cast<f32>(dval_52 * dval_52);
            f32 fval_54 = static_cast<f32>(dval_52 * static_cast<f64>(0.5f));
            f32 fval_55 = static_cast<f32>(-std::fma(
                static_cast<f64>(fval_53), static_cast<f64>(fval_27), -(static_cast<f64>(3.0f))));
            f32 fval_56 = static_cast<f32>(static_cast<f64>(fval_55) * static_cast<f64>(fval_54));
            f32 fval_57 = static_cast<f32>(static_cast<f64>(fval_56) * static_cast<f64>(fval_27));
            f32 fres_58 =
                botw::abi::call<f32>(0x04210e90u, param_u0, param_p1, param_p2, param_u3, param_u4,
                                     0x101c0000u, param_p6, 0x101c0000u, fval_28, fval_57);
            f32 fval_59 = detail::readField<f32>(param_p2, 0x0);
            f32 fval_60 = (-(fres_58));
            f32 fval_61 = detail::readField<f32>(param_p2, 0x8);
            f32 mfv_62 = 0.0f;
            if (static_cast<f64>(fval_59) == static_cast<f64>(0.0f)) {
                f32 fmv_84 = 0.0f;
                if (!((static_cast<f64>(fval_61) == static_cast<f64>(0.0f)))) {
                    f32 fres_88 = botw::abi::call<f32>(0x04210e90u, fval_59, fval_61);
                    fmv_84 = fres_88;
                }
                mfv_62 = fmv_84;
            } else {
                f32 fres_89 = botw::abi::call<f32>(0x04210e90u, fval_59, fval_61);
                mfv_62 = fres_89;
            }
            mfv_29 = mfv_62;
            mfv_37 = fval_60;
        } else {
            f32 fval_90 = static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_27));
            f32 fres_91 =
                botw::abi::call<f32>(0x04210e90u, param_u0, param_p1, param_p2, param_u3, param_u4,
                                     param_p5, param_p6, 0x101c0000u, fval_28, fval_90);
            f32 fval_92 = detail::readField<f32>(param_p2, 0x0);
            f32 fval_93 = (-(fres_91));
            f32 fval_94 = detail::readField<f32>(param_p2, 0x8);
            f32 mfv_95 = 0.0f;
            if (static_cast<f64>(fval_92) == static_cast<f64>(0.0f)) {
                f32 fmv_117 = 0.0f;
                if (!((static_cast<f64>(fval_94) == static_cast<f64>(0.0f)))) {
                    f32 fres_121 = botw::abi::call<f32>(0x04210e90u, fval_92, fval_94);
                    fmv_117 = fres_121;
                }
                mfv_95 = fmv_117;
            } else {
                f32 fres_122 = botw::abi::call<f32>(0x04210e90u, fval_92, fval_94);
                mfv_95 = fres_122;
            }
            mfv_29 = mfv_95;
            mfv_37 = fval_93;
        }
        mfv_3 = mfv_29;
        mfv_11 = mfv_37;
    } else {
        f32 mfv_123 = 0.0f;
        f32 mfv_131 = 0.0f;
        if (static_cast<f64>(fval_2) == static_cast<f64>(0.0f)) {
            f32 fval_146 = detail::readField<f32>(param_p2, 0x4);
            f32 fval_147 = (-(fval_146));
            f64 dval_148 = (static_cast<f64>(fval_147) >= 0.0 ? static_cast<f64>(1.5707964f)
                                                              : static_cast<f64>(-1.5707964f));
            f32 mfv_149 = 0.0f;
            if (!((static_cast<f64>(fval_1) == static_cast<f64>(0.0f)))) {
                f32 fres_171 = botw::abi::call<f32>(0x04210e90u, param_u0, param_p1, param_p2,
                                                    param_u3, param_u4, param_p5, 0x101c0000u,
                                                    0x101c0000u, fval_1, fval_2);
                mfv_149 = fres_171;
            } else {
                f32 fmv_172 = 0.0f;
                if (!((static_cast<f64>(fval_2) == static_cast<f64>(0.0f)))) {
                    f32 fres_183 = botw::abi::call<f32>(0x04210e90u, param_u0, param_p1, param_p2,
                                                        param_u3, param_u4, param_p5, 0x101c0000u,
                                                        0x101c0000u, fval_1, fval_2);
                    fmv_172 = fres_183;
                }
                mfv_149 = fmv_172;
            }
            mfv_123 = mfv_149;
            mfv_131 = static_cast<f32>(dval_148);
        } else {
            f32 fval_184 = static_cast<f32>(static_cast<f64>(fval_2) * static_cast<f64>(fval_2));
            f32 fval_185 = static_cast<f32>(std::fma(
                static_cast<f64>(fval_1), static_cast<f64>(fval_1), static_cast<f64>(fval_184)));
            f32 fval_186 = detail::readField<f32>(param_p2, 0x4);
            f32 mfv_187 = 0.0f;
            f32 mfv_195 = 0.0f;
            if (static_cast<f64>(fval_185) > static_cast<f64>(0.0f)) {
                f64 dval_210 = (1.0 / std::sqrt(static_cast<f64>(fval_185)));
                f32 fval_211 = static_cast<f32>(dval_210 * dval_210);
                f32 fval_212 = static_cast<f32>(dval_210 * static_cast<f64>(0.5f));
                f32 fval_213 = static_cast<f32>(-std::fma(static_cast<f64>(fval_211),
                                                          static_cast<f64>(fval_185),
                                                          -(static_cast<f64>(3.0f))));
                f32 fval_214 =
                    static_cast<f32>(static_cast<f64>(fval_213) * static_cast<f64>(fval_212));
                f32 fval_215 =
                    static_cast<f32>(static_cast<f64>(fval_214) * static_cast<f64>(fval_185));
                f32 fres_216 = botw::abi::call<f32>(0x04210e90u, param_u0, param_p1, param_p2,
                                                    param_u3, param_u4, 0x101c0000u, param_p6,
                                                    0x101c0000u, fval_186, fval_215);
                f32 fval_217 = detail::readField<f32>(param_p2, 0x0);
                f32 fval_218 = (-(fres_216));
                f32 fval_219 = detail::readField<f32>(param_p2, 0x8);
                f32 mfv_220 = 0.0f;
                if (static_cast<f64>(fval_217) == static_cast<f64>(0.0f)) {
                    f32 fmv_242 = 0.0f;
                    if (!((static_cast<f64>(fval_219) == static_cast<f64>(0.0f)))) {
                        f32 fres_246 = botw::abi::call<f32>(0x04210e90u, fval_217, fval_219);
                        fmv_242 = fres_246;
                    }
                    mfv_220 = fmv_242;
                } else {
                    f32 fres_247 = botw::abi::call<f32>(0x04210e90u, fval_217, fval_219);
                    mfv_220 = fres_247;
                }
                mfv_187 = mfv_220;
                mfv_195 = fval_218;
            } else {
                f32 fval_248 =
                    static_cast<f32>(static_cast<f64>(0.0f) * static_cast<f64>(fval_185));
                f32 fres_249 = botw::abi::call<f32>(0x04210e90u, param_u0, param_p1, param_p2,
                                                    param_u3, param_u4, param_p5, param_p6,
                                                    0x101c0000u, fval_186, fval_248);
                f32 fval_250 = detail::readField<f32>(param_p2, 0x0);
                f32 fval_251 = (-(fres_249));
                f32 fval_252 = detail::readField<f32>(param_p2, 0x8);
                f32 mfv_253 = 0.0f;
                if (static_cast<f64>(fval_250) == static_cast<f64>(0.0f)) {
                    f32 fmv_275 = 0.0f;
                    if (!((static_cast<f64>(fval_252) == static_cast<f64>(0.0f)))) {
                        f32 fres_279 = botw::abi::call<f32>(0x04210e90u, fval_250, fval_252);
                        fmv_275 = fres_279;
                    }
                    mfv_253 = fmv_275;
                } else {
                    f32 fres_280 = botw::abi::call<f32>(0x04210e90u, fval_250, fval_252);
                    mfv_253 = fres_280;
                }
                mfv_187 = mfv_253;
                mfv_195 = fval_251;
            }
            mfv_123 = mfv_187;
            mfv_131 = mfv_195;
        }
        mfv_3 = mfv_123;
        mfv_11 = mfv_131;
    }
    detail::writeField<f32>(stack_buf.ptr(), 0x8, mfv_11);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, mfv_3);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, 0.0f);
    botw::abi::call<void>(0x020225b4u, param_u3, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_282 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_283 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_284 = detail::readField<f32>(param_p1, 0x4);
    u32 res_285 =
        botw::abi::call<u32>(0x03c700b0u, param_u3, param_u3, fval_282, fval_284, fval_283);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_285);
}
BOTW_EXPORT(0x02bc6c4c, &action_helper_02bc6c4c);

ksys::act::ai::ActionBase* action_helper_02bc8f04() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc8f04, &action_helper_02bc8f04);

ksys::act::ai::ActionBase* action_helper_02bc9d88() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc9d88, &action_helper_02bc9d88);

ksys::act::ai::ActionBase* action_helper_02bc9d90() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bc9d90, &action_helper_02bc9d90);

ksys::act::ai::ActionBase* action_helper_02bc9edc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bc9edc, &action_helper_02bc9edc);

ksys::act::ai::ActionBase* action_helper_02bca684() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bca684, &action_helper_02bca684);

ksys::act::ai::ActionBase* action_helper_02bca68c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bca68c, &action_helper_02bca68c);

ksys::act::ai::ActionBase* action_helper_02bca698() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bca698, &action_helper_02bca698);

ksys::act::ai::ActionBase* action_helper_02bca6a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bca6a4, &action_helper_02bca6a4);

ksys::act::ai::ActionBase* action_helper_02bcc2bc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bcc2bc, &action_helper_02bcc2bc);

ksys::act::ai::ActionBase* action_helper_02bcd150() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bcd150, &action_helper_02bcd150);

ksys::act::ai::ActionBase* action_helper_02bcd158() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bcd158, &action_helper_02bcd158);

ksys::act::ai::ActionBase* action_helper_02bcd164() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bcd164, &action_helper_02bcd164);

ksys::act::ai::ActionBase* action_helper_02bce394() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bce394, &action_helper_02bce394);

ksys::act::ai::ActionBase* action_helper_02bce39c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bce39c, &action_helper_02bce39c);

ksys::act::ai::ActionBase* action_helper_02bce3a8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bce3a8, &action_helper_02bce3a8);

ksys::act::ai::ActionBase* action_helper_02bcfdd8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bcfdd8, &action_helper_02bcfdd8);

ksys::act::ai::ActionBase* action_helper_02bcfde4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bcfde4, &action_helper_02bcfde4);

ksys::act::ai::ActionBase* action_helper_02bcfdec() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bcfdec, &action_helper_02bcfdec);

ksys::act::ai::ActionBase* action_helper_02bd03dc(u32 param_u0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    detail::writeField<f32>(param_p1, 0x0, 0.0f);
    detail::writeField<f32>(param_p1, 0x8, -1.5707964f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02bd03dc, &action_helper_02bd03dc);

ksys::act::ai::ActionBase* action_helper_02bd0400(u32 param_u0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    u32 val_1 = detail::readField<u32>(param_p1, 0xc);
    if (static_cast<s32>(val_1) == 0) {
        f32 fval_2 = static_cast<f32>(static_cast<f64>(0.1f) * static_cast<f64>(3.1415927f));
        detail::writeField<f32>(param_p1, 0x4, fval_2);
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    } else {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
        f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_3) * static_cast<f64>(3.1415927f));
        detail::writeField<f32>(param_p1, 0x4, fval_4);
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
}
BOTW_EXPORT(0x02bd0400, &action_helper_02bd0400);

ksys::act::ai::ActionBase* action_helper_02bd0a14(void* param_p0, void* param_p1) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    detail::writeField<u8>(stack_buf.ptr(), 0x10, static_cast<u8>(0x0u));
    detail::writeField<u32>(stack_buf.ptr(), 0xc, 0x0u);
    detail::writeField<u8>(stack_buf.ptr(), 0x8, static_cast<u8>(0x0u));
    botw::abi::call<void>(0x02e5b7d8u, detail::addOffset(stack_buf.ptr(), 0x8));
    u32 res_2 = botw::abi::call<u32>(0x030e3a9cu, detail::addOffset(stack_buf.ptr(), 0x8));
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(res_2), 0x0);
    detail::writeField<f32>(param_p1, 0x0, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(res_2), 0x10);
    detail::writeField<f32>(param_p1, 0x4, fval_4);
    f32 fval_5 = detail::readField<f32>(detail::globalPtr(res_2), 0x20);
    f32 fval_6 = static_cast<f32>(static_cast<f64>(fval_5) * static_cast<f64>(fval_5));
    detail::writeField<f32>(param_p1, 0x4, 0.0f);
    f32 fval_7 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_3), static_cast<f64>(fval_6)));
    detail::writeField<f32>(param_p1, 0x8, fval_5);
    f32 fval_8 = detail::readField<f32>(param_p0, 0x78);
    if (!(!((static_cast<f64>(fval_7) > static_cast<f64>(0.0f))))) {
        f64 dval_11 = (1.0 / std::sqrt(static_cast<f64>(fval_7)));
        f32 fval_12 = static_cast<f32>(dval_11 * dval_11);
        f32 fval_13 = static_cast<f32>(dval_11 * static_cast<f64>(fval_8));
        f32 fval_14 = static_cast<f32>(-std::fma(
            static_cast<f64>(fval_12), static_cast<f64>(fval_7), -(static_cast<f64>(3.0f))));
        f32 fval_15 = static_cast<f32>(static_cast<f64>(fval_13) * static_cast<f64>(0.5f));
        f32 fval_16 = static_cast<f32>(static_cast<f64>(fval_14) * static_cast<f64>(fval_15));
        f32 fval_17 = detail::readField<f32>(param_p1, 0x8);
        f32 ps0_18 = detail::readField<f32>(param_p1, 0x0);
        f32 ps1_19 = detail::readField<f32>(param_p1, 0x4);
        f32 fval_20 = static_cast<f32>(static_cast<f64>(fval_17) * static_cast<f64>(fval_16));
        f32 ps0_21 = static_cast<f32>(static_cast<f64>(ps0_18) * static_cast<f64>(fval_16));
        f32 ps1_22 = static_cast<f32>(static_cast<f64>(ps1_19) * static_cast<f64>(fval_16));
        detail::writeField<f32>(param_p1, 0x8, fval_20);
        detail::writeField<f32>(param_p1, 0x0, ps0_21);
        detail::writeField<f32>(param_p1, 0x4, ps1_22);
    }
    u32 res_23 = botw::abi::call<u32>(0x031f9d70u, detail::addOffset(stack_buf.ptr(), 0x8), 0x2u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_23);
}
BOTW_EXPORT(0x02bd0a14, &action_helper_02bd0a14);

ksys::act::ai::ActionBase* action_helper_02bd0d34(void* param_p0) {
    (void)detail::readField<f32>(param_p0, 0x78);
    u32 res_2 = botw::abi::call<u32>(0x02bd0a14u, param_p0, detail::addOffset(param_p0, 0x6c));
    f32 fval_3 = detail::readField<f32>(param_p0, 0x7c);
    f32 fval_4 = detail::readField<f32>(param_p0, 0x70);
    f32 fval_5 = static_cast<f32>(static_cast<f64>(fval_4) + static_cast<f64>(fval_3));
    detail::writeField<f32>(param_p0, 0x70, fval_5);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
}
BOTW_EXPORT(0x02bd0d34, &action_helper_02bd0d34);

ksys::act::ai::ActionBase* action_helper_02bd0d78(void* param_p0) {
    botw::abi::call<void>(0x02bd06ccu, param_p0);
    botw::abi::call<void>(0x02bd09ccu, param_p0);
    u32 res_3 = botw::abi::call<u32>(0x02bd0a00u, param_p0);
    botw::abi::call<void>(0x02bd0aecu, res_3);
    u32 res_5 = botw::abi::call<u32>(0x02bd0d34u, param_p0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_5);
}
BOTW_EXPORT(0x02bd0d78, &action_helper_02bd0d78);

ksys::act::ai::ActionBase* action_helper_02bd18cc(void* param_p0) {
    botw::abi::call<void>(0x02bd09ccu, param_p0);
    botw::abi::call<void>(0x02bd17f4u, param_p0);
    botw::abi::call<void>(0x02bd0aecu, param_p0);
    u32 res_4 = botw::abi::call<u32>(0x02bd0d34u, param_p0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_4);
}
BOTW_EXPORT(0x02bd18cc, &action_helper_02bd18cc);

ksys::act::ai::ActionBase* action_helper_02bd3670(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050e988u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050e9b8u, 0.5f);
    detail::writeGuest<u32>(0x1050e970u, 0x0u);
    detail::writeGuest<u32>(0x1050e974u, 0x0u);
    detail::writeGuest<u32>(0x1050e98cu, 0x8004efu);
    detail::writeGuest<u8>(0x1050e990u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1050e994u, 0.0f);
    u32 val_1 = (0x10510000u + 0xffffe994u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050e991u, static_cast<u8>(0xfeu));
    detail::writeGuest<u32>(0x1050e978u, 0x0u);
    detail::writeGuest<f32>(0x1050e9a4u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffe9a4u);
    detail::writeGuest<u32>(0x1050e97cu, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u32>(0x1050e980u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050e9d0u, 0.5f);
    detail::writeGuest<f32>(0x1050e9c0u, 1.0f);
    detail::writeGuest<f32>(0x1050e9e0u, 1.0f);
    detail::writeGuest<f32>(0x1050ea04u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffea04u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050ea20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e9b4u, 0.5f);
    detail::writeGuest<f32>(0x1050e9bcu, 0.5f);
    detail::writeGuest<f32>(0x1050ea2cu, 0.0f);
    detail::writeGuest<f32>(0x1050e9f0u, 0.5f);
    detail::writeGuest<f32>(0x1050e9fcu, 0.0f);
    detail::writeGuest<f32>(0x1050ea38u, 0.0f);
    detail::writeGuest<f32>(0x1050ea34u, 0.0f);
    detail::writeGuest<f32>(0x1050ea3cu, 1.0f);
    detail::writeGuest<f32>(0x1050ea40u, 1.0f);
    detail::writeGuest<f32>(0x1050ea1cu, 0.0f);
    detail::writeGuest<f32>(0x1050ea18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050ea28u, 1.0f);
    detail::writeGuest<f32>(0x1050ea24u, 0.0f);
    detail::writeGuest<f32>(0x1050e984u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<f32>(0x1050e9c4u, 0.5f);
    detail::writeGuest<f32>(0x1050e9ecu, 1.0f);
    detail::writeGuest<f32>(0x1050e9f4u, 1.0f);
    detail::writeGuest<f32>(0x1050ea30u, 0.5f);
    detail::writeGuest<f32>(0x1050ea50u, 0.5f);
    detail::writeGuest<f32>(0x1050ea60u, 1.0f);
    detail::writeGuest<f32>(0x1050ea70u, 0.5f);
    detail::writeGuest<f32>(0x1050ea7cu, 1.0f);
    detail::writeGuest<f32>(0x1050ea14u, 0.0f);
    detail::writeGuest<f32>(0x1050e9e8u, 1.0f);
    detail::writeGuest<f32>(0x1050e9e4u, 1.0f);
    detail::writeGuest<f32>(0x1050ea84u, 1.0f);
    u32 val_4 = (0x10510000u + 0xffffea84u);
    detail::writeGuest<f32>(0x1050ea78u, 0.0f);
    detail::writeGuest<f32>(0x1050ea74u, 1.0f);
    detail::writeGuest<f32>(0x1050e9f8u, 0.0f);
    detail::writeGuest<f32>(0x1050ea6cu, 0.0f);
    detail::writeGuest<f32>(0x1050ea68u, 1.0f);
    detail::writeGuest<f32>(0x1050ea00u, 1.0f);
    detail::writeGuest<f32>(0x1050ea64u, 1.0f);
    detail::writeGuest<f32>(0x1050eab4u, 0.0f);
    u32 val_5 = (0x10510000u + 0xffffeab4u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050e9d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050ea5cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050eaa0u, 1.0f);
    detail::writeGuest<f32>(0x1050ea9cu, 1.0f);
    detail::writeGuest<f32>(0x1050eaccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050eac8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050eaacu, 1.0f);
    detail::writeGuest<f32>(0x1050eac4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050ea98u, 1.0f);
    detail::writeGuest<f32>(0x1050ea94u, 0.0f);
    detail::writeGuest<f32>(0x1050e9dcu, 1.0f);
    detail::writeGuest<f32>(0x1050e9d8u, 1.0f);
    detail::writeGuest<f32>(0x1050e9c8u, 0.5f);
    detail::writeGuest<f32>(0x1050eaa8u, 1.0f);
    detail::writeGuest<f32>(0x1050eaa4u, 0.0f);
    detail::writeGuest<f32>(0x1050eab0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1050ea44u, 0.0f);
    detail::writeGuest<f32>(0x1050ea4cu, 1.0f);
    detail::writeGuest<f32>(0x1050ea48u, 0.0f);
    detail::writeGuest<f32>(0x1050ea58u, 1.0f);
    detail::writeGuest<f32>(0x1050ea54u, 1.0f);
    detail::writeGuest<f32>(0x1050e9ccu, 0.5f);
    detail::writeGuest<f32>(0x1050ea80u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1050e9d4u);
}
BOTW_EXPORT(0x02bd3670, &action_helper_02bd3670);

ksys::act::ai::ActionBase* action_helper_02bd39f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd39f4, &action_helper_02bd39f4);

ksys::act::ai::ActionBase* action_helper_02bd3a00() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd3a00, &action_helper_02bd3a00);

ksys::act::ai::ActionBase* action_helper_02bd3a08() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd3a08, &action_helper_02bd3a08);

ksys::act::ai::ActionBase* action_helper_02bd3bfc(u32 param_u0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    detail::writeField<f32>(param_p1, 0x8, 0.0f);
    detail::writeField<f32>(param_p1, 0x0, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02bd3bfc, &action_helper_02bd3bfc);

ksys::act::ai::ActionBase* action_helper_02bd3c18(u32 param_u0, void* param_p1) {
    if (static_cast<s32>(detail::guestAddrOf(param_p1)) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
    u32 val_1 = detail::readField<u32>(param_p1, 0xc);
    if (static_cast<s32>(val_1) == 0) {
        f32 fval_2 = static_cast<f32>(static_cast<f64>(0.1f) * static_cast<f64>(3.1415927f));
        detail::writeField<f32>(param_p1, 0x4, fval_2);
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    } else {
        f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_1), 0x0);
        f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_3) * static_cast<f64>(3.1415927f));
        detail::writeField<f32>(param_p1, 0x4, fval_4);
        return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
    }
}
BOTW_EXPORT(0x02bd3c18, &action_helper_02bd3c18);

ksys::act::ai::ActionBase* action_helper_02bd5098(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    detail::writeGuest<f32>(0x1050ead4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050ead0u, 0x0u);
    detail::writeGuest<f32>(0x1050eb24u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffeb24u);
    detail::writeGuest<u32>(0x1050eadcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1050eaf4u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffeaf4u);
    detail::writeGuest<f32>(0x1050eb5cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050eb0cu, 0.0f);
    detail::writeGuest<f32>(0x1050eb40u, 1.0f);
    detail::writeGuest<f32>(0x1050eb4cu, 1.0f);
    detail::writeGuest<f32>(0x1050eb48u, 1.0f);
    detail::writeGuest<f32>(0x1050eb34u, 1.0f);
    detail::writeGuest<f32>(0x1050eb58u, 0.0f);
    detail::writeGuest<f32>(0x1050eb54u, 1.0f);
    detail::writeGuest<f32>(0x1050ead8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050eb44u, 1.0f);
    detail::writeGuest<f32>(0x1050eb08u, 0.0f);
    detail::writeGuest<u8>(0x1050eaf1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050eb3cu, 1.0f);
    detail::writeGuest<f32>(0x1050eb38u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050eb04u, 0.0f);
    detail::writeGuest<u8>(0x1050eaf0u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050eb10u, 0.5f);
    detail::writeGuest<f32>(0x1050eb20u, 1.0f);
    detail::writeGuest<f32>(0x1050eb1cu, 0.5f);
    detail::writeGuest<f32>(0x1050eb50u, 0.5f);
    detail::writeGuest<f32>(0x1050eb64u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffeb64u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050eb18u, 0.5f);
    detail::writeGuest<f32>(0x1050eb74u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffeb74u);
    detail::writeGuest<f32>(0x1050eb14u, 0.5f);
    detail::writeGuest<f32>(0x1050eba0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050eb60u, 1.0f);
    detail::writeGuest<f32>(0x1050ebc0u, 1.0f);
    detail::writeGuest<f32>(0x1050eb90u, 0.5f);
    detail::writeGuest<f32>(0x1050ebf0u, 0.5f);
    detail::writeGuest<f32>(0x1050ebfcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050ec04u, 0.0f);
    u32 val_5 = (0x10510000u + 0xffffec04u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050ebd4u, 1.0f);
    u32 val_6 = (0x10510000u + 0xffffebd4u);
    detail::writeGuest<f32>(0x1050ebf8u, 1.0f);
    detail::writeGuest<f32>(0x1050ebf4u, 0.0f);
    detail::writeGuest<f32>(0x1050ebecu, 1.0f);
    detail::writeGuest<f32>(0x1050ebe8u, 0.0f);
    detail::writeGuest<f32>(0x1050ebbcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050ebb0u, 0.5f);
    detail::writeGuest<f32>(0x1050eb84u, 0.0f);
    detail::writeGuest<f32>(0x1050eb88u, 1.0f);
    detail::writeGuest<f32>(0x1050eb8cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050ebccu, 0.0f);
    detail::writeGuest<f32>(0x1050ebc8u, 1.0f);
    detail::writeGuest<f32>(0x1050ebc4u, 1.0f);
    detail::writeGuest<u32>(0x1050eaecu, 0x0u);
    detail::writeGuest<u32>(0x1050eae4u, 0x0u);
    detail::writeGuest<f32>(0x1050ec24u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xffffec24u);
    detail::writeGuest<u32>(0x1050eae8u, 0x0u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1050eae0u, 0x0u);
    detail::writeGuest<f32>(0x1050ec00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050ebd0u, 0.5f);
    detail::writeGuest<f32>(0x1050eba8u, 0.0f);
    detail::writeGuest<f32>(0x1050ebacu, 1.0f);
    detail::writeGuest<f32>(0x1050ec1cu, 0.0f);
    detail::writeGuest<f32>(0x1050ec18u, 0.0f);
    detail::writeGuest<f32>(0x1050ec14u, 0.0f);
    detail::writeGuest<f32>(0x1050ec20u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050eb94u, 0.0f);
    detail::writeGuest<f32>(0x1050eb9cu, 1.0f);
    detail::writeGuest<f32>(0x1050eb98u, 0.0f);
    detail::writeGuest<f32>(0x1050ebb8u, 1.0f);
    detail::writeGuest<f32>(0x1050ebb4u, 1.0f);
    detail::writeGuest<f32>(0x1050eba4u, 0.0f);
    detail::writeGuest<f32>(0x1050ebe4u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1050eba4u);
}
BOTW_EXPORT(0x02bd5098, &action_helper_02bd5098);

ksys::act::ai::ActionBase* action_helper_02bd541c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd541c, &action_helper_02bd541c);

ksys::act::ai::ActionBase* action_helper_02bd5424() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd5424, &action_helper_02bd5424);

ksys::act::ai::ActionBase* action_helper_02bd542c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd542c, &action_helper_02bd542c);

ksys::act::ai::ActionBase* action_helper_02bd59a4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd59a4, &action_helper_02bd59a4);

ksys::act::ai::ActionBase* action_helper_02bd59b4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd59b4, &action_helper_02bd59b4);

ksys::act::ai::ActionBase* action_helper_02bd59bc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd59bc, &action_helper_02bd59bc);

ksys::act::ai::ActionBase* action_helper_02bd5db8() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e55138u);
}
BOTW_EXPORT(0x02bd5db8, &action_helper_02bd5db8);

ksys::act::ai::ActionBase* action_helper_02bd5dbc() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e55144u);
}
BOTW_EXPORT(0x02bd5dbc, &action_helper_02bd5dbc);

ksys::act::ai::ActionBase* action_helper_02bd6060() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd6060, &action_helper_02bd6060);

ksys::act::ai::ActionBase* action_helper_02bd6068() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd6068, &action_helper_02bd6068);

ksys::act::ai::ActionBase* action_helper_02bd6070() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd6070, &action_helper_02bd6070);

ksys::act::ai::ActionBase* action_helper_02bd607c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd607c, &action_helper_02bd607c);

ksys::act::ai::ActionBase* action_helper_02bd6084() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd6084, &action_helper_02bd6084);

ksys::act::ai::ActionBase* action_helper_02bd608c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x02bd608c, &action_helper_02bd608c);

ksys::act::ai::ActionBase* action_helper_02bd6094() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd6094, &action_helper_02bd6094);

ksys::act::ai::ActionBase* action_helper_02bd63f4(void* param_p0) {
    (void)param_p0;
    u32 gval_1 = detail::readGlobal<u32>(0x1046ce48u);
    if (static_cast<s32>(gval_1) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(gval_1);
    }
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x0317251cu, gval_1);
}
BOTW_EXPORT(0x02bd63f4, &action_helper_02bd63f4);

ksys::act::ai::ActionBase* action_helper_02bd7910(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    botw::GuestLocal<detail::LocalStorage<0x90u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10), param_u1,
                                     param_u2, param_u3, param_u4, param_u5, param_p6, param_p7);
    u32 mval_2 = res_1;
    if (!((static_cast<s32>(res_1) == 0))) {
        f32 ps0_3 = detail::readField<f32>(detail::globalPtr(res_1), 0x550);
        f32 ps1_4 = detail::readField<f32>(detail::globalPtr(res_1), 0x554);
        f32 ps0_5 = detail::readField<f32>(detail::globalPtr(res_1), 0x55c);
        f32 ps1_6 = detail::readField<f32>(detail::globalPtr(res_1), 0x560);
        f32 ps0_7 = static_cast<f32>(static_cast<f64>(ps0_3) - static_cast<f64>(ps0_5));
        f32 ps1_8 = static_cast<f32>(static_cast<f64>(ps1_4) - static_cast<f64>(ps1_6));
        detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_7);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_8);
        f32 fval_9 = detail::readField<f32>(detail::globalPtr(res_1), 0x558);
        f32 fval_10 = detail::readField<f32>(detail::globalPtr(res_1), 0x564);
        u32 val_11 = detail::readField<u32>(stack_buf.ptr(), 0x14);
        f32 fval_12 = static_cast<f32>(static_cast<f64>(fval_9) - static_cast<f64>(fval_10));
        u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x18);
        detail::writeField<u32>(stack_buf.ptr(), 0x50, val_11);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_12);
        u32 val_14 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
        u32 val_15 = (res_1 + 0x550u);
        detail::writeField<u32>(stack_buf.ptr(), 0x54, val_13);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_14);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x50));
        f32 fval_17 = detail::readField<f32>(param_p0, 0x160);
        f32 fval_18 = detail::readField<f32>(param_p0, 0x13c);
        f32 fval_19 = static_cast<f32>(static_cast<f64>(fval_18) + static_cast<f64>(fval_17));
        f32 fres_20 = botw::abi::call<f32>(0x02e5527cu, fval_19);
        f32 fval_21 = detail::readField<f32>(param_p0, 0x134);
        f32 fval_22 = detail::readField<f32>(param_p0, 0x138);
        f32 mfv_23 = 0.0f;
        if (!((static_cast<f64>(fres_20) < static_cast<f64>(fval_21)))) {
            f32 fmv_45 = fres_20;
            if (!(!((static_cast<f64>(fres_20) > static_cast<f64>(fval_22))))) {
                fmv_45 = fval_22;
            }
            f32 fres_46 = botw::abi::call<f32>(0x02e5527cu, fmv_45);
            f32 fval_47 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(param_p0, 0x150, fres_46);
            f32 fval_48 = static_cast<f32>(static_cast<f64>(fval_47) - static_cast<f64>(fres_46));
            f32 fres_49 = botw::abi::call<f32>(0x02e5527cu, fval_48);
            f32 fval_50 = detail::readField<f32>(param_p0, 0x164);
            f32 fval_51 = detail::readField<f32>(param_p0, 0x140);
            detail::writeField<f32>(param_p0, 0x158, fres_49);
            f32 fval_52 = static_cast<f32>(static_cast<f64>(fval_51) + static_cast<f64>(fval_50));
            f32 fres_53 = botw::abi::call<f32>(0x02e5527cu, fval_52);
            f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(param_p0, 0x154, fres_53);
            f32 fval_55 = static_cast<f32>(static_cast<f64>(fval_54) - static_cast<f64>(fres_53));
            f32 fres_56 = botw::abi::call<f32>(0x02e5527cu, fval_55);
            f32 fval_57 = detail::readField<f32>(param_p0, 0x14c);
            f32 fval_58 = detail::readField<f32>(param_p0, 0x148);
            detail::writeField<f32>(param_p0, 0x180, fval_57);
            f32 fval_59 = detail::readField<f32>(param_p0, 0x144);
            detail::writeField<f32>(param_p0, 0x17c, fval_58);
            detail::writeField<f32>(param_p0, 0x178, fval_59);
            detail::writeField<f32>(param_p0, 0x15c, fres_56);
            mfv_23 = fval_57;
        } else {
            f32 fres_60 = botw::abi::call<f32>(0x02e5527cu, fval_21);
            f32 fval_61 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(param_p0, 0x150, fres_60);
            f32 fval_62 = static_cast<f32>(static_cast<f64>(fval_61) - static_cast<f64>(fres_60));
            f32 fres_63 = botw::abi::call<f32>(0x02e5527cu, fval_62);
            f32 fval_64 = detail::readField<f32>(param_p0, 0x164);
            f32 fval_65 = detail::readField<f32>(param_p0, 0x140);
            detail::writeField<f32>(param_p0, 0x158, fres_63);
            f32 fval_66 = static_cast<f32>(static_cast<f64>(fval_65) + static_cast<f64>(fval_64));
            f32 fres_67 = botw::abi::call<f32>(0x02e5527cu, fval_66);
            f32 fval_68 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(param_p0, 0x154, fres_67);
            f32 fval_69 = static_cast<f32>(static_cast<f64>(fval_68) - static_cast<f64>(fres_67));
            f32 fres_70 = botw::abi::call<f32>(0x02e5527cu, fval_69);
            f32 fval_71 = detail::readField<f32>(param_p0, 0x14c);
            f32 fval_72 = detail::readField<f32>(param_p0, 0x144);
            detail::writeField<f32>(param_p0, 0x180, fval_71);
            detail::writeField<f32>(param_p0, 0x178, fval_72);
            f32 fval_73 = detail::readField<f32>(param_p0, 0x148);
            detail::writeField<f32>(param_p0, 0x15c, fres_70);
            detail::writeField<f32>(param_p0, 0x17c, fval_73);
            mfv_23 = fval_71;
        }
        f32 ps0_74 = detail::readField<f32>(detail::globalPtr(val_15), 0xc);
        f32 ps1_75 = detail::readField<f32>(detail::globalPtr(val_15), 0x10);
        f32 ps0_76 = detail::readField<f32>(param_p0, 0x178);
        f32 ps1_77 = detail::readField<f32>(param_p0, 0x17c);
        u32 val_78 = detail::readField<u32>(param_p0, 0x1d0);
        f32 ps0_79 = static_cast<f32>(static_cast<f64>(ps0_74) - static_cast<f64>(ps0_76));
        f32 ps1_80 = static_cast<f32>(static_cast<f64>(ps1_75) - static_cast<f64>(ps1_77));
        detail::writeField<f32>(stack_buf.ptr(), 0x20, ps0_79);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, ps1_80);
        f32 fval_81 = detail::readField<f32>(detail::globalPtr(val_15), 0x14);
        u32 val_82 = detail::readField<u32>(stack_buf.ptr(), 0x24);
        u32 val_83 = detail::readField<u32>(stack_buf.ptr(), 0x20);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_82);
        f32 fval_84 = static_cast<f32>(static_cast<f64>(fval_81) - static_cast<f64>(mfv_23));
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_83);
        f32 fval_85 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 fval_86 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_84);
        u32 val_87 = detail::readField<u32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(param_p0, 0x184, fval_85);
        detail::writeField<u32>(stack_buf.ptr(), 0x34, val_87);
        f32 fval_88 = detail::readField<f32>(stack_buf.ptr(), 0x34);
        detail::writeField<f32>(param_p0, 0x188, fval_86);
        detail::writeField<f32>(param_p0, 0x18c, fval_88);
        f32 fval_89 = detail::readField<f32>(detail::globalPtr(val_78), 0x0);
        f32 fres_90 = botw::abi::call<f32>(0x02e58b1cu, fval_89);
        f32 fval_91 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_92 = static_cast<f32>(static_cast<f64>(fval_91) - static_cast<f64>(fres_90));
        u32 val_93 = detail::readField<u32>(param_p0, 0x1dc);
        detail::writeField<f32>(param_p0, 0x190, fval_92);
        f32 fval_94 = detail::readField<f32>(detail::globalPtr(val_93), 0x0);
        f32 fval_95 = detail::readField<f32>(detail::globalPtr(val_15), 0x24);
        f32 fval_96 = static_cast<f32>(static_cast<f64>(fval_95) - static_cast<f64>(fval_94));
        detail::writeField<f32>(param_p0, 0x194, fval_96);
        botw::abi::call<void>(0x02c11354u, detail::addOffset(param_p0, 0x198), 10.0f, 0.0f);
        f32 fval_98 = detail::readField<f32>(stack_buf.ptr(), 0x10);
        f32 fval_99 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x5c), 1.0f, fval_99,
                              fval_98);
        f32 fval_101 = detail::readField<f32>(param_p0, 0x154);
        f32 fval_102 = detail::readField<f32>(param_p0, 0x150);
        botw::abi::call<void>(0x02e555bcu, detail::addOffset(stack_buf.ptr(), 0x68), 1.0f, fval_102,
                              fval_101);
        botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x38),
                              detail::addOffset(stack_buf.ptr(), 0x5c));
        botw::abi::call<void>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x44),
                              detail::addOffset(stack_buf.ptr(), 0x68));
        f32 ps0_106 = detail::readField<f32>(stack_buf.ptr(), 0x44);
        f32 ps1_107 = detail::readField<f32>(stack_buf.ptr(), 0x48);
        f32 ps0_108 = detail::readField<f32>(stack_buf.ptr(), 0x38);
        f32 ps1_109 = detail::readField<f32>(stack_buf.ptr(), 0x3c);
        f32 ps0_110 = static_cast<f32>(static_cast<f64>(ps0_108) * static_cast<f64>(ps0_106));
        f32 ps1_111 = static_cast<f32>(static_cast<f64>(ps1_109) * static_cast<f64>(ps1_107));
        f32 ps0_112 = static_cast<f32>(static_cast<f64>(ps0_110) + static_cast<f64>(ps1_111));
        f32 fval_114 = detail::readField<f32>(stack_buf.ptr(), 0x4c);
        f32 fval_115 = detail::readField<f32>(stack_buf.ptr(), 0x40);
        f32 fval_116 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_115), static_cast<f64>(fval_114), static_cast<f64>(ps0_112)));
        u32 res_117 = botw::abi::call<u32>(0x02b900f4u, param_p0, fval_116);
        mval_2 = res_117;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x02bd7910, &action_helper_02bd7910);

ksys::act::ai::ActionBase* action_helper_02bd821c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050ec64u, 0.0f);
    u32 val_1 = (0x10510000u + 0xffffec64u);
    detail::writeGuest<f32>(0x1050ec58u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1050ec60u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1050ec54u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050ec5cu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050ec84u, 0.5f);
    u32 val_2 = (0x10510000u + 0xffffec84u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1050ec61u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1050ec74u, 0.0f);
    u32 val_3 = (0x10510000u + 0xffffec74u);
    detail::writeGuest<f32>(0x1050eca0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050ecb0u, 1.0f);
    detail::writeGuest<f32>(0x1050ecd8u, 0.0f);
    detail::writeGuest<f32>(0x1050ecd4u, 1.0f);
    detail::writeGuest<f32>(0x1050ecc0u, 0.5f);
    detail::writeGuest<u32>(0x1050ec50u, 0x0u);
    detail::writeGuest<f32>(0x1050ecdcu, 0.0f);
    detail::writeGuest<f32>(0x1050ece0u, 0.5f);
    detail::writeGuest<f32>(0x1050ed04u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffed04u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050ecb4u, 1.0f);
    detail::writeGuest<f32>(0x1050ecacu, 1.0f);
    detail::writeGuest<f32>(0x1050ed14u, 0.0f);
    u32 val_5 = (0x10510000u + 0xffffed14u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050ece8u, 1.0f);
    detail::writeGuest<f32>(0x1050ececu, 0.0f);
    detail::writeGuest<f32>(0x1050ecb8u, 1.0f);
    detail::writeGuest<f32>(0x1050ecbcu, 1.0f);
    detail::writeGuest<f32>(0x1050eca4u, 1.0f);
    detail::writeGuest<f32>(0x1050eca8u, 1.0f);
    detail::writeGuest<f32>(0x1050ec9cu, 0.5f);
    detail::writeGuest<f32>(0x1050ecf0u, 1.0f);
    detail::writeGuest<f32>(0x1050ec98u, 0.5f);
    detail::writeGuest<f32>(0x1050ecd0u, 1.0f);
    detail::writeGuest<f32>(0x1050ecc4u, 1.0f);
    detail::writeGuest<f32>(0x1050ecccu, 0.0f);
    detail::writeGuest<f32>(0x1050ece4u, 0.0f);
    detail::writeGuest<f32>(0x1050ecc8u, 0.0f);
    detail::writeGuest<f32>(0x1050ecf4u, 0.0f);
    u32 val_6 = (0x10510000u + 0xffffecf4u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050ed24u, 1.0f);
    u32 val_7 = (0x10510000u + 0xffffed24u);
    detail::writeGuest<f32>(0x1050ec94u, 0.5f);
    detail::writeGuest<f32>(0x1050ed70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050ed7cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050ed84u, 0.0f);
    u32 val_8 = (0x10510000u + 0xffffed84u);
    detail::writeGuest<f32>(0x1050ed60u, 0.5f);
    detail::writeGuest<f32>(0x1050ed9cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050ed54u, 1.0f);
    detail::writeGuest<f32>(0x1050ed58u, 0.0f);
    detail::writeGuest<f32>(0x1050ed5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050ed98u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050ed94u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1050ed78u, 1.0f);
    detail::writeGuest<f32>(0x1050ed74u, 0.0f);
    detail::writeGuest<f32>(0x1050ed80u, 0.5f);
    detail::writeGuest<f32>(0x1050ed40u, 0.5f);
    detail::writeGuest<f32>(0x1050ed34u, 1.0f);
    detail::writeGuest<f32>(0x1050ed38u, 1.0f);
    detail::writeGuest<f32>(0x1050ed3cu, 0.0f);
    detail::writeGuest<f32>(0x1050ed6cu, 1.0f);
    detail::writeGuest<f32>(0x1050ed68u, 1.0f);
    detail::writeGuest<f32>(0x1050ed64u, 0.0f);
    detail::writeGuest<f32>(0x1050ed50u, 1.0f);
    detail::writeGuest<f32>(0x1050ed44u, 1.0f);
    detail::writeGuest<f32>(0x1050ed4cu, 1.0f);
    detail::writeGuest<f32>(0x1050ed48u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02bd821c, &action_helper_02bd821c);

ksys::act::ai::ActionBase* action_helper_02bd8560() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd8560, &action_helper_02bd8560);

ksys::act::ai::ActionBase* action_helper_02bd856c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd856c, &action_helper_02bd856c);

ksys::act::ai::ActionBase* action_helper_02bd8574() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd8574, &action_helper_02bd8574);

ksys::act::ai::ActionBase* action_helper_02bd8acc(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  u32 param_u6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_u6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 fres_1 = botw::abi::call<f32>(0x02c037e4u, 0.15f);
    f32 fval_2 = detail::readField<f32>(param_p0, 0x8c);
    f32 fval_3 = detail::readField<f32>(param_p0, 0x74);
    f32 fval_4 = static_cast<f32>(static_cast<f64>(fval_3) - static_cast<f64>(fval_2));
    f32 fres_5 = botw::abi::call<f32>(0x02e5527cu, fval_4);
    f32 fval_6 = static_cast<f32>(static_cast<f64>(fres_5) * static_cast<f64>(fres_1));
    f32 fres_7 = botw::abi::call<f32>(0x02e5527cu, fval_6);
    f32 fval_8 = detail::readField<f32>(param_p0, 0x8c);
    f32 fval_9 = static_cast<f32>(static_cast<f64>(fval_8) + static_cast<f64>(fres_7));
    f32 fres_10 = botw::abi::call<f32>(0x02e5527cu, fval_9);
    f32 fval_11 = detail::readField<f32>(param_p0, 0x88);
    f32 fval_12 = detail::readField<f32>(param_p0, 0x70);
    f32 fval_13 = detail::readField<f32>(param_p0, 0x90);
    f32 fval_14 = static_cast<f32>(static_cast<f64>(fval_12) - static_cast<f64>(fval_11));
    f32 fval_15 = detail::readField<f32>(param_p0, 0x78);
    f32 fval_16 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_14), static_cast<f64>(fres_1), static_cast<f64>(fval_11)));
    detail::writeField<f32>(param_p0, 0x8c, fres_10);
    f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_15) - static_cast<f64>(fval_13));
    detail::writeField<f32>(param_p0, 0x88, fval_16);
    f32 fres_18 = botw::abi::call<f32>(0x02e5527cu, fval_17);
    botw::abi::call<void>(0x02e55174u, fres_18);
    f32 fres_20 = botw::abi::call<f32>(0x02c037e4u);
    f32 fval_21 = static_cast<f32>(static_cast<f64>(fres_18) * static_cast<f64>(fres_20));
    f32 fres_22 = botw::abi::call<f32>(0x02e5527cu, fval_21);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, fres_22);
    f32 fres_23 = botw::abi::call<f32>(0x02e5527cu, 0.0f);
    f32 fval_24 = static_cast<f32>(std::fabs(static_cast<f64>(fres_18)));
    u32 mval_40 = 0u;
    if (static_cast<f64>(5.0f) < static_cast<f64>(fval_24)) {
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_18);
        botw::abi::call<void>(0x02034490u, detail::addOffset(stack_buf.ptr(), 0x8), 0.0f);
        f32 fval_49 = detail::readField<f32>(stack_buf.ptr(), 0x8);
        f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_51 = static_cast<f32>(std::fabs(static_cast<f64>(fval_49)));
        f32 fval_52 = static_cast<f32>(std::fabs(static_cast<f64>(fval_50)));
        u32 mval_53 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xc));
        if (!(!((static_cast<f64>(fval_52) < static_cast<f64>(fval_51))))) {
            mval_53 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x8));
        }
        mval_40 = mval_53;
    } else {
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fres_23);
        f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_55 = static_cast<f32>(std::fabs(static_cast<f64>(fres_23)));
        f32 fval_56 = static_cast<f32>(std::fabs(static_cast<f64>(fval_54)));
        u32 mval_57 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0xc));
        if (!(!((static_cast<f64>(fval_56) < static_cast<f64>(fval_55))))) {
            mval_57 = detail::guestAddrOf(detail::addOffset(stack_buf.ptr(), 0x8));
        }
        mval_40 = mval_57;
    }
    f32 fval_58 = detail::readField<f32>(param_p0, 0x90);
    f32 fval_59 = detail::readField<f32>(detail::globalPtr(mval_40), 0x0);
    f32 fval_60 = static_cast<f32>(static_cast<f64>(fval_58) + static_cast<f64>(fval_59));
    f32 fres_61 = botw::abi::call<f32>(0x02e5527cu, fval_60);
    detail::writeField<f32>(param_p0, 0x90, fres_61);
    u32 res_62 = botw::abi::call<u32>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x10),
                                      detail::addOffset(param_p0, 0x88));
    f32 fval_63 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_64 = detail::readField<f32>(stack_buf.ptr(), 0x18);
    f32 fval_65 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(param_p0, 0x84, fval_64);
    detail::writeField<f32>(param_p0, 0x7c, fval_65);
    detail::writeField<f32>(param_p0, 0x80, fval_63);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_62);
}
BOTW_EXPORT(0x02bd8acc, &action_helper_02bd8acc);

ksys::act::ai::ActionBase* action_helper_02bd8c4c() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e5515cu);
}
BOTW_EXPORT(0x02bd8c4c, &action_helper_02bd8c4c);

ksys::act::ai::ActionBase* action_helper_02bd8c50() {
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e55168u);
}
BOTW_EXPORT(0x02bd8c50, &action_helper_02bd8c50);

ksys::act::ai::ActionBase* action_helper_02bd96dc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd96dc, &action_helper_02bd96dc);

ksys::act::ai::ActionBase* action_helper_02bd96e4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bd96e4, &action_helper_02bd96e4);

ksys::act::ai::ActionBase* action_helper_02bd96f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bd96f4, &action_helper_02bd96f4);

ksys::act::ai::ActionBase* action_helper_02bd96fc(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_p4;
    (void)param_u5;
    (void)param_p6;
    u32 gval_1 = detail::readGlobal<u32>(0x1048fca0u);
    u32 val_2 = (0x10490000u + 0xfffffca0u);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeField<u32>(detail::globalPtr(val_2), 0x0, 0x1u);
        detail::writeGuest<u32>(0x10490608u, 0x101baad4u);
    }
    if (!((param_u1 == 0x10490608u))) {
        u32 gval_3 = detail::readGlobal<u32>(0x1048fc98u);
        u32 val_4 = (0x10490000u + 0xfffffc98u);
        if (!(!((static_cast<s32>(gval_3) == 0)))) {
            u32 val_5 = (0x101c0000u + 0xffffaa7cu);
            detail::writeField<u32>(detail::globalPtr(val_4), 0x0, 0x1u);
            detail::writeGuest<u32>(0x10490604u, val_5);
        }
        u32 val_6 = (param_u1 ^ 0x10490604u);
        u32 val_7 = detail::countLeadingZeros(val_6);
        u32 val_8 = ((val_7 >> 5u) & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_8);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02bd96fc, &action_helper_02bd96fc);

ksys::act::ai::ActionBase* action_helper_02bd9938(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x23cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02bd9938, &action_helper_02bd9938);

ksys::act::ai::ActionBase* action_helper_02bd9940(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x23cu);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02bd9940, &action_helper_02bd9940);

ksys::act::ai::ActionBase* action_helper_02bd9948(u32 param_u0) {
    u32 val_1 = (param_u0 + 0x320u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02bd9948, &action_helper_02bd9948);

ksys::act::ai::ActionBase* action_helper_02bdd884(void* param_p0, u32 param_u1, u32 param_u2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u1;
    (void)param_u2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    botw::GuestLocal<detail::LocalStorage<0x140u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(param_p0, 0x194);
    u32 val_2 = detail::readField<u32>(param_p0, 0x288);
    u32 val_3 = (val_2 - 0x34u);
    f32 fval_4 = detail::readField<f32>(param_p0, 0x1a4);
    f32 fval_5 = detail::readField<f32>(param_p0, 0x184);
    detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_4);
    detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_1);
    detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_5);
    if (!((val_3 == detail::guestAddrOf(detail::addOffset(param_p0, 0x250))))) {
        f32 fval_7 = detail::readField<f32>(detail::globalPtr(val_3), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x2c, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::globalPtr(val_3), 0x1c);
        f32 fval_9 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<f32>(stack_buf.ptr(), 0x30, fval_8);
        f32 ps0_10 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 ps1_11 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_3), 0x2c);
        f32 ps0_13 = detail::readField<f32>(stack_buf.ptr(), 0x20);
        f32 ps1_14 = detail::readField<f32>(stack_buf.ptr(), 0x24);
        f32 fval_15 = static_cast<f32>(static_cast<f64>(fval_9) - static_cast<f64>(fval_12));
        detail::writeField<f32>(stack_buf.ptr(), 0x34, fval_12);
        f32 ps0_16 = static_cast<f32>(static_cast<f64>(ps0_13) - static_cast<f64>(ps0_10));
        f32 ps1_17 = static_cast<f32>(static_cast<f64>(ps1_14) - static_cast<f64>(ps1_11));
        detail::writeField<f32>(stack_buf.ptr(), 0x50, ps0_16);
        detail::writeField<f32>(stack_buf.ptr(), 0x54, ps1_17);
        u32 val_18 = detail::readField<u32>(stack_buf.ptr(), 0x54);
        detail::writeField<f32>(stack_buf.ptr(), 0x58, fval_15);
        u32 val_19 = detail::readField<u32>(stack_buf.ptr(), 0x58);
        u32 val_20 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        detail::writeField<u32>(stack_buf.ptr(), 0x70, val_19);
        detail::writeField<u32>(stack_buf.ptr(), 0x68, val_20);
        detail::writeField<u32>(stack_buf.ptr(), 0x6c, val_18);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(val_3), 0x30);
        f32 fval_22 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        f32 fval_23 = static_cast<f32>(static_cast<f64>(1.0f) / static_cast<f64>(fval_21));
        f32 fval_24 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        f32 fval_25 = static_cast<f32>(static_cast<f64>(fval_24) * static_cast<f64>(fval_23));
        f32 fval_26 = detail::readField<f32>(stack_buf.ptr(), 0x70);
        f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_22) * static_cast<f64>(fval_23));
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_25);
        u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, fval_27);
        u32 val_29 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        f32 fval_30 = static_cast<f32>(static_cast<f64>(fval_26) * static_cast<f64>(fval_23));
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_28);
        f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_29);
        f32 fval_32 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        detail::writeField<f32>(stack_buf.ptr(), 0x40, fval_30);
        u32 val_33 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        detail::writeField<f32>(param_p0, 0x208, fval_32);
        detail::writeField<u32>(stack_buf.ptr(), 0x64, val_33);
        f32 fval_34 = detail::readField<f32>(stack_buf.ptr(), 0x64);
        detail::writeField<f32>(param_p0, 0x20c, fval_31);
        detail::writeField<f32>(param_p0, 0x210, fval_34);
    }
    u32 val_35 = detail::readField<u32>(param_p0, 0x210);
    u32 val_36 = detail::readField<u32>(param_p0, 0x208);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_35);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x10);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
    f32 fval_38 = detail::readField<f32>(param_p0, 0x1a0);
    detail::writeField<u32>(stack_buf.ptr(), 0x8, val_36);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x8);
    (void)detail::readField<f32>(stack_buf.ptr(), 0xc);
    detail::writeField<f32>(stack_buf.ptr(), 0x4c, fval_38);
    u32 val_41 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
    f32 fval_42 = detail::readField<f32>(param_p0, 0x180);
    f32 fval_43 = detail::readField<f32>(param_p0, 0x190);
    detail::writeField<f32>(stack_buf.ptr(), 0x44, fval_42);
    u32 val_44 = detail::readField<u32>(stack_buf.ptr(), 0x44);
    detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_43);
    u32 val_45 = detail::readField<u32>(stack_buf.ptr(), 0x48);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_44);
    detail::writeField<u32>(stack_buf.ptr(), 0x18, val_45);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x14);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x18);
    detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_41);
    (void)detail::readField<f32>(stack_buf.ptr(), 0x1c);
    botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8),
                          detail::addOffset(stack_buf.ptr(), 0x14),
                          detail::addOffset(stack_buf.ptr(), 0x98));
    u32 res_55 = botw::abi::call<u32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0x98));
    f32 fres_56 = botw::abi::call<f32>(0x04210e90u, res_55);
    u32 res_57 = botw::abi::call<u32>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8),
                                      detail::addOffset(stack_buf.ptr(), 0x14),
                                      detail::addOffset(stack_buf.ptr(), 0xa4));
    u32 val_58 = detail::readField<u32>(param_p0, 0xf4);
    f32 fval_59 = detail::readField<f32>(detail::globalPtr(val_58), 0x0);
    f32 fval_60 = detail::readField<f32>(stack_buf.ptr(), 0xa8);
    f32 fval_61 = static_cast<f32>(static_cast<f64>(3.1415927f) * static_cast<f64>(fval_59));
    f64 dval_62 =
        (static_cast<f64>(fval_60) >= 0.0 ? static_cast<f64>(1.0f) : static_cast<f64>(-1.0f));
    f32 fval_63 = static_cast<f32>(static_cast<f64>(fres_56) * dval_62);
    f32 fval_64 = static_cast<f32>(std::fabs(static_cast<f64>(fval_63)));
    f64 dval_65 =
        (static_cast<f64>(fval_63) >= 0.0 ? static_cast<f64>(1.0f) : static_cast<f64>(-1.0f));
    if (!((static_cast<f64>(fval_64) < static_cast<f64>(1.5707964f)))) {
        f32 fval_88 = static_cast<f32>(
            std::fma(dval_65, static_cast<f64>(3.1415927f), -(static_cast<f64>(fval_63))));
        f32 fval_89 = static_cast<f32>(static_cast<f64>(fval_88) / static_cast<f64>(1.5707964f));
        f32 fval_90 = static_cast<f32>(std::fabs(static_cast<f64>(fval_89)));
        if (!((static_cast<f64>(fval_61) == static_cast<f64>(0.0f)))) {
            f32 fval_113 =
                static_cast<f32>(static_cast<f64>(1.5707964f) / static_cast<f64>(fval_61));
            f32 fval_114 = static_cast<f32>(static_cast<f64>(fval_113) * static_cast<f64>(fval_90));
            f32 fval_115 = (-(fval_114));
            botw::abi::call<void>(0x04210b8cu, res_57, fval_115);
            f32 fres_120 = botw::abi::call<f32>(0x04210514u, fval_64);
            if (!((static_cast<f64>(fres_120) < static_cast<f64>(0.0f)))) {
                f32 fmv_143 = fres_120;
                if (!(!((static_cast<f64>(fres_120) > static_cast<f64>(1.0f))))) {
                    fmv_143 = 1.0f;
                }
                if (!((static_cast<f64>(fmv_143) == static_cast<f64>(0.0f)))) {
                    f32 fres_166 = botw::abi::call<f32>(0x030ab8e0u, fmv_143);
                    f32 fval_167 =
                        static_cast<f32>(static_cast<f64>(fres_166) * static_cast<f64>(5.0f));
                    botw::abi::call<void>(0x030ab814u, fval_167);
                } else {
                }
            } else {
                if (static_cast<f64>(0.0f) == static_cast<f64>(0.0f)) {
                } else {
                    f32 fres_194 = botw::abi::call<f32>(0x030ab8e0u, 0.0f);
                    f32 fval_195 =
                        static_cast<f32>(static_cast<f64>(fres_194) * static_cast<f64>(5.0f));
                    botw::abi::call<void>(0x030ab814u, fval_195);
                }
            }
        } else {
            f32 fres_198 = botw::abi::call<f32>(0x04210514u, fval_64);
            if (static_cast<f64>(fres_198) < static_cast<f64>(0.0f)) {
                if (static_cast<f64>(0.0f) == static_cast<f64>(0.0f)) {
                } else {
                    f32 fres_244 = botw::abi::call<f32>(0x030ab8e0u, 0.0f);
                    f32 fval_245 =
                        static_cast<f32>(static_cast<f64>(fres_244) * static_cast<f64>(5.0f));
                    botw::abi::call<void>(0x030ab814u, fval_245);
                }
            } else {
                f32 fmv_248 = fres_198;
                if (!(!((static_cast<f64>(fres_198) > static_cast<f64>(1.0f))))) {
                    fmv_248 = 1.0f;
                }
                if (!((static_cast<f64>(fmv_248) == static_cast<f64>(0.0f)))) {
                    f32 fres_271 = botw::abi::call<f32>(0x030ab8e0u, fmv_248);
                    f32 fval_272 =
                        static_cast<f32>(static_cast<f64>(fres_271) * static_cast<f64>(5.0f));
                    botw::abi::call<void>(0x030ab814u, fval_272);
                } else {
                }
            }
        }
    } else {
        f32 fval_277 = static_cast<f32>(static_cast<f64>(fval_63) / static_cast<f64>(1.5707964f));
        f32 fval_278 = static_cast<f32>(std::fabs(static_cast<f64>(fval_277)));
        if (!((static_cast<f64>(fval_61) == static_cast<f64>(0.0f)))) {
            f32 fval_301 =
                static_cast<f32>(static_cast<f64>(1.5707964f) / static_cast<f64>(fval_61));
            f32 fval_302 =
                static_cast<f32>(static_cast<f64>(fval_301) * static_cast<f64>(fval_278));
            f32 fval_303 = (-(fval_302));
            botw::abi::call<void>(0x04210b8cu, res_57, fval_303);
        } else {
        }
    }
    u32 res_310 = botw::abi::call<u32>(0x0203d528u, detail::addOffset(stack_buf.ptr(), 0x74));
    if (!(!((static_cast<f64>(fval_59) < static_cast<f64>(1.0f))))) {
        f32 fval_311 = detail::readField<f32>(param_p0, 0x20c);
        f32 fval_312 = detail::readField<f32>(stack_buf.ptr(), 0x78);
        f32 fval_313 = detail::readField<f32>(stack_buf.ptr(), 0x84);
        f32 fval_314 = static_cast<f32>(static_cast<f64>(fval_312) * static_cast<f64>(fval_311));
        f32 fval_315 = detail::readField<f32>(param_p0, 0x208);
        f32 fval_316 = detail::readField<f32>(stack_buf.ptr(), 0x74);
        f32 fval_317 = static_cast<f32>(static_cast<f64>(fval_313) * static_cast<f64>(fval_311));
        f32 fval_318 = detail::readField<f32>(stack_buf.ptr(), 0x90);
        f32 fval_319 = detail::readField<f32>(stack_buf.ptr(), 0x80);
        f32 fval_320 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_316), static_cast<f64>(fval_315), static_cast<f64>(fval_314)));
        f32 fval_321 = detail::readField<f32>(param_p0, 0x210);
        f32 fval_322 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_319), static_cast<f64>(fval_315), static_cast<f64>(fval_317)));
        f32 fval_323 = detail::readField<f32>(stack_buf.ptr(), 0x7c);
        f32 fval_324 = static_cast<f32>(static_cast<f64>(fval_318) * static_cast<f64>(fval_311));
        f32 fval_325 = detail::readField<f32>(stack_buf.ptr(), 0x8c);
        f32 fval_326 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_323), static_cast<f64>(fval_321), static_cast<f64>(fval_320)));
        f32 fval_327 = detail::readField<f32>(stack_buf.ptr(), 0x88);
        f32 fval_328 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_325), static_cast<f64>(fval_315), static_cast<f64>(fval_324)));
        f32 fval_329 = detail::readField<f32>(stack_buf.ptr(), 0x94);
        f32 fval_330 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_327), static_cast<f64>(fval_321), static_cast<f64>(fval_322)));
        detail::writeField<f32>(param_p0, 0x208, fval_326);
        f32 fval_331 = static_cast<f32>(std::fma(
            static_cast<f64>(fval_329), static_cast<f64>(fval_321), static_cast<f64>(fval_328)));
        detail::writeField<f32>(param_p0, 0x20c, fval_330);
        detail::writeField<f32>(param_p0, 0x210, fval_331);
    }
    u32 res_332 = botw::abi::call<u32>(0x02e55214u, res_310);
    u32 mval_333 = res_332;
    if (!((static_cast<s32>(res_332) == 0))) {
        f32 fval_334 = detail::readField<f32>(param_p0, 0x208);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x14);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x18);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, fval_334);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, 0.0f);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x8);
        (void)detail::readField<f32>(stack_buf.ptr(), 0xc);
        f32 fval_339 = detail::readField<f32>(param_p0, 0x210);
        (void)detail::readField<f32>(stack_buf.ptr(), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_339);
        botw::abi::call<void>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8),
                              detail::addOffset(stack_buf.ptr(), 0x14),
                              detail::addOffset(stack_buf.ptr(), 0xb0));
        u32 res_347 = botw::abi::call<u32>(0x03c6fcf0u, detail::addOffset(stack_buf.ptr(), 0xb0));
        botw::abi::call<void>(0x04210e90u, res_347);
        u32 res_349 = botw::abi::call<u32>(0x03c6fc8cu, detail::addOffset(stack_buf.ptr(), 0x8),
                                           detail::addOffset(stack_buf.ptr(), 0x14),
                                           detail::addOffset(stack_buf.ptr(), 0xbc));
        mval_333 = res_349;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_333);
}
BOTW_EXPORT(0x02bdd884, &action_helper_02bdd884);

ksys::act::ai::ActionBase* action_helper_02be098c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050edb4u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050edb0u, 0x0u);
    detail::writeGuest<f32>(0x1050edf4u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffedf4u);
    detail::writeGuest<u32>(0x1050edbcu, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050edc4u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffedc4u);
    detail::writeGuest<f32>(0x1050edb8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050ee10u, 1.0f);
    detail::writeGuest<f32>(0x1050ee04u, 1.0f);
    detail::writeGuest<f32>(0x1050ee2cu, 0.0f);
    detail::writeGuest<f32>(0x1050ee28u, 0.0f);
    detail::writeGuest<f32>(0x1050eddcu, 0.0f);
    detail::writeGuest<f32>(0x1050ee1cu, 1.0f);
    detail::writeGuest<f32>(0x1050ee24u, 1.0f);
    detail::writeGuest<f32>(0x1050ee18u, 1.0f);
    detail::writeGuest<f32>(0x1050edd8u, 0.0f);
    detail::writeGuest<f32>(0x1050ee14u, 1.0f);
    detail::writeGuest<u8>(0x1050edc1u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050ee0cu, 1.0f);
    detail::writeGuest<f32>(0x1050ee08u, 1.0f);
    detail::writeGuest<f32>(0x1050edd4u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050edc0u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050edf0u, 1.0f);
    detail::writeGuest<f32>(0x1050edecu, 0.5f);
    detail::writeGuest<f32>(0x1050ede8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050ee34u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffee34u);
    detail::writeGuest<f32>(0x1050ede4u, 0.5f);
    detail::writeGuest<f32>(0x1050ee20u, 0.5f);
    detail::writeGuest<f32>(0x1050ede0u, 0.5f);
    detail::writeGuest<f32>(0x1050ee70u, 1.0f);
    detail::writeGuest<f32>(0x1050ee44u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffee44u);
    detail::writeGuest<f32>(0x1050ee90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050eea4u, 1.0f);
    u32 val_5 = (0x10510000u + 0xffffeea4u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050ee30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050ee60u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050ee54u, 0.0f);
    detail::writeGuest<f32>(0x1050eeccu, 1.0f);
    detail::writeGuest<f32>(0x1050eec8u, 1.0f);
    detail::writeGuest<f32>(0x1050eec4u, 0.0f);
    detail::writeGuest<f32>(0x1050eed4u, 0.0f);
    u32 val_6 = (0x10510000u + 0xffffeed4u);
    detail::writeGuest<f32>(0x1050ee8cu, 0.0f);
    detail::writeGuest<f32>(0x1050ee58u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050ee5cu, 0.0f);
    detail::writeGuest<f32>(0x1050ee80u, 0.5f);
    detail::writeGuest<f32>(0x1050ee88u, 1.0f);
    detail::writeGuest<f32>(0x1050eeecu, 0.0f);
    detail::writeGuest<f32>(0x1050ee84u, 1.0f);
    detail::writeGuest<f32>(0x1050ee64u, 0.0f);
    detail::writeGuest<f32>(0x1050ee68u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050ee9cu, 0.0f);
    detail::writeGuest<f32>(0x1050ee98u, 1.0f);
    detail::writeGuest<f32>(0x1050ee94u, 1.0f);
    detail::writeGuest<f32>(0x1050eea0u, 0.5f);
    detail::writeGuest<f32>(0x1050ee6cu, 1.0f);
    detail::writeGuest<f32>(0x1050eee8u, 0.0f);
    detail::writeGuest<f32>(0x1050eee4u, 0.0f);
    detail::writeGuest<f32>(0x1050ee74u, 0.0f);
    detail::writeGuest<f32>(0x1050ee7cu, 1.0f);
    detail::writeGuest<f32>(0x1050eef0u, 0.0f);
    detail::writeGuest<f32>(0x1050eec0u, 0.5f);
    detail::writeGuest<f32>(0x1050eef4u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xffffeef4u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050ee78u, 0.0f);
    detail::writeGuest<f32>(0x1050eebcu, 1.0f);
    detail::writeGuest<f32>(0x1050eeb8u, 0.0f);
    detail::writeGuest<f32>(0x1050eeb4u, 1.0f);
    detail::writeGuest<f32>(0x1050eed0u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02be098c, &action_helper_02be098c);

ksys::act::ai::ActionBase* action_helper_02be0ebc(void* param_p0, void* param_p1, f32 param_f0) {
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    f32 ps0_1 = detail::readField<f32>(param_p1, 0x0);
    f32 ps1_2 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_3 = detail::readField<f32>(param_p1, 0x8);
    f32 ps0_4 = static_cast<f32>(static_cast<f64>(ps0_1) * static_cast<f64>(param_f0));
    f32 ps1_5 = static_cast<f32>(static_cast<f64>(ps1_2) * static_cast<f64>(param_f0));
    detail::writeField<f32>(stack_buf.ptr(), 0x8, ps0_4);
    detail::writeField<f32>(stack_buf.ptr(), 0xc, ps1_5);
    u32 val_6 = detail::readField<u32>(stack_buf.ptr(), 0x8);
    f32 fval_7 = static_cast<f32>(static_cast<f64>(fval_3) * static_cast<f64>(param_f0));
    u32 val_8 = detail::readField<u32>(stack_buf.ptr(), 0xc);
    detail::writeField<u32>(param_p0, 0x0, val_6);
    detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_7);
    u32 val_9 = detail::readField<u32>(stack_buf.ptr(), 0x10);
    detail::writeField<u32>(param_p0, 0x4, val_8);
    detail::writeField<u32>(param_p0, 0x8, val_9);
    return static_cast<ksys::act::ai::ActionBase*>(param_p0);
}
BOTW_EXPORT(0x02be0ebc, &action_helper_02be0ebc);

ksys::act::ai::ActionBase* action_helper_02be105c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02be105c, &action_helper_02be105c);

ksys::act::ai::ActionBase* action_helper_02be1068() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02be1068, &action_helper_02be1068);

ksys::act::ai::ActionBase* action_helper_02be1070() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02be1070, &action_helper_02be1070);

ksys::act::ai::ActionBase* action_helper_02be2ce0(u32 param_u0) {
    u32 val_1 = (param_u0 + 0xe4u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_1);
}
BOTW_EXPORT(0x02be2ce0, &action_helper_02be2ce0);

ksys::act::ai::ActionBase* action_helper_02be3f10(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050ef08u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050ef04u, 0x0u);
    detail::writeGuest<f32>(0x1050ef48u, 0.5f);
    u32 val_1 = (0x10510000u + 0xffffef48u);
    detail::writeGuest<u32>(0x1050ef10u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050ef18u, 0.0f);
    u32 val_2 = (0x10510000u + 0xffffef18u);
    detail::writeGuest<f32>(0x1050ef0cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050ef64u, 1.0f);
    detail::writeGuest<f32>(0x1050ef58u, 1.0f);
    detail::writeGuest<f32>(0x1050ef80u, 0.0f);
    detail::writeGuest<f32>(0x1050ef7cu, 0.0f);
    detail::writeGuest<f32>(0x1050ef30u, 0.0f);
    detail::writeGuest<f32>(0x1050ef70u, 1.0f);
    detail::writeGuest<f32>(0x1050ef78u, 1.0f);
    detail::writeGuest<f32>(0x1050ef6cu, 1.0f);
    detail::writeGuest<f32>(0x1050ef2cu, 0.0f);
    detail::writeGuest<f32>(0x1050ef68u, 1.0f);
    detail::writeGuest<u8>(0x1050ef15u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050ef60u, 1.0f);
    detail::writeGuest<f32>(0x1050ef5cu, 1.0f);
    detail::writeGuest<f32>(0x1050ef28u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050ef14u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050ef44u, 1.0f);
    detail::writeGuest<f32>(0x1050ef40u, 0.5f);
    detail::writeGuest<f32>(0x1050ef3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050ef88u, 1.0f);
    u32 val_3 = (0x10510000u + 0xffffef88u);
    detail::writeGuest<f32>(0x1050ef38u, 0.5f);
    detail::writeGuest<f32>(0x1050ef74u, 0.5f);
    detail::writeGuest<f32>(0x1050ef34u, 0.5f);
    detail::writeGuest<f32>(0x1050efc4u, 1.0f);
    detail::writeGuest<f32>(0x1050ef98u, 0.0f);
    u32 val_4 = (0x10510000u + 0xffffef98u);
    detail::writeGuest<f32>(0x1050efe4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050eff8u, 1.0f);
    u32 val_5 = (0x10510000u + 0xffffeff8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050ef84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050efb4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050efa8u, 0.0f);
    detail::writeGuest<f32>(0x1050f020u, 1.0f);
    detail::writeGuest<f32>(0x1050f01cu, 1.0f);
    detail::writeGuest<f32>(0x1050f018u, 0.0f);
    detail::writeGuest<f32>(0x1050f028u, 0.0f);
    u32 val_6 = (0x10510000u + 0xfffff028u);
    detail::writeGuest<f32>(0x1050efe0u, 0.0f);
    detail::writeGuest<f32>(0x1050efacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050efb0u, 0.0f);
    detail::writeGuest<f32>(0x1050efd4u, 0.5f);
    detail::writeGuest<f32>(0x1050efdcu, 1.0f);
    detail::writeGuest<f32>(0x1050f040u, 0.0f);
    detail::writeGuest<f32>(0x1050efd8u, 1.0f);
    detail::writeGuest<f32>(0x1050efb8u, 0.0f);
    detail::writeGuest<f32>(0x1050efbcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050eff0u, 0.0f);
    detail::writeGuest<f32>(0x1050efecu, 1.0f);
    detail::writeGuest<f32>(0x1050efe8u, 1.0f);
    detail::writeGuest<f32>(0x1050eff4u, 0.5f);
    detail::writeGuest<f32>(0x1050efc0u, 1.0f);
    detail::writeGuest<f32>(0x1050f03cu, 0.0f);
    detail::writeGuest<f32>(0x1050f038u, 0.0f);
    detail::writeGuest<f32>(0x1050efc8u, 0.0f);
    detail::writeGuest<f32>(0x1050efd0u, 1.0f);
    detail::writeGuest<f32>(0x1050f044u, 0.0f);
    detail::writeGuest<f32>(0x1050f014u, 0.5f);
    detail::writeGuest<f32>(0x1050f048u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xfffff048u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050efccu, 0.0f);
    detail::writeGuest<f32>(0x1050f010u, 1.0f);
    detail::writeGuest<f32>(0x1050f00cu, 0.0f);
    detail::writeGuest<f32>(0x1050f008u, 1.0f);
    detail::writeGuest<f32>(0x1050f024u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02be3f10, &action_helper_02be3f10);

ksys::act::ai::ActionBase* action_helper_02be425c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02be425c, &action_helper_02be425c);

ksys::act::ai::ActionBase* action_helper_02be4264() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02be4264, &action_helper_02be4264);

ksys::act::ai::ActionBase* action_helper_02be426c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02be426c, &action_helper_02be426c);

ksys::act::ai::ActionBase* action_helper_02be56e4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050f058u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050f054u, 0x0u);
    detail::writeGuest<f32>(0x1050f098u, 0.5f);
    u32 val_1 = (0x10510000u + 0xfffff098u);
    detail::writeGuest<u32>(0x1050f060u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f068u, 0.0f);
    u32 val_2 = (0x10510000u + 0xfffff068u);
    detail::writeGuest<f32>(0x1050f05cu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050f0b4u, 1.0f);
    detail::writeGuest<f32>(0x1050f0a8u, 1.0f);
    detail::writeGuest<f32>(0x1050f0d0u, 0.0f);
    detail::writeGuest<f32>(0x1050f0ccu, 0.0f);
    detail::writeGuest<f32>(0x1050f080u, 0.0f);
    detail::writeGuest<f32>(0x1050f0c0u, 1.0f);
    detail::writeGuest<f32>(0x1050f0c8u, 1.0f);
    detail::writeGuest<f32>(0x1050f0bcu, 1.0f);
    detail::writeGuest<f32>(0x1050f07cu, 0.0f);
    detail::writeGuest<f32>(0x1050f0b8u, 1.0f);
    detail::writeGuest<u8>(0x1050f065u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050f0b0u, 1.0f);
    detail::writeGuest<f32>(0x1050f0acu, 1.0f);
    detail::writeGuest<f32>(0x1050f078u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050f064u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050f094u, 1.0f);
    detail::writeGuest<f32>(0x1050f090u, 0.5f);
    detail::writeGuest<f32>(0x1050f08cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050f0d8u, 1.0f);
    u32 val_3 = (0x10510000u + 0xfffff0d8u);
    detail::writeGuest<f32>(0x1050f088u, 0.5f);
    detail::writeGuest<f32>(0x1050f0c4u, 0.5f);
    detail::writeGuest<f32>(0x1050f084u, 0.5f);
    detail::writeGuest<f32>(0x1050f114u, 1.0f);
    detail::writeGuest<f32>(0x1050f0e8u, 0.0f);
    u32 val_4 = (0x10510000u + 0xfffff0e8u);
    detail::writeGuest<f32>(0x1050f134u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050f148u, 1.0f);
    u32 val_5 = (0x10510000u + 0xfffff148u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050f0d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f104u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050f0f8u, 0.0f);
    detail::writeGuest<f32>(0x1050f170u, 1.0f);
    detail::writeGuest<f32>(0x1050f16cu, 1.0f);
    detail::writeGuest<f32>(0x1050f168u, 0.0f);
    detail::writeGuest<f32>(0x1050f178u, 0.0f);
    u32 val_6 = (0x10510000u + 0xfffff178u);
    detail::writeGuest<f32>(0x1050f130u, 0.0f);
    detail::writeGuest<f32>(0x1050f0fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050f100u, 0.0f);
    detail::writeGuest<f32>(0x1050f124u, 0.5f);
    detail::writeGuest<f32>(0x1050f12cu, 1.0f);
    detail::writeGuest<f32>(0x1050f190u, 0.0f);
    detail::writeGuest<f32>(0x1050f128u, 1.0f);
    detail::writeGuest<f32>(0x1050f108u, 0.0f);
    detail::writeGuest<f32>(0x1050f10cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f140u, 0.0f);
    detail::writeGuest<f32>(0x1050f13cu, 1.0f);
    detail::writeGuest<f32>(0x1050f138u, 1.0f);
    detail::writeGuest<f32>(0x1050f144u, 0.5f);
    detail::writeGuest<f32>(0x1050f110u, 1.0f);
    detail::writeGuest<f32>(0x1050f18cu, 0.0f);
    detail::writeGuest<f32>(0x1050f188u, 0.0f);
    detail::writeGuest<f32>(0x1050f118u, 0.0f);
    detail::writeGuest<f32>(0x1050f120u, 1.0f);
    detail::writeGuest<f32>(0x1050f194u, 0.0f);
    detail::writeGuest<f32>(0x1050f164u, 0.5f);
    detail::writeGuest<f32>(0x1050f198u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xfffff198u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050f11cu, 0.0f);
    detail::writeGuest<f32>(0x1050f160u, 1.0f);
    detail::writeGuest<f32>(0x1050f15cu, 0.0f);
    detail::writeGuest<f32>(0x1050f158u, 1.0f);
    detail::writeGuest<f32>(0x1050f174u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02be56e4, &action_helper_02be56e4);

ksys::act::ai::ActionBase* action_helper_02be5a30() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02be5a30, &action_helper_02be5a30);

ksys::act::ai::ActionBase* action_helper_02be5a38() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02be5a38, &action_helper_02be5a38);

ksys::act::ai::ActionBase* action_helper_02be5a40() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02be5a40, &action_helper_02be5a40);

ksys::act::ai::ActionBase* action_helper_02be6724(u32 param_u0, u32 param_u1) {
    (void)param_u0;
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e58d1cu, param_u1);
}
BOTW_EXPORT(0x02be6724, &action_helper_02be6724);

ksys::act::ai::ActionBase* action_helper_02beae08() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02beae08, &action_helper_02beae08);

ksys::act::ai::ActionBase* action_helper_02beae14() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02beae14, &action_helper_02beae14);

ksys::act::ai::ActionBase* action_helper_02beae1c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02beae1c, &action_helper_02beae1c);

ksys::act::ai::ActionBase* action_helper_02bebd24(void* param_p0) {
    f32 fres_1 = botw::abi::call<f32>(0x02e5518cu, param_p0);
    f32 fres_2 = botw::abi::call<f32>(0x02e55198u, fres_1);
    u32 res_3 = botw::abi::call<u32>(0x02e58a94u, detail::addOffset(param_p0, 0xc4),
                                     detail::addOffset(param_p0, 0xc8), fres_1, fres_2);
    f32 fval_4 = detail::readField<f32>(param_p0, 0xc4);
    f32 fval_5 = detail::readField<f32>(param_p0, 0xc8);
    f64 dval_6 =
        (static_cast<f64>(fval_4) >= 0.0 ? static_cast<f64>(fval_4) : static_cast<f64>(0.0f));
    f64 dval_7 =
        (static_cast<f64>(fval_5) >= 0.0 ? static_cast<f64>(fval_5) : static_cast<f64>(0.0f));
    detail::writeField<f32>(param_p0, 0xc4, static_cast<f32>(dval_6));
    detail::writeField<f32>(param_p0, 0xc8, static_cast<f32>(dval_7));
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x02bebd24, &action_helper_02bebd24);

ksys::act::ai::ActionBase* action_helper_02bec574(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    botw::GuestLocal<detail::LocalStorage<0x60u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10), param_u1,
                                     param_u2, param_u3, param_p4, param_p5, param_p6, param_p7);
    if (static_cast<s32>(res_1) == 0) {
        return detail::globalPtr<ksys::act::ai::ActionBase>(res_1);
    } else {
        u32 val_2 = (res_1 + 0x550u);
        u32 res_3 = botw::abi::call<u32>(0x02e5b520u, res_1);
        if (!((static_cast<s32>(res_3) == 0))) {
            botw::abi::call<void>(0x02c11390u, detail::addOffset(param_p0, 0xd4), 1.0f);
            f32 ps0_5 = detail::readField<f32>(detail::globalPtr(val_2), 0x0);
            f32 ps1_6 = detail::readField<f32>(detail::globalPtr(val_2), 0x4);
            f32 ps0_7 = detail::readField<f32>(detail::globalPtr(val_2), 0xc);
            f32 ps1_8 = detail::readField<f32>(detail::globalPtr(val_2), 0x10);
            f32 ps0_9 = static_cast<f32>(static_cast<f64>(ps0_5) - static_cast<f64>(ps0_7));
            f32 ps1_10 = static_cast<f32>(static_cast<f64>(ps1_6) - static_cast<f64>(ps1_8));
            detail::writeField<f32>(stack_buf.ptr(), 0x14, ps0_9);
            detail::writeField<f32>(stack_buf.ptr(), 0x18, ps1_10);
            f32 fval_11 = detail::readField<f32>(detail::globalPtr(val_2), 0x8);
            f32 fval_12 = detail::readField<f32>(detail::globalPtr(val_2), 0x14);
            u32 val_13 = detail::readField<u32>(stack_buf.ptr(), 0x14);
            f32 fval_14 = static_cast<f32>(static_cast<f64>(fval_11) - static_cast<f64>(fval_12));
            u32 val_15 = detail::readField<u32>(stack_buf.ptr(), 0x18);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_13);
            detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_14);
            u32 val_16 = detail::readField<u32>(stack_buf.ptr(), 0x1c);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_15);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_16);
            botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x2c),
                                  detail::addOffset(stack_buf.ptr(), 0x8));
            u32 res_18 =
                botw::abi::call<u32>(0x02bec4f0u, param_p0, detail::addOffset(param_p0, 0x74));
            f32 ps0_19 = detail::readField<f32>(detail::globalPtr(val_2), 0xc);
            f32 ps1_20 = detail::readField<f32>(detail::globalPtr(val_2), 0x10);
            f32 ps0_21 = detail::readField<f32>(param_p0, 0x74);
            f32 ps1_22 = detail::readField<f32>(param_p0, 0x78);
            f32 fval_23 = detail::readField<f32>(param_p0, 0x7c);
            f32 ps0_24 = static_cast<f32>(static_cast<f64>(ps0_19) - static_cast<f64>(ps0_21));
            f32 ps1_25 = static_cast<f32>(static_cast<f64>(ps1_20) - static_cast<f64>(ps1_22));
            detail::writeField<f32>(stack_buf.ptr(), 0x20, ps0_24);
            detail::writeField<f32>(stack_buf.ptr(), 0x24, ps1_25);
            f32 fval_26 = detail::readField<f32>(detail::globalPtr(val_2), 0x14);
            u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0x20);
            u32 val_28 = detail::readField<u32>(stack_buf.ptr(), 0x24);
            f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_26) - static_cast<f64>(fval_23));
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_27);
            f32 fval_30 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            detail::writeField<u32>(stack_buf.ptr(), 0xc, val_28);
            f32 fval_31 = detail::readField<f32>(stack_buf.ptr(), 0xc);
            detail::writeField<f32>(stack_buf.ptr(), 0x28, fval_29);
            u32 val_32 = detail::readField<u32>(stack_buf.ptr(), 0x28);
            detail::writeField<f32>(param_p0, 0x80, fval_30);
            detail::writeField<u32>(stack_buf.ptr(), 0x10, val_32);
            f32 fval_33 = detail::readField<f32>(stack_buf.ptr(), 0x10);
            detail::writeField<f32>(param_p0, 0x84, fval_31);
            detail::writeField<f32>(param_p0, 0x88, fval_33);
            u32 mval_35 = 0u;
            if (!((static_cast<f64>(fval_30) == static_cast<f64>(0.0f)))) {
                f32 fres_36 = botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(param_p0, 0x80));
                f32 fval_37 = static_cast<f32>(static_cast<f64>(fres_36) * static_cast<f64>(10.0f));
                if (!(!((static_cast<f64>(10.0f) < static_cast<f64>(fval_37))))) {
                }
            } else {
                f32 fval_39 = detail::readField<f32>(param_p0, 0x84);
                u32 mval_41 = 0u;
                if (!((static_cast<f64>(fval_39) == static_cast<f64>(0.0f)))) {
                    f32 fres_42 =
                        botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(param_p0, 0x80));
                    f32 fval_43 =
                        static_cast<f32>(static_cast<f64>(fres_42) * static_cast<f64>(10.0f));
                    if (!(!((static_cast<f64>(10.0f) < static_cast<f64>(fval_43))))) {
                    }
                } else {
                    u32 mval_46 = res_18;
                    if (!((static_cast<f64>(fval_33) == static_cast<f64>(0.0f)))) {
                        f32 fres_47 =
                            botw::abi::call<f32>(0x03c6fcf0u, detail::addOffset(param_p0, 0x80));
                        f32 fval_48 =
                            static_cast<f32>(static_cast<f64>(fres_47) * static_cast<f64>(10.0f));
                        if (!(!((static_cast<f64>(10.0f) < static_cast<f64>(fval_48))))) {
                        }
                    }
                    mval_41 = mval_46;
                }
                mval_35 = mval_41;
            }
            u32 val_50 = detail::readField<u32>(param_p0, 0x148);
            f32 fval_51 = detail::readField<f32>(detail::globalPtr(val_2), 0x24);
            f32 fval_52 = detail::readField<f32>(detail::globalPtr(val_50), 0x0);
            f32 fval_53 = static_cast<f32>(static_cast<f64>(fval_51) - static_cast<f64>(fval_52));
            detail::writeField<f32>(param_p0, 0xac, fval_53);
            return detail::globalPtr<ksys::act::ai::ActionBase>(mval_35);
        } else {
            return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
        }
    }
}
BOTW_EXPORT(0x02bec574, &action_helper_02bec574);

ksys::act::ai::ActionBase* action_helper_02bec730(void* param_p0) {
    f32 gfval_1 = detail::readGlobal<f32>(0x10549dd0u);
    u32 val_2 = (0x10550000u + 0xffff9dd0u);
    detail::writeField<f32>(param_p0, 0x0, gfval_1);
    f32 fval_3 = detail::readField<f32>(detail::globalPtr(val_2), 0x4);
    detail::writeField<f32>(param_p0, 0x4, fval_3);
    f32 fval_4 = detail::readField<f32>(detail::globalPtr(val_2), 0x8);
    detail::writeField<f32>(param_p0, 0x18, gfval_1);
    detail::writeField<f32>(param_p0, 0x14, fval_4);
    detail::writeField<f32>(param_p0, 0x1c, fval_3);
    detail::writeField<f32>(param_p0, 0x8, fval_4);
    detail::writeField<f32>(param_p0, 0x24, 0.0f);
    detail::writeField<f32>(param_p0, 0x20, fval_4);
    detail::writeField<f32>(param_p0, 0xc, gfval_1);
    detail::writeField<f32>(param_p0, 0x10, fval_3);
    detail::writeField<f32>(param_p0, 0x28, 0.0f);
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02beb448u, param_p0);
}
BOTW_EXPORT(0x02bec730, &action_helper_02bec730);

ksys::act::ai::ActionBase* action_helper_02becdfc(void* param_p0, f32 param_f0, f32 param_f1) {
    f32 fval_1 = detail::readField<f32>(param_p0, 0x38);
    f32 fval_2 = static_cast<f32>(static_cast<f64>(param_f0) * static_cast<f64>(0.017453292f));
    f32 fval_3 = (-(fval_1));
    f32 fval_4 = static_cast<f32>(static_cast<f64>(param_f1) * static_cast<f64>(0.017453292f));
    u32 mval_5 = 0u;
    if (!((static_cast<f64>(fval_2) < static_cast<f64>(fval_3)))) {
        f32 fmv_6 = fval_2;
        if (!(!((static_cast<f64>(fval_2) > static_cast<f64>(fval_1))))) {
            fmv_6 = fval_1;
        }
        u32 mval_7 = 0u;
        if (!((static_cast<f64>(fval_4) < static_cast<f64>(fval_3)))) {
            f32 fmv_8 = fval_4;
            if (!(!((static_cast<f64>(fval_4) > static_cast<f64>(fval_1))))) {
                fmv_8 = fval_1;
            }
            f32 fres_9 = botw::abi::call<f32>(0x04210340u, fmv_8);
            f32 fval_10 = detail::readField<f32>(param_p0, 0x2c);
            f32 fval_11 = static_cast<f32>(static_cast<f64>(fres_9) * static_cast<f64>(fval_10));
            f32 fres_12 = botw::abi::call<f32>(0x04210340u, fmv_6);
            f32 fval_13 = detail::readField<f32>(param_p0, 0x2c);
            detail::writeField<f32>(param_p0, 0x24, fval_11);
            f32 fval_14 = static_cast<f32>(static_cast<f64>(fres_12) * static_cast<f64>(fval_13));
            detail::writeField<f32>(param_p0, 0x28, fval_14);
            u32 res_15 = botw::abi::call<u32>(0x02becce0u, param_p0);
            mval_7 = res_15;
        } else {
            f32 fres_16 = botw::abi::call<f32>(0x04210340u, fval_3);
            f32 fval_17 = detail::readField<f32>(param_p0, 0x2c);
            f32 fval_18 = static_cast<f32>(static_cast<f64>(fres_16) * static_cast<f64>(fval_17));
            f32 fres_19 = botw::abi::call<f32>(0x04210340u, fmv_6);
            f32 fval_20 = detail::readField<f32>(param_p0, 0x2c);
            detail::writeField<f32>(param_p0, 0x24, fval_18);
            f32 fval_21 = static_cast<f32>(static_cast<f64>(fres_19) * static_cast<f64>(fval_20));
            detail::writeField<f32>(param_p0, 0x28, fval_21);
            u32 res_22 = botw::abi::call<u32>(0x02becce0u, param_p0);
            mval_7 = res_22;
        }
        mval_5 = mval_7;
    } else {
        u32 mval_23 = 0u;
        if (static_cast<f64>(fval_4) < static_cast<f64>(fval_3)) {
            f32 fres_24 = botw::abi::call<f32>(0x04210340u, fval_3);
            f32 fval_25 = detail::readField<f32>(param_p0, 0x2c);
            f32 fval_26 = static_cast<f32>(static_cast<f64>(fres_24) * static_cast<f64>(fval_25));
            f32 fres_27 = botw::abi::call<f32>(0x04210340u, fval_3);
            f32 fval_28 = detail::readField<f32>(param_p0, 0x2c);
            detail::writeField<f32>(param_p0, 0x24, fval_26);
            f32 fval_29 = static_cast<f32>(static_cast<f64>(fres_27) * static_cast<f64>(fval_28));
            detail::writeField<f32>(param_p0, 0x28, fval_29);
            u32 res_30 = botw::abi::call<u32>(0x02becce0u, param_p0);
            mval_23 = res_30;
        } else {
            f32 fmv_31 = fval_4;
            if (!(!((static_cast<f64>(fval_4) > static_cast<f64>(fval_1))))) {
                fmv_31 = fval_1;
            }
            f32 fres_32 = botw::abi::call<f32>(0x04210340u, fmv_31);
            f32 fval_33 = detail::readField<f32>(param_p0, 0x2c);
            f32 fval_34 = static_cast<f32>(static_cast<f64>(fres_32) * static_cast<f64>(fval_33));
            f32 fres_35 = botw::abi::call<f32>(0x04210340u, fval_3);
            f32 fval_36 = detail::readField<f32>(param_p0, 0x2c);
            detail::writeField<f32>(param_p0, 0x24, fval_34);
            f32 fval_37 = static_cast<f32>(static_cast<f64>(fres_35) * static_cast<f64>(fval_36));
            detail::writeField<f32>(param_p0, 0x28, fval_37);
            u32 res_38 = botw::abi::call<u32>(0x02becce0u, param_p0);
            mval_23 = res_38;
        }
        mval_5 = mval_23;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_5);
}
BOTW_EXPORT(0x02becdfc, &action_helper_02becdfc);

ksys::act::ai::ActionBase* action_helper_02bed2a4(void* param_p0) {
    f32 fval_1 = detail::readField<f32>(param_p0, 0xa8);
    u32 mval_2 = 0x0u;
    if (!((static_cast<f64>(-1.1920929e-07f) > static_cast<f64>(fval_1)))) {
        u32 mval_3 = 0x0u;
        if (!((static_cast<f64>(fval_1) > static_cast<f64>(1.1920929e-07f)))) {
            mval_3 = 0x1u;
        }
        mval_2 = mval_3;
    }
    u32 val_4 = (mval_2 & 0xffu);
    u32 val_5 = detail::countLeadingZeros(val_4);
    u32 val_6 = (val_5 >> 5u);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_6);
}
BOTW_EXPORT(0x02bed2a4, &action_helper_02bed2a4);

ksys::act::ai::ActionBase* action_helper_02bedc44(void* param_p0, u32 param_u1, void* param_p2,
                                                  void* param_p3, u32 param_u4, u32 param_u5,
                                                  void* param_p6) {
    (void)param_p2;
    botw::GuestLocal<detail::LocalStorage<0x50u>> stack_buf{};
    f32 fval_1 = detail::readField<f32>(param_p0, 0x100);
    detail::writeField<f32>(param_p0, 0xfc, 0.0f);
    u32 mval_2 = detail::guestAddrOf(param_p0);
    if (!((static_cast<f64>(fval_1) < static_cast<f64>(20.0f)))) {
        u32 res_3 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10), param_u1,
                                         0x101c0000u, param_p3, param_u4, param_u5, param_p6);
        u32 mval_4 = res_3;
        if (!((static_cast<s32>(res_3) == 0))) {
            u32 val_5 = (res_3 + 0x550u);
            u32 res_6 = botw::abi::call<u32>(0x02e5b520u, res_3);
            u32 mval_7 = res_6;
            if (!((static_cast<s32>(res_6) == 0))) {
                u32 gval_8 = detail::readGlobal<u32>(0x10549dd0u);
                u32 val_9 = (0x10550000u + 0xffff9dd0u);
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_9), 0x4);
                detail::writeField<u32>(stack_buf.ptr(), 0xc, gval_8);
                u32 val_11 = detail::readField<u32>(detail::globalPtr(val_9), 0x8);
                detail::writeField<u32>(stack_buf.ptr(), 0x10, val_10);
                detail::writeField<u32>(stack_buf.ptr(), 0x14, val_11);
                f32 fval_12 = detail::readField<f32>(detail::globalPtr(res_6), 0x204);
                detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_12);
                f32 fval_13 = detail::readField<f32>(detail::globalPtr(res_6), 0x214);
                detail::writeField<f32>(stack_buf.ptr(), 0x10, fval_13);
                f32 fval_14 = detail::readField<f32>(detail::globalPtr(res_6), 0x224);
                detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
                detail::writeField<f32>(stack_buf.ptr(), 0x14, fval_14);
                u32 res_15 = botw::abi::call<u32>(0x0379241cu,
                                                  detail::addOffset(stack_buf.ptr(), 0x8), 1.0f);
                f32 fval_16 = detail::readField<f32>(stack_buf.ptr(), 0x8);
                u32 mval_17 = res_15;
                if (!((static_cast<f64>(0.0f) == static_cast<f64>(fval_16)))) {
                    u32 val_18 = (val_5 + 0x164u);
                    u32 res_19 = botw::abi::call<u32>(0x02e57e78u, val_18);
                    f32 fres_20 = botw::abi::call<f32>(
                        0x03c6fd44u, detail::addOffset(stack_buf.ptr(), 0xc), res_19);
                    f32 fval_21 =
                        static_cast<f32>(static_cast<f64>(fres_20) / static_cast<f64>(fval_16));
                    f32 fval_22 =
                        static_cast<f32>(static_cast<f64>(fval_21) - static_cast<f64>(0.05f));
                    f32 fval_23 =
                        static_cast<f32>(static_cast<f64>(fval_22) / static_cast<f64>(0.05f));
                    if (!((static_cast<f64>(fval_23) < static_cast<f64>(0.0f)))) {
                        f32 fmv_24 = fval_23;
                        if (!(!((static_cast<f64>(fval_23) > static_cast<f64>(1.0f))))) {
                            fmv_24 = 1.0f;
                        }
                        detail::writeField<f32>(param_p0, 0xfc, fmv_24);
                    } else {
                        detail::writeField<f32>(param_p0, 0xfc, 0.0f);
                    }
                }
                mval_7 = mval_17;
            }
            mval_4 = mval_7;
        }
        mval_2 = mval_4;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x02bedc44, &action_helper_02bedc44);

ksys::act::ai::ActionBase* action_helper_02bedf34(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x0);
    u32 val_2 = (param_u1 & 0xffu);
    u32 val_3 = (static_cast<u32>(flag_1) & val_2);
    u32 val_4 = (val_3 + 0xffffffffu);
    u32 val_5 =
        (~(val_4) + val_3 + static_cast<u32>(((static_cast<u64>(val_3) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x02bedf34, &action_helper_02bedf34);

ksys::act::ai::ActionBase* action_helper_02bef33c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050f2f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050f2f4u, 0x0u);
    detail::writeGuest<f32>(0x1050f338u, 0.5f);
    u32 val_1 = (0x10510000u + 0xfffff338u);
    detail::writeGuest<u32>(0x1050f300u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f308u, 0.0f);
    u32 val_2 = (0x10510000u + 0xfffff308u);
    detail::writeGuest<f32>(0x1050f2fcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050f354u, 1.0f);
    detail::writeGuest<f32>(0x1050f348u, 1.0f);
    detail::writeGuest<f32>(0x1050f370u, 0.0f);
    detail::writeGuest<f32>(0x1050f36cu, 0.0f);
    detail::writeGuest<f32>(0x1050f320u, 0.0f);
    detail::writeGuest<f32>(0x1050f360u, 1.0f);
    detail::writeGuest<f32>(0x1050f368u, 1.0f);
    detail::writeGuest<f32>(0x1050f35cu, 1.0f);
    detail::writeGuest<f32>(0x1050f31cu, 0.0f);
    detail::writeGuest<f32>(0x1050f358u, 1.0f);
    detail::writeGuest<u8>(0x1050f305u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050f350u, 1.0f);
    detail::writeGuest<f32>(0x1050f34cu, 1.0f);
    detail::writeGuest<f32>(0x1050f318u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050f304u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050f334u, 1.0f);
    detail::writeGuest<f32>(0x1050f330u, 0.5f);
    detail::writeGuest<f32>(0x1050f32cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050f378u, 1.0f);
    u32 val_3 = (0x10510000u + 0xfffff378u);
    detail::writeGuest<f32>(0x1050f328u, 0.5f);
    detail::writeGuest<f32>(0x1050f364u, 0.5f);
    detail::writeGuest<f32>(0x1050f324u, 0.5f);
    detail::writeGuest<f32>(0x1050f3b4u, 1.0f);
    detail::writeGuest<f32>(0x1050f388u, 0.0f);
    u32 val_4 = (0x10510000u + 0xfffff388u);
    detail::writeGuest<f32>(0x1050f3d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050f3e8u, 1.0f);
    u32 val_5 = (0x10510000u + 0xfffff3e8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050f374u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f3a4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050f398u, 0.0f);
    detail::writeGuest<f32>(0x1050f410u, 1.0f);
    detail::writeGuest<f32>(0x1050f40cu, 1.0f);
    detail::writeGuest<f32>(0x1050f408u, 0.0f);
    detail::writeGuest<f32>(0x1050f418u, 0.0f);
    u32 val_6 = (0x10510000u + 0xfffff418u);
    detail::writeGuest<f32>(0x1050f3d0u, 0.0f);
    detail::writeGuest<f32>(0x1050f39cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050f3a0u, 0.0f);
    detail::writeGuest<f32>(0x1050f3c4u, 0.5f);
    detail::writeGuest<f32>(0x1050f3ccu, 1.0f);
    detail::writeGuest<f32>(0x1050f430u, 0.0f);
    detail::writeGuest<f32>(0x1050f3c8u, 1.0f);
    detail::writeGuest<f32>(0x1050f3a8u, 0.0f);
    detail::writeGuest<f32>(0x1050f3acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f3e0u, 0.0f);
    detail::writeGuest<f32>(0x1050f3dcu, 1.0f);
    detail::writeGuest<f32>(0x1050f3d8u, 1.0f);
    detail::writeGuest<f32>(0x1050f3e4u, 0.5f);
    detail::writeGuest<f32>(0x1050f3b0u, 1.0f);
    detail::writeGuest<f32>(0x1050f42cu, 0.0f);
    detail::writeGuest<f32>(0x1050f428u, 0.0f);
    detail::writeGuest<f32>(0x1050f3b8u, 0.0f);
    detail::writeGuest<f32>(0x1050f3c0u, 1.0f);
    detail::writeGuest<f32>(0x1050f434u, 0.0f);
    detail::writeGuest<f32>(0x1050f404u, 0.5f);
    detail::writeGuest<f32>(0x1050f438u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xfffff438u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050f3bcu, 0.0f);
    detail::writeGuest<f32>(0x1050f400u, 1.0f);
    detail::writeGuest<f32>(0x1050f3fcu, 0.0f);
    detail::writeGuest<f32>(0x1050f3f8u, 1.0f);
    detail::writeGuest<f32>(0x1050f414u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02bef33c, &action_helper_02bef33c);

ksys::act::ai::ActionBase* action_helper_02bef68c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bef68c, &action_helper_02bef68c);

ksys::act::ai::ActionBase* action_helper_02bef694() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bef694, &action_helper_02bef694);

ksys::act::ai::ActionBase* action_helper_02bf2be8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf2be8, &action_helper_02bf2be8);

ksys::act::ai::ActionBase* action_helper_02bf2bf0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bf2bf0, &action_helper_02bf2bf0);

ksys::act::ai::ActionBase* action_helper_02bf2bf8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf2bf8, &action_helper_02bf2bf8);

ksys::act::ai::ActionBase* action_helper_02bf2c08() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf2c08, &action_helper_02bf2c08);

ksys::act::ai::ActionBase* action_helper_02bf2c10() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0xffffffffu);
}
BOTW_EXPORT(0x02bf2c10, &action_helper_02bf2c10);

ksys::act::ai::ActionBase* action_helper_02bf2c18() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf2c18, &action_helper_02bf2c18);

ksys::act::ai::ActionBase* action_helper_02bf2c24() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf2c24, &action_helper_02bf2c24);

ksys::act::ai::ActionBase* action_helper_02bf2c2c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf2c2c, &action_helper_02bf2c2c);

ksys::act::ai::ActionBase* action_helper_02bf3924(u32 param_u0, u32 param_u1) {
    (void)param_u0;
    return botw::abi::call<ksys::act::ai::ActionBase*>(0x02e58d1cu, param_u1);
}
BOTW_EXPORT(0x02bf3924, &action_helper_02bf3924);

ksys::act::ai::ActionBase* action_helper_02bf3fe0(void* param_p0) {
    botw::abi::call<void>(0x02bf3d3cu, param_p0);
    f32 fval_2 = detail::readField<f32>(param_p0, 0x58);
    u32 res_3 = botw::abi::call<u32>(0x02c11390u, detail::addOffset(param_p0, 0x40), fval_2);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_3);
}
BOTW_EXPORT(0x02bf3fe0, &action_helper_02bf3fe0);

ksys::act::ai::ActionBase* action_helper_02bf7e70() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bf7e70, &action_helper_02bf7e70);

ksys::act::ai::ActionBase* action_helper_02bf7e7c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf7e7c, &action_helper_02bf7e7c);

ksys::act::ai::ActionBase* action_helper_02bf7e84() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bf7e84, &action_helper_02bf7e84);

ksys::act::ai::ActionBase* action_helper_02bf835c(void* param_p0) {
    botw::abi::call<void>(0x02bf81e0u, param_p0);
    u32 res_2 = botw::abi::call<u32>(0x02bf82a0u, param_p0);
    return detail::globalPtr<ksys::act::ai::ActionBase>(res_2);
}
BOTW_EXPORT(0x02bf835c, &action_helper_02bf835c);

ksys::act::ai::ActionBase* action_helper_02bf87b4(void* param_p0, u32 param_u1) {
    u8 flag_1 = detail::readField<u8>(param_p0, 0x0);
    u32 val_2 = (param_u1 & 0xffu);
    u32 val_3 = (static_cast<u32>(flag_1) & val_2);
    u32 val_4 = (val_3 + 0xffffffffu);
    u32 val_5 =
        (~(val_4) + val_3 + static_cast<u32>(((static_cast<u64>(val_3) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_5);
}
BOTW_EXPORT(0x02bf87b4, &action_helper_02bf87b4);

ksys::act::ai::ActionBase* action_helper_02bf9694(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1050f6f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1050f6f4u, 0x0u);
    detail::writeGuest<f32>(0x1050f738u, 0.5f);
    u32 val_1 = (0x10510000u + 0xfffff738u);
    detail::writeGuest<u32>(0x1050f700u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f708u, 0.0f);
    u32 val_2 = (0x10510000u + 0xfffff708u);
    detail::writeGuest<f32>(0x1050f6fcu, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.5f);
    detail::writeGuest<f32>(0x1050f754u, 1.0f);
    detail::writeGuest<f32>(0x1050f748u, 1.0f);
    detail::writeGuest<f32>(0x1050f770u, 0.0f);
    detail::writeGuest<f32>(0x1050f76cu, 0.0f);
    detail::writeGuest<f32>(0x1050f720u, 0.0f);
    detail::writeGuest<f32>(0x1050f760u, 1.0f);
    detail::writeGuest<f32>(0x1050f768u, 1.0f);
    detail::writeGuest<f32>(0x1050f75cu, 1.0f);
    detail::writeGuest<f32>(0x1050f71cu, 0.0f);
    detail::writeGuest<f32>(0x1050f758u, 1.0f);
    detail::writeGuest<u8>(0x1050f705u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x1050f750u, 1.0f);
    detail::writeGuest<f32>(0x1050f74cu, 1.0f);
    detail::writeGuest<f32>(0x1050f718u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.0f);
    detail::writeGuest<u8>(0x1050f704u, static_cast<u8>(0x0u));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1050f734u, 1.0f);
    detail::writeGuest<f32>(0x1050f730u, 0.5f);
    detail::writeGuest<f32>(0x1050f72cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050f778u, 1.0f);
    u32 val_3 = (0x10510000u + 0xfffff778u);
    detail::writeGuest<f32>(0x1050f728u, 0.5f);
    detail::writeGuest<f32>(0x1050f764u, 0.5f);
    detail::writeGuest<f32>(0x1050f724u, 0.5f);
    detail::writeGuest<f32>(0x1050f7b4u, 1.0f);
    detail::writeGuest<f32>(0x1050f788u, 0.0f);
    u32 val_4 = (0x10510000u + 0xfffff788u);
    detail::writeGuest<f32>(0x1050f7d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1050f7e8u, 1.0f);
    u32 val_5 = (0x10510000u + 0xfffff7e8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1050f774u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f7a4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1050f798u, 0.0f);
    detail::writeGuest<f32>(0x1050f810u, 1.0f);
    detail::writeGuest<f32>(0x1050f80cu, 1.0f);
    detail::writeGuest<f32>(0x1050f808u, 0.0f);
    detail::writeGuest<f32>(0x1050f818u, 0.0f);
    u32 val_6 = (0x10510000u + 0xfffff818u);
    detail::writeGuest<f32>(0x1050f7d0u, 0.0f);
    detail::writeGuest<f32>(0x1050f79cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeGuest<f32>(0x1050f7a0u, 0.0f);
    detail::writeGuest<f32>(0x1050f7c4u, 0.5f);
    detail::writeGuest<f32>(0x1050f7ccu, 1.0f);
    detail::writeGuest<f32>(0x1050f830u, 0.0f);
    detail::writeGuest<f32>(0x1050f7c8u, 1.0f);
    detail::writeGuest<f32>(0x1050f7a8u, 0.0f);
    detail::writeGuest<f32>(0x1050f7acu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1050f7e0u, 0.0f);
    detail::writeGuest<f32>(0x1050f7dcu, 1.0f);
    detail::writeGuest<f32>(0x1050f7d8u, 1.0f);
    detail::writeGuest<f32>(0x1050f7e4u, 0.5f);
    detail::writeGuest<f32>(0x1050f7b0u, 1.0f);
    detail::writeGuest<f32>(0x1050f82cu, 0.0f);
    detail::writeGuest<f32>(0x1050f828u, 0.0f);
    detail::writeGuest<f32>(0x1050f7b8u, 0.0f);
    detail::writeGuest<f32>(0x1050f7c0u, 1.0f);
    detail::writeGuest<f32>(0x1050f834u, 0.0f);
    detail::writeGuest<f32>(0x1050f804u, 0.5f);
    detail::writeGuest<f32>(0x1050f838u, 3.4028235e+38f);
    u32 val_7 = (0x10510000u + 0xfffff838u);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1050f7bcu, 0.0f);
    detail::writeGuest<f32>(0x1050f800u, 1.0f);
    detail::writeGuest<f32>(0x1050f7fcu, 0.0f);
    detail::writeGuest<f32>(0x1050f7f8u, 1.0f);
    detail::writeGuest<f32>(0x1050f814u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02bf9694, &action_helper_02bf9694);

ksys::act::ai::ActionBase* action_helper_02bf99e0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bf99e0, &action_helper_02bf99e0);

ksys::act::ai::ActionBase* action_helper_02bf99ec() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bf99ec, &action_helper_02bf99ec);

ksys::act::ai::ActionBase* action_helper_02bf99f4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bf99f4, &action_helper_02bf99f4);

ksys::act::ai::ActionBase* action_helper_02bfa460(void* param_p0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, void* param_p4, void* param_p5,
                                                  u32 param_u6, void* param_p7) {
    botw::GuestLocal<detail::LocalStorage<0x98u>> stack_buf{};
    u32 res_1 = botw::abi::call<u32>(0x02c0378cu, detail::addOffset(param_p0, 0x10), param_u1,
                                     param_u2, param_u3, param_p4, param_p5, param_u6, param_p7);
    u32 mval_2 = res_1;
    if (!((static_cast<s32>(res_1) == 0))) {
        f32 fval_3 = detail::readField<f32>(param_p0, 0x88);
        f32 fval_4 = static_cast<f32>(static_cast<f64>(1.0f) - static_cast<f64>(fval_3));
        u32 val_5 = (res_1 + 0x550u);
        f32 mfv_6 = 0.0f;
        u32 mval_8 = 0u;
        if (!((static_cast<f64>(fval_4) < static_cast<f64>(0.0f)))) {
            f32 fmv_10 = fval_4;
            if (!(!((static_cast<f64>(fval_4) > static_cast<f64>(1.0f))))) {
                fmv_10 = 1.0f;
            }
            u32 gval_11 = detail::readGlobal<u32>(0x10549dd0u);
            u32 gval_12 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, gval_11);
            u32 gval_13 = detail::readGlobal<u32>(0x10549dd8u);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_12);
            u32 val_14 = (res_1 + 0xe2cu);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_13);
            mfv_6 = fmv_10;
            mval_8 = val_14;
        } else {
            u32 gval_15 = detail::readGlobal<u32>(0x10549dd8u);
            u32 gval_16 = detail::readGlobal<u32>(0x10549dd0u);
            u32 gval_17 = detail::readGlobal<u32>(0x10549dd4u);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, gval_16);
            detail::writeField<u32>(stack_buf.ptr(), 0x20, gval_17);
            u32 val_18 = (res_1 + 0xe2cu);
            detail::writeField<u32>(stack_buf.ptr(), 0x24, gval_15);
            mfv_6 = 0.0f;
            mval_8 = val_18;
        }
        f32 fval_19 = detail::readField<f32>(detail::globalPtr(mval_8), 0xc);
        detail::writeField<f32>(stack_buf.ptr(), 0x1c, fval_19);
        f32 fval_20 = detail::readField<f32>(detail::globalPtr(mval_8), 0x1c);
        detail::writeField<f32>(stack_buf.ptr(), 0x20, fval_20);
        f32 fval_21 = detail::readField<f32>(detail::globalPtr(mval_8), 0x2c);
        detail::writeField<f32>(stack_buf.ptr(), 0x8, 0.0f);
        detail::writeField<f32>(stack_buf.ptr(), 0x24, fval_21);
        u32 res_22 = botw::abi::call<u32>(0x02e5b500u, detail::addOffset(stack_buf.ptr(), 0x1c),
                                          detail::addOffset(stack_buf.ptr(), 0x8));
        f32 fval_23 = detail::readField<f32>(detail::globalPtr(val_5), 0x288);
        detail::writeField<f32>(stack_buf.ptr(), 0xc, fval_23);
        if (!((static_cast<s32>(res_22) == 0))) {
            u32 val_24 = detail::readField<u32>(param_p0, 0xa4);
            f32 fval_25 = detail::readField<f32>(detail::globalPtr(val_24), 0x0);
            f64 dval_26 = (static_cast<f64>(fval_25) >= 0.0 ? static_cast<f64>(fval_25)
                                                            : static_cast<f64>(0.0f));
            f32 fval_27 = detail::readField<f32>(stack_buf.ptr(), 0x8);
            f32 fval_28 = static_cast<f32>(static_cast<f64>(fval_27) + dval_26);
            f32 fmv_29 = fval_23;
            if (!(!((static_cast<f64>(fval_23) < static_cast<f64>(fval_28))))) {
                fmv_29 = fval_28;
            }
            detail::writeField<f32>(stack_buf.ptr(), 0xc, fmv_29);
        }
        u32 res_30 = botw::abi::call<u32>(0x02c036e4u, detail::addOffset(param_p0, 0x10));
        botw::abi::call<void>(0x02e590f0u, res_30);
        botw::abi::call<void>(0x02b8f350u, detail::addOffset(param_p0, 0x44),
                              detail::addOffset(stack_buf.ptr(), 0xc));
        f32 ps0_33 = detail::readField<f32>(param_p0, 0x64);
        f32 ps1_34 = detail::readField<f32>(param_p0, 0x68);
        f32 fval_35 = detail::readField<f32>(param_p0, 0x6c);
        f32 ps0_36 = static_cast<f32>(static_cast<f64>(ps0_33) * static_cast<f64>(mfv_6));
        f32 ps1_37 = static_cast<f32>(static_cast<f64>(ps1_34) * static_cast<f64>(mfv_6));
        f32 fval_38 = detail::readField<f32>(param_p0, 0x48);
        detail::writeField<f32>(stack_buf.ptr(), 0x34, ps0_36);
        detail::writeField<f32>(stack_buf.ptr(), 0x38, ps1_37);
        u32 val_39 = detail::readField<u32>(stack_buf.ptr(), 0x34);
        u32 val_40 = detail::readField<u32>(stack_buf.ptr(), 0x38);
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_39);
        f32 fval_41 = static_cast<f32>(static_cast<f64>(fval_35) * static_cast<f64>(mfv_6));
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_40);
        f32 ps0_42 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        f32 ps1_43 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        f32 ps0_44 = detail::readField<f32>(param_p0, 0x40);
        f32 ps1_45 = detail::readField<f32>(param_p0, 0x44);
        detail::writeField<f32>(stack_buf.ptr(), 0x3c, fval_41);
        u32 val_46 = detail::readField<u32>(stack_buf.ptr(), 0x3c);
        f32 ps0_47 = static_cast<f32>(static_cast<f64>(ps0_44) + static_cast<f64>(ps0_42));
        f32 ps1_48 = static_cast<f32>(static_cast<f64>(ps1_45) + static_cast<f64>(ps1_43));
        detail::writeField<f32>(stack_buf.ptr(), 0x40, ps0_47);
        detail::writeField<f32>(stack_buf.ptr(), 0x44, ps1_48);
        u32 val_49 = detail::readField<u32>(stack_buf.ptr(), 0x44);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_46);
        f32 fval_50 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        u32 val_51 = detail::readField<u32>(stack_buf.ptr(), 0x40);
        f32 fval_52 = static_cast<f32>(static_cast<f64>(fval_38) + static_cast<f64>(fval_50));
        detail::writeField<u32>(stack_buf.ptr(), 0x5c, val_49);
        detail::writeField<u32>(stack_buf.ptr(), 0x58, val_51);
        detail::writeField<f32>(stack_buf.ptr(), 0x48, fval_52);
        u32 val_53 = detail::readField<u32>(stack_buf.ptr(), 0x48);
        f32 fval_54 = detail::readField<f32>(stack_buf.ptr(), 0x58);
        detail::writeField<u32>(stack_buf.ptr(), 0x60, val_53);
        detail::writeField<f32>(detail::globalPtr(val_5), 0x0, fval_54);
        f32 fval_55 = detail::readField<f32>(stack_buf.ptr(), 0x5c);
        detail::writeField<f32>(detail::globalPtr(val_5), 0x4, fval_55);
        f32 fval_56 = detail::readField<f32>(stack_buf.ptr(), 0x60);
        detail::writeField<f32>(detail::globalPtr(val_5), 0x8, fval_56);
        botw::abi::call<void>(0x02e557d0u, detail::addOffset(stack_buf.ptr(), 0x10), 0x10549df4u);
        f32 fval_58 = detail::readField<f32>(param_p0, 0x50);
        f32 fval_59 = static_cast<f32>(static_cast<f64>(fval_58) * static_cast<f64>(mfv_6));
        f32 fres_60 = botw::abi::call<f32>(0x02e5527cu, fval_59);
        f32 fval_61 = detail::readField<f32>(param_p0, 0x2c);
        f32 fval_62 = static_cast<f32>(static_cast<f64>(fval_61) + static_cast<f64>(fres_60));
        f32 fres_63 = botw::abi::call<f32>(0x02e5527cu, fval_62);
        f32 fval_64 = detail::readField<f32>(param_p0, 0x4c);
        detail::writeField<f32>(stack_buf.ptr(), 0x18, fres_63);
        f32 fval_65 = static_cast<f32>(static_cast<f64>(fval_64) * static_cast<f64>(mfv_6));
        f32 fres_66 = botw::abi::call<f32>(0x02e5527cu, fval_65);
        f32 fval_67 = detail::readField<f32>(param_p0, 0x28);
        f32 fval_68 = static_cast<f32>(static_cast<f64>(fval_67) + static_cast<f64>(fres_66));
        botw::abi::call<void>(0x02e5527cu, fval_68);
        botw::abi::call<void>(0x02e58aacu);
        f32 fres_71 = botw::abi::call<f32>(0x02e5527cu);
        f32 fval_72 = detail::readField<f32>(param_p0, 0x54);
        f32 fval_73 = detail::readField<f32>(param_p0, 0x30);
        detail::writeField<f32>(stack_buf.ptr(), 0x14, fres_71);
        f32 fval_74 = static_cast<f32>(std::fma(static_cast<f64>(fval_72), static_cast<f64>(mfv_6),
                                                static_cast<f64>(fval_73)));
        f32 fres_75 = botw::abi::call<f32>(0x02e58b1cu, fval_74);
        detail::writeField<f32>(stack_buf.ptr(), 0x10, fres_75);
        u32 res_76 = botw::abi::call<u32>(0x02e55864u, detail::addOffset(stack_buf.ptr(), 0x64),
                                          detail::addOffset(stack_buf.ptr(), 0x10));
        f32 ps0_77 = detail::readField<f32>(detail::globalPtr(val_5), 0x0);
        f32 ps1_78 = detail::readField<f32>(detail::globalPtr(val_5), 0x4);
        f32 ps0_79 = detail::readField<f32>(stack_buf.ptr(), 0x64);
        f32 ps1_80 = detail::readField<f32>(stack_buf.ptr(), 0x68);
        f32 ps0_81 = static_cast<f32>(static_cast<f64>(ps0_77) + static_cast<f64>(ps0_79));
        f32 ps1_82 = static_cast<f32>(static_cast<f64>(ps1_78) + static_cast<f64>(ps1_80));
        f32 fval_83 = detail::readField<f32>(stack_buf.ptr(), 0x6c);
        detail::writeField<f32>(stack_buf.ptr(), 0x4c, ps0_81);
        detail::writeField<f32>(stack_buf.ptr(), 0x50, ps1_82);
        f32 fval_84 = detail::readField<f32>(detail::globalPtr(val_5), 0x8);
        u32 val_85 = detail::readField<u32>(stack_buf.ptr(), 0x50);
        u32 val_86 = detail::readField<u32>(stack_buf.ptr(), 0x4c);
        f32 fval_87 = static_cast<f32>(static_cast<f64>(fval_84) + static_cast<f64>(fval_83));
        detail::writeField<u32>(stack_buf.ptr(), 0x28, val_86);
        detail::writeField<u32>(stack_buf.ptr(), 0x2c, val_85);
        detail::writeField<f32>(stack_buf.ptr(), 0x54, fval_87);
        u32 val_88 = detail::readField<u32>(stack_buf.ptr(), 0x54);
        f32 fval_89 = detail::readField<f32>(stack_buf.ptr(), 0x28);
        detail::writeField<u32>(stack_buf.ptr(), 0x30, val_88);
        detail::writeField<f32>(detail::globalPtr(val_5), 0xc, fval_89);
        f32 fval_90 = detail::readField<f32>(stack_buf.ptr(), 0x2c);
        detail::writeField<f32>(detail::globalPtr(val_5), 0x10, fval_90);
        f32 fval_91 = detail::readField<f32>(stack_buf.ptr(), 0x30);
        detail::writeField<f32>(detail::globalPtr(val_5), 0x14, fval_91);
        f32 fval_92 = detail::readField<f32>(param_p0, 0x70);
        f32 fval_93 = detail::readField<f32>(param_p0, 0xb4);
        f32 fval_94 = static_cast<f32>(std::fma(static_cast<f64>(fval_92), static_cast<f64>(mfv_6),
                                                static_cast<f64>(fval_93)));
        detail::writeField<f32>(detail::globalPtr(val_5), 0x24, fval_94);
        f32 fval_95 = detail::readField<f32>(param_p0, 0x74);
        f32 fval_96 = static_cast<f32>(static_cast<f64>(fval_95) * static_cast<f64>(mfv_6));
        detail::writeField<f32>(detail::globalPtr(val_5), 0x28, fval_96);
        mval_2 = res_76;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_2);
}
BOTW_EXPORT(0x02bfa460, &action_helper_02bfa460);

ksys::act::ai::ActionBase* action_helper_02bfaaa8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bfaaa8, &action_helper_02bfaaa8);

ksys::act::ai::ActionBase* action_helper_02bfaab4() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02bfaab4, &action_helper_02bfaab4);

ksys::act::ai::ActionBase* action_helper_02bfaabc() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02bfaabc, &action_helper_02bfaabc);

ksys::act::ai::ActionBase* action_helper_02c5f498(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10513ba0u, 0.0f);
    u32 val_1 = (0x10510000u + 0x3ba0u);
    detail::writeGuest<f32>(0x10513b94u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10513b9cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10513b90u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10513b98u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513bc0u, 0.5f);
    u32 val_2 = (0x10510000u + 0x3bc0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10513b9du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10513bb0u, 0.0f);
    u32 val_3 = (0x10510000u + 0x3bb0u);
    detail::writeGuest<f32>(0x10513bdcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513becu, 1.0f);
    detail::writeGuest<f32>(0x10513c14u, 0.0f);
    detail::writeGuest<f32>(0x10513c10u, 1.0f);
    detail::writeGuest<f32>(0x10513bfcu, 0.5f);
    detail::writeGuest<u32>(0x10513b8cu, 0x0u);
    detail::writeGuest<f32>(0x10513c18u, 0.0f);
    detail::writeGuest<f32>(0x10513c1cu, 0.5f);
    detail::writeGuest<f32>(0x10513c40u, 0.0f);
    u32 val_4 = (0x10510000u + 0x3c40u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513bf0u, 1.0f);
    detail::writeGuest<f32>(0x10513be8u, 1.0f);
    detail::writeGuest<f32>(0x10513c50u, 0.0f);
    u32 val_5 = (0x10510000u + 0x3c50u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513c24u, 1.0f);
    detail::writeGuest<f32>(0x10513c28u, 0.0f);
    detail::writeGuest<f32>(0x10513bf4u, 1.0f);
    detail::writeGuest<f32>(0x10513bf8u, 1.0f);
    detail::writeGuest<f32>(0x10513be0u, 1.0f);
    detail::writeGuest<f32>(0x10513be4u, 1.0f);
    detail::writeGuest<f32>(0x10513bd8u, 0.5f);
    detail::writeGuest<f32>(0x10513c2cu, 1.0f);
    detail::writeGuest<f32>(0x10513bd4u, 0.5f);
    detail::writeGuest<f32>(0x10513c0cu, 1.0f);
    detail::writeGuest<f32>(0x10513c00u, 1.0f);
    detail::writeGuest<f32>(0x10513c08u, 0.0f);
    detail::writeGuest<f32>(0x10513c20u, 0.0f);
    detail::writeGuest<f32>(0x10513c04u, 0.0f);
    detail::writeGuest<f32>(0x10513c30u, 0.0f);
    u32 val_6 = (0x10510000u + 0x3c30u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10513c60u, 1.0f);
    u32 val_7 = (0x10510000u + 0x3c60u);
    detail::writeGuest<f32>(0x10513bd0u, 0.5f);
    detail::writeGuest<f32>(0x10513cacu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513cb8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513cc0u, 0.0f);
    u32 val_8 = (0x10510000u + 0x3cc0u);
    detail::writeGuest<f32>(0x10513c9cu, 0.5f);
    detail::writeGuest<f32>(0x10513cd8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10513c90u, 1.0f);
    detail::writeGuest<f32>(0x10513c94u, 0.0f);
    detail::writeGuest<f32>(0x10513c98u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10513cd4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10513cd0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10513cb4u, 1.0f);
    detail::writeGuest<f32>(0x10513cb0u, 0.0f);
    detail::writeGuest<f32>(0x10513cbcu, 0.5f);
    detail::writeGuest<f32>(0x10513c7cu, 0.5f);
    detail::writeGuest<f32>(0x10513c70u, 1.0f);
    detail::writeGuest<f32>(0x10513c74u, 1.0f);
    detail::writeGuest<f32>(0x10513c78u, 0.0f);
    detail::writeGuest<f32>(0x10513ca8u, 1.0f);
    detail::writeGuest<f32>(0x10513ca4u, 1.0f);
    detail::writeGuest<f32>(0x10513ca0u, 0.0f);
    detail::writeGuest<f32>(0x10513c8cu, 1.0f);
    detail::writeGuest<f32>(0x10513c80u, 1.0f);
    detail::writeGuest<f32>(0x10513c88u, 1.0f);
    detail::writeGuest<f32>(0x10513c84u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c5f498, &action_helper_02c5f498);

ksys::act::ai::ActionBase* action_helper_02c5f760(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c5f760, &action_helper_02c5f760);

ksys::act::ai::ActionBase* action_helper_02c60184(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10513d00u, 0.0f);
    u32 val_1 = (0x10510000u + 0x3d00u);
    detail::writeGuest<f32>(0x10513cf4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10513cfcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10513cf0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10513cf8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513d20u, 0.5f);
    u32 val_2 = (0x10510000u + 0x3d20u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10513cfdu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10513d10u, 0.0f);
    u32 val_3 = (0x10510000u + 0x3d10u);
    detail::writeGuest<f32>(0x10513d3cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513d4cu, 1.0f);
    detail::writeGuest<f32>(0x10513d74u, 0.0f);
    detail::writeGuest<f32>(0x10513d70u, 1.0f);
    detail::writeGuest<f32>(0x10513d5cu, 0.5f);
    detail::writeGuest<u32>(0x10513cecu, 0x0u);
    detail::writeGuest<f32>(0x10513d78u, 0.0f);
    detail::writeGuest<f32>(0x10513d7cu, 0.5f);
    detail::writeGuest<f32>(0x10513da0u, 0.0f);
    u32 val_4 = (0x10510000u + 0x3da0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513d50u, 1.0f);
    detail::writeGuest<f32>(0x10513d48u, 1.0f);
    detail::writeGuest<f32>(0x10513db0u, 0.0f);
    u32 val_5 = (0x10510000u + 0x3db0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513d84u, 1.0f);
    detail::writeGuest<f32>(0x10513d88u, 0.0f);
    detail::writeGuest<f32>(0x10513d54u, 1.0f);
    detail::writeGuest<f32>(0x10513d58u, 1.0f);
    detail::writeGuest<f32>(0x10513d40u, 1.0f);
    detail::writeGuest<f32>(0x10513d44u, 1.0f);
    detail::writeGuest<f32>(0x10513d38u, 0.5f);
    detail::writeGuest<f32>(0x10513d8cu, 1.0f);
    detail::writeGuest<f32>(0x10513d34u, 0.5f);
    detail::writeGuest<f32>(0x10513d6cu, 1.0f);
    detail::writeGuest<f32>(0x10513d60u, 1.0f);
    detail::writeGuest<f32>(0x10513d68u, 0.0f);
    detail::writeGuest<f32>(0x10513d80u, 0.0f);
    detail::writeGuest<f32>(0x10513d64u, 0.0f);
    detail::writeGuest<f32>(0x10513d90u, 0.0f);
    u32 val_6 = (0x10510000u + 0x3d90u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10513dc0u, 1.0f);
    u32 val_7 = (0x10510000u + 0x3dc0u);
    detail::writeGuest<f32>(0x10513d30u, 0.5f);
    detail::writeGuest<f32>(0x10513e0cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513e18u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513e20u, 0.0f);
    u32 val_8 = (0x10510000u + 0x3e20u);
    detail::writeGuest<f32>(0x10513dfcu, 0.5f);
    detail::writeGuest<f32>(0x10513e38u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10513df0u, 1.0f);
    detail::writeGuest<f32>(0x10513df4u, 0.0f);
    detail::writeGuest<f32>(0x10513df8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10513e34u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10513e30u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10513e14u, 1.0f);
    detail::writeGuest<f32>(0x10513e10u, 0.0f);
    detail::writeGuest<f32>(0x10513e1cu, 0.5f);
    detail::writeGuest<f32>(0x10513ddcu, 0.5f);
    detail::writeGuest<f32>(0x10513dd0u, 1.0f);
    detail::writeGuest<f32>(0x10513dd4u, 1.0f);
    detail::writeGuest<f32>(0x10513dd8u, 0.0f);
    detail::writeGuest<f32>(0x10513e08u, 1.0f);
    detail::writeGuest<f32>(0x10513e04u, 1.0f);
    detail::writeGuest<f32>(0x10513e00u, 0.0f);
    detail::writeGuest<f32>(0x10513decu, 1.0f);
    detail::writeGuest<f32>(0x10513de0u, 1.0f);
    detail::writeGuest<f32>(0x10513de8u, 1.0f);
    detail::writeGuest<f32>(0x10513de4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c60184, &action_helper_02c60184);

ksys::act::ai::ActionBase* action_helper_02c6114c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10513e50u, 0.0f);
    u32 val_1 = (0x10510000u + 0x3e50u);
    detail::writeGuest<f32>(0x10513e44u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10513e4cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10513e40u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10513e48u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513e70u, 0.5f);
    u32 val_2 = (0x10510000u + 0x3e70u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10513e4du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10513e60u, 0.0f);
    u32 val_3 = (0x10510000u + 0x3e60u);
    detail::writeGuest<f32>(0x10513e8cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513e9cu, 1.0f);
    detail::writeGuest<f32>(0x10513ec4u, 0.0f);
    detail::writeGuest<f32>(0x10513ec0u, 1.0f);
    detail::writeGuest<f32>(0x10513eacu, 0.5f);
    detail::writeGuest<u32>(0x10513e3cu, 0x0u);
    detail::writeGuest<f32>(0x10513ec8u, 0.0f);
    detail::writeGuest<f32>(0x10513eccu, 0.5f);
    detail::writeGuest<f32>(0x10513ef0u, 0.0f);
    u32 val_4 = (0x10510000u + 0x3ef0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513ea0u, 1.0f);
    detail::writeGuest<f32>(0x10513e98u, 1.0f);
    detail::writeGuest<f32>(0x10513f00u, 0.0f);
    u32 val_5 = (0x10510000u + 0x3f00u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513ed4u, 1.0f);
    detail::writeGuest<f32>(0x10513ed8u, 0.0f);
    detail::writeGuest<f32>(0x10513ea4u, 1.0f);
    detail::writeGuest<f32>(0x10513ea8u, 1.0f);
    detail::writeGuest<f32>(0x10513e90u, 1.0f);
    detail::writeGuest<f32>(0x10513e94u, 1.0f);
    detail::writeGuest<f32>(0x10513e88u, 0.5f);
    detail::writeGuest<f32>(0x10513edcu, 1.0f);
    detail::writeGuest<f32>(0x10513e84u, 0.5f);
    detail::writeGuest<f32>(0x10513ebcu, 1.0f);
    detail::writeGuest<f32>(0x10513eb0u, 1.0f);
    detail::writeGuest<f32>(0x10513eb8u, 0.0f);
    detail::writeGuest<f32>(0x10513ed0u, 0.0f);
    detail::writeGuest<f32>(0x10513eb4u, 0.0f);
    detail::writeGuest<f32>(0x10513ee0u, 0.0f);
    u32 val_6 = (0x10510000u + 0x3ee0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10513f10u, 1.0f);
    u32 val_7 = (0x10510000u + 0x3f10u);
    detail::writeGuest<f32>(0x10513e80u, 0.5f);
    detail::writeGuest<f32>(0x10513f5cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513f68u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513f70u, 0.0f);
    u32 val_8 = (0x10510000u + 0x3f70u);
    detail::writeGuest<f32>(0x10513f4cu, 0.5f);
    detail::writeGuest<f32>(0x10513f88u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10513f40u, 1.0f);
    detail::writeGuest<f32>(0x10513f44u, 0.0f);
    detail::writeGuest<f32>(0x10513f48u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10513f84u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10513f80u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10513f64u, 1.0f);
    detail::writeGuest<f32>(0x10513f60u, 0.0f);
    detail::writeGuest<f32>(0x10513f6cu, 0.5f);
    detail::writeGuest<f32>(0x10513f2cu, 0.5f);
    detail::writeGuest<f32>(0x10513f20u, 1.0f);
    detail::writeGuest<f32>(0x10513f24u, 1.0f);
    detail::writeGuest<f32>(0x10513f28u, 0.0f);
    detail::writeGuest<f32>(0x10513f58u, 1.0f);
    detail::writeGuest<f32>(0x10513f54u, 1.0f);
    detail::writeGuest<f32>(0x10513f50u, 0.0f);
    detail::writeGuest<f32>(0x10513f3cu, 1.0f);
    detail::writeGuest<f32>(0x10513f30u, 1.0f);
    detail::writeGuest<f32>(0x10513f38u, 1.0f);
    detail::writeGuest<f32>(0x10513f34u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6114c, &action_helper_02c6114c);

ksys::act::ai::ActionBase* action_helper_02c61d5c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10513fa0u, 0.0f);
    u32 val_1 = (0x10510000u + 0x3fa0u);
    detail::writeGuest<f32>(0x10513f94u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10513f9cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10513f90u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10513f98u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513fc0u, 0.5f);
    u32 val_2 = (0x10510000u + 0x3fc0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10513f9du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10513fb0u, 0.0f);
    u32 val_3 = (0x10510000u + 0x3fb0u);
    detail::writeGuest<f32>(0x10513fdcu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10513fecu, 1.0f);
    detail::writeGuest<f32>(0x10514014u, 0.0f);
    detail::writeGuest<f32>(0x10514010u, 1.0f);
    detail::writeGuest<f32>(0x10513ffcu, 0.5f);
    detail::writeGuest<u32>(0x10513f8cu, 0x0u);
    detail::writeGuest<f32>(0x10514018u, 0.0f);
    detail::writeGuest<f32>(0x1051401cu, 0.5f);
    detail::writeGuest<f32>(0x10514040u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4040u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10513ff0u, 1.0f);
    detail::writeGuest<f32>(0x10513fe8u, 1.0f);
    detail::writeGuest<f32>(0x10514050u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4050u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514024u, 1.0f);
    detail::writeGuest<f32>(0x10514028u, 0.0f);
    detail::writeGuest<f32>(0x10513ff4u, 1.0f);
    detail::writeGuest<f32>(0x10513ff8u, 1.0f);
    detail::writeGuest<f32>(0x10513fe0u, 1.0f);
    detail::writeGuest<f32>(0x10513fe4u, 1.0f);
    detail::writeGuest<f32>(0x10513fd8u, 0.5f);
    detail::writeGuest<f32>(0x1051402cu, 1.0f);
    detail::writeGuest<f32>(0x10513fd4u, 0.5f);
    detail::writeGuest<f32>(0x1051400cu, 1.0f);
    detail::writeGuest<f32>(0x10514000u, 1.0f);
    detail::writeGuest<f32>(0x10514008u, 0.0f);
    detail::writeGuest<f32>(0x10514020u, 0.0f);
    detail::writeGuest<f32>(0x10514004u, 0.0f);
    detail::writeGuest<f32>(0x10514030u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4030u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514060u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4060u);
    detail::writeGuest<f32>(0x10513fd0u, 0.5f);
    detail::writeGuest<f32>(0x105140acu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105140b8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105140c0u, 0.0f);
    u32 val_8 = (0x10510000u + 0x40c0u);
    detail::writeGuest<f32>(0x1051409cu, 0.5f);
    detail::writeGuest<f32>(0x105140d8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514090u, 1.0f);
    detail::writeGuest<f32>(0x10514094u, 0.0f);
    detail::writeGuest<f32>(0x10514098u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105140d4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105140d0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105140b4u, 1.0f);
    detail::writeGuest<f32>(0x105140b0u, 0.0f);
    detail::writeGuest<f32>(0x105140bcu, 0.5f);
    detail::writeGuest<f32>(0x1051407cu, 0.5f);
    detail::writeGuest<f32>(0x10514070u, 1.0f);
    detail::writeGuest<f32>(0x10514074u, 1.0f);
    detail::writeGuest<f32>(0x10514078u, 0.0f);
    detail::writeGuest<f32>(0x105140a8u, 1.0f);
    detail::writeGuest<f32>(0x105140a4u, 1.0f);
    detail::writeGuest<f32>(0x105140a0u, 0.0f);
    detail::writeGuest<f32>(0x1051408cu, 1.0f);
    detail::writeGuest<f32>(0x10514080u, 1.0f);
    detail::writeGuest<f32>(0x10514088u, 1.0f);
    detail::writeGuest<f32>(0x10514084u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c61d5c, &action_helper_02c61d5c);

ksys::act::ai::ActionBase* action_helper_02c633f4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105140f0u, 0.0f);
    u32 val_1 = (0x10510000u + 0x40f0u);
    detail::writeGuest<f32>(0x105140e4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105140ecu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105140e0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105140e8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514110u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4110u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105140edu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514100u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4100u);
    detail::writeGuest<f32>(0x1051412cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051413cu, 1.0f);
    detail::writeGuest<f32>(0x10514164u, 0.0f);
    detail::writeGuest<f32>(0x10514160u, 1.0f);
    detail::writeGuest<f32>(0x1051414cu, 0.5f);
    detail::writeGuest<u32>(0x105140dcu, 0x0u);
    detail::writeGuest<f32>(0x10514168u, 0.0f);
    detail::writeGuest<f32>(0x1051416cu, 0.5f);
    detail::writeGuest<f32>(0x10514190u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4190u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514140u, 1.0f);
    detail::writeGuest<f32>(0x10514138u, 1.0f);
    detail::writeGuest<f32>(0x105141a0u, 0.0f);
    u32 val_5 = (0x10510000u + 0x41a0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514174u, 1.0f);
    detail::writeGuest<f32>(0x10514178u, 0.0f);
    detail::writeGuest<f32>(0x10514144u, 1.0f);
    detail::writeGuest<f32>(0x10514148u, 1.0f);
    detail::writeGuest<f32>(0x10514130u, 1.0f);
    detail::writeGuest<f32>(0x10514134u, 1.0f);
    detail::writeGuest<f32>(0x10514128u, 0.5f);
    detail::writeGuest<f32>(0x1051417cu, 1.0f);
    detail::writeGuest<f32>(0x10514124u, 0.5f);
    detail::writeGuest<f32>(0x1051415cu, 1.0f);
    detail::writeGuest<f32>(0x10514150u, 1.0f);
    detail::writeGuest<f32>(0x10514158u, 0.0f);
    detail::writeGuest<f32>(0x10514170u, 0.0f);
    detail::writeGuest<f32>(0x10514154u, 0.0f);
    detail::writeGuest<f32>(0x10514180u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4180u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105141b0u, 1.0f);
    u32 val_7 = (0x10510000u + 0x41b0u);
    detail::writeGuest<f32>(0x10514120u, 0.5f);
    detail::writeGuest<f32>(0x105141fcu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514208u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514210u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4210u);
    detail::writeGuest<f32>(0x105141ecu, 0.5f);
    detail::writeGuest<f32>(0x10514228u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105141e0u, 1.0f);
    detail::writeGuest<f32>(0x105141e4u, 0.0f);
    detail::writeGuest<f32>(0x105141e8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514224u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514220u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514204u, 1.0f);
    detail::writeGuest<f32>(0x10514200u, 0.0f);
    detail::writeGuest<f32>(0x1051420cu, 0.5f);
    detail::writeGuest<f32>(0x105141ccu, 0.5f);
    detail::writeGuest<f32>(0x105141c0u, 1.0f);
    detail::writeGuest<f32>(0x105141c4u, 1.0f);
    detail::writeGuest<f32>(0x105141c8u, 0.0f);
    detail::writeGuest<f32>(0x105141f8u, 1.0f);
    detail::writeGuest<f32>(0x105141f4u, 1.0f);
    detail::writeGuest<f32>(0x105141f0u, 0.0f);
    detail::writeGuest<f32>(0x105141dcu, 1.0f);
    detail::writeGuest<f32>(0x105141d0u, 1.0f);
    detail::writeGuest<f32>(0x105141d8u, 1.0f);
    detail::writeGuest<f32>(0x105141d4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c633f4, &action_helper_02c633f4);

ksys::act::ai::ActionBase* action_helper_02c63ea8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514240u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4240u);
    detail::writeGuest<f32>(0x10514234u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051423cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514230u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514238u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514260u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4260u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051423du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514250u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4250u);
    detail::writeGuest<f32>(0x1051427cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051428cu, 1.0f);
    detail::writeGuest<f32>(0x105142b4u, 0.0f);
    detail::writeGuest<f32>(0x105142b0u, 1.0f);
    detail::writeGuest<f32>(0x1051429cu, 0.5f);
    detail::writeGuest<u32>(0x1051422cu, 0x0u);
    detail::writeGuest<f32>(0x105142b8u, 0.0f);
    detail::writeGuest<f32>(0x105142bcu, 0.5f);
    detail::writeGuest<f32>(0x105142e0u, 0.0f);
    u32 val_4 = (0x10510000u + 0x42e0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514290u, 1.0f);
    detail::writeGuest<f32>(0x10514288u, 1.0f);
    detail::writeGuest<f32>(0x105142f0u, 0.0f);
    u32 val_5 = (0x10510000u + 0x42f0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105142c4u, 1.0f);
    detail::writeGuest<f32>(0x105142c8u, 0.0f);
    detail::writeGuest<f32>(0x10514294u, 1.0f);
    detail::writeGuest<f32>(0x10514298u, 1.0f);
    detail::writeGuest<f32>(0x10514280u, 1.0f);
    detail::writeGuest<f32>(0x10514284u, 1.0f);
    detail::writeGuest<f32>(0x10514278u, 0.5f);
    detail::writeGuest<f32>(0x105142ccu, 1.0f);
    detail::writeGuest<f32>(0x10514274u, 0.5f);
    detail::writeGuest<f32>(0x105142acu, 1.0f);
    detail::writeGuest<f32>(0x105142a0u, 1.0f);
    detail::writeGuest<f32>(0x105142a8u, 0.0f);
    detail::writeGuest<f32>(0x105142c0u, 0.0f);
    detail::writeGuest<f32>(0x105142a4u, 0.0f);
    detail::writeGuest<f32>(0x105142d0u, 0.0f);
    u32 val_6 = (0x10510000u + 0x42d0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514300u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4300u);
    detail::writeGuest<f32>(0x10514270u, 0.5f);
    detail::writeGuest<f32>(0x1051434cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514358u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514360u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4360u);
    detail::writeGuest<f32>(0x1051433cu, 0.5f);
    detail::writeGuest<f32>(0x10514378u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514330u, 1.0f);
    detail::writeGuest<f32>(0x10514334u, 0.0f);
    detail::writeGuest<f32>(0x10514338u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514374u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514370u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514354u, 1.0f);
    detail::writeGuest<f32>(0x10514350u, 0.0f);
    detail::writeGuest<f32>(0x1051435cu, 0.5f);
    detail::writeGuest<f32>(0x1051431cu, 0.5f);
    detail::writeGuest<f32>(0x10514310u, 1.0f);
    detail::writeGuest<f32>(0x10514314u, 1.0f);
    detail::writeGuest<f32>(0x10514318u, 0.0f);
    detail::writeGuest<f32>(0x10514348u, 1.0f);
    detail::writeGuest<f32>(0x10514344u, 1.0f);
    detail::writeGuest<f32>(0x10514340u, 0.0f);
    detail::writeGuest<f32>(0x1051432cu, 1.0f);
    detail::writeGuest<f32>(0x10514320u, 1.0f);
    detail::writeGuest<f32>(0x10514328u, 1.0f);
    detail::writeGuest<f32>(0x10514324u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c63ea8, &action_helper_02c63ea8);

ksys::act::ai::ActionBase* action_helper_02c6451c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514390u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4390u);
    detail::writeGuest<f32>(0x10514384u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051438cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514380u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514388u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105143b0u, 0.5f);
    u32 val_2 = (0x10510000u + 0x43b0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051438du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105143a0u, 0.0f);
    u32 val_3 = (0x10510000u + 0x43a0u);
    detail::writeGuest<f32>(0x105143ccu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105143dcu, 1.0f);
    detail::writeGuest<f32>(0x10514404u, 0.0f);
    detail::writeGuest<f32>(0x10514400u, 1.0f);
    detail::writeGuest<f32>(0x105143ecu, 0.5f);
    detail::writeGuest<u32>(0x1051437cu, 0x0u);
    detail::writeGuest<f32>(0x10514408u, 0.0f);
    detail::writeGuest<f32>(0x1051440cu, 0.5f);
    detail::writeGuest<f32>(0x10514430u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4430u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105143e0u, 1.0f);
    detail::writeGuest<f32>(0x105143d8u, 1.0f);
    detail::writeGuest<f32>(0x10514440u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4440u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514414u, 1.0f);
    detail::writeGuest<f32>(0x10514418u, 0.0f);
    detail::writeGuest<f32>(0x105143e4u, 1.0f);
    detail::writeGuest<f32>(0x105143e8u, 1.0f);
    detail::writeGuest<f32>(0x105143d0u, 1.0f);
    detail::writeGuest<f32>(0x105143d4u, 1.0f);
    detail::writeGuest<f32>(0x105143c8u, 0.5f);
    detail::writeGuest<f32>(0x1051441cu, 1.0f);
    detail::writeGuest<f32>(0x105143c4u, 0.5f);
    detail::writeGuest<f32>(0x105143fcu, 1.0f);
    detail::writeGuest<f32>(0x105143f0u, 1.0f);
    detail::writeGuest<f32>(0x105143f8u, 0.0f);
    detail::writeGuest<f32>(0x10514410u, 0.0f);
    detail::writeGuest<f32>(0x105143f4u, 0.0f);
    detail::writeGuest<f32>(0x10514420u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4420u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514450u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4450u);
    detail::writeGuest<f32>(0x105143c0u, 0.5f);
    detail::writeGuest<f32>(0x1051449cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105144a8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105144b0u, 0.0f);
    u32 val_8 = (0x10510000u + 0x44b0u);
    detail::writeGuest<f32>(0x1051448cu, 0.5f);
    detail::writeGuest<f32>(0x105144c8u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514480u, 1.0f);
    detail::writeGuest<f32>(0x10514484u, 0.0f);
    detail::writeGuest<f32>(0x10514488u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105144c4u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105144c0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105144a4u, 1.0f);
    detail::writeGuest<f32>(0x105144a0u, 0.0f);
    detail::writeGuest<f32>(0x105144acu, 0.5f);
    detail::writeGuest<f32>(0x1051446cu, 0.5f);
    detail::writeGuest<f32>(0x10514460u, 1.0f);
    detail::writeGuest<f32>(0x10514464u, 1.0f);
    detail::writeGuest<f32>(0x10514468u, 0.0f);
    detail::writeGuest<f32>(0x10514498u, 1.0f);
    detail::writeGuest<f32>(0x10514494u, 1.0f);
    detail::writeGuest<f32>(0x10514490u, 0.0f);
    detail::writeGuest<f32>(0x1051447cu, 1.0f);
    detail::writeGuest<f32>(0x10514470u, 1.0f);
    detail::writeGuest<f32>(0x10514478u, 1.0f);
    detail::writeGuest<f32>(0x10514474u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6451c, &action_helper_02c6451c);

ksys::act::ai::ActionBase* action_helper_02c64768() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c64768, &action_helper_02c64768);

ksys::act::ai::ActionBase* action_helper_02c64770() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c64770, &action_helper_02c64770);

ksys::act::ai::ActionBase* action_helper_02c64778() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c64778, &action_helper_02c64778);

ksys::act::ai::ActionBase* action_helper_02c64780() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c64780, &action_helper_02c64780);

ksys::act::ai::ActionBase* action_helper_02c6478c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c6478c, &action_helper_02c6478c);

ksys::act::ai::ActionBase* action_helper_02c64794() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c64794, &action_helper_02c64794);

ksys::act::ai::ActionBase* action_helper_02c6479c() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c6479c, &action_helper_02c6479c);

ksys::act::ai::ActionBase* action_helper_02c647a8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c647a8, &action_helper_02c647a8);

ksys::act::ai::ActionBase* action_helper_02c647b0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c647b0, &action_helper_02c647b0);

ksys::act::ai::ActionBase* action_helper_02c647b8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c647b8, &action_helper_02c647b8);

ksys::act::ai::ActionBase* action_helper_02c647c0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c647c0, &action_helper_02c647c0);

ksys::act::ai::ActionBase* action_helper_02c647e0() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c647e0, &action_helper_02c647e0);

ksys::act::ai::ActionBase* action_helper_02c647e8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c647e8, &action_helper_02c647e8);

ksys::act::ai::ActionBase* action_helper_02c647f0(u32 param_u0, u32 param_u1, u32 param_u2,
                                                  u32 param_u3, u32 param_u4, u32 param_u5,
                                                  void* param_p6, void* param_p7) {
    (void)param_u0;
    (void)param_u2;
    (void)param_u3;
    (void)param_u4;
    (void)param_u5;
    (void)param_p6;
    (void)param_p7;
    u32 gval_1 = detail::readGlobal<u32>(0x1048999cu);
    if (!(!((static_cast<s32>(gval_1) == 0)))) {
        detail::writeGuest<u32>(0x1048999cu, 0x1u);
        detail::writeGuest<u32>(0x104899a0u, 0x101c8c34u);
    }
    if (!((param_u1 == 0x104899a0u))) {
        u32 gval_2 = detail::readGlobal<u32>(0x10487130u);
        if (!(!((static_cast<s32>(gval_2) == 0)))) {
            detail::writeGuest<u32>(0x10487130u, 0x1u);
            detail::writeGuest<u32>(0x10487158u, 0x101c8c24u);
        }
        u32 mval_3 = 0u;
        if (!((param_u1 == 0x10487158u))) {
            u32 gval_4 = detail::readGlobal<u32>(0x10485ed4u);
            u32 val_5 = (0x10480000u + 0x5ed4u);
            if (!(!((static_cast<s32>(gval_4) == 0)))) {
                detail::writeField<u32>(detail::globalPtr(val_5), 0x0, 0x1u);
                detail::writeGuest<u32>(0x10486d3cu, 0x101c8c14u);
            }
            u32 mval_6 = 0u;
            if (!((param_u1 == 0x10486d3cu))) {
                u32 gval_7 = detail::readGlobal<u32>(0x10485ed0u);
                u32 val_8 = (0x10480000u + 0x5ed0u);
                if (!(!((static_cast<s32>(gval_7) == 0)))) {
                    u32 val_9 = (0x101d0000u + 0xffff8c04u);
                    detail::writeField<u32>(detail::globalPtr(val_8), 0x0, 0x1u);
                    detail::writeGuest<u32>(0x10486d38u, val_9);
                }
                u32 val_10 = (param_u1 ^ 0x10486d38u);
                u32 val_11 = detail::countLeadingZeros(val_10);
                u32 val_12 = ((val_11 >> 5u) & 0xffu);
                mval_6 = val_12;
            } else {
                mval_6 = 0x1u;
            }
            mval_3 = mval_6;
        } else {
            mval_3 = 0x1u;
        }
        u32 val_13 = (mval_3 & 0xffu);
        return detail::globalPtr<ksys::act::ai::ActionBase>(val_13);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    }
}
BOTW_EXPORT(0x02c647f0, &action_helper_02c647f0);

ksys::act::ai::ActionBase* action_helper_02c64c80(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105144e0u, 0.0f);
    u32 val_1 = (0x10510000u + 0x44e0u);
    detail::writeGuest<f32>(0x105144d4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105144dcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105144d0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105144d8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514500u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4500u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105144ddu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105144f0u, 0.0f);
    u32 val_3 = (0x10510000u + 0x44f0u);
    detail::writeGuest<f32>(0x1051451cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051452cu, 1.0f);
    detail::writeGuest<f32>(0x10514554u, 0.0f);
    detail::writeGuest<f32>(0x10514550u, 1.0f);
    detail::writeGuest<f32>(0x1051453cu, 0.5f);
    detail::writeGuest<u32>(0x105144ccu, 0x0u);
    detail::writeGuest<f32>(0x10514558u, 0.0f);
    detail::writeGuest<f32>(0x1051455cu, 0.5f);
    detail::writeGuest<f32>(0x10514580u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4580u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514530u, 1.0f);
    detail::writeGuest<f32>(0x10514528u, 1.0f);
    detail::writeGuest<f32>(0x10514590u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4590u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514564u, 1.0f);
    detail::writeGuest<f32>(0x10514568u, 0.0f);
    detail::writeGuest<f32>(0x10514534u, 1.0f);
    detail::writeGuest<f32>(0x10514538u, 1.0f);
    detail::writeGuest<f32>(0x10514520u, 1.0f);
    detail::writeGuest<f32>(0x10514524u, 1.0f);
    detail::writeGuest<f32>(0x10514518u, 0.5f);
    detail::writeGuest<f32>(0x1051456cu, 1.0f);
    detail::writeGuest<f32>(0x10514514u, 0.5f);
    detail::writeGuest<f32>(0x1051454cu, 1.0f);
    detail::writeGuest<f32>(0x10514540u, 1.0f);
    detail::writeGuest<f32>(0x10514548u, 0.0f);
    detail::writeGuest<f32>(0x10514560u, 0.0f);
    detail::writeGuest<f32>(0x10514544u, 0.0f);
    detail::writeGuest<f32>(0x10514570u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4570u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105145a0u, 1.0f);
    u32 val_7 = (0x10510000u + 0x45a0u);
    detail::writeGuest<f32>(0x10514510u, 0.5f);
    detail::writeGuest<f32>(0x105145ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105145f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514600u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4600u);
    detail::writeGuest<f32>(0x105145dcu, 0.5f);
    detail::writeGuest<f32>(0x10514618u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105145d0u, 1.0f);
    detail::writeGuest<f32>(0x105145d4u, 0.0f);
    detail::writeGuest<f32>(0x105145d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514614u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514610u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105145f4u, 1.0f);
    detail::writeGuest<f32>(0x105145f0u, 0.0f);
    detail::writeGuest<f32>(0x105145fcu, 0.5f);
    detail::writeGuest<f32>(0x105145bcu, 0.5f);
    detail::writeGuest<f32>(0x105145b0u, 1.0f);
    detail::writeGuest<f32>(0x105145b4u, 1.0f);
    detail::writeGuest<f32>(0x105145b8u, 0.0f);
    detail::writeGuest<f32>(0x105145e8u, 1.0f);
    detail::writeGuest<f32>(0x105145e4u, 1.0f);
    detail::writeGuest<f32>(0x105145e0u, 0.0f);
    detail::writeGuest<f32>(0x105145ccu, 1.0f);
    detail::writeGuest<f32>(0x105145c0u, 1.0f);
    detail::writeGuest<f32>(0x105145c8u, 1.0f);
    detail::writeGuest<f32>(0x105145c4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c64c80, &action_helper_02c64c80);

ksys::act::ai::ActionBase* action_helper_02c651bc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514630u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4630u);
    detail::writeGuest<f32>(0x10514624u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051462cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514620u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514628u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514650u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4650u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051462du, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514640u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4640u);
    detail::writeGuest<f32>(0x1051466cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051467cu, 1.0f);
    detail::writeGuest<f32>(0x105146a4u, 0.0f);
    detail::writeGuest<f32>(0x105146a0u, 1.0f);
    detail::writeGuest<f32>(0x1051468cu, 0.5f);
    detail::writeGuest<u32>(0x1051461cu, 0x0u);
    detail::writeGuest<f32>(0x105146a8u, 0.0f);
    detail::writeGuest<f32>(0x105146acu, 0.5f);
    detail::writeGuest<f32>(0x105146d0u, 0.0f);
    u32 val_4 = (0x10510000u + 0x46d0u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514680u, 1.0f);
    detail::writeGuest<f32>(0x10514678u, 1.0f);
    detail::writeGuest<f32>(0x105146e0u, 0.0f);
    u32 val_5 = (0x10510000u + 0x46e0u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105146b4u, 1.0f);
    detail::writeGuest<f32>(0x105146b8u, 0.0f);
    detail::writeGuest<f32>(0x10514684u, 1.0f);
    detail::writeGuest<f32>(0x10514688u, 1.0f);
    detail::writeGuest<f32>(0x10514670u, 1.0f);
    detail::writeGuest<f32>(0x10514674u, 1.0f);
    detail::writeGuest<f32>(0x10514668u, 0.5f);
    detail::writeGuest<f32>(0x105146bcu, 1.0f);
    detail::writeGuest<f32>(0x10514664u, 0.5f);
    detail::writeGuest<f32>(0x1051469cu, 1.0f);
    detail::writeGuest<f32>(0x10514690u, 1.0f);
    detail::writeGuest<f32>(0x10514698u, 0.0f);
    detail::writeGuest<f32>(0x105146b0u, 0.0f);
    detail::writeGuest<f32>(0x10514694u, 0.0f);
    detail::writeGuest<f32>(0x105146c0u, 0.0f);
    u32 val_6 = (0x10510000u + 0x46c0u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105146f0u, 1.0f);
    u32 val_7 = (0x10510000u + 0x46f0u);
    detail::writeGuest<f32>(0x10514660u, 0.5f);
    detail::writeGuest<f32>(0x1051473cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514748u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514750u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4750u);
    detail::writeGuest<f32>(0x1051472cu, 0.5f);
    detail::writeGuest<f32>(0x10514768u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514720u, 1.0f);
    detail::writeGuest<f32>(0x10514724u, 0.0f);
    detail::writeGuest<f32>(0x10514728u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514764u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514760u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514744u, 1.0f);
    detail::writeGuest<f32>(0x10514740u, 0.0f);
    detail::writeGuest<f32>(0x1051474cu, 0.5f);
    detail::writeGuest<f32>(0x1051470cu, 0.5f);
    detail::writeGuest<f32>(0x10514700u, 1.0f);
    detail::writeGuest<f32>(0x10514704u, 1.0f);
    detail::writeGuest<f32>(0x10514708u, 0.0f);
    detail::writeGuest<f32>(0x10514738u, 1.0f);
    detail::writeGuest<f32>(0x10514734u, 1.0f);
    detail::writeGuest<f32>(0x10514730u, 0.0f);
    detail::writeGuest<f32>(0x1051471cu, 1.0f);
    detail::writeGuest<f32>(0x10514710u, 1.0f);
    detail::writeGuest<f32>(0x10514718u, 1.0f);
    detail::writeGuest<f32>(0x10514714u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c651bc, &action_helper_02c651bc);

ksys::act::ai::ActionBase* action_helper_02c65938(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514790u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4790u);
    detail::writeGuest<f32>(0x10514784u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051478cu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514780u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514788u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105147b0u, 0.5f);
    u32 val_2 = (0x10510000u + 0x47b0u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051478du, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x105147ccu, 0.5f);
    detail::writeGuest<f32>(0x105147a0u, 0.0f);
    u32 val_3 = (0x10510000u + 0x47a0u);
    detail::writeGuest<f32>(0x105147dcu, 1.0f);
    detail::writeGuest<f32>(0x10514804u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x105147ecu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514800u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x1051476cu, 0x0u);
    detail::writeGuest<f32>(0x105147e0u, 1.0f);
    detail::writeGuest<f32>(0x10514820u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4820u);
    detail::writeGuest<f32>(0x10514814u, 1.0f);
    detail::writeGuest<f32>(0x10514818u, 0.0f);
    detail::writeGuest<f32>(0x1051481cu, 1.0f);
    detail::writeGuest<f32>(0x10514808u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514830u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4830u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x105147e4u, 1.0f);
    detail::writeGuest<f32>(0x105147e8u, 1.0f);
    detail::writeGuest<f32>(0x10514840u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4840u);
    detail::writeGuest<f32>(0x105147d8u, 1.0f);
    detail::writeGuest<f32>(0x1051480cu, 0.5f);
    detail::writeGuest<f32>(0x105147d0u, 1.0f);
    detail::writeGuest<f32>(0x105147d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514810u, 0.0f);
    detail::writeGuest<f32>(0x105147c8u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105147fcu, 1.0f);
    detail::writeGuest<f32>(0x10514850u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4850u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105147c4u, 0.5f);
    detail::writeGuest<f32>(0x105147f0u, 1.0f);
    detail::writeGuest<f32>(0x105147f8u, 0.0f);
    detail::writeGuest<f32>(0x105147f4u, 0.0f);
    detail::writeGuest<f32>(0x1051486cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051489cu, 1.0f);
    detail::writeGuest<f32>(0x105147c0u, 0.5f);
    detail::writeGuest<f32>(0x1051488cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105148b0u, 0.0f);
    u32 val_8 = (0x10510000u + 0x48b0u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051487cu, 1.0f);
    detail::writeGuest<f32>(0x105148a8u, 1.0f);
    detail::writeGuest<u32>(0x10514778u, 0x0u);
    detail::writeGuest<f32>(0x105148c8u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x10514774u, 0x0u);
    detail::writeGuest<f32>(0x105148c4u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x10514770u, 0x0u);
    detail::writeGuest<f32>(0x10514898u, 1.0f);
    detail::writeGuest<f32>(0x105148a4u, 1.0f);
    detail::writeGuest<f32>(0x105148acu, 0.5f);
    detail::writeGuest<f32>(0x10514878u, 1.0f);
    detail::writeGuest<f32>(0x10514874u, 0.0f);
    detail::writeGuest<f32>(0x10514880u, 1.0f);
    detail::writeGuest<f32>(0x10514884u, 0.0f);
    detail::writeGuest<f32>(0x10514888u, 1.0f);
    detail::writeGuest<f32>(0x10514894u, 1.0f);
    detail::writeGuest<f32>(0x10514890u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514860u, 1.0f);
    detail::writeGuest<f32>(0x10514864u, 1.0f);
    detail::writeGuest<f32>(0x10514868u, 0.0f);
    detail::writeGuest<f32>(0x105148c0u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105148a0u, 0.0f);
    detail::writeGuest<u32>(0x1051477cu, 0x0u);
    detail::writeGuest<f32>(0x10514870u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c65938, &action_helper_02c65938);

ksys::act::ai::ActionBase* action_helper_02c65dc0(void* param_p0, void* param_p1) {
    f32 fval_1 = detail::readField<f32>(param_p1, 0x8);
    f32 fval_2 = detail::readField<f32>(param_p1, 0x10);
    f32 fval_3 = detail::readField<f32>(param_p1, 0x4);
    f32 fval_4 = detail::readField<f32>(param_p1, 0x18);
    f32 fval_5 = static_cast<f32>(static_cast<f64>(fval_1) * static_cast<f64>(fval_2));
    f32 fval_6 = detail::readField<f32>(param_p1, 0x14);
    f32 fval_7 = detail::readField<f32>(param_p1, 0x0);
    f32 fval_8 = static_cast<f32>(static_cast<f64>(fval_3) * static_cast<f64>(fval_4));
    f32 fval_9 = detail::readField<f32>(param_p1, 0x20);
    f32 fval_10 = static_cast<f32>(static_cast<f64>(fval_7) * static_cast<f64>(fval_6));
    f32 fval_11 = static_cast<f32>(static_cast<f64>(fval_8) * static_cast<f64>(fval_9));
    f32 fval_12 = detail::readField<f32>(param_p1, 0x28);
    f32 fval_13 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_10), static_cast<f64>(fval_12), static_cast<f64>(fval_11)));
    f32 fval_14 = detail::readField<f32>(param_p1, 0x24);
    f32 fval_15 = static_cast<f32>(static_cast<f64>(fval_9) * static_cast<f64>(fval_6));
    f32 fval_16 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_5), static_cast<f64>(fval_14), static_cast<f64>(fval_13)));
    f32 fval_17 = static_cast<f32>(static_cast<f64>(fval_2) * static_cast<f64>(fval_3));
    f32 fval_18 = static_cast<f32>(-std::fma(static_cast<f64>(fval_15), static_cast<f64>(fval_1),
                                             -(static_cast<f64>(fval_16))));
    f32 fval_19 = static_cast<f32>(static_cast<f64>(fval_7) * static_cast<f64>(fval_14));
    f32 fval_20 = static_cast<f32>(-std::fma(static_cast<f64>(fval_17), static_cast<f64>(fval_12),
                                             -(static_cast<f64>(fval_18))));
    f32 fval_21 = static_cast<f32>(-std::fma(static_cast<f64>(fval_19), static_cast<f64>(fval_4),
                                             -(static_cast<f64>(fval_20))));
    if (!((static_cast<f64>(fval_21) == static_cast<f64>(0.0f)))) {
        f32 fval_22 = static_cast<f32>(static_cast<f64>(fval_9) * static_cast<f64>(fval_4));
        f32 fval_23 = static_cast<f32>(static_cast<f64>(fval_14) * static_cast<f64>(fval_1));
        f32 fval_24 = static_cast<f32>(std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_12),
                                                -(static_cast<f64>(fval_22))));
        f32 fval_25 = static_cast<f32>(std::fma(static_cast<f64>(fval_3), static_cast<f64>(fval_12),
                                                -(static_cast<f64>(fval_23))));
        f32 fval_26 = static_cast<f32>(static_cast<f64>(1.0f) / static_cast<f64>(fval_21));
        f32 fval_27 = static_cast<f32>(static_cast<f64>(fval_25) * static_cast<f64>(fval_26));
        f32 fval_28 = static_cast<f32>(std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_4),
                                                -(static_cast<f64>(fval_5))));
        f32 fval_29 = static_cast<f32>(static_cast<f64>(fval_14) * static_cast<f64>(fval_4));
        f32 fval_30 = static_cast<f32>(-std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_1),
                                                 -(static_cast<f64>(fval_8))));
        f32 fval_31 = static_cast<f32>(std::fma(static_cast<f64>(fval_6), static_cast<f64>(fval_12),
                                                -(static_cast<f64>(fval_29))));
        f32 fval_32 = (-(fval_27));
        f32 fval_33 = static_cast<f32>(static_cast<f64>(fval_30) * static_cast<f64>(fval_26));
        f32 fval_34 = static_cast<f32>(std::fma(static_cast<f64>(fval_2), static_cast<f64>(fval_14),
                                                -(static_cast<f64>(fval_15))));
        detail::writeField<f32>(param_p0, 0x8, fval_33);
        f32 fval_35 = static_cast<f32>(static_cast<f64>(fval_24) * static_cast<f64>(fval_26));
        f32 fval_36 = static_cast<f32>(static_cast<f64>(fval_31) * static_cast<f64>(fval_26));
        f32 fval_37 = (-(fval_35));
        f32 fval_38 = static_cast<f32>(static_cast<f64>(fval_9) * static_cast<f64>(fval_1));
        detail::writeField<f32>(param_p0, 0x10, fval_37);
        f32 fval_39 = static_cast<f32>(static_cast<f64>(fval_34) * static_cast<f64>(fval_26));
        f32 fval_40 = static_cast<f32>(std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_12),
                                                -(static_cast<f64>(fval_38))));
        detail::writeField<f32>(param_p0, 0x2c, 0.0f);
        f32 fval_41 = static_cast<f32>(-std::fma(static_cast<f64>(fval_9), static_cast<f64>(fval_3),
                                                 -(static_cast<f64>(fval_19))));
        detail::writeField<f32>(param_p0, 0xc, 0.0f);
        f32 fval_42 = static_cast<f32>(static_cast<f64>(fval_40) * static_cast<f64>(fval_26));
        detail::writeField<f32>(param_p0, 0x0, fval_36);
        f32 fval_43 = static_cast<f32>(static_cast<f64>(fval_28) * static_cast<f64>(fval_26));
        detail::writeField<f32>(param_p0, 0x4, fval_32);
        f32 fval_44 = static_cast<f32>(static_cast<f64>(fval_41) * static_cast<f64>(fval_26));
        detail::writeField<f32>(param_p0, 0x1c, 0.0f);
        f32 fval_45 = (-(fval_43));
        detail::writeField<f32>(param_p0, 0x20, fval_39);
        f32 fval_46 = static_cast<f32>(static_cast<f64>(fval_10) - static_cast<f64>(fval_17));
        f32 fval_47 = (-(fval_44));
        detail::writeField<f32>(param_p0, 0x14, fval_42);
        f32 fval_48 = static_cast<f32>(static_cast<f64>(fval_46) * static_cast<f64>(fval_26));
        detail::writeField<f32>(param_p0, 0x18, fval_45);
        detail::writeField<f32>(param_p0, 0x24, fval_47);
        detail::writeField<f32>(param_p0, 0x28, fval_48);
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
    } else {
        return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
    }
}
BOTW_EXPORT(0x02c65dc0, &action_helper_02c65dc0);

ksys::act::ai::ActionBase* action_helper_02c662e8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105148e0u, 0.0f);
    u32 val_1 = (0x10510000u + 0x48e0u);
    detail::writeGuest<f32>(0x105148d4u, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105148dcu, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105148d0u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105148d8u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514900u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4900u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105148ddu, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105148f0u, 0.0f);
    u32 val_3 = (0x10510000u + 0x48f0u);
    detail::writeGuest<f32>(0x1051491cu, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051492cu, 1.0f);
    detail::writeGuest<f32>(0x10514954u, 0.0f);
    detail::writeGuest<f32>(0x10514950u, 1.0f);
    detail::writeGuest<f32>(0x1051493cu, 0.5f);
    detail::writeGuest<u32>(0x105148ccu, 0x0u);
    detail::writeGuest<f32>(0x10514958u, 0.0f);
    detail::writeGuest<f32>(0x1051495cu, 0.5f);
    detail::writeGuest<f32>(0x10514980u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4980u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514930u, 1.0f);
    detail::writeGuest<f32>(0x10514928u, 1.0f);
    detail::writeGuest<f32>(0x10514990u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4990u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514964u, 1.0f);
    detail::writeGuest<f32>(0x10514968u, 0.0f);
    detail::writeGuest<f32>(0x10514934u, 1.0f);
    detail::writeGuest<f32>(0x10514938u, 1.0f);
    detail::writeGuest<f32>(0x10514920u, 1.0f);
    detail::writeGuest<f32>(0x10514924u, 1.0f);
    detail::writeGuest<f32>(0x10514918u, 0.5f);
    detail::writeGuest<f32>(0x1051496cu, 1.0f);
    detail::writeGuest<f32>(0x10514914u, 0.5f);
    detail::writeGuest<f32>(0x1051494cu, 1.0f);
    detail::writeGuest<f32>(0x10514940u, 1.0f);
    detail::writeGuest<f32>(0x10514948u, 0.0f);
    detail::writeGuest<f32>(0x10514960u, 0.0f);
    detail::writeGuest<f32>(0x10514944u, 0.0f);
    detail::writeGuest<f32>(0x10514970u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4970u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105149a0u, 1.0f);
    u32 val_7 = (0x10510000u + 0x49a0u);
    detail::writeGuest<f32>(0x10514910u, 0.5f);
    detail::writeGuest<f32>(0x105149ecu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105149f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514a00u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4a00u);
    detail::writeGuest<f32>(0x105149dcu, 0.5f);
    detail::writeGuest<f32>(0x10514a18u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105149d0u, 1.0f);
    detail::writeGuest<f32>(0x105149d4u, 0.0f);
    detail::writeGuest<f32>(0x105149d8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514a14u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514a10u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105149f4u, 1.0f);
    detail::writeGuest<f32>(0x105149f0u, 0.0f);
    detail::writeGuest<f32>(0x105149fcu, 0.5f);
    detail::writeGuest<f32>(0x105149bcu, 0.5f);
    detail::writeGuest<f32>(0x105149b0u, 1.0f);
    detail::writeGuest<f32>(0x105149b4u, 1.0f);
    detail::writeGuest<f32>(0x105149b8u, 0.0f);
    detail::writeGuest<f32>(0x105149e8u, 1.0f);
    detail::writeGuest<f32>(0x105149e4u, 1.0f);
    detail::writeGuest<f32>(0x105149e0u, 0.0f);
    detail::writeGuest<f32>(0x105149ccu, 1.0f);
    detail::writeGuest<f32>(0x105149c0u, 1.0f);
    detail::writeGuest<f32>(0x105149c8u, 1.0f);
    detail::writeGuest<f32>(0x105149c4u, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c662e8, &action_helper_02c662e8);

ksys::act::ai::ActionBase* action_helper_02c67c38(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514a58u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4a58u);
    detail::writeGuest<f32>(0x10514a4cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10514a54u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514a48u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514a50u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514a78u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4a78u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10514a55u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514a68u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4a68u);
    detail::writeGuest<f32>(0x10514a94u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514aa4u, 1.0f);
    detail::writeGuest<f32>(0x10514accu, 0.0f);
    detail::writeGuest<f32>(0x10514ac8u, 1.0f);
    detail::writeGuest<f32>(0x10514ab4u, 0.5f);
    detail::writeGuest<u32>(0x10514a44u, 0x0u);
    detail::writeGuest<f32>(0x10514ad0u, 0.0f);
    detail::writeGuest<f32>(0x10514ad4u, 0.5f);
    detail::writeGuest<f32>(0x10514af8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4af8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514aa8u, 1.0f);
    detail::writeGuest<f32>(0x10514aa0u, 1.0f);
    detail::writeGuest<f32>(0x10514b08u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4b08u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514adcu, 1.0f);
    detail::writeGuest<f32>(0x10514ae0u, 0.0f);
    detail::writeGuest<f32>(0x10514aacu, 1.0f);
    detail::writeGuest<f32>(0x10514ab0u, 1.0f);
    detail::writeGuest<f32>(0x10514a98u, 1.0f);
    detail::writeGuest<f32>(0x10514a9cu, 1.0f);
    detail::writeGuest<f32>(0x10514a90u, 0.5f);
    detail::writeGuest<f32>(0x10514ae4u, 1.0f);
    detail::writeGuest<f32>(0x10514a8cu, 0.5f);
    detail::writeGuest<f32>(0x10514ac4u, 1.0f);
    detail::writeGuest<f32>(0x10514ab8u, 1.0f);
    detail::writeGuest<f32>(0x10514ac0u, 0.0f);
    detail::writeGuest<f32>(0x10514ad8u, 0.0f);
    detail::writeGuest<f32>(0x10514abcu, 0.0f);
    detail::writeGuest<f32>(0x10514ae8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4ae8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514b18u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4b18u);
    detail::writeGuest<f32>(0x10514a88u, 0.5f);
    detail::writeGuest<f32>(0x10514b64u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514b70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514b78u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4b78u);
    detail::writeGuest<f32>(0x10514b54u, 0.5f);
    detail::writeGuest<f32>(0x10514b90u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514b48u, 1.0f);
    detail::writeGuest<f32>(0x10514b4cu, 0.0f);
    detail::writeGuest<f32>(0x10514b50u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514b8cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514b88u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514b6cu, 1.0f);
    detail::writeGuest<f32>(0x10514b68u, 0.0f);
    detail::writeGuest<f32>(0x10514b74u, 0.5f);
    detail::writeGuest<f32>(0x10514b34u, 0.5f);
    detail::writeGuest<f32>(0x10514b28u, 1.0f);
    detail::writeGuest<f32>(0x10514b2cu, 1.0f);
    detail::writeGuest<f32>(0x10514b30u, 0.0f);
    detail::writeGuest<f32>(0x10514b60u, 1.0f);
    detail::writeGuest<f32>(0x10514b5cu, 1.0f);
    detail::writeGuest<f32>(0x10514b58u, 0.0f);
    detail::writeGuest<f32>(0x10514b44u, 1.0f);
    detail::writeGuest<f32>(0x10514b38u, 1.0f);
    detail::writeGuest<f32>(0x10514b40u, 1.0f);
    detail::writeGuest<f32>(0x10514b3cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c67c38, &action_helper_02c67c38);

ksys::act::ai::ActionBase* action_helper_02c684ac(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514ba8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4ba8u);
    detail::writeGuest<f32>(0x10514b9cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10514ba4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514b98u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514ba0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514bc8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4bc8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10514ba5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514bb8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4bb8u);
    detail::writeGuest<f32>(0x10514be4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514bf4u, 1.0f);
    detail::writeGuest<f32>(0x10514c1cu, 0.0f);
    detail::writeGuest<f32>(0x10514c18u, 1.0f);
    detail::writeGuest<f32>(0x10514c04u, 0.5f);
    detail::writeGuest<u32>(0x10514b94u, 0x0u);
    detail::writeGuest<f32>(0x10514c20u, 0.0f);
    detail::writeGuest<f32>(0x10514c24u, 0.5f);
    detail::writeGuest<f32>(0x10514c48u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4c48u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514bf8u, 1.0f);
    detail::writeGuest<f32>(0x10514bf0u, 1.0f);
    detail::writeGuest<f32>(0x10514c58u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4c58u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514c2cu, 1.0f);
    detail::writeGuest<f32>(0x10514c30u, 0.0f);
    detail::writeGuest<f32>(0x10514bfcu, 1.0f);
    detail::writeGuest<f32>(0x10514c00u, 1.0f);
    detail::writeGuest<f32>(0x10514be8u, 1.0f);
    detail::writeGuest<f32>(0x10514becu, 1.0f);
    detail::writeGuest<f32>(0x10514be0u, 0.5f);
    detail::writeGuest<f32>(0x10514c34u, 1.0f);
    detail::writeGuest<f32>(0x10514bdcu, 0.5f);
    detail::writeGuest<f32>(0x10514c14u, 1.0f);
    detail::writeGuest<f32>(0x10514c08u, 1.0f);
    detail::writeGuest<f32>(0x10514c10u, 0.0f);
    detail::writeGuest<f32>(0x10514c28u, 0.0f);
    detail::writeGuest<f32>(0x10514c0cu, 0.0f);
    detail::writeGuest<f32>(0x10514c38u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4c38u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514c68u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4c68u);
    detail::writeGuest<f32>(0x10514bd8u, 0.5f);
    detail::writeGuest<f32>(0x10514cb4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514cc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514cc8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4cc8u);
    detail::writeGuest<f32>(0x10514ca4u, 0.5f);
    detail::writeGuest<f32>(0x10514ce0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514c98u, 1.0f);
    detail::writeGuest<f32>(0x10514c9cu, 0.0f);
    detail::writeGuest<f32>(0x10514ca0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514cdcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514cd8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514cbcu, 1.0f);
    detail::writeGuest<f32>(0x10514cb8u, 0.0f);
    detail::writeGuest<f32>(0x10514cc4u, 0.5f);
    detail::writeGuest<f32>(0x10514c84u, 0.5f);
    detail::writeGuest<f32>(0x10514c78u, 1.0f);
    detail::writeGuest<f32>(0x10514c7cu, 1.0f);
    detail::writeGuest<f32>(0x10514c80u, 0.0f);
    detail::writeGuest<f32>(0x10514cb0u, 1.0f);
    detail::writeGuest<f32>(0x10514cacu, 1.0f);
    detail::writeGuest<f32>(0x10514ca8u, 0.0f);
    detail::writeGuest<f32>(0x10514c94u, 1.0f);
    detail::writeGuest<f32>(0x10514c88u, 1.0f);
    detail::writeGuest<f32>(0x10514c90u, 1.0f);
    detail::writeGuest<f32>(0x10514c8cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c684ac, &action_helper_02c684ac);

ksys::act::ai::ActionBase* action_helper_02c69958(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514cf8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4cf8u);
    detail::writeGuest<f32>(0x10514cecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10514cf4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514ce8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514cf0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514d18u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4d18u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10514cf5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514d08u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4d08u);
    detail::writeGuest<f32>(0x10514d34u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514d44u, 1.0f);
    detail::writeGuest<f32>(0x10514d6cu, 0.0f);
    detail::writeGuest<f32>(0x10514d68u, 1.0f);
    detail::writeGuest<f32>(0x10514d54u, 0.5f);
    detail::writeGuest<u32>(0x10514ce4u, 0x0u);
    detail::writeGuest<f32>(0x10514d70u, 0.0f);
    detail::writeGuest<f32>(0x10514d74u, 0.5f);
    detail::writeGuest<f32>(0x10514d98u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4d98u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514d48u, 1.0f);
    detail::writeGuest<f32>(0x10514d40u, 1.0f);
    detail::writeGuest<f32>(0x10514da8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4da8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514d7cu, 1.0f);
    detail::writeGuest<f32>(0x10514d80u, 0.0f);
    detail::writeGuest<f32>(0x10514d4cu, 1.0f);
    detail::writeGuest<f32>(0x10514d50u, 1.0f);
    detail::writeGuest<f32>(0x10514d38u, 1.0f);
    detail::writeGuest<f32>(0x10514d3cu, 1.0f);
    detail::writeGuest<f32>(0x10514d30u, 0.5f);
    detail::writeGuest<f32>(0x10514d84u, 1.0f);
    detail::writeGuest<f32>(0x10514d2cu, 0.5f);
    detail::writeGuest<f32>(0x10514d64u, 1.0f);
    detail::writeGuest<f32>(0x10514d58u, 1.0f);
    detail::writeGuest<f32>(0x10514d60u, 0.0f);
    detail::writeGuest<f32>(0x10514d78u, 0.0f);
    detail::writeGuest<f32>(0x10514d5cu, 0.0f);
    detail::writeGuest<f32>(0x10514d88u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4d88u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514db8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4db8u);
    detail::writeGuest<f32>(0x10514d28u, 0.5f);
    detail::writeGuest<f32>(0x10514e04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514e10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514e18u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4e18u);
    detail::writeGuest<f32>(0x10514df4u, 0.5f);
    detail::writeGuest<f32>(0x10514e30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514de8u, 1.0f);
    detail::writeGuest<f32>(0x10514decu, 0.0f);
    detail::writeGuest<f32>(0x10514df0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514e2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514e28u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514e0cu, 1.0f);
    detail::writeGuest<f32>(0x10514e08u, 0.0f);
    detail::writeGuest<f32>(0x10514e14u, 0.5f);
    detail::writeGuest<f32>(0x10514dd4u, 0.5f);
    detail::writeGuest<f32>(0x10514dc8u, 1.0f);
    detail::writeGuest<f32>(0x10514dccu, 1.0f);
    detail::writeGuest<f32>(0x10514dd0u, 0.0f);
    detail::writeGuest<f32>(0x10514e00u, 1.0f);
    detail::writeGuest<f32>(0x10514dfcu, 1.0f);
    detail::writeGuest<f32>(0x10514df8u, 0.0f);
    detail::writeGuest<f32>(0x10514de4u, 1.0f);
    detail::writeGuest<f32>(0x10514dd8u, 1.0f);
    detail::writeGuest<f32>(0x10514de0u, 1.0f);
    detail::writeGuest<f32>(0x10514ddcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c69958, &action_helper_02c69958);

ksys::act::ai::ActionBase* action_helper_02c69eb4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514e48u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4e48u);
    detail::writeGuest<f32>(0x10514e3cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10514e44u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514e38u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514e40u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514e68u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4e68u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10514e45u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514e58u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4e58u);
    detail::writeGuest<f32>(0x10514e84u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514e94u, 1.0f);
    detail::writeGuest<f32>(0x10514ebcu, 0.0f);
    detail::writeGuest<f32>(0x10514eb8u, 1.0f);
    detail::writeGuest<f32>(0x10514ea4u, 0.5f);
    detail::writeGuest<u32>(0x10514e34u, 0x0u);
    detail::writeGuest<f32>(0x10514ec0u, 0.0f);
    detail::writeGuest<f32>(0x10514ec4u, 0.5f);
    detail::writeGuest<f32>(0x10514ee8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x4ee8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514e98u, 1.0f);
    detail::writeGuest<f32>(0x10514e90u, 1.0f);
    detail::writeGuest<f32>(0x10514ef8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x4ef8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514eccu, 1.0f);
    detail::writeGuest<f32>(0x10514ed0u, 0.0f);
    detail::writeGuest<f32>(0x10514e9cu, 1.0f);
    detail::writeGuest<f32>(0x10514ea0u, 1.0f);
    detail::writeGuest<f32>(0x10514e88u, 1.0f);
    detail::writeGuest<f32>(0x10514e8cu, 1.0f);
    detail::writeGuest<f32>(0x10514e80u, 0.5f);
    detail::writeGuest<f32>(0x10514ed4u, 1.0f);
    detail::writeGuest<f32>(0x10514e7cu, 0.5f);
    detail::writeGuest<f32>(0x10514eb4u, 1.0f);
    detail::writeGuest<f32>(0x10514ea8u, 1.0f);
    detail::writeGuest<f32>(0x10514eb0u, 0.0f);
    detail::writeGuest<f32>(0x10514ec8u, 0.0f);
    detail::writeGuest<f32>(0x10514eacu, 0.0f);
    detail::writeGuest<f32>(0x10514ed8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x4ed8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10514f08u, 1.0f);
    u32 val_7 = (0x10510000u + 0x4f08u);
    detail::writeGuest<f32>(0x10514e78u, 0.5f);
    detail::writeGuest<f32>(0x10514f54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514f60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514f68u, 0.0f);
    u32 val_8 = (0x10510000u + 0x4f68u);
    detail::writeGuest<f32>(0x10514f44u, 0.5f);
    detail::writeGuest<f32>(0x10514f80u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514f38u, 1.0f);
    detail::writeGuest<f32>(0x10514f3cu, 0.0f);
    detail::writeGuest<f32>(0x10514f40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10514f7cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10514f78u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10514f5cu, 1.0f);
    detail::writeGuest<f32>(0x10514f58u, 0.0f);
    detail::writeGuest<f32>(0x10514f64u, 0.5f);
    detail::writeGuest<f32>(0x10514f24u, 0.5f);
    detail::writeGuest<f32>(0x10514f18u, 1.0f);
    detail::writeGuest<f32>(0x10514f1cu, 1.0f);
    detail::writeGuest<f32>(0x10514f20u, 0.0f);
    detail::writeGuest<f32>(0x10514f50u, 1.0f);
    detail::writeGuest<f32>(0x10514f4cu, 1.0f);
    detail::writeGuest<f32>(0x10514f48u, 0.0f);
    detail::writeGuest<f32>(0x10514f34u, 1.0f);
    detail::writeGuest<f32>(0x10514f28u, 1.0f);
    detail::writeGuest<f32>(0x10514f30u, 1.0f);
    detail::writeGuest<f32>(0x10514f2cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c69eb4, &action_helper_02c69eb4);

ksys::act::ai::ActionBase* action_helper_02c6a9e0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10514f98u, 0.0f);
    u32 val_1 = (0x10510000u + 0x4f98u);
    detail::writeGuest<f32>(0x10514f8cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10514f94u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10514f88u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10514f90u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514fb8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x4fb8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10514f95u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10514fa8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x4fa8u);
    detail::writeGuest<f32>(0x10514fd4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10514fe4u, 1.0f);
    detail::writeGuest<f32>(0x1051500cu, 0.0f);
    detail::writeGuest<f32>(0x10515008u, 1.0f);
    detail::writeGuest<f32>(0x10514ff4u, 0.5f);
    detail::writeGuest<u32>(0x10514f84u, 0x0u);
    detail::writeGuest<f32>(0x10515010u, 0.0f);
    detail::writeGuest<f32>(0x10515014u, 0.5f);
    detail::writeGuest<f32>(0x10515038u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5038u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10514fe8u, 1.0f);
    detail::writeGuest<f32>(0x10514fe0u, 1.0f);
    detail::writeGuest<f32>(0x10515048u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5048u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051501cu, 1.0f);
    detail::writeGuest<f32>(0x10515020u, 0.0f);
    detail::writeGuest<f32>(0x10514fecu, 1.0f);
    detail::writeGuest<f32>(0x10514ff0u, 1.0f);
    detail::writeGuest<f32>(0x10514fd8u, 1.0f);
    detail::writeGuest<f32>(0x10514fdcu, 1.0f);
    detail::writeGuest<f32>(0x10514fd0u, 0.5f);
    detail::writeGuest<f32>(0x10515024u, 1.0f);
    detail::writeGuest<f32>(0x10514fccu, 0.5f);
    detail::writeGuest<f32>(0x10515004u, 1.0f);
    detail::writeGuest<f32>(0x10514ff8u, 1.0f);
    detail::writeGuest<f32>(0x10515000u, 0.0f);
    detail::writeGuest<f32>(0x10515018u, 0.0f);
    detail::writeGuest<f32>(0x10514ffcu, 0.0f);
    detail::writeGuest<f32>(0x10515028u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5028u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515058u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5058u);
    detail::writeGuest<f32>(0x10514fc8u, 0.5f);
    detail::writeGuest<f32>(0x105150a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105150b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105150b8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x50b8u);
    detail::writeGuest<f32>(0x10515094u, 0.5f);
    detail::writeGuest<f32>(0x105150d0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515088u, 1.0f);
    detail::writeGuest<f32>(0x1051508cu, 0.0f);
    detail::writeGuest<f32>(0x10515090u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105150ccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105150c8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105150acu, 1.0f);
    detail::writeGuest<f32>(0x105150a8u, 0.0f);
    detail::writeGuest<f32>(0x105150b4u, 0.5f);
    detail::writeGuest<f32>(0x10515074u, 0.5f);
    detail::writeGuest<f32>(0x10515068u, 1.0f);
    detail::writeGuest<f32>(0x1051506cu, 1.0f);
    detail::writeGuest<f32>(0x10515070u, 0.0f);
    detail::writeGuest<f32>(0x105150a0u, 1.0f);
    detail::writeGuest<f32>(0x1051509cu, 1.0f);
    detail::writeGuest<f32>(0x10515098u, 0.0f);
    detail::writeGuest<f32>(0x10515084u, 1.0f);
    detail::writeGuest<f32>(0x10515078u, 1.0f);
    detail::writeGuest<f32>(0x10515080u, 1.0f);
    detail::writeGuest<f32>(0x1051507cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6a9e0, &action_helper_02c6a9e0);

ksys::act::ai::ActionBase* action_helper_02c6c4b8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105150e8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x50e8u);
    detail::writeGuest<f32>(0x105150dcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105150e4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105150d8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105150e0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515108u, 0.5f);
    u32 val_2 = (0x10510000u + 0x5108u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105150e5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105150f8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x50f8u);
    detail::writeGuest<f32>(0x10515124u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515134u, 1.0f);
    detail::writeGuest<f32>(0x1051515cu, 0.0f);
    detail::writeGuest<f32>(0x10515158u, 1.0f);
    detail::writeGuest<f32>(0x10515144u, 0.5f);
    detail::writeGuest<u32>(0x105150d4u, 0x0u);
    detail::writeGuest<f32>(0x10515160u, 0.0f);
    detail::writeGuest<f32>(0x10515164u, 0.5f);
    detail::writeGuest<f32>(0x10515188u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5188u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515138u, 1.0f);
    detail::writeGuest<f32>(0x10515130u, 1.0f);
    detail::writeGuest<f32>(0x10515198u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5198u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051516cu, 1.0f);
    detail::writeGuest<f32>(0x10515170u, 0.0f);
    detail::writeGuest<f32>(0x1051513cu, 1.0f);
    detail::writeGuest<f32>(0x10515140u, 1.0f);
    detail::writeGuest<f32>(0x10515128u, 1.0f);
    detail::writeGuest<f32>(0x1051512cu, 1.0f);
    detail::writeGuest<f32>(0x10515120u, 0.5f);
    detail::writeGuest<f32>(0x10515174u, 1.0f);
    detail::writeGuest<f32>(0x1051511cu, 0.5f);
    detail::writeGuest<f32>(0x10515154u, 1.0f);
    detail::writeGuest<f32>(0x10515148u, 1.0f);
    detail::writeGuest<f32>(0x10515150u, 0.0f);
    detail::writeGuest<f32>(0x10515168u, 0.0f);
    detail::writeGuest<f32>(0x1051514cu, 0.0f);
    detail::writeGuest<f32>(0x10515178u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5178u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105151a8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x51a8u);
    detail::writeGuest<f32>(0x10515118u, 0.5f);
    detail::writeGuest<f32>(0x105151f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515200u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515208u, 0.0f);
    u32 val_8 = (0x10510000u + 0x5208u);
    detail::writeGuest<f32>(0x105151e4u, 0.5f);
    detail::writeGuest<f32>(0x10515220u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105151d8u, 1.0f);
    detail::writeGuest<f32>(0x105151dcu, 0.0f);
    detail::writeGuest<f32>(0x105151e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051521cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515218u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105151fcu, 1.0f);
    detail::writeGuest<f32>(0x105151f8u, 0.0f);
    detail::writeGuest<f32>(0x10515204u, 0.5f);
    detail::writeGuest<f32>(0x105151c4u, 0.5f);
    detail::writeGuest<f32>(0x105151b8u, 1.0f);
    detail::writeGuest<f32>(0x105151bcu, 1.0f);
    detail::writeGuest<f32>(0x105151c0u, 0.0f);
    detail::writeGuest<f32>(0x105151f0u, 1.0f);
    detail::writeGuest<f32>(0x105151ecu, 1.0f);
    detail::writeGuest<f32>(0x105151e8u, 0.0f);
    detail::writeGuest<f32>(0x105151d4u, 1.0f);
    detail::writeGuest<f32>(0x105151c8u, 1.0f);
    detail::writeGuest<f32>(0x105151d0u, 1.0f);
    detail::writeGuest<f32>(0x105151ccu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6c4b8, &action_helper_02c6c4b8);

ksys::act::ai::ActionBase* action_helper_02c6d084(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515238u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5238u);
    detail::writeGuest<f32>(0x1051522cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515234u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515228u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515230u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515258u, 0.5f);
    u32 val_2 = (0x10510000u + 0x5258u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515235u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10515248u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5248u);
    detail::writeGuest<f32>(0x10515274u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515284u, 1.0f);
    detail::writeGuest<f32>(0x105152acu, 0.0f);
    detail::writeGuest<f32>(0x105152a8u, 1.0f);
    detail::writeGuest<f32>(0x10515294u, 0.5f);
    detail::writeGuest<u32>(0x10515224u, 0x0u);
    detail::writeGuest<f32>(0x105152b0u, 0.0f);
    detail::writeGuest<f32>(0x105152b4u, 0.5f);
    detail::writeGuest<f32>(0x105152d8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x52d8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515288u, 1.0f);
    detail::writeGuest<f32>(0x10515280u, 1.0f);
    detail::writeGuest<f32>(0x105152e8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x52e8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105152bcu, 1.0f);
    detail::writeGuest<f32>(0x105152c0u, 0.0f);
    detail::writeGuest<f32>(0x1051528cu, 1.0f);
    detail::writeGuest<f32>(0x10515290u, 1.0f);
    detail::writeGuest<f32>(0x10515278u, 1.0f);
    detail::writeGuest<f32>(0x1051527cu, 1.0f);
    detail::writeGuest<f32>(0x10515270u, 0.5f);
    detail::writeGuest<f32>(0x105152c4u, 1.0f);
    detail::writeGuest<f32>(0x1051526cu, 0.5f);
    detail::writeGuest<f32>(0x105152a4u, 1.0f);
    detail::writeGuest<f32>(0x10515298u, 1.0f);
    detail::writeGuest<f32>(0x105152a0u, 0.0f);
    detail::writeGuest<f32>(0x105152b8u, 0.0f);
    detail::writeGuest<f32>(0x1051529cu, 0.0f);
    detail::writeGuest<f32>(0x105152c8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x52c8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105152f8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x52f8u);
    detail::writeGuest<f32>(0x10515268u, 0.5f);
    detail::writeGuest<f32>(0x10515344u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515350u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515358u, 0.0f);
    u32 val_8 = (0x10510000u + 0x5358u);
    detail::writeGuest<f32>(0x10515334u, 0.5f);
    detail::writeGuest<f32>(0x10515370u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515328u, 1.0f);
    detail::writeGuest<f32>(0x1051532cu, 0.0f);
    detail::writeGuest<f32>(0x10515330u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051536cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515368u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051534cu, 1.0f);
    detail::writeGuest<f32>(0x10515348u, 0.0f);
    detail::writeGuest<f32>(0x10515354u, 0.5f);
    detail::writeGuest<f32>(0x10515314u, 0.5f);
    detail::writeGuest<f32>(0x10515308u, 1.0f);
    detail::writeGuest<f32>(0x1051530cu, 1.0f);
    detail::writeGuest<f32>(0x10515310u, 0.0f);
    detail::writeGuest<f32>(0x10515340u, 1.0f);
    detail::writeGuest<f32>(0x1051533cu, 1.0f);
    detail::writeGuest<f32>(0x10515338u, 0.0f);
    detail::writeGuest<f32>(0x10515324u, 1.0f);
    detail::writeGuest<f32>(0x10515318u, 1.0f);
    detail::writeGuest<f32>(0x10515320u, 1.0f);
    detail::writeGuest<f32>(0x1051531cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6d084, &action_helper_02c6d084);

ksys::act::ai::ActionBase* action_helper_02c6e29c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515388u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5388u);
    detail::writeGuest<f32>(0x1051537cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515384u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515378u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515380u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105153a8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x53a8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515385u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10515398u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5398u);
    detail::writeGuest<f32>(0x105153c4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105153d4u, 1.0f);
    detail::writeGuest<f32>(0x105153fcu, 0.0f);
    detail::writeGuest<f32>(0x105153f8u, 1.0f);
    detail::writeGuest<f32>(0x105153e4u, 0.5f);
    detail::writeGuest<u32>(0x10515374u, 0x0u);
    detail::writeGuest<f32>(0x10515400u, 0.0f);
    detail::writeGuest<f32>(0x10515404u, 0.5f);
    detail::writeGuest<f32>(0x10515428u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5428u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105153d8u, 1.0f);
    detail::writeGuest<f32>(0x105153d0u, 1.0f);
    detail::writeGuest<f32>(0x10515438u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5438u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051540cu, 1.0f);
    detail::writeGuest<f32>(0x10515410u, 0.0f);
    detail::writeGuest<f32>(0x105153dcu, 1.0f);
    detail::writeGuest<f32>(0x105153e0u, 1.0f);
    detail::writeGuest<f32>(0x105153c8u, 1.0f);
    detail::writeGuest<f32>(0x105153ccu, 1.0f);
    detail::writeGuest<f32>(0x105153c0u, 0.5f);
    detail::writeGuest<f32>(0x10515414u, 1.0f);
    detail::writeGuest<f32>(0x105153bcu, 0.5f);
    detail::writeGuest<f32>(0x105153f4u, 1.0f);
    detail::writeGuest<f32>(0x105153e8u, 1.0f);
    detail::writeGuest<f32>(0x105153f0u, 0.0f);
    detail::writeGuest<f32>(0x10515408u, 0.0f);
    detail::writeGuest<f32>(0x105153ecu, 0.0f);
    detail::writeGuest<f32>(0x10515418u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5418u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515448u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5448u);
    detail::writeGuest<f32>(0x105153b8u, 0.5f);
    detail::writeGuest<f32>(0x10515494u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105154a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105154a8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x54a8u);
    detail::writeGuest<f32>(0x10515484u, 0.5f);
    detail::writeGuest<f32>(0x105154c0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515478u, 1.0f);
    detail::writeGuest<f32>(0x1051547cu, 0.0f);
    detail::writeGuest<f32>(0x10515480u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105154bcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105154b8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051549cu, 1.0f);
    detail::writeGuest<f32>(0x10515498u, 0.0f);
    detail::writeGuest<f32>(0x105154a4u, 0.5f);
    detail::writeGuest<f32>(0x10515464u, 0.5f);
    detail::writeGuest<f32>(0x10515458u, 1.0f);
    detail::writeGuest<f32>(0x1051545cu, 1.0f);
    detail::writeGuest<f32>(0x10515460u, 0.0f);
    detail::writeGuest<f32>(0x10515490u, 1.0f);
    detail::writeGuest<f32>(0x1051548cu, 1.0f);
    detail::writeGuest<f32>(0x10515488u, 0.0f);
    detail::writeGuest<f32>(0x10515474u, 1.0f);
    detail::writeGuest<f32>(0x10515468u, 1.0f);
    detail::writeGuest<f32>(0x10515470u, 1.0f);
    detail::writeGuest<f32>(0x1051546cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6e29c, &action_helper_02c6e29c);

ksys::act::ai::ActionBase* action_helper_02c6f290(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105154d8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x54d8u);
    detail::writeGuest<f32>(0x105154ccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105154d4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105154c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105154d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105154f8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x54f8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105154d5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105154e8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x54e8u);
    detail::writeGuest<f32>(0x10515514u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515524u, 1.0f);
    detail::writeGuest<f32>(0x1051554cu, 0.0f);
    detail::writeGuest<f32>(0x10515548u, 1.0f);
    detail::writeGuest<f32>(0x10515534u, 0.5f);
    detail::writeGuest<u32>(0x105154c4u, 0x0u);
    detail::writeGuest<f32>(0x10515550u, 0.0f);
    detail::writeGuest<f32>(0x10515554u, 0.5f);
    detail::writeGuest<f32>(0x10515578u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5578u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515528u, 1.0f);
    detail::writeGuest<f32>(0x10515520u, 1.0f);
    detail::writeGuest<f32>(0x10515588u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5588u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051555cu, 1.0f);
    detail::writeGuest<f32>(0x10515560u, 0.0f);
    detail::writeGuest<f32>(0x1051552cu, 1.0f);
    detail::writeGuest<f32>(0x10515530u, 1.0f);
    detail::writeGuest<f32>(0x10515518u, 1.0f);
    detail::writeGuest<f32>(0x1051551cu, 1.0f);
    detail::writeGuest<f32>(0x10515510u, 0.5f);
    detail::writeGuest<f32>(0x10515564u, 1.0f);
    detail::writeGuest<f32>(0x1051550cu, 0.5f);
    detail::writeGuest<f32>(0x10515544u, 1.0f);
    detail::writeGuest<f32>(0x10515538u, 1.0f);
    detail::writeGuest<f32>(0x10515540u, 0.0f);
    detail::writeGuest<f32>(0x10515558u, 0.0f);
    detail::writeGuest<f32>(0x1051553cu, 0.0f);
    detail::writeGuest<f32>(0x10515568u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5568u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515598u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5598u);
    detail::writeGuest<f32>(0x10515508u, 0.5f);
    detail::writeGuest<f32>(0x105155e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105155f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105155f8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x55f8u);
    detail::writeGuest<f32>(0x105155d4u, 0.5f);
    detail::writeGuest<f32>(0x10515610u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105155c8u, 1.0f);
    detail::writeGuest<f32>(0x105155ccu, 0.0f);
    detail::writeGuest<f32>(0x105155d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051560cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515608u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105155ecu, 1.0f);
    detail::writeGuest<f32>(0x105155e8u, 0.0f);
    detail::writeGuest<f32>(0x105155f4u, 0.5f);
    detail::writeGuest<f32>(0x105155b4u, 0.5f);
    detail::writeGuest<f32>(0x105155a8u, 1.0f);
    detail::writeGuest<f32>(0x105155acu, 1.0f);
    detail::writeGuest<f32>(0x105155b0u, 0.0f);
    detail::writeGuest<f32>(0x105155e0u, 1.0f);
    detail::writeGuest<f32>(0x105155dcu, 1.0f);
    detail::writeGuest<f32>(0x105155d8u, 0.0f);
    detail::writeGuest<f32>(0x105155c4u, 1.0f);
    detail::writeGuest<f32>(0x105155b8u, 1.0f);
    detail::writeGuest<f32>(0x105155c0u, 1.0f);
    detail::writeGuest<f32>(0x105155bcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6f290, &action_helper_02c6f290);

ksys::act::ai::ActionBase* action_helper_02c6f984(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515628u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5628u);
    detail::writeGuest<f32>(0x1051561cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515624u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515618u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515620u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515648u, 0.5f);
    u32 val_2 = (0x10510000u + 0x5648u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515625u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10515638u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5638u);
    detail::writeGuest<f32>(0x10515664u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515674u, 1.0f);
    detail::writeGuest<f32>(0x1051569cu, 0.0f);
    detail::writeGuest<f32>(0x10515698u, 1.0f);
    detail::writeGuest<f32>(0x10515684u, 0.5f);
    detail::writeGuest<u32>(0x10515614u, 0x0u);
    detail::writeGuest<f32>(0x105156a0u, 0.0f);
    detail::writeGuest<f32>(0x105156a4u, 0.5f);
    detail::writeGuest<f32>(0x105156c8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x56c8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515678u, 1.0f);
    detail::writeGuest<f32>(0x10515670u, 1.0f);
    detail::writeGuest<f32>(0x105156d8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x56d8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105156acu, 1.0f);
    detail::writeGuest<f32>(0x105156b0u, 0.0f);
    detail::writeGuest<f32>(0x1051567cu, 1.0f);
    detail::writeGuest<f32>(0x10515680u, 1.0f);
    detail::writeGuest<f32>(0x10515668u, 1.0f);
    detail::writeGuest<f32>(0x1051566cu, 1.0f);
    detail::writeGuest<f32>(0x10515660u, 0.5f);
    detail::writeGuest<f32>(0x105156b4u, 1.0f);
    detail::writeGuest<f32>(0x1051565cu, 0.5f);
    detail::writeGuest<f32>(0x10515694u, 1.0f);
    detail::writeGuest<f32>(0x10515688u, 1.0f);
    detail::writeGuest<f32>(0x10515690u, 0.0f);
    detail::writeGuest<f32>(0x105156a8u, 0.0f);
    detail::writeGuest<f32>(0x1051568cu, 0.0f);
    detail::writeGuest<f32>(0x105156b8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x56b8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105156e8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x56e8u);
    detail::writeGuest<f32>(0x10515658u, 0.5f);
    detail::writeGuest<f32>(0x10515734u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515740u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515748u, 0.0f);
    u32 val_8 = (0x10510000u + 0x5748u);
    detail::writeGuest<f32>(0x10515724u, 0.5f);
    detail::writeGuest<f32>(0x10515760u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515718u, 1.0f);
    detail::writeGuest<f32>(0x1051571cu, 0.0f);
    detail::writeGuest<f32>(0x10515720u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051575cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515758u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051573cu, 1.0f);
    detail::writeGuest<f32>(0x10515738u, 0.0f);
    detail::writeGuest<f32>(0x10515744u, 0.5f);
    detail::writeGuest<f32>(0x10515704u, 0.5f);
    detail::writeGuest<f32>(0x105156f8u, 1.0f);
    detail::writeGuest<f32>(0x105156fcu, 1.0f);
    detail::writeGuest<f32>(0x10515700u, 0.0f);
    detail::writeGuest<f32>(0x10515730u, 1.0f);
    detail::writeGuest<f32>(0x1051572cu, 1.0f);
    detail::writeGuest<f32>(0x10515728u, 0.0f);
    detail::writeGuest<f32>(0x10515714u, 1.0f);
    detail::writeGuest<f32>(0x10515708u, 1.0f);
    detail::writeGuest<f32>(0x10515710u, 1.0f);
    detail::writeGuest<f32>(0x1051570cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c6f984, &action_helper_02c6f984);

ksys::act::ai::ActionBase* action_helper_02c6febc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x914);
    if (!((static_cast<s32>(val_2) == 1))) {
        if (!((static_cast<s32>(val_2) == 2))) {
            u32 val_3 = detail::readField<u32>(param_p0, 0x14);
            (void)detail::readField<f32>(detail::globalPtr(val_3), 0x0);
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        } else {
            u32 val_5 = detail::readField<u32>(param_p0, 0x1c);
            (void)detail::readField<f32>(detail::globalPtr(val_5), 0x0);
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        }
    } else {
        u32 val_7 = detail::readField<u32>(param_p0, 0x18);
        (void)detail::readField<f32>(detail::globalPtr(val_7), 0x0);
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
}
BOTW_EXPORT(0x02c6febc, &action_helper_02c6febc);

ksys::act::ai::ActionBase* action_helper_02c71994(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515788u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5788u);
    detail::writeGuest<f32>(0x1051577cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515784u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515778u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515780u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105157a8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x57a8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515785u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x105157c4u, 0.5f);
    detail::writeGuest<f32>(0x10515798u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5798u);
    detail::writeGuest<f32>(0x105157d4u, 1.0f);
    detail::writeGuest<f32>(0x105157fcu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x105157e4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105157f8u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x10515764u, 0x0u);
    detail::writeGuest<f32>(0x105157d8u, 1.0f);
    detail::writeGuest<f32>(0x10515818u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5818u);
    detail::writeGuest<f32>(0x1051580cu, 1.0f);
    detail::writeGuest<f32>(0x10515810u, 0.0f);
    detail::writeGuest<f32>(0x10515814u, 1.0f);
    detail::writeGuest<f32>(0x10515800u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515828u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5828u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x105157dcu, 1.0f);
    detail::writeGuest<f32>(0x105157e0u, 1.0f);
    detail::writeGuest<f32>(0x10515838u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5838u);
    detail::writeGuest<f32>(0x105157d0u, 1.0f);
    detail::writeGuest<f32>(0x10515804u, 0.5f);
    detail::writeGuest<f32>(0x105157c8u, 1.0f);
    detail::writeGuest<f32>(0x105157ccu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515808u, 0.0f);
    detail::writeGuest<f32>(0x105157c0u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105157f4u, 1.0f);
    detail::writeGuest<f32>(0x10515848u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5848u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105157bcu, 0.5f);
    detail::writeGuest<f32>(0x105157e8u, 1.0f);
    detail::writeGuest<f32>(0x105157f0u, 0.0f);
    detail::writeGuest<f32>(0x105157ecu, 0.0f);
    detail::writeGuest<f32>(0x10515864u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x10515894u, 1.0f);
    detail::writeGuest<f32>(0x105157b8u, 0.5f);
    detail::writeGuest<f32>(0x10515884u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105158a8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x58a8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10515874u, 1.0f);
    detail::writeGuest<f32>(0x105158a0u, 1.0f);
    detail::writeGuest<u32>(0x10515770u, 0x0u);
    detail::writeGuest<f32>(0x105158c0u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x1051576cu, 0x0u);
    detail::writeGuest<f32>(0x105158bcu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x10515768u, 0x0u);
    detail::writeGuest<f32>(0x10515890u, 1.0f);
    detail::writeGuest<f32>(0x1051589cu, 1.0f);
    detail::writeGuest<f32>(0x105158a4u, 0.5f);
    detail::writeGuest<f32>(0x10515870u, 1.0f);
    detail::writeGuest<f32>(0x1051586cu, 0.0f);
    detail::writeGuest<f32>(0x10515878u, 1.0f);
    detail::writeGuest<f32>(0x1051587cu, 0.0f);
    detail::writeGuest<f32>(0x10515880u, 1.0f);
    detail::writeGuest<f32>(0x1051588cu, 1.0f);
    detail::writeGuest<f32>(0x10515888u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10515858u, 1.0f);
    detail::writeGuest<f32>(0x1051585cu, 1.0f);
    detail::writeGuest<f32>(0x10515860u, 0.0f);
    detail::writeGuest<f32>(0x105158b8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515898u, 0.0f);
    detail::writeGuest<u32>(0x10515774u, 0x0u);
    detail::writeGuest<f32>(0x10515868u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c71994, &action_helper_02c71994);

ksys::act::ai::ActionBase* action_helper_02c71c78(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c71c78, &action_helper_02c71c78);

ksys::act::ai::ActionBase* action_helper_02c71e24(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105158d8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x58d8u);
    detail::writeGuest<f32>(0x105158ccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105158d4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105158c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105158d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105158f8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x58f8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105158d5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105158e8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x58e8u);
    detail::writeGuest<f32>(0x10515914u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515924u, 1.0f);
    detail::writeGuest<f32>(0x1051594cu, 0.0f);
    detail::writeGuest<f32>(0x10515948u, 1.0f);
    detail::writeGuest<f32>(0x10515934u, 0.5f);
    detail::writeGuest<u32>(0x105158c4u, 0x0u);
    detail::writeGuest<f32>(0x10515950u, 0.0f);
    detail::writeGuest<f32>(0x10515954u, 0.5f);
    detail::writeGuest<f32>(0x10515978u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5978u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515928u, 1.0f);
    detail::writeGuest<f32>(0x10515920u, 1.0f);
    detail::writeGuest<f32>(0x10515988u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5988u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051595cu, 1.0f);
    detail::writeGuest<f32>(0x10515960u, 0.0f);
    detail::writeGuest<f32>(0x1051592cu, 1.0f);
    detail::writeGuest<f32>(0x10515930u, 1.0f);
    detail::writeGuest<f32>(0x10515918u, 1.0f);
    detail::writeGuest<f32>(0x1051591cu, 1.0f);
    detail::writeGuest<f32>(0x10515910u, 0.5f);
    detail::writeGuest<f32>(0x10515964u, 1.0f);
    detail::writeGuest<f32>(0x1051590cu, 0.5f);
    detail::writeGuest<f32>(0x10515944u, 1.0f);
    detail::writeGuest<f32>(0x10515938u, 1.0f);
    detail::writeGuest<f32>(0x10515940u, 0.0f);
    detail::writeGuest<f32>(0x10515958u, 0.0f);
    detail::writeGuest<f32>(0x1051593cu, 0.0f);
    detail::writeGuest<f32>(0x10515968u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5968u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515998u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5998u);
    detail::writeGuest<f32>(0x10515908u, 0.5f);
    detail::writeGuest<f32>(0x105159e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105159f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105159f8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x59f8u);
    detail::writeGuest<f32>(0x105159d4u, 0.5f);
    detail::writeGuest<f32>(0x10515a10u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105159c8u, 1.0f);
    detail::writeGuest<f32>(0x105159ccu, 0.0f);
    detail::writeGuest<f32>(0x105159d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10515a0cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515a08u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105159ecu, 1.0f);
    detail::writeGuest<f32>(0x105159e8u, 0.0f);
    detail::writeGuest<f32>(0x105159f4u, 0.5f);
    detail::writeGuest<f32>(0x105159b4u, 0.5f);
    detail::writeGuest<f32>(0x105159a8u, 1.0f);
    detail::writeGuest<f32>(0x105159acu, 1.0f);
    detail::writeGuest<f32>(0x105159b0u, 0.0f);
    detail::writeGuest<f32>(0x105159e0u, 1.0f);
    detail::writeGuest<f32>(0x105159dcu, 1.0f);
    detail::writeGuest<f32>(0x105159d8u, 0.0f);
    detail::writeGuest<f32>(0x105159c4u, 1.0f);
    detail::writeGuest<f32>(0x105159b8u, 1.0f);
    detail::writeGuest<f32>(0x105159c0u, 1.0f);
    detail::writeGuest<f32>(0x105159bcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c71e24, &action_helper_02c71e24);

ksys::act::ai::ActionBase* action_helper_02c73704(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515a28u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5a28u);
    detail::writeGuest<f32>(0x10515a1cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515a24u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515a18u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515a20u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515a48u, 0.5f);
    u32 val_2 = (0x10510000u + 0x5a48u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515a25u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10515a38u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5a38u);
    detail::writeGuest<f32>(0x10515a64u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515a74u, 1.0f);
    detail::writeGuest<f32>(0x10515a9cu, 0.0f);
    detail::writeGuest<f32>(0x10515a98u, 1.0f);
    detail::writeGuest<f32>(0x10515a84u, 0.5f);
    detail::writeGuest<u32>(0x10515a14u, 0x0u);
    detail::writeGuest<f32>(0x10515aa0u, 0.0f);
    detail::writeGuest<f32>(0x10515aa4u, 0.5f);
    detail::writeGuest<f32>(0x10515ac8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5ac8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515a78u, 1.0f);
    detail::writeGuest<f32>(0x10515a70u, 1.0f);
    detail::writeGuest<f32>(0x10515ad8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5ad8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515aacu, 1.0f);
    detail::writeGuest<f32>(0x10515ab0u, 0.0f);
    detail::writeGuest<f32>(0x10515a7cu, 1.0f);
    detail::writeGuest<f32>(0x10515a80u, 1.0f);
    detail::writeGuest<f32>(0x10515a68u, 1.0f);
    detail::writeGuest<f32>(0x10515a6cu, 1.0f);
    detail::writeGuest<f32>(0x10515a60u, 0.5f);
    detail::writeGuest<f32>(0x10515ab4u, 1.0f);
    detail::writeGuest<f32>(0x10515a5cu, 0.5f);
    detail::writeGuest<f32>(0x10515a94u, 1.0f);
    detail::writeGuest<f32>(0x10515a88u, 1.0f);
    detail::writeGuest<f32>(0x10515a90u, 0.0f);
    detail::writeGuest<f32>(0x10515aa8u, 0.0f);
    detail::writeGuest<f32>(0x10515a8cu, 0.0f);
    detail::writeGuest<f32>(0x10515ab8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5ab8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515ae8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5ae8u);
    detail::writeGuest<f32>(0x10515a58u, 0.5f);
    detail::writeGuest<f32>(0x10515b34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515b40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515b48u, 0.0f);
    u32 val_8 = (0x10510000u + 0x5b48u);
    detail::writeGuest<f32>(0x10515b24u, 0.5f);
    detail::writeGuest<f32>(0x10515b60u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515b18u, 1.0f);
    detail::writeGuest<f32>(0x10515b1cu, 0.0f);
    detail::writeGuest<f32>(0x10515b20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10515b5cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515b58u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10515b3cu, 1.0f);
    detail::writeGuest<f32>(0x10515b38u, 0.0f);
    detail::writeGuest<f32>(0x10515b44u, 0.5f);
    detail::writeGuest<f32>(0x10515b04u, 0.5f);
    detail::writeGuest<f32>(0x10515af8u, 1.0f);
    detail::writeGuest<f32>(0x10515afcu, 1.0f);
    detail::writeGuest<f32>(0x10515b00u, 0.0f);
    detail::writeGuest<f32>(0x10515b30u, 1.0f);
    detail::writeGuest<f32>(0x10515b2cu, 1.0f);
    detail::writeGuest<f32>(0x10515b28u, 0.0f);
    detail::writeGuest<f32>(0x10515b14u, 1.0f);
    detail::writeGuest<f32>(0x10515b08u, 1.0f);
    detail::writeGuest<f32>(0x10515b10u, 1.0f);
    detail::writeGuest<f32>(0x10515b0cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c73704, &action_helper_02c73704);

ksys::act::ai::ActionBase* action_helper_02c73cc0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515b78u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5b78u);
    detail::writeGuest<f32>(0x10515b6cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515b74u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515b68u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515b70u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515b98u, 0.5f);
    u32 val_2 = (0x10510000u + 0x5b98u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515b75u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10515b88u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5b88u);
    detail::writeGuest<f32>(0x10515bb4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515bc4u, 1.0f);
    detail::writeGuest<f32>(0x10515becu, 0.0f);
    detail::writeGuest<f32>(0x10515be8u, 1.0f);
    detail::writeGuest<f32>(0x10515bd4u, 0.5f);
    detail::writeGuest<u32>(0x10515b64u, 0x0u);
    detail::writeGuest<f32>(0x10515bf0u, 0.0f);
    detail::writeGuest<f32>(0x10515bf4u, 0.5f);
    detail::writeGuest<f32>(0x10515c18u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5c18u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515bc8u, 1.0f);
    detail::writeGuest<f32>(0x10515bc0u, 1.0f);
    detail::writeGuest<f32>(0x10515c28u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5c28u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515bfcu, 1.0f);
    detail::writeGuest<f32>(0x10515c00u, 0.0f);
    detail::writeGuest<f32>(0x10515bccu, 1.0f);
    detail::writeGuest<f32>(0x10515bd0u, 1.0f);
    detail::writeGuest<f32>(0x10515bb8u, 1.0f);
    detail::writeGuest<f32>(0x10515bbcu, 1.0f);
    detail::writeGuest<f32>(0x10515bb0u, 0.5f);
    detail::writeGuest<f32>(0x10515c04u, 1.0f);
    detail::writeGuest<f32>(0x10515bacu, 0.5f);
    detail::writeGuest<f32>(0x10515be4u, 1.0f);
    detail::writeGuest<f32>(0x10515bd8u, 1.0f);
    detail::writeGuest<f32>(0x10515be0u, 0.0f);
    detail::writeGuest<f32>(0x10515bf8u, 0.0f);
    detail::writeGuest<f32>(0x10515bdcu, 0.0f);
    detail::writeGuest<f32>(0x10515c08u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5c08u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515c38u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5c38u);
    detail::writeGuest<f32>(0x10515ba8u, 0.5f);
    detail::writeGuest<f32>(0x10515c84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515c90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515c98u, 0.0f);
    u32 val_8 = (0x10510000u + 0x5c98u);
    detail::writeGuest<f32>(0x10515c74u, 0.5f);
    detail::writeGuest<f32>(0x10515cb0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515c68u, 1.0f);
    detail::writeGuest<f32>(0x10515c6cu, 0.0f);
    detail::writeGuest<f32>(0x10515c70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10515cacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515ca8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10515c8cu, 1.0f);
    detail::writeGuest<f32>(0x10515c88u, 0.0f);
    detail::writeGuest<f32>(0x10515c94u, 0.5f);
    detail::writeGuest<f32>(0x10515c54u, 0.5f);
    detail::writeGuest<f32>(0x10515c48u, 1.0f);
    detail::writeGuest<f32>(0x10515c4cu, 1.0f);
    detail::writeGuest<f32>(0x10515c50u, 0.0f);
    detail::writeGuest<f32>(0x10515c80u, 1.0f);
    detail::writeGuest<f32>(0x10515c7cu, 1.0f);
    detail::writeGuest<f32>(0x10515c78u, 0.0f);
    detail::writeGuest<f32>(0x10515c64u, 1.0f);
    detail::writeGuest<f32>(0x10515c58u, 1.0f);
    detail::writeGuest<f32>(0x10515c60u, 1.0f);
    detail::writeGuest<f32>(0x10515c5cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c73cc0, &action_helper_02c73cc0);

ksys::act::ai::ActionBase* action_helper_02c741f4(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x914);
    if (!((static_cast<s32>(val_2) == 1))) {
        if (!((static_cast<s32>(val_2) == 2))) {
            u32 val_3 = detail::readField<u32>(param_p0, 0x18);
            (void)detail::readField<f32>(detail::globalPtr(val_3), 0x0);
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        } else {
            u32 val_5 = detail::readField<u32>(param_p0, 0x20);
            (void)detail::readField<f32>(detail::globalPtr(val_5), 0x0);
            return static_cast<ksys::act::ai::ActionBase*>(param_p0);
        }
    } else {
        u32 val_7 = detail::readField<u32>(param_p0, 0x1c);
        (void)detail::readField<f32>(detail::globalPtr(val_7), 0x0);
        return static_cast<ksys::act::ai::ActionBase*>(param_p0);
    }
}
BOTW_EXPORT(0x02c741f4, &action_helper_02c741f4);

ksys::act::ai::ActionBase* action_helper_02c7547c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515cc8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5cc8u);
    detail::writeGuest<f32>(0x10515cbcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515cc4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515cb8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515cc0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515ce8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x5ce8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515cc5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10515cd8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5cd8u);
    detail::writeGuest<f32>(0x10515d04u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515d14u, 1.0f);
    detail::writeGuest<f32>(0x10515d3cu, 0.0f);
    detail::writeGuest<f32>(0x10515d38u, 1.0f);
    detail::writeGuest<f32>(0x10515d24u, 0.5f);
    detail::writeGuest<u32>(0x10515cb4u, 0x0u);
    detail::writeGuest<f32>(0x10515d40u, 0.0f);
    detail::writeGuest<f32>(0x10515d44u, 0.5f);
    detail::writeGuest<f32>(0x10515d68u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5d68u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515d18u, 1.0f);
    detail::writeGuest<f32>(0x10515d10u, 1.0f);
    detail::writeGuest<f32>(0x10515d78u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5d78u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515d4cu, 1.0f);
    detail::writeGuest<f32>(0x10515d50u, 0.0f);
    detail::writeGuest<f32>(0x10515d1cu, 1.0f);
    detail::writeGuest<f32>(0x10515d20u, 1.0f);
    detail::writeGuest<f32>(0x10515d08u, 1.0f);
    detail::writeGuest<f32>(0x10515d0cu, 1.0f);
    detail::writeGuest<f32>(0x10515d00u, 0.5f);
    detail::writeGuest<f32>(0x10515d54u, 1.0f);
    detail::writeGuest<f32>(0x10515cfcu, 0.5f);
    detail::writeGuest<f32>(0x10515d34u, 1.0f);
    detail::writeGuest<f32>(0x10515d28u, 1.0f);
    detail::writeGuest<f32>(0x10515d30u, 0.0f);
    detail::writeGuest<f32>(0x10515d48u, 0.0f);
    detail::writeGuest<f32>(0x10515d2cu, 0.0f);
    detail::writeGuest<f32>(0x10515d58u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5d58u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515d88u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5d88u);
    detail::writeGuest<f32>(0x10515cf8u, 0.5f);
    detail::writeGuest<f32>(0x10515dd4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515de0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515de8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x5de8u);
    detail::writeGuest<f32>(0x10515dc4u, 0.5f);
    detail::writeGuest<f32>(0x10515e00u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515db8u, 1.0f);
    detail::writeGuest<f32>(0x10515dbcu, 0.0f);
    detail::writeGuest<f32>(0x10515dc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10515dfcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515df8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10515ddcu, 1.0f);
    detail::writeGuest<f32>(0x10515dd8u, 0.0f);
    detail::writeGuest<f32>(0x10515de4u, 0.5f);
    detail::writeGuest<f32>(0x10515da4u, 0.5f);
    detail::writeGuest<f32>(0x10515d98u, 1.0f);
    detail::writeGuest<f32>(0x10515d9cu, 1.0f);
    detail::writeGuest<f32>(0x10515da0u, 0.0f);
    detail::writeGuest<f32>(0x10515dd0u, 1.0f);
    detail::writeGuest<f32>(0x10515dccu, 1.0f);
    detail::writeGuest<f32>(0x10515dc8u, 0.0f);
    detail::writeGuest<f32>(0x10515db4u, 1.0f);
    detail::writeGuest<f32>(0x10515da8u, 1.0f);
    detail::writeGuest<f32>(0x10515db0u, 1.0f);
    detail::writeGuest<f32>(0x10515dacu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c7547c, &action_helper_02c7547c);

ksys::act::ai::ActionBase* action_helper_02c76b70(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10515e18u, 0.0f);
    u32 val_1 = (0x10510000u + 0x5e18u);
    detail::writeGuest<f32>(0x10515e0cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10515e14u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10515e08u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10515e10u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515e38u, 0.5f);
    u32 val_2 = (0x10510000u + 0x5e38u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10515e15u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10515e28u, 0.0f);
    u32 val_3 = (0x10510000u + 0x5e28u);
    detail::writeGuest<f32>(0x10515e54u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515e64u, 1.0f);
    detail::writeGuest<f32>(0x10515e8cu, 0.0f);
    detail::writeGuest<f32>(0x10515e88u, 1.0f);
    detail::writeGuest<f32>(0x10515e74u, 0.5f);
    detail::writeGuest<u32>(0x10515e04u, 0x0u);
    detail::writeGuest<f32>(0x10515e90u, 0.0f);
    detail::writeGuest<f32>(0x10515e94u, 0.5f);
    detail::writeGuest<f32>(0x10515eb8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x5eb8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515e68u, 1.0f);
    detail::writeGuest<f32>(0x10515e60u, 1.0f);
    detail::writeGuest<f32>(0x10515ec8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x5ec8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515e9cu, 1.0f);
    detail::writeGuest<f32>(0x10515ea0u, 0.0f);
    detail::writeGuest<f32>(0x10515e6cu, 1.0f);
    detail::writeGuest<f32>(0x10515e70u, 1.0f);
    detail::writeGuest<f32>(0x10515e58u, 1.0f);
    detail::writeGuest<f32>(0x10515e5cu, 1.0f);
    detail::writeGuest<f32>(0x10515e50u, 0.5f);
    detail::writeGuest<f32>(0x10515ea4u, 1.0f);
    detail::writeGuest<f32>(0x10515e4cu, 0.5f);
    detail::writeGuest<f32>(0x10515e84u, 1.0f);
    detail::writeGuest<f32>(0x10515e78u, 1.0f);
    detail::writeGuest<f32>(0x10515e80u, 0.0f);
    detail::writeGuest<f32>(0x10515e98u, 0.0f);
    detail::writeGuest<f32>(0x10515e7cu, 0.0f);
    detail::writeGuest<f32>(0x10515ea8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x5ea8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10515ed8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x5ed8u);
    detail::writeGuest<f32>(0x10515e48u, 0.5f);
    detail::writeGuest<f32>(0x10515f24u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10515f30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10515f38u, 0.0f);
    u32 val_8 = (0x10510000u + 0x5f38u);
    detail::writeGuest<f32>(0x10515f14u, 0.5f);
    detail::writeGuest<f32>(0x10515f50u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515f08u, 1.0f);
    detail::writeGuest<f32>(0x10515f0cu, 0.0f);
    detail::writeGuest<f32>(0x10515f10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10515f4cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10515f48u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10515f2cu, 1.0f);
    detail::writeGuest<f32>(0x10515f28u, 0.0f);
    detail::writeGuest<f32>(0x10515f34u, 0.5f);
    detail::writeGuest<f32>(0x10515ef4u, 0.5f);
    detail::writeGuest<f32>(0x10515ee8u, 1.0f);
    detail::writeGuest<f32>(0x10515eecu, 1.0f);
    detail::writeGuest<f32>(0x10515ef0u, 0.0f);
    detail::writeGuest<f32>(0x10515f20u, 1.0f);
    detail::writeGuest<f32>(0x10515f1cu, 1.0f);
    detail::writeGuest<f32>(0x10515f18u, 0.0f);
    detail::writeGuest<f32>(0x10515f04u, 1.0f);
    detail::writeGuest<f32>(0x10515ef8u, 1.0f);
    detail::writeGuest<f32>(0x10515f00u, 1.0f);
    detail::writeGuest<f32>(0x10515efcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c76b70, &action_helper_02c76b70);

ksys::act::ai::ActionBase* action_helper_02c7ab70(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10516208u, 0.0f);
    u32 val_1 = (0x10510000u + 0x6208u);
    detail::writeGuest<f32>(0x105161fcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10516204u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105161f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10516200u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516228u, 0.5f);
    u32 val_2 = (0x10510000u + 0x6228u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10516205u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10516218u, 0.0f);
    u32 val_3 = (0x10510000u + 0x6218u);
    detail::writeGuest<f32>(0x10516244u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516254u, 1.0f);
    detail::writeGuest<f32>(0x1051627cu, 0.0f);
    detail::writeGuest<f32>(0x10516278u, 1.0f);
    detail::writeGuest<f32>(0x10516264u, 0.5f);
    detail::writeGuest<u32>(0x105161f4u, 0x0u);
    detail::writeGuest<f32>(0x10516280u, 0.0f);
    detail::writeGuest<f32>(0x10516284u, 0.5f);
    detail::writeGuest<f32>(0x105162a8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x62a8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516258u, 1.0f);
    detail::writeGuest<f32>(0x10516250u, 1.0f);
    detail::writeGuest<f32>(0x105162b8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x62b8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051628cu, 1.0f);
    detail::writeGuest<f32>(0x10516290u, 0.0f);
    detail::writeGuest<f32>(0x1051625cu, 1.0f);
    detail::writeGuest<f32>(0x10516260u, 1.0f);
    detail::writeGuest<f32>(0x10516248u, 1.0f);
    detail::writeGuest<f32>(0x1051624cu, 1.0f);
    detail::writeGuest<f32>(0x10516240u, 0.5f);
    detail::writeGuest<f32>(0x10516294u, 1.0f);
    detail::writeGuest<f32>(0x1051623cu, 0.5f);
    detail::writeGuest<f32>(0x10516274u, 1.0f);
    detail::writeGuest<f32>(0x10516268u, 1.0f);
    detail::writeGuest<f32>(0x10516270u, 0.0f);
    detail::writeGuest<f32>(0x10516288u, 0.0f);
    detail::writeGuest<f32>(0x1051626cu, 0.0f);
    detail::writeGuest<f32>(0x10516298u, 0.0f);
    u32 val_6 = (0x10510000u + 0x6298u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105162c8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x62c8u);
    detail::writeGuest<f32>(0x10516238u, 0.5f);
    detail::writeGuest<f32>(0x10516314u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516320u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516328u, 0.0f);
    u32 val_8 = (0x10510000u + 0x6328u);
    detail::writeGuest<f32>(0x10516304u, 0.5f);
    detail::writeGuest<f32>(0x10516340u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105162f8u, 1.0f);
    detail::writeGuest<f32>(0x105162fcu, 0.0f);
    detail::writeGuest<f32>(0x10516300u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051633cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516338u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051631cu, 1.0f);
    detail::writeGuest<f32>(0x10516318u, 0.0f);
    detail::writeGuest<f32>(0x10516324u, 0.5f);
    detail::writeGuest<f32>(0x105162e4u, 0.5f);
    detail::writeGuest<f32>(0x105162d8u, 1.0f);
    detail::writeGuest<f32>(0x105162dcu, 1.0f);
    detail::writeGuest<f32>(0x105162e0u, 0.0f);
    detail::writeGuest<f32>(0x10516310u, 1.0f);
    detail::writeGuest<f32>(0x1051630cu, 1.0f);
    detail::writeGuest<f32>(0x10516308u, 0.0f);
    detail::writeGuest<f32>(0x105162f4u, 1.0f);
    detail::writeGuest<f32>(0x105162e8u, 1.0f);
    detail::writeGuest<f32>(0x105162f0u, 1.0f);
    detail::writeGuest<f32>(0x105162ecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c7ab70, &action_helper_02c7ab70);

ksys::act::ai::ActionBase* action_helper_02c7c180(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10516898u, 0.0f);
    u32 val_1 = (0x10510000u + 0x6898u);
    detail::writeGuest<f32>(0x1051688cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10516894u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10516888u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10516890u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105168b8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x68b8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10516895u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105168a8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x68a8u);
    detail::writeGuest<f32>(0x105168d4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105168e4u, 1.0f);
    detail::writeGuest<f32>(0x1051690cu, 0.0f);
    detail::writeGuest<f32>(0x10516908u, 1.0f);
    detail::writeGuest<f32>(0x105168f4u, 0.5f);
    detail::writeGuest<u32>(0x10516884u, 0x0u);
    detail::writeGuest<f32>(0x10516910u, 0.0f);
    detail::writeGuest<f32>(0x10516914u, 0.5f);
    detail::writeGuest<f32>(0x10516938u, 0.0f);
    u32 val_4 = (0x10510000u + 0x6938u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105168e8u, 1.0f);
    detail::writeGuest<f32>(0x105168e0u, 1.0f);
    detail::writeGuest<f32>(0x10516948u, 0.0f);
    u32 val_5 = (0x10510000u + 0x6948u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051691cu, 1.0f);
    detail::writeGuest<f32>(0x10516920u, 0.0f);
    detail::writeGuest<f32>(0x105168ecu, 1.0f);
    detail::writeGuest<f32>(0x105168f0u, 1.0f);
    detail::writeGuest<f32>(0x105168d8u, 1.0f);
    detail::writeGuest<f32>(0x105168dcu, 1.0f);
    detail::writeGuest<f32>(0x105168d0u, 0.5f);
    detail::writeGuest<f32>(0x10516924u, 1.0f);
    detail::writeGuest<f32>(0x105168ccu, 0.5f);
    detail::writeGuest<f32>(0x10516904u, 1.0f);
    detail::writeGuest<f32>(0x105168f8u, 1.0f);
    detail::writeGuest<f32>(0x10516900u, 0.0f);
    detail::writeGuest<f32>(0x10516918u, 0.0f);
    detail::writeGuest<f32>(0x105168fcu, 0.0f);
    detail::writeGuest<f32>(0x10516928u, 0.0f);
    u32 val_6 = (0x10510000u + 0x6928u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10516958u, 1.0f);
    u32 val_7 = (0x10510000u + 0x6958u);
    detail::writeGuest<f32>(0x105168c8u, 0.5f);
    detail::writeGuest<f32>(0x105169a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105169b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105169b8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x69b8u);
    detail::writeGuest<f32>(0x10516994u, 0.5f);
    detail::writeGuest<f32>(0x105169d0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516988u, 1.0f);
    detail::writeGuest<f32>(0x1051698cu, 0.0f);
    detail::writeGuest<f32>(0x10516990u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105169ccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105169c8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105169acu, 1.0f);
    detail::writeGuest<f32>(0x105169a8u, 0.0f);
    detail::writeGuest<f32>(0x105169b4u, 0.5f);
    detail::writeGuest<f32>(0x10516974u, 0.5f);
    detail::writeGuest<f32>(0x10516968u, 1.0f);
    detail::writeGuest<f32>(0x1051696cu, 1.0f);
    detail::writeGuest<f32>(0x10516970u, 0.0f);
    detail::writeGuest<f32>(0x105169a0u, 1.0f);
    detail::writeGuest<f32>(0x1051699cu, 1.0f);
    detail::writeGuest<f32>(0x10516998u, 0.0f);
    detail::writeGuest<f32>(0x10516984u, 1.0f);
    detail::writeGuest<f32>(0x10516978u, 1.0f);
    detail::writeGuest<f32>(0x10516980u, 1.0f);
    detail::writeGuest<f32>(0x1051697cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c7c180, &action_helper_02c7c180);

ksys::act::ai::ActionBase* action_helper_02c7d970(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105169f8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x69f8u);
    detail::writeGuest<f32>(0x105169ecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105169f4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105169e8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105169f0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516a18u, 0.5f);
    u32 val_2 = (0x10510000u + 0x6a18u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105169f5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10516a08u, 0.0f);
    u32 val_3 = (0x10510000u + 0x6a08u);
    detail::writeGuest<f32>(0x10516a34u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516a44u, 1.0f);
    detail::writeGuest<f32>(0x10516a6cu, 0.0f);
    detail::writeGuest<f32>(0x10516a68u, 1.0f);
    detail::writeGuest<f32>(0x10516a54u, 0.5f);
    detail::writeGuest<u32>(0x105169e4u, 0x0u);
    detail::writeGuest<f32>(0x10516a70u, 0.0f);
    detail::writeGuest<f32>(0x10516a74u, 0.5f);
    detail::writeGuest<f32>(0x10516a98u, 0.0f);
    u32 val_4 = (0x10510000u + 0x6a98u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516a48u, 1.0f);
    detail::writeGuest<f32>(0x10516a40u, 1.0f);
    detail::writeGuest<f32>(0x10516aa8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x6aa8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516a7cu, 1.0f);
    detail::writeGuest<f32>(0x10516a80u, 0.0f);
    detail::writeGuest<f32>(0x10516a4cu, 1.0f);
    detail::writeGuest<f32>(0x10516a50u, 1.0f);
    detail::writeGuest<f32>(0x10516a38u, 1.0f);
    detail::writeGuest<f32>(0x10516a3cu, 1.0f);
    detail::writeGuest<f32>(0x10516a30u, 0.5f);
    detail::writeGuest<f32>(0x10516a84u, 1.0f);
    detail::writeGuest<f32>(0x10516a2cu, 0.5f);
    detail::writeGuest<f32>(0x10516a64u, 1.0f);
    detail::writeGuest<f32>(0x10516a58u, 1.0f);
    detail::writeGuest<f32>(0x10516a60u, 0.0f);
    detail::writeGuest<f32>(0x10516a78u, 0.0f);
    detail::writeGuest<f32>(0x10516a5cu, 0.0f);
    detail::writeGuest<f32>(0x10516a88u, 0.0f);
    u32 val_6 = (0x10510000u + 0x6a88u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10516ab8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x6ab8u);
    detail::writeGuest<f32>(0x10516a28u, 0.5f);
    detail::writeGuest<f32>(0x10516b04u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516b10u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516b18u, 0.0f);
    u32 val_8 = (0x10510000u + 0x6b18u);
    detail::writeGuest<f32>(0x10516af4u, 0.5f);
    detail::writeGuest<f32>(0x10516b30u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516ae8u, 1.0f);
    detail::writeGuest<f32>(0x10516aecu, 0.0f);
    detail::writeGuest<f32>(0x10516af0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10516b2cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516b28u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10516b0cu, 1.0f);
    detail::writeGuest<f32>(0x10516b08u, 0.0f);
    detail::writeGuest<f32>(0x10516b14u, 0.5f);
    detail::writeGuest<f32>(0x10516ad4u, 0.5f);
    detail::writeGuest<f32>(0x10516ac8u, 1.0f);
    detail::writeGuest<f32>(0x10516accu, 1.0f);
    detail::writeGuest<f32>(0x10516ad0u, 0.0f);
    detail::writeGuest<f32>(0x10516b00u, 1.0f);
    detail::writeGuest<f32>(0x10516afcu, 1.0f);
    detail::writeGuest<f32>(0x10516af8u, 0.0f);
    detail::writeGuest<f32>(0x10516ae4u, 1.0f);
    detail::writeGuest<f32>(0x10516ad8u, 1.0f);
    detail::writeGuest<f32>(0x10516ae0u, 1.0f);
    detail::writeGuest<f32>(0x10516adcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c7d970, &action_helper_02c7d970);

ksys::act::ai::ActionBase* action_helper_02c7e3fc(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10516b48u, 0.0f);
    u32 val_1 = (0x10510000u + 0x6b48u);
    detail::writeGuest<f32>(0x10516b3cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10516b44u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10516b38u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10516b40u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516b68u, 0.5f);
    u32 val_2 = (0x10510000u + 0x6b68u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10516b45u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10516b58u, 0.0f);
    u32 val_3 = (0x10510000u + 0x6b58u);
    detail::writeGuest<f32>(0x10516b84u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516b94u, 1.0f);
    detail::writeGuest<f32>(0x10516bbcu, 0.0f);
    detail::writeGuest<f32>(0x10516bb8u, 1.0f);
    detail::writeGuest<f32>(0x10516ba4u, 0.5f);
    detail::writeGuest<u32>(0x10516b34u, 0x0u);
    detail::writeGuest<f32>(0x10516bc0u, 0.0f);
    detail::writeGuest<f32>(0x10516bc4u, 0.5f);
    detail::writeGuest<f32>(0x10516be8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x6be8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516b98u, 1.0f);
    detail::writeGuest<f32>(0x10516b90u, 1.0f);
    detail::writeGuest<f32>(0x10516bf8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x6bf8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516bccu, 1.0f);
    detail::writeGuest<f32>(0x10516bd0u, 0.0f);
    detail::writeGuest<f32>(0x10516b9cu, 1.0f);
    detail::writeGuest<f32>(0x10516ba0u, 1.0f);
    detail::writeGuest<f32>(0x10516b88u, 1.0f);
    detail::writeGuest<f32>(0x10516b8cu, 1.0f);
    detail::writeGuest<f32>(0x10516b80u, 0.5f);
    detail::writeGuest<f32>(0x10516bd4u, 1.0f);
    detail::writeGuest<f32>(0x10516b7cu, 0.5f);
    detail::writeGuest<f32>(0x10516bb4u, 1.0f);
    detail::writeGuest<f32>(0x10516ba8u, 1.0f);
    detail::writeGuest<f32>(0x10516bb0u, 0.0f);
    detail::writeGuest<f32>(0x10516bc8u, 0.0f);
    detail::writeGuest<f32>(0x10516bacu, 0.0f);
    detail::writeGuest<f32>(0x10516bd8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x6bd8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10516c08u, 1.0f);
    u32 val_7 = (0x10510000u + 0x6c08u);
    detail::writeGuest<f32>(0x10516b78u, 0.5f);
    detail::writeGuest<f32>(0x10516c54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516c60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516c68u, 0.0f);
    u32 val_8 = (0x10510000u + 0x6c68u);
    detail::writeGuest<f32>(0x10516c44u, 0.5f);
    detail::writeGuest<f32>(0x10516c80u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516c38u, 1.0f);
    detail::writeGuest<f32>(0x10516c3cu, 0.0f);
    detail::writeGuest<f32>(0x10516c40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10516c7cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516c78u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10516c5cu, 1.0f);
    detail::writeGuest<f32>(0x10516c58u, 0.0f);
    detail::writeGuest<f32>(0x10516c64u, 0.5f);
    detail::writeGuest<f32>(0x10516c24u, 0.5f);
    detail::writeGuest<f32>(0x10516c18u, 1.0f);
    detail::writeGuest<f32>(0x10516c1cu, 1.0f);
    detail::writeGuest<f32>(0x10516c20u, 0.0f);
    detail::writeGuest<f32>(0x10516c50u, 1.0f);
    detail::writeGuest<f32>(0x10516c4cu, 1.0f);
    detail::writeGuest<f32>(0x10516c48u, 0.0f);
    detail::writeGuest<f32>(0x10516c34u, 1.0f);
    detail::writeGuest<f32>(0x10516c28u, 1.0f);
    detail::writeGuest<f32>(0x10516c30u, 1.0f);
    detail::writeGuest<f32>(0x10516c2cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c7e3fc, &action_helper_02c7e3fc);

ksys::act::ai::ActionBase* action_helper_02c7ed38(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10516c98u, 0.0f);
    u32 val_1 = (0x10510000u + 0x6c98u);
    detail::writeGuest<f32>(0x10516c8cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10516c94u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10516c88u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10516c90u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516cb8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x6cb8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10516c95u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10516ca8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x6ca8u);
    detail::writeGuest<f32>(0x10516cd4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516ce4u, 1.0f);
    detail::writeGuest<f32>(0x10516d0cu, 0.0f);
    detail::writeGuest<f32>(0x10516d08u, 1.0f);
    detail::writeGuest<f32>(0x10516cf4u, 0.5f);
    detail::writeGuest<u32>(0x10516c84u, 0x0u);
    detail::writeGuest<f32>(0x10516d10u, 0.0f);
    detail::writeGuest<f32>(0x10516d14u, 0.5f);
    detail::writeGuest<f32>(0x10516d38u, 0.0f);
    u32 val_4 = (0x10510000u + 0x6d38u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516ce8u, 1.0f);
    detail::writeGuest<f32>(0x10516ce0u, 1.0f);
    detail::writeGuest<f32>(0x10516d48u, 0.0f);
    u32 val_5 = (0x10510000u + 0x6d48u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516d1cu, 1.0f);
    detail::writeGuest<f32>(0x10516d20u, 0.0f);
    detail::writeGuest<f32>(0x10516cecu, 1.0f);
    detail::writeGuest<f32>(0x10516cf0u, 1.0f);
    detail::writeGuest<f32>(0x10516cd8u, 1.0f);
    detail::writeGuest<f32>(0x10516cdcu, 1.0f);
    detail::writeGuest<f32>(0x10516cd0u, 0.5f);
    detail::writeGuest<f32>(0x10516d24u, 1.0f);
    detail::writeGuest<f32>(0x10516cccu, 0.5f);
    detail::writeGuest<f32>(0x10516d04u, 1.0f);
    detail::writeGuest<f32>(0x10516cf8u, 1.0f);
    detail::writeGuest<f32>(0x10516d00u, 0.0f);
    detail::writeGuest<f32>(0x10516d18u, 0.0f);
    detail::writeGuest<f32>(0x10516cfcu, 0.0f);
    detail::writeGuest<f32>(0x10516d28u, 0.0f);
    u32 val_6 = (0x10510000u + 0x6d28u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10516d58u, 1.0f);
    u32 val_7 = (0x10510000u + 0x6d58u);
    detail::writeGuest<f32>(0x10516cc8u, 0.5f);
    detail::writeGuest<f32>(0x10516da4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516db0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516db8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x6db8u);
    detail::writeGuest<f32>(0x10516d94u, 0.5f);
    detail::writeGuest<f32>(0x10516dd0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516d88u, 1.0f);
    detail::writeGuest<f32>(0x10516d8cu, 0.0f);
    detail::writeGuest<f32>(0x10516d90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10516dccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516dc8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10516dacu, 1.0f);
    detail::writeGuest<f32>(0x10516da8u, 0.0f);
    detail::writeGuest<f32>(0x10516db4u, 0.5f);
    detail::writeGuest<f32>(0x10516d74u, 0.5f);
    detail::writeGuest<f32>(0x10516d68u, 1.0f);
    detail::writeGuest<f32>(0x10516d6cu, 1.0f);
    detail::writeGuest<f32>(0x10516d70u, 0.0f);
    detail::writeGuest<f32>(0x10516da0u, 1.0f);
    detail::writeGuest<f32>(0x10516d9cu, 1.0f);
    detail::writeGuest<f32>(0x10516d98u, 0.0f);
    detail::writeGuest<f32>(0x10516d84u, 1.0f);
    detail::writeGuest<f32>(0x10516d78u, 1.0f);
    detail::writeGuest<f32>(0x10516d80u, 1.0f);
    detail::writeGuest<f32>(0x10516d7cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c7ed38, &action_helper_02c7ed38);

ksys::act::ai::ActionBase* action_helper_02c8121c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10516de8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x6de8u);
    detail::writeGuest<f32>(0x10516ddcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10516de4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10516dd8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10516de0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516e08u, 0.5f);
    u32 val_2 = (0x10510000u + 0x6e08u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10516de5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10516df8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x6df8u);
    detail::writeGuest<f32>(0x10516e24u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516e34u, 1.0f);
    detail::writeGuest<f32>(0x10516e5cu, 0.0f);
    detail::writeGuest<f32>(0x10516e58u, 1.0f);
    detail::writeGuest<f32>(0x10516e44u, 0.5f);
    detail::writeGuest<u32>(0x10516dd4u, 0x0u);
    detail::writeGuest<f32>(0x10516e60u, 0.0f);
    detail::writeGuest<f32>(0x10516e64u, 0.5f);
    detail::writeGuest<f32>(0x10516e88u, 0.0f);
    u32 val_4 = (0x10510000u + 0x6e88u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516e38u, 1.0f);
    detail::writeGuest<f32>(0x10516e30u, 1.0f);
    detail::writeGuest<f32>(0x10516e98u, 0.0f);
    u32 val_5 = (0x10510000u + 0x6e98u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516e6cu, 1.0f);
    detail::writeGuest<f32>(0x10516e70u, 0.0f);
    detail::writeGuest<f32>(0x10516e3cu, 1.0f);
    detail::writeGuest<f32>(0x10516e40u, 1.0f);
    detail::writeGuest<f32>(0x10516e28u, 1.0f);
    detail::writeGuest<f32>(0x10516e2cu, 1.0f);
    detail::writeGuest<f32>(0x10516e20u, 0.5f);
    detail::writeGuest<f32>(0x10516e74u, 1.0f);
    detail::writeGuest<f32>(0x10516e1cu, 0.5f);
    detail::writeGuest<f32>(0x10516e54u, 1.0f);
    detail::writeGuest<f32>(0x10516e48u, 1.0f);
    detail::writeGuest<f32>(0x10516e50u, 0.0f);
    detail::writeGuest<f32>(0x10516e68u, 0.0f);
    detail::writeGuest<f32>(0x10516e4cu, 0.0f);
    detail::writeGuest<f32>(0x10516e78u, 0.0f);
    u32 val_6 = (0x10510000u + 0x6e78u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10516ea8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x6ea8u);
    detail::writeGuest<f32>(0x10516e18u, 0.5f);
    detail::writeGuest<f32>(0x10516ef4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516f00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516f08u, 0.0f);
    u32 val_8 = (0x10510000u + 0x6f08u);
    detail::writeGuest<f32>(0x10516ee4u, 0.5f);
    detail::writeGuest<f32>(0x10516f20u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516ed8u, 1.0f);
    detail::writeGuest<f32>(0x10516edcu, 0.0f);
    detail::writeGuest<f32>(0x10516ee0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10516f1cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10516f18u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10516efcu, 1.0f);
    detail::writeGuest<f32>(0x10516ef8u, 0.0f);
    detail::writeGuest<f32>(0x10516f04u, 0.5f);
    detail::writeGuest<f32>(0x10516ec4u, 0.5f);
    detail::writeGuest<f32>(0x10516eb8u, 1.0f);
    detail::writeGuest<f32>(0x10516ebcu, 1.0f);
    detail::writeGuest<f32>(0x10516ec0u, 0.0f);
    detail::writeGuest<f32>(0x10516ef0u, 1.0f);
    detail::writeGuest<f32>(0x10516eecu, 1.0f);
    detail::writeGuest<f32>(0x10516ee8u, 0.0f);
    detail::writeGuest<f32>(0x10516ed4u, 1.0f);
    detail::writeGuest<f32>(0x10516ec8u, 1.0f);
    detail::writeGuest<f32>(0x10516ed0u, 1.0f);
    detail::writeGuest<f32>(0x10516eccu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8121c, &action_helper_02c8121c);

ksys::act::ai::ActionBase* action_helper_02c81854() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x0u);
}
BOTW_EXPORT(0x02c81854, &action_helper_02c81854);

ksys::act::ai::ActionBase* action_helper_02c82228(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10516f38u, 0.0f);
    u32 val_1 = (0x10510000u + 0x6f38u);
    detail::writeGuest<f32>(0x10516f2cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10516f34u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10516f28u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10516f30u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516f58u, 0.5f);
    u32 val_2 = (0x10510000u + 0x6f58u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10516f35u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10516f48u, 0.0f);
    u32 val_3 = (0x10510000u + 0x6f48u);
    detail::writeGuest<f32>(0x10516f74u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10516f84u, 1.0f);
    detail::writeGuest<f32>(0x10516facu, 0.0f);
    detail::writeGuest<f32>(0x10516fa8u, 1.0f);
    detail::writeGuest<f32>(0x10516f94u, 0.5f);
    detail::writeGuest<u32>(0x10516f24u, 0x0u);
    detail::writeGuest<f32>(0x10516fb0u, 0.0f);
    detail::writeGuest<f32>(0x10516fb4u, 0.5f);
    detail::writeGuest<f32>(0x10516fd8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x6fd8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516f88u, 1.0f);
    detail::writeGuest<f32>(0x10516f80u, 1.0f);
    detail::writeGuest<f32>(0x10516fe8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x6fe8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10516fbcu, 1.0f);
    detail::writeGuest<f32>(0x10516fc0u, 0.0f);
    detail::writeGuest<f32>(0x10516f8cu, 1.0f);
    detail::writeGuest<f32>(0x10516f90u, 1.0f);
    detail::writeGuest<f32>(0x10516f78u, 1.0f);
    detail::writeGuest<f32>(0x10516f7cu, 1.0f);
    detail::writeGuest<f32>(0x10516f70u, 0.5f);
    detail::writeGuest<f32>(0x10516fc4u, 1.0f);
    detail::writeGuest<f32>(0x10516f6cu, 0.5f);
    detail::writeGuest<f32>(0x10516fa4u, 1.0f);
    detail::writeGuest<f32>(0x10516f98u, 1.0f);
    detail::writeGuest<f32>(0x10516fa0u, 0.0f);
    detail::writeGuest<f32>(0x10516fb8u, 0.0f);
    detail::writeGuest<f32>(0x10516f9cu, 0.0f);
    detail::writeGuest<f32>(0x10516fc8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x6fc8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10516ff8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x6ff8u);
    detail::writeGuest<f32>(0x10516f68u, 0.5f);
    detail::writeGuest<f32>(0x10517044u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517050u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517058u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7058u);
    detail::writeGuest<f32>(0x10517034u, 0.5f);
    detail::writeGuest<f32>(0x10517070u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517028u, 1.0f);
    detail::writeGuest<f32>(0x1051702cu, 0.0f);
    detail::writeGuest<f32>(0x10517030u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051706cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517068u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051704cu, 1.0f);
    detail::writeGuest<f32>(0x10517048u, 0.0f);
    detail::writeGuest<f32>(0x10517054u, 0.5f);
    detail::writeGuest<f32>(0x10517014u, 0.5f);
    detail::writeGuest<f32>(0x10517008u, 1.0f);
    detail::writeGuest<f32>(0x1051700cu, 1.0f);
    detail::writeGuest<f32>(0x10517010u, 0.0f);
    detail::writeGuest<f32>(0x10517040u, 1.0f);
    detail::writeGuest<f32>(0x1051703cu, 1.0f);
    detail::writeGuest<f32>(0x10517038u, 0.0f);
    detail::writeGuest<f32>(0x10517024u, 1.0f);
    detail::writeGuest<f32>(0x10517018u, 1.0f);
    detail::writeGuest<f32>(0x10517020u, 1.0f);
    detail::writeGuest<f32>(0x1051701cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c82228, &action_helper_02c82228);

ksys::act::ai::ActionBase* action_helper_02c82860() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c82860, &action_helper_02c82860);

ksys::act::ai::ActionBase* action_helper_02c83278(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10517088u, 0.0f);
    u32 val_1 = (0x10510000u + 0x7088u);
    detail::writeGuest<f32>(0x1051707cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10517084u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10517078u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10517080u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105170a8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x70a8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10517085u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517098u, 0.0f);
    u32 val_3 = (0x10510000u + 0x7098u);
    detail::writeGuest<f32>(0x105170c4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105170d4u, 1.0f);
    detail::writeGuest<f32>(0x105170fcu, 0.0f);
    detail::writeGuest<f32>(0x105170f8u, 1.0f);
    detail::writeGuest<f32>(0x105170e4u, 0.5f);
    detail::writeGuest<u32>(0x10517074u, 0x0u);
    detail::writeGuest<f32>(0x10517100u, 0.0f);
    detail::writeGuest<f32>(0x10517104u, 0.5f);
    detail::writeGuest<f32>(0x10517128u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7128u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105170d8u, 1.0f);
    detail::writeGuest<f32>(0x105170d0u, 1.0f);
    detail::writeGuest<f32>(0x10517138u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7138u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051710cu, 1.0f);
    detail::writeGuest<f32>(0x10517110u, 0.0f);
    detail::writeGuest<f32>(0x105170dcu, 1.0f);
    detail::writeGuest<f32>(0x105170e0u, 1.0f);
    detail::writeGuest<f32>(0x105170c8u, 1.0f);
    detail::writeGuest<f32>(0x105170ccu, 1.0f);
    detail::writeGuest<f32>(0x105170c0u, 0.5f);
    detail::writeGuest<f32>(0x10517114u, 1.0f);
    detail::writeGuest<f32>(0x105170bcu, 0.5f);
    detail::writeGuest<f32>(0x105170f4u, 1.0f);
    detail::writeGuest<f32>(0x105170e8u, 1.0f);
    detail::writeGuest<f32>(0x105170f0u, 0.0f);
    detail::writeGuest<f32>(0x10517108u, 0.0f);
    detail::writeGuest<f32>(0x105170ecu, 0.0f);
    detail::writeGuest<f32>(0x10517118u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7118u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517148u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7148u);
    detail::writeGuest<f32>(0x105170b8u, 0.5f);
    detail::writeGuest<f32>(0x10517194u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105171a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105171a8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x71a8u);
    detail::writeGuest<f32>(0x10517184u, 0.5f);
    detail::writeGuest<f32>(0x105171c0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517178u, 1.0f);
    detail::writeGuest<f32>(0x1051717cu, 0.0f);
    detail::writeGuest<f32>(0x10517180u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105171bcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105171b8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051719cu, 1.0f);
    detail::writeGuest<f32>(0x10517198u, 0.0f);
    detail::writeGuest<f32>(0x105171a4u, 0.5f);
    detail::writeGuest<f32>(0x10517164u, 0.5f);
    detail::writeGuest<f32>(0x10517158u, 1.0f);
    detail::writeGuest<f32>(0x1051715cu, 1.0f);
    detail::writeGuest<f32>(0x10517160u, 0.0f);
    detail::writeGuest<f32>(0x10517190u, 1.0f);
    detail::writeGuest<f32>(0x1051718cu, 1.0f);
    detail::writeGuest<f32>(0x10517188u, 0.0f);
    detail::writeGuest<f32>(0x10517174u, 1.0f);
    detail::writeGuest<f32>(0x10517168u, 1.0f);
    detail::writeGuest<f32>(0x10517170u, 1.0f);
    detail::writeGuest<f32>(0x1051716cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c83278, &action_helper_02c83278);

ksys::act::ai::ActionBase* action_helper_02c838ec() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c838ec, &action_helper_02c838ec);

ksys::act::ai::ActionBase* action_helper_02c83fd0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105171d8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x71d8u);
    detail::writeGuest<f32>(0x105171ccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105171d4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105171c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105171d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105171f8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x71f8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105171d5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105171e8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x71e8u);
    detail::writeGuest<f32>(0x10517214u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517224u, 1.0f);
    detail::writeGuest<f32>(0x1051724cu, 0.0f);
    detail::writeGuest<f32>(0x10517248u, 1.0f);
    detail::writeGuest<f32>(0x10517234u, 0.5f);
    detail::writeGuest<u32>(0x105171c4u, 0x0u);
    detail::writeGuest<f32>(0x10517250u, 0.0f);
    detail::writeGuest<f32>(0x10517254u, 0.5f);
    detail::writeGuest<f32>(0x10517278u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7278u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517228u, 1.0f);
    detail::writeGuest<f32>(0x10517220u, 1.0f);
    detail::writeGuest<f32>(0x10517288u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7288u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051725cu, 1.0f);
    detail::writeGuest<f32>(0x10517260u, 0.0f);
    detail::writeGuest<f32>(0x1051722cu, 1.0f);
    detail::writeGuest<f32>(0x10517230u, 1.0f);
    detail::writeGuest<f32>(0x10517218u, 1.0f);
    detail::writeGuest<f32>(0x1051721cu, 1.0f);
    detail::writeGuest<f32>(0x10517210u, 0.5f);
    detail::writeGuest<f32>(0x10517264u, 1.0f);
    detail::writeGuest<f32>(0x1051720cu, 0.5f);
    detail::writeGuest<f32>(0x10517244u, 1.0f);
    detail::writeGuest<f32>(0x10517238u, 1.0f);
    detail::writeGuest<f32>(0x10517240u, 0.0f);
    detail::writeGuest<f32>(0x10517258u, 0.0f);
    detail::writeGuest<f32>(0x1051723cu, 0.0f);
    detail::writeGuest<f32>(0x10517268u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7268u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517298u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7298u);
    detail::writeGuest<f32>(0x10517208u, 0.5f);
    detail::writeGuest<f32>(0x105172e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105172f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105172f8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x72f8u);
    detail::writeGuest<f32>(0x105172d4u, 0.5f);
    detail::writeGuest<f32>(0x10517310u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105172c8u, 1.0f);
    detail::writeGuest<f32>(0x105172ccu, 0.0f);
    detail::writeGuest<f32>(0x105172d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051730cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517308u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105172ecu, 1.0f);
    detail::writeGuest<f32>(0x105172e8u, 0.0f);
    detail::writeGuest<f32>(0x105172f4u, 0.5f);
    detail::writeGuest<f32>(0x105172b4u, 0.5f);
    detail::writeGuest<f32>(0x105172a8u, 1.0f);
    detail::writeGuest<f32>(0x105172acu, 1.0f);
    detail::writeGuest<f32>(0x105172b0u, 0.0f);
    detail::writeGuest<f32>(0x105172e0u, 1.0f);
    detail::writeGuest<f32>(0x105172dcu, 1.0f);
    detail::writeGuest<f32>(0x105172d8u, 0.0f);
    detail::writeGuest<f32>(0x105172c4u, 1.0f);
    detail::writeGuest<f32>(0x105172b8u, 1.0f);
    detail::writeGuest<f32>(0x105172c0u, 1.0f);
    detail::writeGuest<f32>(0x105172bcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c83fd0, &action_helper_02c83fd0);

ksys::act::ai::ActionBase* action_helper_02c843d8() {
    return detail::globalPtr<ksys::act::ai::ActionBase>(0x1u);
}
BOTW_EXPORT(0x02c843d8, &action_helper_02c843d8);

ksys::act::ai::ActionBase* action_helper_02c84bb4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10517328u, 0.0f);
    u32 val_1 = (0x10510000u + 0x7328u);
    detail::writeGuest<f32>(0x1051731cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10517324u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10517318u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10517320u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517348u, 0.5f);
    u32 val_2 = (0x10510000u + 0x7348u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10517325u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517338u, 0.0f);
    u32 val_3 = (0x10510000u + 0x7338u);
    detail::writeGuest<f32>(0x10517364u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517374u, 1.0f);
    detail::writeGuest<f32>(0x1051739cu, 0.0f);
    detail::writeGuest<f32>(0x10517398u, 1.0f);
    detail::writeGuest<f32>(0x10517384u, 0.5f);
    detail::writeGuest<u32>(0x10517314u, 0x0u);
    detail::writeGuest<f32>(0x105173a0u, 0.0f);
    detail::writeGuest<f32>(0x105173a4u, 0.5f);
    detail::writeGuest<f32>(0x105173c8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x73c8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517378u, 1.0f);
    detail::writeGuest<f32>(0x10517370u, 1.0f);
    detail::writeGuest<f32>(0x105173d8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x73d8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105173acu, 1.0f);
    detail::writeGuest<f32>(0x105173b0u, 0.0f);
    detail::writeGuest<f32>(0x1051737cu, 1.0f);
    detail::writeGuest<f32>(0x10517380u, 1.0f);
    detail::writeGuest<f32>(0x10517368u, 1.0f);
    detail::writeGuest<f32>(0x1051736cu, 1.0f);
    detail::writeGuest<f32>(0x10517360u, 0.5f);
    detail::writeGuest<f32>(0x105173b4u, 1.0f);
    detail::writeGuest<f32>(0x1051735cu, 0.5f);
    detail::writeGuest<f32>(0x10517394u, 1.0f);
    detail::writeGuest<f32>(0x10517388u, 1.0f);
    detail::writeGuest<f32>(0x10517390u, 0.0f);
    detail::writeGuest<f32>(0x105173a8u, 0.0f);
    detail::writeGuest<f32>(0x1051738cu, 0.0f);
    detail::writeGuest<f32>(0x105173b8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x73b8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105173e8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x73e8u);
    detail::writeGuest<f32>(0x10517358u, 0.5f);
    detail::writeGuest<f32>(0x10517434u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517440u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517448u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7448u);
    detail::writeGuest<f32>(0x10517424u, 0.5f);
    detail::writeGuest<f32>(0x10517460u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517418u, 1.0f);
    detail::writeGuest<f32>(0x1051741cu, 0.0f);
    detail::writeGuest<f32>(0x10517420u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051745cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517458u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051743cu, 1.0f);
    detail::writeGuest<f32>(0x10517438u, 0.0f);
    detail::writeGuest<f32>(0x10517444u, 0.5f);
    detail::writeGuest<f32>(0x10517404u, 0.5f);
    detail::writeGuest<f32>(0x105173f8u, 1.0f);
    detail::writeGuest<f32>(0x105173fcu, 1.0f);
    detail::writeGuest<f32>(0x10517400u, 0.0f);
    detail::writeGuest<f32>(0x10517430u, 1.0f);
    detail::writeGuest<f32>(0x1051742cu, 1.0f);
    detail::writeGuest<f32>(0x10517428u, 0.0f);
    detail::writeGuest<f32>(0x10517414u, 1.0f);
    detail::writeGuest<f32>(0x10517408u, 1.0f);
    detail::writeGuest<f32>(0x10517410u, 1.0f);
    detail::writeGuest<f32>(0x1051740cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c84bb4, &action_helper_02c84bb4);

ksys::act::ai::ActionBase* action_helper_02c8584c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10517478u, 0.0f);
    u32 val_1 = (0x10510000u + 0x7478u);
    detail::writeGuest<f32>(0x1051746cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10517474u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10517468u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10517470u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517498u, 0.5f);
    u32 val_2 = (0x10510000u + 0x7498u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10517475u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517488u, 0.0f);
    u32 val_3 = (0x10510000u + 0x7488u);
    detail::writeGuest<f32>(0x105174b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105174c4u, 1.0f);
    detail::writeGuest<f32>(0x105174ecu, 0.0f);
    detail::writeGuest<f32>(0x105174e8u, 1.0f);
    detail::writeGuest<f32>(0x105174d4u, 0.5f);
    detail::writeGuest<u32>(0x10517464u, 0x0u);
    detail::writeGuest<f32>(0x105174f0u, 0.0f);
    detail::writeGuest<f32>(0x105174f4u, 0.5f);
    detail::writeGuest<f32>(0x10517518u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7518u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105174c8u, 1.0f);
    detail::writeGuest<f32>(0x105174c0u, 1.0f);
    detail::writeGuest<f32>(0x10517528u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7528u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105174fcu, 1.0f);
    detail::writeGuest<f32>(0x10517500u, 0.0f);
    detail::writeGuest<f32>(0x105174ccu, 1.0f);
    detail::writeGuest<f32>(0x105174d0u, 1.0f);
    detail::writeGuest<f32>(0x105174b8u, 1.0f);
    detail::writeGuest<f32>(0x105174bcu, 1.0f);
    detail::writeGuest<f32>(0x105174b0u, 0.5f);
    detail::writeGuest<f32>(0x10517504u, 1.0f);
    detail::writeGuest<f32>(0x105174acu, 0.5f);
    detail::writeGuest<f32>(0x105174e4u, 1.0f);
    detail::writeGuest<f32>(0x105174d8u, 1.0f);
    detail::writeGuest<f32>(0x105174e0u, 0.0f);
    detail::writeGuest<f32>(0x105174f8u, 0.0f);
    detail::writeGuest<f32>(0x105174dcu, 0.0f);
    detail::writeGuest<f32>(0x10517508u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7508u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517538u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7538u);
    detail::writeGuest<f32>(0x105174a8u, 0.5f);
    detail::writeGuest<f32>(0x10517584u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517590u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517598u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7598u);
    detail::writeGuest<f32>(0x10517574u, 0.5f);
    detail::writeGuest<f32>(0x105175b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517568u, 1.0f);
    detail::writeGuest<f32>(0x1051756cu, 0.0f);
    detail::writeGuest<f32>(0x10517570u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105175acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105175a8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051758cu, 1.0f);
    detail::writeGuest<f32>(0x10517588u, 0.0f);
    detail::writeGuest<f32>(0x10517594u, 0.5f);
    detail::writeGuest<f32>(0x10517554u, 0.5f);
    detail::writeGuest<f32>(0x10517548u, 1.0f);
    detail::writeGuest<f32>(0x1051754cu, 1.0f);
    detail::writeGuest<f32>(0x10517550u, 0.0f);
    detail::writeGuest<f32>(0x10517580u, 1.0f);
    detail::writeGuest<f32>(0x1051757cu, 1.0f);
    detail::writeGuest<f32>(0x10517578u, 0.0f);
    detail::writeGuest<f32>(0x10517564u, 1.0f);
    detail::writeGuest<f32>(0x10517558u, 1.0f);
    detail::writeGuest<f32>(0x10517560u, 1.0f);
    detail::writeGuest<f32>(0x1051755cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8584c, &action_helper_02c8584c);

ksys::act::ai::ActionBase* action_helper_02c865e8(void* param_p0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p0;
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105175d8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x75d8u);
    detail::writeGuest<f32>(0x105175ccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105175d4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105175c8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105175d0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105175f8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x75f8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105175d5u, static_cast<u8>(0xfeu));
    detail::writeGuest<f32>(0x10517614u, 0.5f);
    detail::writeGuest<f32>(0x105175e8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x75e8u);
    detail::writeGuest<f32>(0x10517624u, 1.0f);
    detail::writeGuest<f32>(0x1051764cu, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeGuest<f32>(0x10517634u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517648u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<u32>(0x105175b4u, 0x0u);
    detail::writeGuest<f32>(0x10517628u, 1.0f);
    detail::writeGuest<f32>(0x10517668u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7668u);
    detail::writeGuest<f32>(0x1051765cu, 1.0f);
    detail::writeGuest<f32>(0x10517660u, 0.0f);
    detail::writeGuest<f32>(0x10517664u, 1.0f);
    detail::writeGuest<f32>(0x10517650u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517678u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7678u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 1.0f);
    detail::writeGuest<f32>(0x1051762cu, 1.0f);
    detail::writeGuest<f32>(0x10517630u, 1.0f);
    detail::writeGuest<f32>(0x10517688u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7688u);
    detail::writeGuest<f32>(0x10517620u, 1.0f);
    detail::writeGuest<f32>(0x10517654u, 0.5f);
    detail::writeGuest<f32>(0x10517618u, 1.0f);
    detail::writeGuest<f32>(0x1051761cu, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517658u, 0.0f);
    detail::writeGuest<f32>(0x10517610u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517644u, 1.0f);
    detail::writeGuest<f32>(0x10517698u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7698u);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051760cu, 0.5f);
    detail::writeGuest<f32>(0x10517638u, 1.0f);
    detail::writeGuest<f32>(0x10517640u, 0.0f);
    detail::writeGuest<f32>(0x1051763cu, 0.0f);
    detail::writeGuest<f32>(0x105176b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeGuest<f32>(0x105176e4u, 1.0f);
    detail::writeGuest<f32>(0x10517608u, 0.5f);
    detail::writeGuest<f32>(0x105176d4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105176f8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x76f8u);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105176c4u, 1.0f);
    detail::writeGuest<f32>(0x105176f0u, 1.0f);
    detail::writeGuest<u32>(0x105175c0u, 0x0u);
    detail::writeGuest<f32>(0x10517710u, 3.4028235e+38f);
    detail::writeGuest<u32>(0x105175bcu, 0x0u);
    detail::writeGuest<f32>(0x1051770cu, 3.4028235e+38f);
    detail::writeGuest<u32>(0x105175b8u, 0x0u);
    detail::writeGuest<f32>(0x105176e0u, 1.0f);
    detail::writeGuest<f32>(0x105176ecu, 1.0f);
    detail::writeGuest<f32>(0x105176f4u, 0.5f);
    detail::writeGuest<f32>(0x105176c0u, 1.0f);
    detail::writeGuest<f32>(0x105176bcu, 0.0f);
    detail::writeGuest<f32>(0x105176c8u, 1.0f);
    detail::writeGuest<f32>(0x105176ccu, 0.0f);
    detail::writeGuest<f32>(0x105176d0u, 1.0f);
    detail::writeGuest<f32>(0x105176dcu, 1.0f);
    detail::writeGuest<f32>(0x105176d8u, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105176a8u, 1.0f);
    detail::writeGuest<f32>(0x105176acu, 1.0f);
    detail::writeGuest<f32>(0x105176b0u, 0.0f);
    detail::writeGuest<f32>(0x10517708u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105176e8u, 0.0f);
    detail::writeGuest<u32>(0x105175c4u, 0x0u);
    detail::writeGuest<f32>(0x105176b8u, 1.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c865e8, &action_helper_02c865e8);

ksys::act::ai::ActionBase* action_helper_02c86d64(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10517728u, 0.0f);
    u32 val_1 = (0x10510000u + 0x7728u);
    detail::writeGuest<f32>(0x1051771cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10517724u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10517718u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10517720u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517748u, 0.5f);
    u32 val_2 = (0x10510000u + 0x7748u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10517725u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517738u, 0.0f);
    u32 val_3 = (0x10510000u + 0x7738u);
    detail::writeGuest<f32>(0x10517764u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517774u, 1.0f);
    detail::writeGuest<f32>(0x1051779cu, 0.0f);
    detail::writeGuest<f32>(0x10517798u, 1.0f);
    detail::writeGuest<f32>(0x10517784u, 0.5f);
    detail::writeGuest<u32>(0x10517714u, 0x0u);
    detail::writeGuest<f32>(0x105177a0u, 0.0f);
    detail::writeGuest<f32>(0x105177a4u, 0.5f);
    detail::writeGuest<f32>(0x105177c8u, 0.0f);
    u32 val_4 = (0x10510000u + 0x77c8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517778u, 1.0f);
    detail::writeGuest<f32>(0x10517770u, 1.0f);
    detail::writeGuest<f32>(0x105177d8u, 0.0f);
    u32 val_5 = (0x10510000u + 0x77d8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105177acu, 1.0f);
    detail::writeGuest<f32>(0x105177b0u, 0.0f);
    detail::writeGuest<f32>(0x1051777cu, 1.0f);
    detail::writeGuest<f32>(0x10517780u, 1.0f);
    detail::writeGuest<f32>(0x10517768u, 1.0f);
    detail::writeGuest<f32>(0x1051776cu, 1.0f);
    detail::writeGuest<f32>(0x10517760u, 0.5f);
    detail::writeGuest<f32>(0x105177b4u, 1.0f);
    detail::writeGuest<f32>(0x1051775cu, 0.5f);
    detail::writeGuest<f32>(0x10517794u, 1.0f);
    detail::writeGuest<f32>(0x10517788u, 1.0f);
    detail::writeGuest<f32>(0x10517790u, 0.0f);
    detail::writeGuest<f32>(0x105177a8u, 0.0f);
    detail::writeGuest<f32>(0x1051778cu, 0.0f);
    detail::writeGuest<f32>(0x105177b8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x77b8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105177e8u, 1.0f);
    u32 val_7 = (0x10510000u + 0x77e8u);
    detail::writeGuest<f32>(0x10517758u, 0.5f);
    detail::writeGuest<f32>(0x10517834u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517840u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517848u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7848u);
    detail::writeGuest<f32>(0x10517824u, 0.5f);
    detail::writeGuest<f32>(0x10517860u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517818u, 1.0f);
    detail::writeGuest<f32>(0x1051781cu, 0.0f);
    detail::writeGuest<f32>(0x10517820u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051785cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517858u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051783cu, 1.0f);
    detail::writeGuest<f32>(0x10517838u, 0.0f);
    detail::writeGuest<f32>(0x10517844u, 0.5f);
    detail::writeGuest<f32>(0x10517804u, 0.5f);
    detail::writeGuest<f32>(0x105177f8u, 1.0f);
    detail::writeGuest<f32>(0x105177fcu, 1.0f);
    detail::writeGuest<f32>(0x10517800u, 0.0f);
    detail::writeGuest<f32>(0x10517830u, 1.0f);
    detail::writeGuest<f32>(0x1051782cu, 1.0f);
    detail::writeGuest<f32>(0x10517828u, 0.0f);
    detail::writeGuest<f32>(0x10517814u, 1.0f);
    detail::writeGuest<f32>(0x10517808u, 1.0f);
    detail::writeGuest<f32>(0x10517810u, 1.0f);
    detail::writeGuest<f32>(0x1051780cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c86d64, &action_helper_02c86d64);

ksys::act::ai::ActionBase* action_helper_02c887a4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10517878u, 0.0f);
    u32 val_1 = (0x10510000u + 0x7878u);
    detail::writeGuest<f32>(0x1051786cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10517874u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10517868u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10517870u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517898u, 0.5f);
    u32 val_2 = (0x10510000u + 0x7898u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10517875u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517888u, 0.0f);
    u32 val_3 = (0x10510000u + 0x7888u);
    detail::writeGuest<f32>(0x105178b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105178c4u, 1.0f);
    detail::writeGuest<f32>(0x105178ecu, 0.0f);
    detail::writeGuest<f32>(0x105178e8u, 1.0f);
    detail::writeGuest<f32>(0x105178d4u, 0.5f);
    detail::writeGuest<u32>(0x10517864u, 0x0u);
    detail::writeGuest<f32>(0x105178f0u, 0.0f);
    detail::writeGuest<f32>(0x105178f4u, 0.5f);
    detail::writeGuest<f32>(0x10517918u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7918u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105178c8u, 1.0f);
    detail::writeGuest<f32>(0x105178c0u, 1.0f);
    detail::writeGuest<f32>(0x10517928u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7928u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105178fcu, 1.0f);
    detail::writeGuest<f32>(0x10517900u, 0.0f);
    detail::writeGuest<f32>(0x105178ccu, 1.0f);
    detail::writeGuest<f32>(0x105178d0u, 1.0f);
    detail::writeGuest<f32>(0x105178b8u, 1.0f);
    detail::writeGuest<f32>(0x105178bcu, 1.0f);
    detail::writeGuest<f32>(0x105178b0u, 0.5f);
    detail::writeGuest<f32>(0x10517904u, 1.0f);
    detail::writeGuest<f32>(0x105178acu, 0.5f);
    detail::writeGuest<f32>(0x105178e4u, 1.0f);
    detail::writeGuest<f32>(0x105178d8u, 1.0f);
    detail::writeGuest<f32>(0x105178e0u, 0.0f);
    detail::writeGuest<f32>(0x105178f8u, 0.0f);
    detail::writeGuest<f32>(0x105178dcu, 0.0f);
    detail::writeGuest<f32>(0x10517908u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7908u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517938u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7938u);
    detail::writeGuest<f32>(0x105178a8u, 0.5f);
    detail::writeGuest<f32>(0x10517984u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517990u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517998u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7998u);
    detail::writeGuest<f32>(0x10517974u, 0.5f);
    detail::writeGuest<f32>(0x105179b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517968u, 1.0f);
    detail::writeGuest<f32>(0x1051796cu, 0.0f);
    detail::writeGuest<f32>(0x10517970u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105179acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105179a8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051798cu, 1.0f);
    detail::writeGuest<f32>(0x10517988u, 0.0f);
    detail::writeGuest<f32>(0x10517994u, 0.5f);
    detail::writeGuest<f32>(0x10517954u, 0.5f);
    detail::writeGuest<f32>(0x10517948u, 1.0f);
    detail::writeGuest<f32>(0x1051794cu, 1.0f);
    detail::writeGuest<f32>(0x10517950u, 0.0f);
    detail::writeGuest<f32>(0x10517980u, 1.0f);
    detail::writeGuest<f32>(0x1051797cu, 1.0f);
    detail::writeGuest<f32>(0x10517978u, 0.0f);
    detail::writeGuest<f32>(0x10517964u, 1.0f);
    detail::writeGuest<f32>(0x10517958u, 1.0f);
    detail::writeGuest<f32>(0x10517960u, 1.0f);
    detail::writeGuest<f32>(0x1051795cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c887a4, &action_helper_02c887a4);

ksys::act::ai::ActionBase* action_helper_02c8907c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105179c8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x79c8u);
    detail::writeGuest<f32>(0x105179bcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105179c4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105179b8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105179c0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105179e8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x79e8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105179c5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105179d8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x79d8u);
    detail::writeGuest<f32>(0x10517a04u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517a14u, 1.0f);
    detail::writeGuest<f32>(0x10517a3cu, 0.0f);
    detail::writeGuest<f32>(0x10517a38u, 1.0f);
    detail::writeGuest<f32>(0x10517a24u, 0.5f);
    detail::writeGuest<u32>(0x105179b4u, 0x0u);
    detail::writeGuest<f32>(0x10517a40u, 0.0f);
    detail::writeGuest<f32>(0x10517a44u, 0.5f);
    detail::writeGuest<f32>(0x10517a68u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7a68u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517a18u, 1.0f);
    detail::writeGuest<f32>(0x10517a10u, 1.0f);
    detail::writeGuest<f32>(0x10517a78u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7a78u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517a4cu, 1.0f);
    detail::writeGuest<f32>(0x10517a50u, 0.0f);
    detail::writeGuest<f32>(0x10517a1cu, 1.0f);
    detail::writeGuest<f32>(0x10517a20u, 1.0f);
    detail::writeGuest<f32>(0x10517a08u, 1.0f);
    detail::writeGuest<f32>(0x10517a0cu, 1.0f);
    detail::writeGuest<f32>(0x10517a00u, 0.5f);
    detail::writeGuest<f32>(0x10517a54u, 1.0f);
    detail::writeGuest<f32>(0x105179fcu, 0.5f);
    detail::writeGuest<f32>(0x10517a34u, 1.0f);
    detail::writeGuest<f32>(0x10517a28u, 1.0f);
    detail::writeGuest<f32>(0x10517a30u, 0.0f);
    detail::writeGuest<f32>(0x10517a48u, 0.0f);
    detail::writeGuest<f32>(0x10517a2cu, 0.0f);
    detail::writeGuest<f32>(0x10517a58u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7a58u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517a88u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7a88u);
    detail::writeGuest<f32>(0x105179f8u, 0.5f);
    detail::writeGuest<f32>(0x10517ad4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517ae0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517ae8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7ae8u);
    detail::writeGuest<f32>(0x10517ac4u, 0.5f);
    detail::writeGuest<f32>(0x10517b00u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517ab8u, 1.0f);
    detail::writeGuest<f32>(0x10517abcu, 0.0f);
    detail::writeGuest<f32>(0x10517ac0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10517afcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517af8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10517adcu, 1.0f);
    detail::writeGuest<f32>(0x10517ad8u, 0.0f);
    detail::writeGuest<f32>(0x10517ae4u, 0.5f);
    detail::writeGuest<f32>(0x10517aa4u, 0.5f);
    detail::writeGuest<f32>(0x10517a98u, 1.0f);
    detail::writeGuest<f32>(0x10517a9cu, 1.0f);
    detail::writeGuest<f32>(0x10517aa0u, 0.0f);
    detail::writeGuest<f32>(0x10517ad0u, 1.0f);
    detail::writeGuest<f32>(0x10517accu, 1.0f);
    detail::writeGuest<f32>(0x10517ac8u, 0.0f);
    detail::writeGuest<f32>(0x10517ab4u, 1.0f);
    detail::writeGuest<f32>(0x10517aa8u, 1.0f);
    detail::writeGuest<f32>(0x10517ab0u, 1.0f);
    detail::writeGuest<f32>(0x10517aacu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8907c, &action_helper_02c8907c);

ksys::act::ai::ActionBase* action_helper_02c8a904(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c8a904, &action_helper_02c8a904);

ksys::act::ai::ActionBase* action_helper_02c8ad44(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10517c68u, 0.0f);
    u32 val_1 = (0x10510000u + 0x7c68u);
    detail::writeGuest<f32>(0x10517c5cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10517c64u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10517c58u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10517c60u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517c88u, 0.5f);
    u32 val_2 = (0x10510000u + 0x7c88u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10517c65u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517c78u, 0.0f);
    u32 val_3 = (0x10510000u + 0x7c78u);
    detail::writeGuest<f32>(0x10517ca4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517cb4u, 1.0f);
    detail::writeGuest<f32>(0x10517cdcu, 0.0f);
    detail::writeGuest<f32>(0x10517cd8u, 1.0f);
    detail::writeGuest<f32>(0x10517cc4u, 0.5f);
    detail::writeGuest<u32>(0x10517c54u, 0x0u);
    detail::writeGuest<f32>(0x10517ce0u, 0.0f);
    detail::writeGuest<f32>(0x10517ce4u, 0.5f);
    detail::writeGuest<f32>(0x10517d08u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7d08u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517cb8u, 1.0f);
    detail::writeGuest<f32>(0x10517cb0u, 1.0f);
    detail::writeGuest<f32>(0x10517d18u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7d18u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517cecu, 1.0f);
    detail::writeGuest<f32>(0x10517cf0u, 0.0f);
    detail::writeGuest<f32>(0x10517cbcu, 1.0f);
    detail::writeGuest<f32>(0x10517cc0u, 1.0f);
    detail::writeGuest<f32>(0x10517ca8u, 1.0f);
    detail::writeGuest<f32>(0x10517cacu, 1.0f);
    detail::writeGuest<f32>(0x10517ca0u, 0.5f);
    detail::writeGuest<f32>(0x10517cf4u, 1.0f);
    detail::writeGuest<f32>(0x10517c9cu, 0.5f);
    detail::writeGuest<f32>(0x10517cd4u, 1.0f);
    detail::writeGuest<f32>(0x10517cc8u, 1.0f);
    detail::writeGuest<f32>(0x10517cd0u, 0.0f);
    detail::writeGuest<f32>(0x10517ce8u, 0.0f);
    detail::writeGuest<f32>(0x10517cccu, 0.0f);
    detail::writeGuest<f32>(0x10517cf8u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7cf8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517d28u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7d28u);
    detail::writeGuest<f32>(0x10517c98u, 0.5f);
    detail::writeGuest<f32>(0x10517d74u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517d80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517d88u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7d88u);
    detail::writeGuest<f32>(0x10517d64u, 0.5f);
    detail::writeGuest<f32>(0x10517da0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517d58u, 1.0f);
    detail::writeGuest<f32>(0x10517d5cu, 0.0f);
    detail::writeGuest<f32>(0x10517d60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10517d9cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517d98u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10517d7cu, 1.0f);
    detail::writeGuest<f32>(0x10517d78u, 0.0f);
    detail::writeGuest<f32>(0x10517d84u, 0.5f);
    detail::writeGuest<f32>(0x10517d44u, 0.5f);
    detail::writeGuest<f32>(0x10517d38u, 1.0f);
    detail::writeGuest<f32>(0x10517d3cu, 1.0f);
    detail::writeGuest<f32>(0x10517d40u, 0.0f);
    detail::writeGuest<f32>(0x10517d70u, 1.0f);
    detail::writeGuest<f32>(0x10517d6cu, 1.0f);
    detail::writeGuest<f32>(0x10517d68u, 0.0f);
    detail::writeGuest<f32>(0x10517d54u, 1.0f);
    detail::writeGuest<f32>(0x10517d48u, 1.0f);
    detail::writeGuest<f32>(0x10517d50u, 1.0f);
    detail::writeGuest<f32>(0x10517d4cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8ad44, &action_helper_02c8ad44);

ksys::act::ai::ActionBase* action_helper_02c8b3e4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10517db8u, 0.0f);
    u32 val_1 = (0x10510000u + 0x7db8u);
    detail::writeGuest<f32>(0x10517dacu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10517db4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10517da8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10517db0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517dd8u, 0.5f);
    u32 val_2 = (0x10510000u + 0x7dd8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10517db5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10517dc8u, 0.0f);
    u32 val_3 = (0x10510000u + 0x7dc8u);
    detail::writeGuest<f32>(0x10517df4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517e04u, 1.0f);
    detail::writeGuest<f32>(0x10517e2cu, 0.0f);
    detail::writeGuest<f32>(0x10517e28u, 1.0f);
    detail::writeGuest<f32>(0x10517e14u, 0.5f);
    detail::writeGuest<u32>(0x10517da4u, 0x0u);
    detail::writeGuest<f32>(0x10517e30u, 0.0f);
    detail::writeGuest<f32>(0x10517e34u, 0.5f);
    detail::writeGuest<f32>(0x10517e58u, 0.0f);
    u32 val_4 = (0x10510000u + 0x7e58u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517e08u, 1.0f);
    detail::writeGuest<f32>(0x10517e00u, 1.0f);
    detail::writeGuest<f32>(0x10517e68u, 0.0f);
    u32 val_5 = (0x10510000u + 0x7e68u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517e3cu, 1.0f);
    detail::writeGuest<f32>(0x10517e40u, 0.0f);
    detail::writeGuest<f32>(0x10517e0cu, 1.0f);
    detail::writeGuest<f32>(0x10517e10u, 1.0f);
    detail::writeGuest<f32>(0x10517df8u, 1.0f);
    detail::writeGuest<f32>(0x10517dfcu, 1.0f);
    detail::writeGuest<f32>(0x10517df0u, 0.5f);
    detail::writeGuest<f32>(0x10517e44u, 1.0f);
    detail::writeGuest<f32>(0x10517decu, 0.5f);
    detail::writeGuest<f32>(0x10517e24u, 1.0f);
    detail::writeGuest<f32>(0x10517e18u, 1.0f);
    detail::writeGuest<f32>(0x10517e20u, 0.0f);
    detail::writeGuest<f32>(0x10517e38u, 0.0f);
    detail::writeGuest<f32>(0x10517e1cu, 0.0f);
    detail::writeGuest<f32>(0x10517e48u, 0.0f);
    u32 val_6 = (0x10510000u + 0x7e48u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10517e78u, 1.0f);
    u32 val_7 = (0x10510000u + 0x7e78u);
    detail::writeGuest<f32>(0x10517de8u, 0.5f);
    detail::writeGuest<f32>(0x10517ec4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10517ed0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10517ed8u, 0.0f);
    u32 val_8 = (0x10510000u + 0x7ed8u);
    detail::writeGuest<f32>(0x10517eb4u, 0.5f);
    detail::writeGuest<f32>(0x10517ef0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517ea8u, 1.0f);
    detail::writeGuest<f32>(0x10517eacu, 0.0f);
    detail::writeGuest<f32>(0x10517eb0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10517eecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10517ee8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10517eccu, 1.0f);
    detail::writeGuest<f32>(0x10517ec8u, 0.0f);
    detail::writeGuest<f32>(0x10517ed4u, 0.5f);
    detail::writeGuest<f32>(0x10517e94u, 0.5f);
    detail::writeGuest<f32>(0x10517e88u, 1.0f);
    detail::writeGuest<f32>(0x10517e8cu, 1.0f);
    detail::writeGuest<f32>(0x10517e90u, 0.0f);
    detail::writeGuest<f32>(0x10517ec0u, 1.0f);
    detail::writeGuest<f32>(0x10517ebcu, 1.0f);
    detail::writeGuest<f32>(0x10517eb8u, 0.0f);
    detail::writeGuest<f32>(0x10517ea4u, 1.0f);
    detail::writeGuest<f32>(0x10517e98u, 1.0f);
    detail::writeGuest<f32>(0x10517ea0u, 1.0f);
    detail::writeGuest<f32>(0x10517e9cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8b3e4, &action_helper_02c8b3e4);

ksys::act::ai::ActionBase* action_helper_02c8d758(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518058u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8058u);
    detail::writeGuest<f32>(0x1051804cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518054u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518048u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518050u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518078u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8078u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518055u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518068u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8068u);
    detail::writeGuest<f32>(0x10518094u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105180a4u, 1.0f);
    detail::writeGuest<f32>(0x105180ccu, 0.0f);
    detail::writeGuest<f32>(0x105180c8u, 1.0f);
    detail::writeGuest<f32>(0x105180b4u, 0.5f);
    detail::writeGuest<u32>(0x10518044u, 0x0u);
    detail::writeGuest<f32>(0x105180d0u, 0.0f);
    detail::writeGuest<f32>(0x105180d4u, 0.5f);
    detail::writeGuest<f32>(0x105180f8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff80f8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105180a8u, 1.0f);
    detail::writeGuest<f32>(0x105180a0u, 1.0f);
    detail::writeGuest<f32>(0x10518108u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8108u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105180dcu, 1.0f);
    detail::writeGuest<f32>(0x105180e0u, 0.0f);
    detail::writeGuest<f32>(0x105180acu, 1.0f);
    detail::writeGuest<f32>(0x105180b0u, 1.0f);
    detail::writeGuest<f32>(0x10518098u, 1.0f);
    detail::writeGuest<f32>(0x1051809cu, 1.0f);
    detail::writeGuest<f32>(0x10518090u, 0.5f);
    detail::writeGuest<f32>(0x105180e4u, 1.0f);
    detail::writeGuest<f32>(0x1051808cu, 0.5f);
    detail::writeGuest<f32>(0x105180c4u, 1.0f);
    detail::writeGuest<f32>(0x105180b8u, 1.0f);
    detail::writeGuest<f32>(0x105180c0u, 0.0f);
    detail::writeGuest<f32>(0x105180d8u, 0.0f);
    detail::writeGuest<f32>(0x105180bcu, 0.0f);
    detail::writeGuest<f32>(0x105180e8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff80e8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518118u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8118u);
    detail::writeGuest<f32>(0x10518088u, 0.5f);
    detail::writeGuest<f32>(0x10518164u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518170u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518178u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8178u);
    detail::writeGuest<f32>(0x10518154u, 0.5f);
    detail::writeGuest<f32>(0x10518190u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518148u, 1.0f);
    detail::writeGuest<f32>(0x1051814cu, 0.0f);
    detail::writeGuest<f32>(0x10518150u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051818cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518188u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051816cu, 1.0f);
    detail::writeGuest<f32>(0x10518168u, 0.0f);
    detail::writeGuest<f32>(0x10518174u, 0.5f);
    detail::writeGuest<f32>(0x10518134u, 0.5f);
    detail::writeGuest<f32>(0x10518128u, 1.0f);
    detail::writeGuest<f32>(0x1051812cu, 1.0f);
    detail::writeGuest<f32>(0x10518130u, 0.0f);
    detail::writeGuest<f32>(0x10518160u, 1.0f);
    detail::writeGuest<f32>(0x1051815cu, 1.0f);
    detail::writeGuest<f32>(0x10518158u, 0.0f);
    detail::writeGuest<f32>(0x10518144u, 1.0f);
    detail::writeGuest<f32>(0x10518138u, 1.0f);
    detail::writeGuest<f32>(0x10518140u, 1.0f);
    detail::writeGuest<f32>(0x1051813cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8d758, &action_helper_02c8d758);

ksys::act::ai::ActionBase* action_helper_02c8e400(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105181a8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff81a8u);
    detail::writeGuest<f32>(0x1051819cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105181a4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518198u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105181a0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105181c8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff81c8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105181a5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105181b8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff81b8u);
    detail::writeGuest<f32>(0x105181e4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105181f4u, 1.0f);
    detail::writeGuest<f32>(0x1051821cu, 0.0f);
    detail::writeGuest<f32>(0x10518218u, 1.0f);
    detail::writeGuest<f32>(0x10518204u, 0.5f);
    detail::writeGuest<u32>(0x10518194u, 0x0u);
    detail::writeGuest<f32>(0x10518220u, 0.0f);
    detail::writeGuest<f32>(0x10518224u, 0.5f);
    detail::writeGuest<f32>(0x10518248u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8248u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105181f8u, 1.0f);
    detail::writeGuest<f32>(0x105181f0u, 1.0f);
    detail::writeGuest<f32>(0x10518258u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8258u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051822cu, 1.0f);
    detail::writeGuest<f32>(0x10518230u, 0.0f);
    detail::writeGuest<f32>(0x105181fcu, 1.0f);
    detail::writeGuest<f32>(0x10518200u, 1.0f);
    detail::writeGuest<f32>(0x105181e8u, 1.0f);
    detail::writeGuest<f32>(0x105181ecu, 1.0f);
    detail::writeGuest<f32>(0x105181e0u, 0.5f);
    detail::writeGuest<f32>(0x10518234u, 1.0f);
    detail::writeGuest<f32>(0x105181dcu, 0.5f);
    detail::writeGuest<f32>(0x10518214u, 1.0f);
    detail::writeGuest<f32>(0x10518208u, 1.0f);
    detail::writeGuest<f32>(0x10518210u, 0.0f);
    detail::writeGuest<f32>(0x10518228u, 0.0f);
    detail::writeGuest<f32>(0x1051820cu, 0.0f);
    detail::writeGuest<f32>(0x10518238u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8238u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518268u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8268u);
    detail::writeGuest<f32>(0x105181d8u, 0.5f);
    detail::writeGuest<f32>(0x105182b4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105182c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105182c8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff82c8u);
    detail::writeGuest<f32>(0x105182a4u, 0.5f);
    detail::writeGuest<f32>(0x105182e0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518298u, 1.0f);
    detail::writeGuest<f32>(0x1051829cu, 0.0f);
    detail::writeGuest<f32>(0x105182a0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105182dcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105182d8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105182bcu, 1.0f);
    detail::writeGuest<f32>(0x105182b8u, 0.0f);
    detail::writeGuest<f32>(0x105182c4u, 0.5f);
    detail::writeGuest<f32>(0x10518284u, 0.5f);
    detail::writeGuest<f32>(0x10518278u, 1.0f);
    detail::writeGuest<f32>(0x1051827cu, 1.0f);
    detail::writeGuest<f32>(0x10518280u, 0.0f);
    detail::writeGuest<f32>(0x105182b0u, 1.0f);
    detail::writeGuest<f32>(0x105182acu, 1.0f);
    detail::writeGuest<f32>(0x105182a8u, 0.0f);
    detail::writeGuest<f32>(0x10518294u, 1.0f);
    detail::writeGuest<f32>(0x10518288u, 1.0f);
    detail::writeGuest<f32>(0x10518290u, 1.0f);
    detail::writeGuest<f32>(0x1051828cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8e400, &action_helper_02c8e400);

ksys::act::ai::ActionBase* action_helper_02c8f994(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105182f8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff82f8u);
    detail::writeGuest<f32>(0x105182ecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105182f4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105182e8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105182f0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518318u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8318u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105182f5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518308u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8308u);
    detail::writeGuest<f32>(0x10518334u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518344u, 1.0f);
    detail::writeGuest<f32>(0x1051836cu, 0.0f);
    detail::writeGuest<f32>(0x10518368u, 1.0f);
    detail::writeGuest<f32>(0x10518354u, 0.5f);
    detail::writeGuest<u32>(0x105182e4u, 0x0u);
    detail::writeGuest<f32>(0x10518370u, 0.0f);
    detail::writeGuest<f32>(0x10518374u, 0.5f);
    detail::writeGuest<f32>(0x10518398u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8398u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518348u, 1.0f);
    detail::writeGuest<f32>(0x10518340u, 1.0f);
    detail::writeGuest<f32>(0x105183a8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff83a8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051837cu, 1.0f);
    detail::writeGuest<f32>(0x10518380u, 0.0f);
    detail::writeGuest<f32>(0x1051834cu, 1.0f);
    detail::writeGuest<f32>(0x10518350u, 1.0f);
    detail::writeGuest<f32>(0x10518338u, 1.0f);
    detail::writeGuest<f32>(0x1051833cu, 1.0f);
    detail::writeGuest<f32>(0x10518330u, 0.5f);
    detail::writeGuest<f32>(0x10518384u, 1.0f);
    detail::writeGuest<f32>(0x1051832cu, 0.5f);
    detail::writeGuest<f32>(0x10518364u, 1.0f);
    detail::writeGuest<f32>(0x10518358u, 1.0f);
    detail::writeGuest<f32>(0x10518360u, 0.0f);
    detail::writeGuest<f32>(0x10518378u, 0.0f);
    detail::writeGuest<f32>(0x1051835cu, 0.0f);
    detail::writeGuest<f32>(0x10518388u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8388u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105183b8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff83b8u);
    detail::writeGuest<f32>(0x10518328u, 0.5f);
    detail::writeGuest<f32>(0x10518404u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518410u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518418u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8418u);
    detail::writeGuest<f32>(0x105183f4u, 0.5f);
    detail::writeGuest<f32>(0x10518430u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105183e8u, 1.0f);
    detail::writeGuest<f32>(0x105183ecu, 0.0f);
    detail::writeGuest<f32>(0x105183f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051842cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518428u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051840cu, 1.0f);
    detail::writeGuest<f32>(0x10518408u, 0.0f);
    detail::writeGuest<f32>(0x10518414u, 0.5f);
    detail::writeGuest<f32>(0x105183d4u, 0.5f);
    detail::writeGuest<f32>(0x105183c8u, 1.0f);
    detail::writeGuest<f32>(0x105183ccu, 1.0f);
    detail::writeGuest<f32>(0x105183d0u, 0.0f);
    detail::writeGuest<f32>(0x10518400u, 1.0f);
    detail::writeGuest<f32>(0x105183fcu, 1.0f);
    detail::writeGuest<f32>(0x105183f8u, 0.0f);
    detail::writeGuest<f32>(0x105183e4u, 1.0f);
    detail::writeGuest<f32>(0x105183d8u, 1.0f);
    detail::writeGuest<f32>(0x105183e0u, 1.0f);
    detail::writeGuest<f32>(0x105183dcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c8f994, &action_helper_02c8f994);

ksys::act::ai::ActionBase* action_helper_02c8fc58(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c8fc58, &action_helper_02c8fc58);

ksys::act::ai::ActionBase* action_helper_02c9054c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518448u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8448u);
    detail::writeGuest<f32>(0x1051843cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518444u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518438u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518440u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518468u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8468u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518445u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518458u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8458u);
    detail::writeGuest<f32>(0x10518484u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518494u, 1.0f);
    detail::writeGuest<f32>(0x105184bcu, 0.0f);
    detail::writeGuest<f32>(0x105184b8u, 1.0f);
    detail::writeGuest<f32>(0x105184a4u, 0.5f);
    detail::writeGuest<u32>(0x10518434u, 0x0u);
    detail::writeGuest<f32>(0x105184c0u, 0.0f);
    detail::writeGuest<f32>(0x105184c4u, 0.5f);
    detail::writeGuest<f32>(0x105184e8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff84e8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518498u, 1.0f);
    detail::writeGuest<f32>(0x10518490u, 1.0f);
    detail::writeGuest<f32>(0x105184f8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff84f8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105184ccu, 1.0f);
    detail::writeGuest<f32>(0x105184d0u, 0.0f);
    detail::writeGuest<f32>(0x1051849cu, 1.0f);
    detail::writeGuest<f32>(0x105184a0u, 1.0f);
    detail::writeGuest<f32>(0x10518488u, 1.0f);
    detail::writeGuest<f32>(0x1051848cu, 1.0f);
    detail::writeGuest<f32>(0x10518480u, 0.5f);
    detail::writeGuest<f32>(0x105184d4u, 1.0f);
    detail::writeGuest<f32>(0x1051847cu, 0.5f);
    detail::writeGuest<f32>(0x105184b4u, 1.0f);
    detail::writeGuest<f32>(0x105184a8u, 1.0f);
    detail::writeGuest<f32>(0x105184b0u, 0.0f);
    detail::writeGuest<f32>(0x105184c8u, 0.0f);
    detail::writeGuest<f32>(0x105184acu, 0.0f);
    detail::writeGuest<f32>(0x105184d8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff84d8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518508u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8508u);
    detail::writeGuest<f32>(0x10518478u, 0.5f);
    detail::writeGuest<f32>(0x10518554u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518560u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518568u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8568u);
    detail::writeGuest<f32>(0x10518544u, 0.5f);
    detail::writeGuest<f32>(0x10518580u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518538u, 1.0f);
    detail::writeGuest<f32>(0x1051853cu, 0.0f);
    detail::writeGuest<f32>(0x10518540u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051857cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518578u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051855cu, 1.0f);
    detail::writeGuest<f32>(0x10518558u, 0.0f);
    detail::writeGuest<f32>(0x10518564u, 0.5f);
    detail::writeGuest<f32>(0x10518524u, 0.5f);
    detail::writeGuest<f32>(0x10518518u, 1.0f);
    detail::writeGuest<f32>(0x1051851cu, 1.0f);
    detail::writeGuest<f32>(0x10518520u, 0.0f);
    detail::writeGuest<f32>(0x10518550u, 1.0f);
    detail::writeGuest<f32>(0x1051854cu, 1.0f);
    detail::writeGuest<f32>(0x10518548u, 0.0f);
    detail::writeGuest<f32>(0x10518534u, 1.0f);
    detail::writeGuest<f32>(0x10518528u, 1.0f);
    detail::writeGuest<f32>(0x10518530u, 1.0f);
    detail::writeGuest<f32>(0x1051852cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9054c, &action_helper_02c9054c);

ksys::act::ai::ActionBase* action_helper_02c90c6c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518598u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8598u);
    detail::writeGuest<f32>(0x1051858cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518594u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518588u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518590u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105185b8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff85b8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518595u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105185a8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff85a8u);
    detail::writeGuest<f32>(0x105185d4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105185e4u, 1.0f);
    detail::writeGuest<f32>(0x1051860cu, 0.0f);
    detail::writeGuest<f32>(0x10518608u, 1.0f);
    detail::writeGuest<f32>(0x105185f4u, 0.5f);
    detail::writeGuest<u32>(0x10518584u, 0x0u);
    detail::writeGuest<f32>(0x10518610u, 0.0f);
    detail::writeGuest<f32>(0x10518614u, 0.5f);
    detail::writeGuest<f32>(0x10518638u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8638u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105185e8u, 1.0f);
    detail::writeGuest<f32>(0x105185e0u, 1.0f);
    detail::writeGuest<f32>(0x10518648u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8648u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051861cu, 1.0f);
    detail::writeGuest<f32>(0x10518620u, 0.0f);
    detail::writeGuest<f32>(0x105185ecu, 1.0f);
    detail::writeGuest<f32>(0x105185f0u, 1.0f);
    detail::writeGuest<f32>(0x105185d8u, 1.0f);
    detail::writeGuest<f32>(0x105185dcu, 1.0f);
    detail::writeGuest<f32>(0x105185d0u, 0.5f);
    detail::writeGuest<f32>(0x10518624u, 1.0f);
    detail::writeGuest<f32>(0x105185ccu, 0.5f);
    detail::writeGuest<f32>(0x10518604u, 1.0f);
    detail::writeGuest<f32>(0x105185f8u, 1.0f);
    detail::writeGuest<f32>(0x10518600u, 0.0f);
    detail::writeGuest<f32>(0x10518618u, 0.0f);
    detail::writeGuest<f32>(0x105185fcu, 0.0f);
    detail::writeGuest<f32>(0x10518628u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8628u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518658u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8658u);
    detail::writeGuest<f32>(0x105185c8u, 0.5f);
    detail::writeGuest<f32>(0x105186a4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105186b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105186b8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff86b8u);
    detail::writeGuest<f32>(0x10518694u, 0.5f);
    detail::writeGuest<f32>(0x105186d0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518688u, 1.0f);
    detail::writeGuest<f32>(0x1051868cu, 0.0f);
    detail::writeGuest<f32>(0x10518690u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105186ccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105186c8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105186acu, 1.0f);
    detail::writeGuest<f32>(0x105186a8u, 0.0f);
    detail::writeGuest<f32>(0x105186b4u, 0.5f);
    detail::writeGuest<f32>(0x10518674u, 0.5f);
    detail::writeGuest<f32>(0x10518668u, 1.0f);
    detail::writeGuest<f32>(0x1051866cu, 1.0f);
    detail::writeGuest<f32>(0x10518670u, 0.0f);
    detail::writeGuest<f32>(0x105186a0u, 1.0f);
    detail::writeGuest<f32>(0x1051869cu, 1.0f);
    detail::writeGuest<f32>(0x10518698u, 0.0f);
    detail::writeGuest<f32>(0x10518684u, 1.0f);
    detail::writeGuest<f32>(0x10518678u, 1.0f);
    detail::writeGuest<f32>(0x10518680u, 1.0f);
    detail::writeGuest<f32>(0x1051867cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c90c6c, &action_helper_02c90c6c);

ksys::act::ai::ActionBase* action_helper_02c911e8(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105186e8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff86e8u);
    detail::writeGuest<f32>(0x105186dcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105186e4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105186d8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105186e0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518708u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8708u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105186e5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105186f8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff86f8u);
    detail::writeGuest<f32>(0x10518724u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518734u, 1.0f);
    detail::writeGuest<f32>(0x1051875cu, 0.0f);
    detail::writeGuest<f32>(0x10518758u, 1.0f);
    detail::writeGuest<f32>(0x10518744u, 0.5f);
    detail::writeGuest<u32>(0x105186d4u, 0x0u);
    detail::writeGuest<f32>(0x10518760u, 0.0f);
    detail::writeGuest<f32>(0x10518764u, 0.5f);
    detail::writeGuest<f32>(0x10518788u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8788u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518738u, 1.0f);
    detail::writeGuest<f32>(0x10518730u, 1.0f);
    detail::writeGuest<f32>(0x10518798u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8798u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051876cu, 1.0f);
    detail::writeGuest<f32>(0x10518770u, 0.0f);
    detail::writeGuest<f32>(0x1051873cu, 1.0f);
    detail::writeGuest<f32>(0x10518740u, 1.0f);
    detail::writeGuest<f32>(0x10518728u, 1.0f);
    detail::writeGuest<f32>(0x1051872cu, 1.0f);
    detail::writeGuest<f32>(0x10518720u, 0.5f);
    detail::writeGuest<f32>(0x10518774u, 1.0f);
    detail::writeGuest<f32>(0x1051871cu, 0.5f);
    detail::writeGuest<f32>(0x10518754u, 1.0f);
    detail::writeGuest<f32>(0x10518748u, 1.0f);
    detail::writeGuest<f32>(0x10518750u, 0.0f);
    detail::writeGuest<f32>(0x10518768u, 0.0f);
    detail::writeGuest<f32>(0x1051874cu, 0.0f);
    detail::writeGuest<f32>(0x10518778u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8778u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105187a8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff87a8u);
    detail::writeGuest<f32>(0x10518718u, 0.5f);
    detail::writeGuest<f32>(0x105187f4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518800u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518808u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8808u);
    detail::writeGuest<f32>(0x105187e4u, 0.5f);
    detail::writeGuest<f32>(0x10518820u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105187d8u, 1.0f);
    detail::writeGuest<f32>(0x105187dcu, 0.0f);
    detail::writeGuest<f32>(0x105187e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051881cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518818u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105187fcu, 1.0f);
    detail::writeGuest<f32>(0x105187f8u, 0.0f);
    detail::writeGuest<f32>(0x10518804u, 0.5f);
    detail::writeGuest<f32>(0x105187c4u, 0.5f);
    detail::writeGuest<f32>(0x105187b8u, 1.0f);
    detail::writeGuest<f32>(0x105187bcu, 1.0f);
    detail::writeGuest<f32>(0x105187c0u, 0.0f);
    detail::writeGuest<f32>(0x105187f0u, 1.0f);
    detail::writeGuest<f32>(0x105187ecu, 1.0f);
    detail::writeGuest<f32>(0x105187e8u, 0.0f);
    detail::writeGuest<f32>(0x105187d4u, 1.0f);
    detail::writeGuest<f32>(0x105187c8u, 1.0f);
    detail::writeGuest<f32>(0x105187d0u, 1.0f);
    detail::writeGuest<f32>(0x105187ccu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c911e8, &action_helper_02c911e8);

ksys::act::ai::ActionBase* action_helper_02c91c9c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518838u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8838u);
    detail::writeGuest<f32>(0x1051882cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518834u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518828u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518830u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518858u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8858u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518835u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518848u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8848u);
    detail::writeGuest<f32>(0x10518874u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518884u, 1.0f);
    detail::writeGuest<f32>(0x105188acu, 0.0f);
    detail::writeGuest<f32>(0x105188a8u, 1.0f);
    detail::writeGuest<f32>(0x10518894u, 0.5f);
    detail::writeGuest<u32>(0x10518824u, 0x0u);
    detail::writeGuest<f32>(0x105188b0u, 0.0f);
    detail::writeGuest<f32>(0x105188b4u, 0.5f);
    detail::writeGuest<f32>(0x105188d8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff88d8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518888u, 1.0f);
    detail::writeGuest<f32>(0x10518880u, 1.0f);
    detail::writeGuest<f32>(0x105188e8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff88e8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105188bcu, 1.0f);
    detail::writeGuest<f32>(0x105188c0u, 0.0f);
    detail::writeGuest<f32>(0x1051888cu, 1.0f);
    detail::writeGuest<f32>(0x10518890u, 1.0f);
    detail::writeGuest<f32>(0x10518878u, 1.0f);
    detail::writeGuest<f32>(0x1051887cu, 1.0f);
    detail::writeGuest<f32>(0x10518870u, 0.5f);
    detail::writeGuest<f32>(0x105188c4u, 1.0f);
    detail::writeGuest<f32>(0x1051886cu, 0.5f);
    detail::writeGuest<f32>(0x105188a4u, 1.0f);
    detail::writeGuest<f32>(0x10518898u, 1.0f);
    detail::writeGuest<f32>(0x105188a0u, 0.0f);
    detail::writeGuest<f32>(0x105188b8u, 0.0f);
    detail::writeGuest<f32>(0x1051889cu, 0.0f);
    detail::writeGuest<f32>(0x105188c8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff88c8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105188f8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff88f8u);
    detail::writeGuest<f32>(0x10518868u, 0.5f);
    detail::writeGuest<f32>(0x10518944u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518950u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518958u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8958u);
    detail::writeGuest<f32>(0x10518934u, 0.5f);
    detail::writeGuest<f32>(0x10518970u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518928u, 1.0f);
    detail::writeGuest<f32>(0x1051892cu, 0.0f);
    detail::writeGuest<f32>(0x10518930u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051896cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518968u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051894cu, 1.0f);
    detail::writeGuest<f32>(0x10518948u, 0.0f);
    detail::writeGuest<f32>(0x10518954u, 0.5f);
    detail::writeGuest<f32>(0x10518914u, 0.5f);
    detail::writeGuest<f32>(0x10518908u, 1.0f);
    detail::writeGuest<f32>(0x1051890cu, 1.0f);
    detail::writeGuest<f32>(0x10518910u, 0.0f);
    detail::writeGuest<f32>(0x10518940u, 1.0f);
    detail::writeGuest<f32>(0x1051893cu, 1.0f);
    detail::writeGuest<f32>(0x10518938u, 0.0f);
    detail::writeGuest<f32>(0x10518924u, 1.0f);
    detail::writeGuest<f32>(0x10518918u, 1.0f);
    detail::writeGuest<f32>(0x10518920u, 1.0f);
    detail::writeGuest<f32>(0x1051891cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c91c9c, &action_helper_02c91c9c);

ksys::act::ai::ActionBase* action_helper_02c9282c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518988u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8988u);
    detail::writeGuest<f32>(0x1051897cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518984u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518978u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518980u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105189a8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff89a8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518985u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518998u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8998u);
    detail::writeGuest<f32>(0x105189c4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105189d4u, 1.0f);
    detail::writeGuest<f32>(0x105189fcu, 0.0f);
    detail::writeGuest<f32>(0x105189f8u, 1.0f);
    detail::writeGuest<f32>(0x105189e4u, 0.5f);
    detail::writeGuest<u32>(0x10518974u, 0x0u);
    detail::writeGuest<f32>(0x10518a00u, 0.0f);
    detail::writeGuest<f32>(0x10518a04u, 0.5f);
    detail::writeGuest<f32>(0x10518a28u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8a28u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105189d8u, 1.0f);
    detail::writeGuest<f32>(0x105189d0u, 1.0f);
    detail::writeGuest<f32>(0x10518a38u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8a38u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518a0cu, 1.0f);
    detail::writeGuest<f32>(0x10518a10u, 0.0f);
    detail::writeGuest<f32>(0x105189dcu, 1.0f);
    detail::writeGuest<f32>(0x105189e0u, 1.0f);
    detail::writeGuest<f32>(0x105189c8u, 1.0f);
    detail::writeGuest<f32>(0x105189ccu, 1.0f);
    detail::writeGuest<f32>(0x105189c0u, 0.5f);
    detail::writeGuest<f32>(0x10518a14u, 1.0f);
    detail::writeGuest<f32>(0x105189bcu, 0.5f);
    detail::writeGuest<f32>(0x105189f4u, 1.0f);
    detail::writeGuest<f32>(0x105189e8u, 1.0f);
    detail::writeGuest<f32>(0x105189f0u, 0.0f);
    detail::writeGuest<f32>(0x10518a08u, 0.0f);
    detail::writeGuest<f32>(0x105189ecu, 0.0f);
    detail::writeGuest<f32>(0x10518a18u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8a18u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518a48u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8a48u);
    detail::writeGuest<f32>(0x105189b8u, 0.5f);
    detail::writeGuest<f32>(0x10518a94u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518aa0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518aa8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8aa8u);
    detail::writeGuest<f32>(0x10518a84u, 0.5f);
    detail::writeGuest<f32>(0x10518ac0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518a78u, 1.0f);
    detail::writeGuest<f32>(0x10518a7cu, 0.0f);
    detail::writeGuest<f32>(0x10518a80u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10518abcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518ab8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10518a9cu, 1.0f);
    detail::writeGuest<f32>(0x10518a98u, 0.0f);
    detail::writeGuest<f32>(0x10518aa4u, 0.5f);
    detail::writeGuest<f32>(0x10518a64u, 0.5f);
    detail::writeGuest<f32>(0x10518a58u, 1.0f);
    detail::writeGuest<f32>(0x10518a5cu, 1.0f);
    detail::writeGuest<f32>(0x10518a60u, 0.0f);
    detail::writeGuest<f32>(0x10518a90u, 1.0f);
    detail::writeGuest<f32>(0x10518a8cu, 1.0f);
    detail::writeGuest<f32>(0x10518a88u, 0.0f);
    detail::writeGuest<f32>(0x10518a74u, 1.0f);
    detail::writeGuest<f32>(0x10518a68u, 1.0f);
    detail::writeGuest<f32>(0x10518a70u, 1.0f);
    detail::writeGuest<f32>(0x10518a6cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9282c, &action_helper_02c9282c);

ksys::act::ai::ActionBase* action_helper_02c92d4c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518ad8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8ad8u);
    detail::writeGuest<f32>(0x10518accu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518ad4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518ac8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518ad0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518af8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8af8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518ad5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518ae8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8ae8u);
    detail::writeGuest<f32>(0x10518b14u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518b24u, 1.0f);
    detail::writeGuest<f32>(0x10518b4cu, 0.0f);
    detail::writeGuest<f32>(0x10518b48u, 1.0f);
    detail::writeGuest<f32>(0x10518b34u, 0.5f);
    detail::writeGuest<u32>(0x10518ac4u, 0x0u);
    detail::writeGuest<f32>(0x10518b50u, 0.0f);
    detail::writeGuest<f32>(0x10518b54u, 0.5f);
    detail::writeGuest<f32>(0x10518b78u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8b78u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518b28u, 1.0f);
    detail::writeGuest<f32>(0x10518b20u, 1.0f);
    detail::writeGuest<f32>(0x10518b88u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8b88u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518b5cu, 1.0f);
    detail::writeGuest<f32>(0x10518b60u, 0.0f);
    detail::writeGuest<f32>(0x10518b2cu, 1.0f);
    detail::writeGuest<f32>(0x10518b30u, 1.0f);
    detail::writeGuest<f32>(0x10518b18u, 1.0f);
    detail::writeGuest<f32>(0x10518b1cu, 1.0f);
    detail::writeGuest<f32>(0x10518b10u, 0.5f);
    detail::writeGuest<f32>(0x10518b64u, 1.0f);
    detail::writeGuest<f32>(0x10518b0cu, 0.5f);
    detail::writeGuest<f32>(0x10518b44u, 1.0f);
    detail::writeGuest<f32>(0x10518b38u, 1.0f);
    detail::writeGuest<f32>(0x10518b40u, 0.0f);
    detail::writeGuest<f32>(0x10518b58u, 0.0f);
    detail::writeGuest<f32>(0x10518b3cu, 0.0f);
    detail::writeGuest<f32>(0x10518b68u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8b68u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518b98u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8b98u);
    detail::writeGuest<f32>(0x10518b08u, 0.5f);
    detail::writeGuest<f32>(0x10518be4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518bf0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518bf8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8bf8u);
    detail::writeGuest<f32>(0x10518bd4u, 0.5f);
    detail::writeGuest<f32>(0x10518c10u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518bc8u, 1.0f);
    detail::writeGuest<f32>(0x10518bccu, 0.0f);
    detail::writeGuest<f32>(0x10518bd0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10518c0cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518c08u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10518becu, 1.0f);
    detail::writeGuest<f32>(0x10518be8u, 0.0f);
    detail::writeGuest<f32>(0x10518bf4u, 0.5f);
    detail::writeGuest<f32>(0x10518bb4u, 0.5f);
    detail::writeGuest<f32>(0x10518ba8u, 1.0f);
    detail::writeGuest<f32>(0x10518bacu, 1.0f);
    detail::writeGuest<f32>(0x10518bb0u, 0.0f);
    detail::writeGuest<f32>(0x10518be0u, 1.0f);
    detail::writeGuest<f32>(0x10518bdcu, 1.0f);
    detail::writeGuest<f32>(0x10518bd8u, 0.0f);
    detail::writeGuest<f32>(0x10518bc4u, 1.0f);
    detail::writeGuest<f32>(0x10518bb8u, 1.0f);
    detail::writeGuest<f32>(0x10518bc0u, 1.0f);
    detail::writeGuest<f32>(0x10518bbcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c92d4c, &action_helper_02c92d4c);

ksys::act::ai::ActionBase* action_helper_02c93290(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518c28u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8c28u);
    detail::writeGuest<f32>(0x10518c1cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518c24u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518c18u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518c20u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518c48u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8c48u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518c25u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518c38u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8c38u);
    detail::writeGuest<f32>(0x10518c64u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518c74u, 1.0f);
    detail::writeGuest<f32>(0x10518c9cu, 0.0f);
    detail::writeGuest<f32>(0x10518c98u, 1.0f);
    detail::writeGuest<f32>(0x10518c84u, 0.5f);
    detail::writeGuest<u32>(0x10518c14u, 0x0u);
    detail::writeGuest<f32>(0x10518ca0u, 0.0f);
    detail::writeGuest<f32>(0x10518ca4u, 0.5f);
    detail::writeGuest<f32>(0x10518cc8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8cc8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518c78u, 1.0f);
    detail::writeGuest<f32>(0x10518c70u, 1.0f);
    detail::writeGuest<f32>(0x10518cd8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8cd8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518cacu, 1.0f);
    detail::writeGuest<f32>(0x10518cb0u, 0.0f);
    detail::writeGuest<f32>(0x10518c7cu, 1.0f);
    detail::writeGuest<f32>(0x10518c80u, 1.0f);
    detail::writeGuest<f32>(0x10518c68u, 1.0f);
    detail::writeGuest<f32>(0x10518c6cu, 1.0f);
    detail::writeGuest<f32>(0x10518c60u, 0.5f);
    detail::writeGuest<f32>(0x10518cb4u, 1.0f);
    detail::writeGuest<f32>(0x10518c5cu, 0.5f);
    detail::writeGuest<f32>(0x10518c94u, 1.0f);
    detail::writeGuest<f32>(0x10518c88u, 1.0f);
    detail::writeGuest<f32>(0x10518c90u, 0.0f);
    detail::writeGuest<f32>(0x10518ca8u, 0.0f);
    detail::writeGuest<f32>(0x10518c8cu, 0.0f);
    detail::writeGuest<f32>(0x10518cb8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8cb8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518ce8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8ce8u);
    detail::writeGuest<f32>(0x10518c58u, 0.5f);
    detail::writeGuest<f32>(0x10518d34u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518d40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518d48u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8d48u);
    detail::writeGuest<f32>(0x10518d24u, 0.5f);
    detail::writeGuest<f32>(0x10518d60u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518d18u, 1.0f);
    detail::writeGuest<f32>(0x10518d1cu, 0.0f);
    detail::writeGuest<f32>(0x10518d20u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10518d5cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518d58u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10518d3cu, 1.0f);
    detail::writeGuest<f32>(0x10518d38u, 0.0f);
    detail::writeGuest<f32>(0x10518d44u, 0.5f);
    detail::writeGuest<f32>(0x10518d04u, 0.5f);
    detail::writeGuest<f32>(0x10518cf8u, 1.0f);
    detail::writeGuest<f32>(0x10518cfcu, 1.0f);
    detail::writeGuest<f32>(0x10518d00u, 0.0f);
    detail::writeGuest<f32>(0x10518d30u, 1.0f);
    detail::writeGuest<f32>(0x10518d2cu, 1.0f);
    detail::writeGuest<f32>(0x10518d28u, 0.0f);
    detail::writeGuest<f32>(0x10518d14u, 1.0f);
    detail::writeGuest<f32>(0x10518d08u, 1.0f);
    detail::writeGuest<f32>(0x10518d10u, 1.0f);
    detail::writeGuest<f32>(0x10518d0cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c93290, &action_helper_02c93290);

ksys::act::ai::ActionBase* action_helper_02c938ac(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518d78u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8d78u);
    detail::writeGuest<f32>(0x10518d6cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518d74u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518d68u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518d70u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518d98u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8d98u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518d75u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518d88u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8d88u);
    detail::writeGuest<f32>(0x10518db4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518dc4u, 1.0f);
    detail::writeGuest<f32>(0x10518decu, 0.0f);
    detail::writeGuest<f32>(0x10518de8u, 1.0f);
    detail::writeGuest<f32>(0x10518dd4u, 0.5f);
    detail::writeGuest<u32>(0x10518d64u, 0x0u);
    detail::writeGuest<f32>(0x10518df0u, 0.0f);
    detail::writeGuest<f32>(0x10518df4u, 0.5f);
    detail::writeGuest<f32>(0x10518e18u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8e18u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518dc8u, 1.0f);
    detail::writeGuest<f32>(0x10518dc0u, 1.0f);
    detail::writeGuest<f32>(0x10518e28u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8e28u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518dfcu, 1.0f);
    detail::writeGuest<f32>(0x10518e00u, 0.0f);
    detail::writeGuest<f32>(0x10518dccu, 1.0f);
    detail::writeGuest<f32>(0x10518dd0u, 1.0f);
    detail::writeGuest<f32>(0x10518db8u, 1.0f);
    detail::writeGuest<f32>(0x10518dbcu, 1.0f);
    detail::writeGuest<f32>(0x10518db0u, 0.5f);
    detail::writeGuest<f32>(0x10518e04u, 1.0f);
    detail::writeGuest<f32>(0x10518dacu, 0.5f);
    detail::writeGuest<f32>(0x10518de4u, 1.0f);
    detail::writeGuest<f32>(0x10518dd8u, 1.0f);
    detail::writeGuest<f32>(0x10518de0u, 0.0f);
    detail::writeGuest<f32>(0x10518df8u, 0.0f);
    detail::writeGuest<f32>(0x10518ddcu, 0.0f);
    detail::writeGuest<f32>(0x10518e08u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8e08u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518e38u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8e38u);
    detail::writeGuest<f32>(0x10518da8u, 0.5f);
    detail::writeGuest<f32>(0x10518e84u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518e90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518e98u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8e98u);
    detail::writeGuest<f32>(0x10518e74u, 0.5f);
    detail::writeGuest<f32>(0x10518eb0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518e68u, 1.0f);
    detail::writeGuest<f32>(0x10518e6cu, 0.0f);
    detail::writeGuest<f32>(0x10518e70u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10518eacu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518ea8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10518e8cu, 1.0f);
    detail::writeGuest<f32>(0x10518e88u, 0.0f);
    detail::writeGuest<f32>(0x10518e94u, 0.5f);
    detail::writeGuest<f32>(0x10518e54u, 0.5f);
    detail::writeGuest<f32>(0x10518e48u, 1.0f);
    detail::writeGuest<f32>(0x10518e4cu, 1.0f);
    detail::writeGuest<f32>(0x10518e50u, 0.0f);
    detail::writeGuest<f32>(0x10518e80u, 1.0f);
    detail::writeGuest<f32>(0x10518e7cu, 1.0f);
    detail::writeGuest<f32>(0x10518e78u, 0.0f);
    detail::writeGuest<f32>(0x10518e64u, 1.0f);
    detail::writeGuest<f32>(0x10518e58u, 1.0f);
    detail::writeGuest<f32>(0x10518e60u, 1.0f);
    detail::writeGuest<f32>(0x10518e5cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c938ac, &action_helper_02c938ac);

ksys::act::ai::ActionBase* action_helper_02c94178(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10518ec8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff8ec8u);
    detail::writeGuest<f32>(0x10518ebcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10518ec4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10518eb8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10518ec0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518ee8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff8ee8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10518ec5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10518ed8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff8ed8u);
    detail::writeGuest<f32>(0x10518f04u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518f14u, 1.0f);
    detail::writeGuest<f32>(0x10518f3cu, 0.0f);
    detail::writeGuest<f32>(0x10518f38u, 1.0f);
    detail::writeGuest<f32>(0x10518f24u, 0.5f);
    detail::writeGuest<u32>(0x10518eb4u, 0x0u);
    detail::writeGuest<f32>(0x10518f40u, 0.0f);
    detail::writeGuest<f32>(0x10518f44u, 0.5f);
    detail::writeGuest<f32>(0x10518f68u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff8f68u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518f18u, 1.0f);
    detail::writeGuest<f32>(0x10518f10u, 1.0f);
    detail::writeGuest<f32>(0x10518f78u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff8f78u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518f4cu, 1.0f);
    detail::writeGuest<f32>(0x10518f50u, 0.0f);
    detail::writeGuest<f32>(0x10518f1cu, 1.0f);
    detail::writeGuest<f32>(0x10518f20u, 1.0f);
    detail::writeGuest<f32>(0x10518f08u, 1.0f);
    detail::writeGuest<f32>(0x10518f0cu, 1.0f);
    detail::writeGuest<f32>(0x10518f00u, 0.5f);
    detail::writeGuest<f32>(0x10518f54u, 1.0f);
    detail::writeGuest<f32>(0x10518efcu, 0.5f);
    detail::writeGuest<f32>(0x10518f34u, 1.0f);
    detail::writeGuest<f32>(0x10518f28u, 1.0f);
    detail::writeGuest<f32>(0x10518f30u, 0.0f);
    detail::writeGuest<f32>(0x10518f48u, 0.0f);
    detail::writeGuest<f32>(0x10518f2cu, 0.0f);
    detail::writeGuest<f32>(0x10518f58u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff8f58u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10518f88u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff8f88u);
    detail::writeGuest<f32>(0x10518ef8u, 0.5f);
    detail::writeGuest<f32>(0x10518fd4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10518fe0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10518fe8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff8fe8u);
    detail::writeGuest<f32>(0x10518fc4u, 0.5f);
    detail::writeGuest<f32>(0x10519000u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518fb8u, 1.0f);
    detail::writeGuest<f32>(0x10518fbcu, 0.0f);
    detail::writeGuest<f32>(0x10518fc0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10518ffcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10518ff8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10518fdcu, 1.0f);
    detail::writeGuest<f32>(0x10518fd8u, 0.0f);
    detail::writeGuest<f32>(0x10518fe4u, 0.5f);
    detail::writeGuest<f32>(0x10518fa4u, 0.5f);
    detail::writeGuest<f32>(0x10518f98u, 1.0f);
    detail::writeGuest<f32>(0x10518f9cu, 1.0f);
    detail::writeGuest<f32>(0x10518fa0u, 0.0f);
    detail::writeGuest<f32>(0x10518fd0u, 1.0f);
    detail::writeGuest<f32>(0x10518fccu, 1.0f);
    detail::writeGuest<f32>(0x10518fc8u, 0.0f);
    detail::writeGuest<f32>(0x10518fb4u, 1.0f);
    detail::writeGuest<f32>(0x10518fa8u, 1.0f);
    detail::writeGuest<f32>(0x10518fb0u, 1.0f);
    detail::writeGuest<f32>(0x10518facu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c94178, &action_helper_02c94178);

ksys::act::ai::ActionBase* action_helper_02c946e4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519018u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9018u);
    detail::writeGuest<f32>(0x1051900cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519014u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519008u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519010u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519038u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9038u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519015u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519028u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9028u);
    detail::writeGuest<f32>(0x10519054u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519064u, 1.0f);
    detail::writeGuest<f32>(0x1051908cu, 0.0f);
    detail::writeGuest<f32>(0x10519088u, 1.0f);
    detail::writeGuest<f32>(0x10519074u, 0.5f);
    detail::writeGuest<u32>(0x10519004u, 0x0u);
    detail::writeGuest<f32>(0x10519090u, 0.0f);
    detail::writeGuest<f32>(0x10519094u, 0.5f);
    detail::writeGuest<f32>(0x105190b8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff90b8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519068u, 1.0f);
    detail::writeGuest<f32>(0x10519060u, 1.0f);
    detail::writeGuest<f32>(0x105190c8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff90c8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051909cu, 1.0f);
    detail::writeGuest<f32>(0x105190a0u, 0.0f);
    detail::writeGuest<f32>(0x1051906cu, 1.0f);
    detail::writeGuest<f32>(0x10519070u, 1.0f);
    detail::writeGuest<f32>(0x10519058u, 1.0f);
    detail::writeGuest<f32>(0x1051905cu, 1.0f);
    detail::writeGuest<f32>(0x10519050u, 0.5f);
    detail::writeGuest<f32>(0x105190a4u, 1.0f);
    detail::writeGuest<f32>(0x1051904cu, 0.5f);
    detail::writeGuest<f32>(0x10519084u, 1.0f);
    detail::writeGuest<f32>(0x10519078u, 1.0f);
    detail::writeGuest<f32>(0x10519080u, 0.0f);
    detail::writeGuest<f32>(0x10519098u, 0.0f);
    detail::writeGuest<f32>(0x1051907cu, 0.0f);
    detail::writeGuest<f32>(0x105190a8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff90a8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105190d8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff90d8u);
    detail::writeGuest<f32>(0x10519048u, 0.5f);
    detail::writeGuest<f32>(0x10519124u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519130u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519138u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9138u);
    detail::writeGuest<f32>(0x10519114u, 0.5f);
    detail::writeGuest<f32>(0x10519150u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519108u, 1.0f);
    detail::writeGuest<f32>(0x1051910cu, 0.0f);
    detail::writeGuest<f32>(0x10519110u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051914cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519148u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051912cu, 1.0f);
    detail::writeGuest<f32>(0x10519128u, 0.0f);
    detail::writeGuest<f32>(0x10519134u, 0.5f);
    detail::writeGuest<f32>(0x105190f4u, 0.5f);
    detail::writeGuest<f32>(0x105190e8u, 1.0f);
    detail::writeGuest<f32>(0x105190ecu, 1.0f);
    detail::writeGuest<f32>(0x105190f0u, 0.0f);
    detail::writeGuest<f32>(0x10519120u, 1.0f);
    detail::writeGuest<f32>(0x1051911cu, 1.0f);
    detail::writeGuest<f32>(0x10519118u, 0.0f);
    detail::writeGuest<f32>(0x10519104u, 1.0f);
    detail::writeGuest<f32>(0x105190f8u, 1.0f);
    detail::writeGuest<f32>(0x10519100u, 1.0f);
    detail::writeGuest<f32>(0x105190fcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c946e4, &action_helper_02c946e4);

ksys::act::ai::ActionBase* action_helper_02c95438(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519168u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9168u);
    detail::writeGuest<f32>(0x1051915cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519164u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519158u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519160u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519188u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9188u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519165u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519178u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9178u);
    detail::writeGuest<f32>(0x105191a4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105191b4u, 1.0f);
    detail::writeGuest<f32>(0x105191dcu, 0.0f);
    detail::writeGuest<f32>(0x105191d8u, 1.0f);
    detail::writeGuest<f32>(0x105191c4u, 0.5f);
    detail::writeGuest<u32>(0x10519154u, 0x0u);
    detail::writeGuest<f32>(0x105191e0u, 0.0f);
    detail::writeGuest<f32>(0x105191e4u, 0.5f);
    detail::writeGuest<f32>(0x10519208u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff9208u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105191b8u, 1.0f);
    detail::writeGuest<f32>(0x105191b0u, 1.0f);
    detail::writeGuest<f32>(0x10519218u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff9218u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105191ecu, 1.0f);
    detail::writeGuest<f32>(0x105191f0u, 0.0f);
    detail::writeGuest<f32>(0x105191bcu, 1.0f);
    detail::writeGuest<f32>(0x105191c0u, 1.0f);
    detail::writeGuest<f32>(0x105191a8u, 1.0f);
    detail::writeGuest<f32>(0x105191acu, 1.0f);
    detail::writeGuest<f32>(0x105191a0u, 0.5f);
    detail::writeGuest<f32>(0x105191f4u, 1.0f);
    detail::writeGuest<f32>(0x1051919cu, 0.5f);
    detail::writeGuest<f32>(0x105191d4u, 1.0f);
    detail::writeGuest<f32>(0x105191c8u, 1.0f);
    detail::writeGuest<f32>(0x105191d0u, 0.0f);
    detail::writeGuest<f32>(0x105191e8u, 0.0f);
    detail::writeGuest<f32>(0x105191ccu, 0.0f);
    detail::writeGuest<f32>(0x105191f8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff91f8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10519228u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff9228u);
    detail::writeGuest<f32>(0x10519198u, 0.5f);
    detail::writeGuest<f32>(0x10519274u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519280u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519288u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9288u);
    detail::writeGuest<f32>(0x10519264u, 0.5f);
    detail::writeGuest<f32>(0x105192a0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519258u, 1.0f);
    detail::writeGuest<f32>(0x1051925cu, 0.0f);
    detail::writeGuest<f32>(0x10519260u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051929cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519298u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051927cu, 1.0f);
    detail::writeGuest<f32>(0x10519278u, 0.0f);
    detail::writeGuest<f32>(0x10519284u, 0.5f);
    detail::writeGuest<f32>(0x10519244u, 0.5f);
    detail::writeGuest<f32>(0x10519238u, 1.0f);
    detail::writeGuest<f32>(0x1051923cu, 1.0f);
    detail::writeGuest<f32>(0x10519240u, 0.0f);
    detail::writeGuest<f32>(0x10519270u, 1.0f);
    detail::writeGuest<f32>(0x1051926cu, 1.0f);
    detail::writeGuest<f32>(0x10519268u, 0.0f);
    detail::writeGuest<f32>(0x10519254u, 1.0f);
    detail::writeGuest<f32>(0x10519248u, 1.0f);
    detail::writeGuest<f32>(0x10519250u, 1.0f);
    detail::writeGuest<f32>(0x1051924cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c95438, &action_helper_02c95438);

ksys::act::ai::ActionBase* action_helper_02c9611c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105192b8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff92b8u);
    detail::writeGuest<f32>(0x105192acu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105192b4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105192a8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105192b0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105192d8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff92d8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105192b5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x105192c8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff92c8u);
    detail::writeGuest<f32>(0x105192f4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519304u, 1.0f);
    detail::writeGuest<f32>(0x1051932cu, 0.0f);
    detail::writeGuest<f32>(0x10519328u, 1.0f);
    detail::writeGuest<f32>(0x10519314u, 0.5f);
    detail::writeGuest<u32>(0x105192a4u, 0x0u);
    detail::writeGuest<f32>(0x10519330u, 0.0f);
    detail::writeGuest<f32>(0x10519334u, 0.5f);
    detail::writeGuest<f32>(0x10519358u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff9358u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519308u, 1.0f);
    detail::writeGuest<f32>(0x10519300u, 1.0f);
    detail::writeGuest<f32>(0x10519368u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff9368u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051933cu, 1.0f);
    detail::writeGuest<f32>(0x10519340u, 0.0f);
    detail::writeGuest<f32>(0x1051930cu, 1.0f);
    detail::writeGuest<f32>(0x10519310u, 1.0f);
    detail::writeGuest<f32>(0x105192f8u, 1.0f);
    detail::writeGuest<f32>(0x105192fcu, 1.0f);
    detail::writeGuest<f32>(0x105192f0u, 0.5f);
    detail::writeGuest<f32>(0x10519344u, 1.0f);
    detail::writeGuest<f32>(0x105192ecu, 0.5f);
    detail::writeGuest<f32>(0x10519324u, 1.0f);
    detail::writeGuest<f32>(0x10519318u, 1.0f);
    detail::writeGuest<f32>(0x10519320u, 0.0f);
    detail::writeGuest<f32>(0x10519338u, 0.0f);
    detail::writeGuest<f32>(0x1051931cu, 0.0f);
    detail::writeGuest<f32>(0x10519348u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff9348u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10519378u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff9378u);
    detail::writeGuest<f32>(0x105192e8u, 0.5f);
    detail::writeGuest<f32>(0x105193c4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105193d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105193d8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff93d8u);
    detail::writeGuest<f32>(0x105193b4u, 0.5f);
    detail::writeGuest<f32>(0x105193f0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105193a8u, 1.0f);
    detail::writeGuest<f32>(0x105193acu, 0.0f);
    detail::writeGuest<f32>(0x105193b0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x105193ecu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105193e8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x105193ccu, 1.0f);
    detail::writeGuest<f32>(0x105193c8u, 0.0f);
    detail::writeGuest<f32>(0x105193d4u, 0.5f);
    detail::writeGuest<f32>(0x10519394u, 0.5f);
    detail::writeGuest<f32>(0x10519388u, 1.0f);
    detail::writeGuest<f32>(0x1051938cu, 1.0f);
    detail::writeGuest<f32>(0x10519390u, 0.0f);
    detail::writeGuest<f32>(0x105193c0u, 1.0f);
    detail::writeGuest<f32>(0x105193bcu, 1.0f);
    detail::writeGuest<f32>(0x105193b8u, 0.0f);
    detail::writeGuest<f32>(0x105193a4u, 1.0f);
    detail::writeGuest<f32>(0x10519398u, 1.0f);
    detail::writeGuest<f32>(0x105193a0u, 1.0f);
    detail::writeGuest<f32>(0x1051939cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9611c, &action_helper_02c9611c);

ksys::act::ai::ActionBase* action_helper_02c975e0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519408u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9408u);
    detail::writeGuest<f32>(0x105193fcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519404u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105193f8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519400u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519428u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9428u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519405u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519418u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9418u);
    detail::writeGuest<f32>(0x10519444u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519454u, 1.0f);
    detail::writeGuest<f32>(0x1051947cu, 0.0f);
    detail::writeGuest<f32>(0x10519478u, 1.0f);
    detail::writeGuest<f32>(0x10519464u, 0.5f);
    detail::writeGuest<u32>(0x105193f4u, 0x0u);
    detail::writeGuest<f32>(0x10519480u, 0.0f);
    detail::writeGuest<f32>(0x10519484u, 0.5f);
    detail::writeGuest<f32>(0x105194a8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff94a8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519458u, 1.0f);
    detail::writeGuest<f32>(0x10519450u, 1.0f);
    detail::writeGuest<f32>(0x105194b8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff94b8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051948cu, 1.0f);
    detail::writeGuest<f32>(0x10519490u, 0.0f);
    detail::writeGuest<f32>(0x1051945cu, 1.0f);
    detail::writeGuest<f32>(0x10519460u, 1.0f);
    detail::writeGuest<f32>(0x10519448u, 1.0f);
    detail::writeGuest<f32>(0x1051944cu, 1.0f);
    detail::writeGuest<f32>(0x10519440u, 0.5f);
    detail::writeGuest<f32>(0x10519494u, 1.0f);
    detail::writeGuest<f32>(0x1051943cu, 0.5f);
    detail::writeGuest<f32>(0x10519474u, 1.0f);
    detail::writeGuest<f32>(0x10519468u, 1.0f);
    detail::writeGuest<f32>(0x10519470u, 0.0f);
    detail::writeGuest<f32>(0x10519488u, 0.0f);
    detail::writeGuest<f32>(0x1051946cu, 0.0f);
    detail::writeGuest<f32>(0x10519498u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff9498u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105194c8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff94c8u);
    detail::writeGuest<f32>(0x10519438u, 0.5f);
    detail::writeGuest<f32>(0x10519514u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519520u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519528u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9528u);
    detail::writeGuest<f32>(0x10519504u, 0.5f);
    detail::writeGuest<f32>(0x10519540u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105194f8u, 1.0f);
    detail::writeGuest<f32>(0x105194fcu, 0.0f);
    detail::writeGuest<f32>(0x10519500u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051953cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519538u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051951cu, 1.0f);
    detail::writeGuest<f32>(0x10519518u, 0.0f);
    detail::writeGuest<f32>(0x10519524u, 0.5f);
    detail::writeGuest<f32>(0x105194e4u, 0.5f);
    detail::writeGuest<f32>(0x105194d8u, 1.0f);
    detail::writeGuest<f32>(0x105194dcu, 1.0f);
    detail::writeGuest<f32>(0x105194e0u, 0.0f);
    detail::writeGuest<f32>(0x10519510u, 1.0f);
    detail::writeGuest<f32>(0x1051950cu, 1.0f);
    detail::writeGuest<f32>(0x10519508u, 0.0f);
    detail::writeGuest<f32>(0x105194f4u, 1.0f);
    detail::writeGuest<f32>(0x105194e8u, 1.0f);
    detail::writeGuest<f32>(0x105194f0u, 1.0f);
    detail::writeGuest<f32>(0x105194ecu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c975e0, &action_helper_02c975e0);

ksys::act::ai::ActionBase* action_helper_02c9811c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519558u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9558u);
    detail::writeGuest<f32>(0x1051954cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519554u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519548u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519550u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519578u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9578u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519555u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519568u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9568u);
    detail::writeGuest<f32>(0x10519594u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x105195a4u, 1.0f);
    detail::writeGuest<f32>(0x105195ccu, 0.0f);
    detail::writeGuest<f32>(0x105195c8u, 1.0f);
    detail::writeGuest<f32>(0x105195b4u, 0.5f);
    detail::writeGuest<u32>(0x10519544u, 0x0u);
    detail::writeGuest<f32>(0x105195d0u, 0.0f);
    detail::writeGuest<f32>(0x105195d4u, 0.5f);
    detail::writeGuest<f32>(0x105195f8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff95f8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105195a8u, 1.0f);
    detail::writeGuest<f32>(0x105195a0u, 1.0f);
    detail::writeGuest<f32>(0x10519608u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff9608u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105195dcu, 1.0f);
    detail::writeGuest<f32>(0x105195e0u, 0.0f);
    detail::writeGuest<f32>(0x105195acu, 1.0f);
    detail::writeGuest<f32>(0x105195b0u, 1.0f);
    detail::writeGuest<f32>(0x10519598u, 1.0f);
    detail::writeGuest<f32>(0x1051959cu, 1.0f);
    detail::writeGuest<f32>(0x10519590u, 0.5f);
    detail::writeGuest<f32>(0x105195e4u, 1.0f);
    detail::writeGuest<f32>(0x1051958cu, 0.5f);
    detail::writeGuest<f32>(0x105195c4u, 1.0f);
    detail::writeGuest<f32>(0x105195b8u, 1.0f);
    detail::writeGuest<f32>(0x105195c0u, 0.0f);
    detail::writeGuest<f32>(0x105195d8u, 0.0f);
    detail::writeGuest<f32>(0x105195bcu, 0.0f);
    detail::writeGuest<f32>(0x105195e8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff95e8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10519618u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff9618u);
    detail::writeGuest<f32>(0x10519588u, 0.5f);
    detail::writeGuest<f32>(0x10519664u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519670u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519678u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9678u);
    detail::writeGuest<f32>(0x10519654u, 0.5f);
    detail::writeGuest<f32>(0x10519690u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519648u, 1.0f);
    detail::writeGuest<f32>(0x1051964cu, 0.0f);
    detail::writeGuest<f32>(0x10519650u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051968cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519688u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051966cu, 1.0f);
    detail::writeGuest<f32>(0x10519668u, 0.0f);
    detail::writeGuest<f32>(0x10519674u, 0.5f);
    detail::writeGuest<f32>(0x10519634u, 0.5f);
    detail::writeGuest<f32>(0x10519628u, 1.0f);
    detail::writeGuest<f32>(0x1051962cu, 1.0f);
    detail::writeGuest<f32>(0x10519630u, 0.0f);
    detail::writeGuest<f32>(0x10519660u, 1.0f);
    detail::writeGuest<f32>(0x1051965cu, 1.0f);
    detail::writeGuest<f32>(0x10519658u, 0.0f);
    detail::writeGuest<f32>(0x10519644u, 1.0f);
    detail::writeGuest<f32>(0x10519638u, 1.0f);
    detail::writeGuest<f32>(0x10519640u, 1.0f);
    detail::writeGuest<f32>(0x1051963cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9811c, &action_helper_02c9811c);

ksys::act::ai::ActionBase* action_helper_02c994d4(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x105197f8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff97f8u);
    detail::writeGuest<f32>(0x105197ecu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x105197f4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x105197e8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x105197f0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519818u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9818u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x105197f5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519808u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9808u);
    detail::writeGuest<f32>(0x10519834u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519844u, 1.0f);
    detail::writeGuest<f32>(0x1051986cu, 0.0f);
    detail::writeGuest<f32>(0x10519868u, 1.0f);
    detail::writeGuest<f32>(0x10519854u, 0.5f);
    detail::writeGuest<u32>(0x105197e4u, 0x0u);
    detail::writeGuest<f32>(0x10519870u, 0.0f);
    detail::writeGuest<f32>(0x10519874u, 0.5f);
    detail::writeGuest<f32>(0x10519898u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff9898u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519848u, 1.0f);
    detail::writeGuest<f32>(0x10519840u, 1.0f);
    detail::writeGuest<f32>(0x105198a8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff98a8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051987cu, 1.0f);
    detail::writeGuest<f32>(0x10519880u, 0.0f);
    detail::writeGuest<f32>(0x1051984cu, 1.0f);
    detail::writeGuest<f32>(0x10519850u, 1.0f);
    detail::writeGuest<f32>(0x10519838u, 1.0f);
    detail::writeGuest<f32>(0x1051983cu, 1.0f);
    detail::writeGuest<f32>(0x10519830u, 0.5f);
    detail::writeGuest<f32>(0x10519884u, 1.0f);
    detail::writeGuest<f32>(0x1051982cu, 0.5f);
    detail::writeGuest<f32>(0x10519864u, 1.0f);
    detail::writeGuest<f32>(0x10519858u, 1.0f);
    detail::writeGuest<f32>(0x10519860u, 0.0f);
    detail::writeGuest<f32>(0x10519878u, 0.0f);
    detail::writeGuest<f32>(0x1051985cu, 0.0f);
    detail::writeGuest<f32>(0x10519888u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff9888u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x105198b8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff98b8u);
    detail::writeGuest<f32>(0x10519828u, 0.5f);
    detail::writeGuest<f32>(0x10519904u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519910u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519918u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9918u);
    detail::writeGuest<f32>(0x105198f4u, 0.5f);
    detail::writeGuest<f32>(0x10519930u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x105198e8u, 1.0f);
    detail::writeGuest<f32>(0x105198ecu, 0.0f);
    detail::writeGuest<f32>(0x105198f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051992cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519928u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051990cu, 1.0f);
    detail::writeGuest<f32>(0x10519908u, 0.0f);
    detail::writeGuest<f32>(0x10519914u, 0.5f);
    detail::writeGuest<f32>(0x105198d4u, 0.5f);
    detail::writeGuest<f32>(0x105198c8u, 1.0f);
    detail::writeGuest<f32>(0x105198ccu, 1.0f);
    detail::writeGuest<f32>(0x105198d0u, 0.0f);
    detail::writeGuest<f32>(0x10519900u, 1.0f);
    detail::writeGuest<f32>(0x105198fcu, 1.0f);
    detail::writeGuest<f32>(0x105198f8u, 0.0f);
    detail::writeGuest<f32>(0x105198e4u, 1.0f);
    detail::writeGuest<f32>(0x105198d8u, 1.0f);
    detail::writeGuest<f32>(0x105198e0u, 1.0f);
    detail::writeGuest<f32>(0x105198dcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c994d4, &action_helper_02c994d4);

ksys::act::ai::ActionBase* action_helper_02c9ab24(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519948u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9948u);
    detail::writeGuest<f32>(0x1051993cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519944u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519938u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519940u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519968u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9968u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519945u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519958u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9958u);
    detail::writeGuest<f32>(0x10519984u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519994u, 1.0f);
    detail::writeGuest<f32>(0x105199bcu, 0.0f);
    detail::writeGuest<f32>(0x105199b8u, 1.0f);
    detail::writeGuest<f32>(0x105199a4u, 0.5f);
    detail::writeGuest<u32>(0x10519934u, 0x0u);
    detail::writeGuest<f32>(0x105199c0u, 0.0f);
    detail::writeGuest<f32>(0x105199c4u, 0.5f);
    detail::writeGuest<f32>(0x105199e8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff99e8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519998u, 1.0f);
    detail::writeGuest<f32>(0x10519990u, 1.0f);
    detail::writeGuest<f32>(0x105199f8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff99f8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x105199ccu, 1.0f);
    detail::writeGuest<f32>(0x105199d0u, 0.0f);
    detail::writeGuest<f32>(0x1051999cu, 1.0f);
    detail::writeGuest<f32>(0x105199a0u, 1.0f);
    detail::writeGuest<f32>(0x10519988u, 1.0f);
    detail::writeGuest<f32>(0x1051998cu, 1.0f);
    detail::writeGuest<f32>(0x10519980u, 0.5f);
    detail::writeGuest<f32>(0x105199d4u, 1.0f);
    detail::writeGuest<f32>(0x1051997cu, 0.5f);
    detail::writeGuest<f32>(0x105199b4u, 1.0f);
    detail::writeGuest<f32>(0x105199a8u, 1.0f);
    detail::writeGuest<f32>(0x105199b0u, 0.0f);
    detail::writeGuest<f32>(0x105199c8u, 0.0f);
    detail::writeGuest<f32>(0x105199acu, 0.0f);
    detail::writeGuest<f32>(0x105199d8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff99d8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10519a08u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff9a08u);
    detail::writeGuest<f32>(0x10519978u, 0.5f);
    detail::writeGuest<f32>(0x10519a54u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519a60u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519a68u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9a68u);
    detail::writeGuest<f32>(0x10519a44u, 0.5f);
    detail::writeGuest<f32>(0x10519a80u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519a38u, 1.0f);
    detail::writeGuest<f32>(0x10519a3cu, 0.0f);
    detail::writeGuest<f32>(0x10519a40u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10519a7cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519a78u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10519a5cu, 1.0f);
    detail::writeGuest<f32>(0x10519a58u, 0.0f);
    detail::writeGuest<f32>(0x10519a64u, 0.5f);
    detail::writeGuest<f32>(0x10519a24u, 0.5f);
    detail::writeGuest<f32>(0x10519a18u, 1.0f);
    detail::writeGuest<f32>(0x10519a1cu, 1.0f);
    detail::writeGuest<f32>(0x10519a20u, 0.0f);
    detail::writeGuest<f32>(0x10519a50u, 1.0f);
    detail::writeGuest<f32>(0x10519a4cu, 1.0f);
    detail::writeGuest<f32>(0x10519a48u, 0.0f);
    detail::writeGuest<f32>(0x10519a34u, 1.0f);
    detail::writeGuest<f32>(0x10519a28u, 1.0f);
    detail::writeGuest<f32>(0x10519a30u, 1.0f);
    detail::writeGuest<f32>(0x10519a2cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9ab24, &action_helper_02c9ab24);

ksys::act::ai::ActionBase* action_helper_02c9c49c(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519a98u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9a98u);
    detail::writeGuest<f32>(0x10519a8cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519a94u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519a88u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519a90u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519ab8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9ab8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519a95u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519aa8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9aa8u);
    detail::writeGuest<f32>(0x10519ad4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519ae4u, 1.0f);
    detail::writeGuest<f32>(0x10519b0cu, 0.0f);
    detail::writeGuest<f32>(0x10519b08u, 1.0f);
    detail::writeGuest<f32>(0x10519af4u, 0.5f);
    detail::writeGuest<u32>(0x10519a84u, 0x0u);
    detail::writeGuest<f32>(0x10519b10u, 0.0f);
    detail::writeGuest<f32>(0x10519b14u, 0.5f);
    detail::writeGuest<f32>(0x10519b38u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff9b38u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519ae8u, 1.0f);
    detail::writeGuest<f32>(0x10519ae0u, 1.0f);
    detail::writeGuest<f32>(0x10519b48u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff9b48u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519b1cu, 1.0f);
    detail::writeGuest<f32>(0x10519b20u, 0.0f);
    detail::writeGuest<f32>(0x10519aecu, 1.0f);
    detail::writeGuest<f32>(0x10519af0u, 1.0f);
    detail::writeGuest<f32>(0x10519ad8u, 1.0f);
    detail::writeGuest<f32>(0x10519adcu, 1.0f);
    detail::writeGuest<f32>(0x10519ad0u, 0.5f);
    detail::writeGuest<f32>(0x10519b24u, 1.0f);
    detail::writeGuest<f32>(0x10519accu, 0.5f);
    detail::writeGuest<f32>(0x10519b04u, 1.0f);
    detail::writeGuest<f32>(0x10519af8u, 1.0f);
    detail::writeGuest<f32>(0x10519b00u, 0.0f);
    detail::writeGuest<f32>(0x10519b18u, 0.0f);
    detail::writeGuest<f32>(0x10519afcu, 0.0f);
    detail::writeGuest<f32>(0x10519b28u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff9b28u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10519b58u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff9b58u);
    detail::writeGuest<f32>(0x10519ac8u, 0.5f);
    detail::writeGuest<f32>(0x10519ba4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519bb0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519bb8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9bb8u);
    detail::writeGuest<f32>(0x10519b94u, 0.5f);
    detail::writeGuest<f32>(0x10519bd0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519b88u, 1.0f);
    detail::writeGuest<f32>(0x10519b8cu, 0.0f);
    detail::writeGuest<f32>(0x10519b90u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10519bccu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519bc8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10519bacu, 1.0f);
    detail::writeGuest<f32>(0x10519ba8u, 0.0f);
    detail::writeGuest<f32>(0x10519bb4u, 0.5f);
    detail::writeGuest<f32>(0x10519b74u, 0.5f);
    detail::writeGuest<f32>(0x10519b68u, 1.0f);
    detail::writeGuest<f32>(0x10519b6cu, 1.0f);
    detail::writeGuest<f32>(0x10519b70u, 0.0f);
    detail::writeGuest<f32>(0x10519ba0u, 1.0f);
    detail::writeGuest<f32>(0x10519b9cu, 1.0f);
    detail::writeGuest<f32>(0x10519b98u, 0.0f);
    detail::writeGuest<f32>(0x10519b84u, 1.0f);
    detail::writeGuest<f32>(0x10519b78u, 1.0f);
    detail::writeGuest<f32>(0x10519b80u, 1.0f);
    detail::writeGuest<f32>(0x10519b7cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9c49c, &action_helper_02c9c49c);

ksys::act::ai::ActionBase* action_helper_02c9ca90(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519be8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9be8u);
    detail::writeGuest<f32>(0x10519bdcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519be4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519bd8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519be0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519c08u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9c08u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519be5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519bf8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9bf8u);
    detail::writeGuest<f32>(0x10519c24u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519c34u, 1.0f);
    detail::writeGuest<f32>(0x10519c5cu, 0.0f);
    detail::writeGuest<f32>(0x10519c58u, 1.0f);
    detail::writeGuest<f32>(0x10519c44u, 0.5f);
    detail::writeGuest<u32>(0x10519bd4u, 0x0u);
    detail::writeGuest<f32>(0x10519c60u, 0.0f);
    detail::writeGuest<f32>(0x10519c64u, 0.5f);
    detail::writeGuest<f32>(0x10519c88u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff9c88u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519c38u, 1.0f);
    detail::writeGuest<f32>(0x10519c30u, 1.0f);
    detail::writeGuest<f32>(0x10519c98u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff9c98u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519c6cu, 1.0f);
    detail::writeGuest<f32>(0x10519c70u, 0.0f);
    detail::writeGuest<f32>(0x10519c3cu, 1.0f);
    detail::writeGuest<f32>(0x10519c40u, 1.0f);
    detail::writeGuest<f32>(0x10519c28u, 1.0f);
    detail::writeGuest<f32>(0x10519c2cu, 1.0f);
    detail::writeGuest<f32>(0x10519c20u, 0.5f);
    detail::writeGuest<f32>(0x10519c74u, 1.0f);
    detail::writeGuest<f32>(0x10519c1cu, 0.5f);
    detail::writeGuest<f32>(0x10519c54u, 1.0f);
    detail::writeGuest<f32>(0x10519c48u, 1.0f);
    detail::writeGuest<f32>(0x10519c50u, 0.0f);
    detail::writeGuest<f32>(0x10519c68u, 0.0f);
    detail::writeGuest<f32>(0x10519c4cu, 0.0f);
    detail::writeGuest<f32>(0x10519c78u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff9c78u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10519ca8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff9ca8u);
    detail::writeGuest<f32>(0x10519c18u, 0.5f);
    detail::writeGuest<f32>(0x10519cf4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519d00u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519d08u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9d08u);
    detail::writeGuest<f32>(0x10519ce4u, 0.5f);
    detail::writeGuest<f32>(0x10519d20u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519cd8u, 1.0f);
    detail::writeGuest<f32>(0x10519cdcu, 0.0f);
    detail::writeGuest<f32>(0x10519ce0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10519d1cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519d18u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10519cfcu, 1.0f);
    detail::writeGuest<f32>(0x10519cf8u, 0.0f);
    detail::writeGuest<f32>(0x10519d04u, 0.5f);
    detail::writeGuest<f32>(0x10519cc4u, 0.5f);
    detail::writeGuest<f32>(0x10519cb8u, 1.0f);
    detail::writeGuest<f32>(0x10519cbcu, 1.0f);
    detail::writeGuest<f32>(0x10519cc0u, 0.0f);
    detail::writeGuest<f32>(0x10519cf0u, 1.0f);
    detail::writeGuest<f32>(0x10519cecu, 1.0f);
    detail::writeGuest<f32>(0x10519ce8u, 0.0f);
    detail::writeGuest<f32>(0x10519cd4u, 1.0f);
    detail::writeGuest<f32>(0x10519cc8u, 1.0f);
    detail::writeGuest<f32>(0x10519cd0u, 1.0f);
    detail::writeGuest<f32>(0x10519cccu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9ca90, &action_helper_02c9ca90);

ksys::act::ai::ActionBase* action_helper_02c9dc68(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519d38u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9d38u);
    detail::writeGuest<f32>(0x10519d2cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519d34u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519d28u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519d30u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519d58u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9d58u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519d35u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519d48u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9d48u);
    detail::writeGuest<f32>(0x10519d74u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519d84u, 1.0f);
    detail::writeGuest<f32>(0x10519dacu, 0.0f);
    detail::writeGuest<f32>(0x10519da8u, 1.0f);
    detail::writeGuest<f32>(0x10519d94u, 0.5f);
    detail::writeGuest<u32>(0x10519d24u, 0x0u);
    detail::writeGuest<f32>(0x10519db0u, 0.0f);
    detail::writeGuest<f32>(0x10519db4u, 0.5f);
    detail::writeGuest<f32>(0x10519dd8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffff9dd8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519d88u, 1.0f);
    detail::writeGuest<f32>(0x10519d80u, 1.0f);
    detail::writeGuest<f32>(0x10519de8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffff9de8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519dbcu, 1.0f);
    detail::writeGuest<f32>(0x10519dc0u, 0.0f);
    detail::writeGuest<f32>(0x10519d8cu, 1.0f);
    detail::writeGuest<f32>(0x10519d90u, 1.0f);
    detail::writeGuest<f32>(0x10519d78u, 1.0f);
    detail::writeGuest<f32>(0x10519d7cu, 1.0f);
    detail::writeGuest<f32>(0x10519d70u, 0.5f);
    detail::writeGuest<f32>(0x10519dc4u, 1.0f);
    detail::writeGuest<f32>(0x10519d6cu, 0.5f);
    detail::writeGuest<f32>(0x10519da4u, 1.0f);
    detail::writeGuest<f32>(0x10519d98u, 1.0f);
    detail::writeGuest<f32>(0x10519da0u, 0.0f);
    detail::writeGuest<f32>(0x10519db8u, 0.0f);
    detail::writeGuest<f32>(0x10519d9cu, 0.0f);
    detail::writeGuest<f32>(0x10519dc8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffff9dc8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x10519df8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffff9df8u);
    detail::writeGuest<f32>(0x10519d68u, 0.5f);
    detail::writeGuest<f32>(0x10519e44u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x10519e50u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519e58u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffff9e58u);
    detail::writeGuest<f32>(0x10519e34u, 0.5f);
    detail::writeGuest<f32>(0x10519e70u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519e28u, 1.0f);
    detail::writeGuest<f32>(0x10519e2cu, 0.0f);
    detail::writeGuest<f32>(0x10519e30u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x10519e6cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x10519e68u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x10519e4cu, 1.0f);
    detail::writeGuest<f32>(0x10519e48u, 0.0f);
    detail::writeGuest<f32>(0x10519e54u, 0.5f);
    detail::writeGuest<f32>(0x10519e14u, 0.5f);
    detail::writeGuest<f32>(0x10519e08u, 1.0f);
    detail::writeGuest<f32>(0x10519e0cu, 1.0f);
    detail::writeGuest<f32>(0x10519e10u, 0.0f);
    detail::writeGuest<f32>(0x10519e40u, 1.0f);
    detail::writeGuest<f32>(0x10519e3cu, 1.0f);
    detail::writeGuest<f32>(0x10519e38u, 0.0f);
    detail::writeGuest<f32>(0x10519e24u, 1.0f);
    detail::writeGuest<f32>(0x10519e18u, 1.0f);
    detail::writeGuest<f32>(0x10519e20u, 1.0f);
    detail::writeGuest<f32>(0x10519e1cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02c9dc68, &action_helper_02c9dc68);

ksys::act::ai::ActionBase* action_helper_02c9fdfc(void* param_p0) {
    u32 val_1 = detail::readField<u32>(param_p0, 0xc);
    u32 val_2 = (val_1 + 0xffffffffu);
    u32 val_3 =
        (~(val_2) + val_1 + static_cast<u32>(((static_cast<u64>(val_1) + 0xffffffffull) >> 32)));
    return detail::globalPtr<ksys::act::ai::ActionBase>(val_3);
}
BOTW_EXPORT(0x02c9fdfc, &action_helper_02c9fdfc);

ksys::act::ai::ActionBase* action_helper_02ca0354(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x10519fd8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffff9fd8u);
    detail::writeGuest<f32>(0x10519fccu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x10519fd4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x10519fc8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x10519fd0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x10519ff8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffff9ff8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x10519fd5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x10519fe8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffff9fe8u);
    detail::writeGuest<f32>(0x1051a014u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a024u, 1.0f);
    detail::writeGuest<f32>(0x1051a04cu, 0.0f);
    detail::writeGuest<f32>(0x1051a048u, 1.0f);
    detail::writeGuest<f32>(0x1051a034u, 0.5f);
    detail::writeGuest<u32>(0x10519fc4u, 0x0u);
    detail::writeGuest<f32>(0x1051a050u, 0.0f);
    detail::writeGuest<f32>(0x1051a054u, 0.5f);
    detail::writeGuest<f32>(0x1051a078u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa078u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a028u, 1.0f);
    detail::writeGuest<f32>(0x1051a020u, 1.0f);
    detail::writeGuest<f32>(0x1051a088u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa088u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a05cu, 1.0f);
    detail::writeGuest<f32>(0x1051a060u, 0.0f);
    detail::writeGuest<f32>(0x1051a02cu, 1.0f);
    detail::writeGuest<f32>(0x1051a030u, 1.0f);
    detail::writeGuest<f32>(0x1051a018u, 1.0f);
    detail::writeGuest<f32>(0x1051a01cu, 1.0f);
    detail::writeGuest<f32>(0x1051a010u, 0.5f);
    detail::writeGuest<f32>(0x1051a064u, 1.0f);
    detail::writeGuest<f32>(0x1051a00cu, 0.5f);
    detail::writeGuest<f32>(0x1051a044u, 1.0f);
    detail::writeGuest<f32>(0x1051a038u, 1.0f);
    detail::writeGuest<f32>(0x1051a040u, 0.0f);
    detail::writeGuest<f32>(0x1051a058u, 0.0f);
    detail::writeGuest<f32>(0x1051a03cu, 0.0f);
    detail::writeGuest<f32>(0x1051a068u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa068u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a098u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa098u);
    detail::writeGuest<f32>(0x1051a008u, 0.5f);
    detail::writeGuest<f32>(0x1051a0e4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a0f0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a0f8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffa0f8u);
    detail::writeGuest<f32>(0x1051a0d4u, 0.5f);
    detail::writeGuest<f32>(0x1051a110u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a0c8u, 1.0f);
    detail::writeGuest<f32>(0x1051a0ccu, 0.0f);
    detail::writeGuest<f32>(0x1051a0d0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051a10cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a108u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051a0ecu, 1.0f);
    detail::writeGuest<f32>(0x1051a0e8u, 0.0f);
    detail::writeGuest<f32>(0x1051a0f4u, 0.5f);
    detail::writeGuest<f32>(0x1051a0b4u, 0.5f);
    detail::writeGuest<f32>(0x1051a0a8u, 1.0f);
    detail::writeGuest<f32>(0x1051a0acu, 1.0f);
    detail::writeGuest<f32>(0x1051a0b0u, 0.0f);
    detail::writeGuest<f32>(0x1051a0e0u, 1.0f);
    detail::writeGuest<f32>(0x1051a0dcu, 1.0f);
    detail::writeGuest<f32>(0x1051a0d8u, 0.0f);
    detail::writeGuest<f32>(0x1051a0c4u, 1.0f);
    detail::writeGuest<f32>(0x1051a0b8u, 1.0f);
    detail::writeGuest<f32>(0x1051a0c0u, 1.0f);
    detail::writeGuest<f32>(0x1051a0bcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca0354, &action_helper_02ca0354);

ksys::act::ai::ActionBase* action_helper_02ca0a18(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051a128u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffa128u);
    detail::writeGuest<f32>(0x1051a11cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051a124u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051a118u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051a120u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a148u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffa148u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051a125u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051a138u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffa138u);
    detail::writeGuest<f32>(0x1051a164u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a174u, 1.0f);
    detail::writeGuest<f32>(0x1051a19cu, 0.0f);
    detail::writeGuest<f32>(0x1051a198u, 1.0f);
    detail::writeGuest<f32>(0x1051a184u, 0.5f);
    detail::writeGuest<u32>(0x1051a114u, 0x0u);
    detail::writeGuest<f32>(0x1051a1a0u, 0.0f);
    detail::writeGuest<f32>(0x1051a1a4u, 0.5f);
    detail::writeGuest<f32>(0x1051a1c8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa1c8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a178u, 1.0f);
    detail::writeGuest<f32>(0x1051a170u, 1.0f);
    detail::writeGuest<f32>(0x1051a1d8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa1d8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a1acu, 1.0f);
    detail::writeGuest<f32>(0x1051a1b0u, 0.0f);
    detail::writeGuest<f32>(0x1051a17cu, 1.0f);
    detail::writeGuest<f32>(0x1051a180u, 1.0f);
    detail::writeGuest<f32>(0x1051a168u, 1.0f);
    detail::writeGuest<f32>(0x1051a16cu, 1.0f);
    detail::writeGuest<f32>(0x1051a160u, 0.5f);
    detail::writeGuest<f32>(0x1051a1b4u, 1.0f);
    detail::writeGuest<f32>(0x1051a15cu, 0.5f);
    detail::writeGuest<f32>(0x1051a194u, 1.0f);
    detail::writeGuest<f32>(0x1051a188u, 1.0f);
    detail::writeGuest<f32>(0x1051a190u, 0.0f);
    detail::writeGuest<f32>(0x1051a1a8u, 0.0f);
    detail::writeGuest<f32>(0x1051a18cu, 0.0f);
    detail::writeGuest<f32>(0x1051a1b8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa1b8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a1e8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa1e8u);
    detail::writeGuest<f32>(0x1051a158u, 0.5f);
    detail::writeGuest<f32>(0x1051a234u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a240u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a248u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffa248u);
    detail::writeGuest<f32>(0x1051a224u, 0.5f);
    detail::writeGuest<f32>(0x1051a260u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a218u, 1.0f);
    detail::writeGuest<f32>(0x1051a21cu, 0.0f);
    detail::writeGuest<f32>(0x1051a220u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051a25cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a258u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051a23cu, 1.0f);
    detail::writeGuest<f32>(0x1051a238u, 0.0f);
    detail::writeGuest<f32>(0x1051a244u, 0.5f);
    detail::writeGuest<f32>(0x1051a204u, 0.5f);
    detail::writeGuest<f32>(0x1051a1f8u, 1.0f);
    detail::writeGuest<f32>(0x1051a1fcu, 1.0f);
    detail::writeGuest<f32>(0x1051a200u, 0.0f);
    detail::writeGuest<f32>(0x1051a230u, 1.0f);
    detail::writeGuest<f32>(0x1051a22cu, 1.0f);
    detail::writeGuest<f32>(0x1051a228u, 0.0f);
    detail::writeGuest<f32>(0x1051a214u, 1.0f);
    detail::writeGuest<f32>(0x1051a208u, 1.0f);
    detail::writeGuest<f32>(0x1051a210u, 1.0f);
    detail::writeGuest<f32>(0x1051a20cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca0a18, &action_helper_02ca0a18);

ksys::act::ai::ActionBase* action_helper_02ca1304(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051a278u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffa278u);
    detail::writeGuest<f32>(0x1051a26cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051a274u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051a268u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051a270u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a298u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffa298u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051a275u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051a288u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffa288u);
    detail::writeGuest<f32>(0x1051a2b4u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a2c4u, 1.0f);
    detail::writeGuest<f32>(0x1051a2ecu, 0.0f);
    detail::writeGuest<f32>(0x1051a2e8u, 1.0f);
    detail::writeGuest<f32>(0x1051a2d4u, 0.5f);
    detail::writeGuest<u32>(0x1051a264u, 0x0u);
    detail::writeGuest<f32>(0x1051a2f0u, 0.0f);
    detail::writeGuest<f32>(0x1051a2f4u, 0.5f);
    detail::writeGuest<f32>(0x1051a318u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa318u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a2c8u, 1.0f);
    detail::writeGuest<f32>(0x1051a2c0u, 1.0f);
    detail::writeGuest<f32>(0x1051a328u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa328u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a2fcu, 1.0f);
    detail::writeGuest<f32>(0x1051a300u, 0.0f);
    detail::writeGuest<f32>(0x1051a2ccu, 1.0f);
    detail::writeGuest<f32>(0x1051a2d0u, 1.0f);
    detail::writeGuest<f32>(0x1051a2b8u, 1.0f);
    detail::writeGuest<f32>(0x1051a2bcu, 1.0f);
    detail::writeGuest<f32>(0x1051a2b0u, 0.5f);
    detail::writeGuest<f32>(0x1051a304u, 1.0f);
    detail::writeGuest<f32>(0x1051a2acu, 0.5f);
    detail::writeGuest<f32>(0x1051a2e4u, 1.0f);
    detail::writeGuest<f32>(0x1051a2d8u, 1.0f);
    detail::writeGuest<f32>(0x1051a2e0u, 0.0f);
    detail::writeGuest<f32>(0x1051a2f8u, 0.0f);
    detail::writeGuest<f32>(0x1051a2dcu, 0.0f);
    detail::writeGuest<f32>(0x1051a308u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa308u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a338u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa338u);
    detail::writeGuest<f32>(0x1051a2a8u, 0.5f);
    detail::writeGuest<f32>(0x1051a384u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a390u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a398u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffa398u);
    detail::writeGuest<f32>(0x1051a374u, 0.5f);
    detail::writeGuest<f32>(0x1051a3b0u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a368u, 1.0f);
    detail::writeGuest<f32>(0x1051a36cu, 0.0f);
    detail::writeGuest<f32>(0x1051a370u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051a3acu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a3a8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051a38cu, 1.0f);
    detail::writeGuest<f32>(0x1051a388u, 0.0f);
    detail::writeGuest<f32>(0x1051a394u, 0.5f);
    detail::writeGuest<f32>(0x1051a354u, 0.5f);
    detail::writeGuest<f32>(0x1051a348u, 1.0f);
    detail::writeGuest<f32>(0x1051a34cu, 1.0f);
    detail::writeGuest<f32>(0x1051a350u, 0.0f);
    detail::writeGuest<f32>(0x1051a380u, 1.0f);
    detail::writeGuest<f32>(0x1051a37cu, 1.0f);
    detail::writeGuest<f32>(0x1051a378u, 0.0f);
    detail::writeGuest<f32>(0x1051a364u, 1.0f);
    detail::writeGuest<f32>(0x1051a358u, 1.0f);
    detail::writeGuest<f32>(0x1051a360u, 1.0f);
    detail::writeGuest<f32>(0x1051a35cu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca1304, &action_helper_02ca1304);

ksys::act::ai::ActionBase* action_helper_02ca1890(void* param_p0, u32 param_u1, u32 param_u2,
                                                  void* param_p3, u32 param_u4, void* param_p5,
                                                  void* param_p6) {
    (void)param_u1;
    (void)param_u2;
    (void)param_p3;
    (void)param_u4;
    (void)param_p5;
    (void)param_p6;
    botw::GuestLocal<detail::LocalStorage<0x40u>> stack_buf{};
    u32 val_1 = detail::readField<u32>(param_p0, 0x0);
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x1298);
    u32 val_3 = detail::readField<u32>(detail::globalPtr(val_2), 0x11c);
    u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0x394);
    detail::writeField<u32>(stack_buf.ptr(), 0x10, val_3);
    u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0x120);
    detail::writeField<u32>(stack_buf.ptr(), 0x14, val_5);
    f32 fval_6 = detail::readField<f32>(stack_buf.ptr(), 0x14);
    f32 fval_7 = detail::readField<f32>(stack_buf.ptr(), 0x10);
    f32 fval_8 = static_cast<f32>(static_cast<f64>(fval_6) * static_cast<f64>(fval_6));
    f32 fval_9 = static_cast<f32>(
        std::fma(static_cast<f64>(fval_7), static_cast<f64>(fval_7), static_cast<f64>(fval_8)));
    u32 mval_10 = 0u;
    if (static_cast<f64>(fval_9) > static_cast<f64>(0.0f)) {
        botw::abi::call<void>(0x037130a8u, val_4, 0x0u, 0x1u);
        u32 val_18 = detail::readField<u32>(param_p0, 0x0);
        u32 val_19 = detail::readField<u32>(detail::globalPtr(val_18), 0x1298);
        f32 fres_20 = botw::abi::call<f32>(0x02de4170u, val_19);
        u32 val_21 = detail::readField<u32>(param_p0, 0x0);
        u32 val_22 = detail::readField<u32>(detail::globalPtr(val_21), 0x394);
        u32 mval_23 = 0u;
        if (!((static_cast<f64>(fres_20) == static_cast<f64>(0.0f)))) {
            botw::abi::call<void>(0x02d5a5d8u, val_21);
            u32 val_25 = detail::readField<u32>(param_p0, 0x0);
            u32 val_26 = detail::readField<u32>(detail::globalPtr(val_25), 0x16a0);
            u32 val_27 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 gval_28 = detail::readGlobal<u32>(0x1031c9f4u);
            u32 val_29 = (val_26 - val_27);
            u32 val_30 = (val_29 & gval_28);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_30);
            u32 res_31 = botw::abi::call<u32>(0x037cd5acu, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_32 = (res_31 ^ 0x80000000u);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_32);
            (void)detail::readField<f64>(stack_buf.ptr(), 0x18);
            (void)detail::readGlobal<f32>(0x1058039cu);
            u32 res_38 = botw::abi::call<u32>(0x03713060u, val_22, 0x6u);
            mval_23 = res_38;
        } else {
            u32 res_39 = botw::abi::call<u32>(0x03713060u, val_22, 0x6u);
            mval_23 = res_39;
        }
        mval_10 = mval_23;
    } else {
        botw::abi::call<void>(0x037130a8u, val_4, 0x0u, 0x1u);
        u32 val_42 = detail::readField<u32>(param_p0, 0x0);
        u32 val_43 = detail::readField<u32>(detail::globalPtr(val_42), 0x1298);
        f32 fres_44 = botw::abi::call<f32>(0x02de4170u, val_43);
        u32 val_45 = detail::readField<u32>(param_p0, 0x0);
        u32 val_46 = detail::readField<u32>(detail::globalPtr(val_45), 0x394);
        u32 mval_47 = 0u;
        if (static_cast<f64>(fres_44) == static_cast<f64>(0.0f)) {
            u32 res_48 = botw::abi::call<u32>(0x03713060u, val_46, 0x6u);
            mval_47 = res_48;
        } else {
            botw::abi::call<void>(0x02d5a5d8u, val_45);
            u32 val_50 = detail::readField<u32>(param_p0, 0x0);
            u32 val_51 = detail::readField<u32>(detail::globalPtr(val_50), 0x16a0);
            u32 val_52 = detail::readField<u32>(stack_buf.ptr(), 0xc);
            u32 gval_53 = detail::readGlobal<u32>(0x1031c9f4u);
            u32 val_54 = (val_51 - val_52);
            u32 val_55 = (val_54 & gval_53);
            detail::writeField<u32>(stack_buf.ptr(), 0x8, val_55);
            u32 res_56 = botw::abi::call<u32>(0x037cd5acu, detail::addOffset(stack_buf.ptr(), 0x8));
            u32 val_57 = (res_56 ^ 0x80000000u);
            detail::writeField<u32>(stack_buf.ptr(), 0x18, 0x43300000u);
            detail::writeField<u32>(stack_buf.ptr(), 0x1c, val_57);
            (void)detail::readField<f64>(stack_buf.ptr(), 0x18);
            (void)detail::readGlobal<f32>(0x1058039cu);
            u32 res_63 = botw::abi::call<u32>(0x03713060u, val_46, 0x6u);
            mval_47 = res_63;
        }
        mval_10 = mval_47;
    }
    return detail::globalPtr<ksys::act::ai::ActionBase>(mval_10);
}
BOTW_EXPORT(0x02ca1890, &action_helper_02ca1890);

ksys::act::ai::ActionBase* action_helper_02ca25a0(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051a3c8u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffa3c8u);
    detail::writeGuest<f32>(0x1051a3bcu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051a3c4u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051a3b8u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051a3c0u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a3e8u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffa3e8u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051a3c5u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051a3d8u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffa3d8u);
    detail::writeGuest<f32>(0x1051a404u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a414u, 1.0f);
    detail::writeGuest<f32>(0x1051a43cu, 0.0f);
    detail::writeGuest<f32>(0x1051a438u, 1.0f);
    detail::writeGuest<f32>(0x1051a424u, 0.5f);
    detail::writeGuest<u32>(0x1051a3b4u, 0x0u);
    detail::writeGuest<f32>(0x1051a440u, 0.0f);
    detail::writeGuest<f32>(0x1051a444u, 0.5f);
    detail::writeGuest<f32>(0x1051a468u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa468u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a418u, 1.0f);
    detail::writeGuest<f32>(0x1051a410u, 1.0f);
    detail::writeGuest<f32>(0x1051a478u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa478u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a44cu, 1.0f);
    detail::writeGuest<f32>(0x1051a450u, 0.0f);
    detail::writeGuest<f32>(0x1051a41cu, 1.0f);
    detail::writeGuest<f32>(0x1051a420u, 1.0f);
    detail::writeGuest<f32>(0x1051a408u, 1.0f);
    detail::writeGuest<f32>(0x1051a40cu, 1.0f);
    detail::writeGuest<f32>(0x1051a400u, 0.5f);
    detail::writeGuest<f32>(0x1051a454u, 1.0f);
    detail::writeGuest<f32>(0x1051a3fcu, 0.5f);
    detail::writeGuest<f32>(0x1051a434u, 1.0f);
    detail::writeGuest<f32>(0x1051a428u, 1.0f);
    detail::writeGuest<f32>(0x1051a430u, 0.0f);
    detail::writeGuest<f32>(0x1051a448u, 0.0f);
    detail::writeGuest<f32>(0x1051a42cu, 0.0f);
    detail::writeGuest<f32>(0x1051a458u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa458u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a488u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa488u);
    detail::writeGuest<f32>(0x1051a3f8u, 0.5f);
    detail::writeGuest<f32>(0x1051a4d4u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a4e0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a4e8u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffa4e8u);
    detail::writeGuest<f32>(0x1051a4c4u, 0.5f);
    detail::writeGuest<f32>(0x1051a500u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a4b8u, 1.0f);
    detail::writeGuest<f32>(0x1051a4bcu, 0.0f);
    detail::writeGuest<f32>(0x1051a4c0u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051a4fcu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a4f8u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051a4dcu, 1.0f);
    detail::writeGuest<f32>(0x1051a4d8u, 0.0f);
    detail::writeGuest<f32>(0x1051a4e4u, 0.5f);
    detail::writeGuest<f32>(0x1051a4a4u, 0.5f);
    detail::writeGuest<f32>(0x1051a498u, 1.0f);
    detail::writeGuest<f32>(0x1051a49cu, 1.0f);
    detail::writeGuest<f32>(0x1051a4a0u, 0.0f);
    detail::writeGuest<f32>(0x1051a4d0u, 1.0f);
    detail::writeGuest<f32>(0x1051a4ccu, 1.0f);
    detail::writeGuest<f32>(0x1051a4c8u, 0.0f);
    detail::writeGuest<f32>(0x1051a4b4u, 1.0f);
    detail::writeGuest<f32>(0x1051a4a8u, 1.0f);
    detail::writeGuest<f32>(0x1051a4b0u, 1.0f);
    detail::writeGuest<f32>(0x1051a4acu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca25a0, &action_helper_02ca25a0);

ksys::act::ai::ActionBase* action_helper_02ca2d44(u32 param_u0, void* param_p1, void* param_p2,
                                                  void* param_p3, void* param_p4, void* param_p5,
                                                  void* param_p6, void* param_p7) {
    (void)param_p1;
    (void)param_p2;
    (void)param_p3;
    (void)param_p4;
    (void)param_p5;
    (void)param_p6;
    (void)param_p7;
    detail::writeGuest<f32>(0x1051a518u, 0.0f);
    u32 val_1 = (0x10520000u + 0xffffa518u);
    detail::writeGuest<f32>(0x1051a50cu, 3.4028235e+38f);
    detail::writeGuest<u8>(0x1051a514u, static_cast<u8>(0x0u));
    detail::writeGuest<f32>(0x1051a508u, detail::bitsToFloat(0x7f800000u));
    detail::writeGuest<u32>(0x1051a510u, 0x8004efu);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_1), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a538u, 0.5f);
    u32 val_2 = (0x10520000u + 0xffffa538u);
    detail::writeField<f32>(detail::globalPtr(val_1), 0xc, 1.0f);
    detail::writeGuest<u8>(0x1051a515u, static_cast<u8>(0xfeu));
    detail::writeField<f32>(detail::globalPtr(val_2), 0x4, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_2), 0x8, 0.5f);
    detail::writeGuest<f32>(0x1051a528u, 0.0f);
    u32 val_3 = (0x10520000u + 0xffffa528u);
    detail::writeGuest<f32>(0x1051a554u, 0.5f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a564u, 1.0f);
    detail::writeGuest<f32>(0x1051a58cu, 0.0f);
    detail::writeGuest<f32>(0x1051a588u, 1.0f);
    detail::writeGuest<f32>(0x1051a574u, 0.5f);
    detail::writeGuest<u32>(0x1051a504u, 0x0u);
    detail::writeGuest<f32>(0x1051a590u, 0.0f);
    detail::writeGuest<f32>(0x1051a594u, 0.5f);
    detail::writeGuest<f32>(0x1051a5b8u, 0.0f);
    u32 val_4 = (0x10520000u + 0xffffa5b8u);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_4), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_3), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a568u, 1.0f);
    detail::writeGuest<f32>(0x1051a560u, 1.0f);
    detail::writeGuest<f32>(0x1051a5c8u, 0.0f);
    u32 val_5 = (0x10520000u + 0xffffa5c8u);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x4, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0x8, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_5), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a59cu, 1.0f);
    detail::writeGuest<f32>(0x1051a5a0u, 0.0f);
    detail::writeGuest<f32>(0x1051a56cu, 1.0f);
    detail::writeGuest<f32>(0x1051a570u, 1.0f);
    detail::writeGuest<f32>(0x1051a558u, 1.0f);
    detail::writeGuest<f32>(0x1051a55cu, 1.0f);
    detail::writeGuest<f32>(0x1051a550u, 0.5f);
    detail::writeGuest<f32>(0x1051a5a4u, 1.0f);
    detail::writeGuest<f32>(0x1051a54cu, 0.5f);
    detail::writeGuest<f32>(0x1051a584u, 1.0f);
    detail::writeGuest<f32>(0x1051a578u, 1.0f);
    detail::writeGuest<f32>(0x1051a580u, 0.0f);
    detail::writeGuest<f32>(0x1051a598u, 0.0f);
    detail::writeGuest<f32>(0x1051a57cu, 0.0f);
    detail::writeGuest<f32>(0x1051a5a8u, 0.0f);
    u32 val_6 = (0x10520000u + 0xffffa5a8u);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x4, 1.0f);
    detail::writeGuest<f32>(0x1051a5d8u, 1.0f);
    u32 val_7 = (0x10520000u + 0xffffa5d8u);
    detail::writeGuest<f32>(0x1051a548u, 0.5f);
    detail::writeGuest<f32>(0x1051a624u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_6), 0xc, 0.5f);
    detail::writeGuest<f32>(0x1051a630u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0xc, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x4, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_7), 0x8, 0.0f);
    detail::writeGuest<f32>(0x1051a638u, 0.0f);
    u32 val_8 = (0x10520000u + 0xffffa638u);
    detail::writeGuest<f32>(0x1051a614u, 0.5f);
    detail::writeGuest<f32>(0x1051a650u, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a608u, 1.0f);
    detail::writeGuest<f32>(0x1051a60cu, 0.0f);
    detail::writeGuest<f32>(0x1051a610u, 1.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x4, 0.0f);
    detail::writeGuest<f32>(0x1051a64cu, 3.4028235e+38f);
    detail::writeGuest<f32>(0x1051a648u, 3.4028235e+38f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0x8, 0.0f);
    detail::writeField<f32>(detail::globalPtr(val_8), 0xc, 0.0f);
    detail::writeGuest<f32>(0x1051a62cu, 1.0f);
    detail::writeGuest<f32>(0x1051a628u, 0.0f);
    detail::writeGuest<f32>(0x1051a634u, 0.5f);
    detail::writeGuest<f32>(0x1051a5f4u, 0.5f);
    detail::writeGuest<f32>(0x1051a5e8u, 1.0f);
    detail::writeGuest<f32>(0x1051a5ecu, 1.0f);
    detail::writeGuest<f32>(0x1051a5f0u, 0.0f);
    detail::writeGuest<f32>(0x1051a620u, 1.0f);
    detail::writeGuest<f32>(0x1051a61cu, 1.0f);
    detail::writeGuest<f32>(0x1051a618u, 0.0f);
    detail::writeGuest<f32>(0x1051a604u, 1.0f);
    detail::writeGuest<f32>(0x1051a5f8u, 1.0f);
    detail::writeGuest<f32>(0x1051a600u, 1.0f);
    detail::writeGuest<f32>(0x1051a5fcu, 0.0f);
    return detail::globalPtr<ksys::act::ai::ActionBase>(param_u0);
}
BOTW_EXPORT(0x02ca2d44, &action_helper_02ca2d44);

} // namespace uking::action
