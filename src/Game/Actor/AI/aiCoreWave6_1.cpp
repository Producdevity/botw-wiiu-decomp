// Dual-mode Wii U / native layout.
#include <bit>
#include <cmath>
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void enter_PreSleepCheck_027ea4a8(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x74cu>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_2 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x200u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_2);
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x210u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x220u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x8cu) = static_cast<f32>((-(ftmp_2)));
    const u32 tmp_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x90u) = static_cast<f32>((-(ftmp_4)));
    const u32 tmp_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x90u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_8;
    const f32 ftmp_10 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x98u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_9;
    const f32 ftmp_12 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x9cu));
    fieldAt<be<f32>>(local_buf.ptr(), 0x94u) = static_cast<f32>((-(ftmp_6)));
    const u32 tmp_14 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x94u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_10);
    fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_14;
    const f32 ftmp_15 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xa0u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_12);
    fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_15);
    const f32 ftmp_17 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x204u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_17);
    auto* tmp_19 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
    const f32 ftmp_20 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x214u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_20);
    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    const f32 ftmp_24 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x224u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x20u) = static_cast<f32>(ftmp_24);
    const f32 ftmp_26 = static_cast<f32>(fieldAt<be<f32>>(tmp_19, 0x0u));
    const f32 ftmp_28 =
        static_cast<f32>(static_cast<f64>(ftmp_22) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_19, 0x0u))));
    const f32 ftmp_29 =
        static_cast<f32>(static_cast<f64>(ftmp_23) *
                         static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_19, 0x0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xa4u) = static_cast<f32>(ftmp_28);
    fieldAt<be<f32>>(local_buf.ptr(), 0xa8u) = static_cast<f32>(ftmp_29);
    const u32 tmp_30 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xa8u));
    const u32 tmp_31 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xa4u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xacu) =
        static_cast<f32>(static_cast<f32>(static_cast<f64>(ftmp_15) * static_cast<f64>(ftmp_26)));
    const u32 tmp_32 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xacu));
    fieldAt<be<u32>>(local_buf.ptr(), 0xbcu) = tmp_31;
    fieldAt<be<u32>>(local_buf.ptr(), 0xc0u) = tmp_30;
    fieldAt<be<u32>>(local_buf.ptr(), 0xc4u) = tmp_32;
    const f32 ftmp_33 = static_cast<f32>(
        static_cast<f64>(ftmp_24) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xc4u))));
    const f32 ftmp_37 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xbcu))));
    const f32 ftmp_38 = static_cast<f32>(
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu))) +
        static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0xc0u))));
    fieldAt<be<f32>>(local_buf.ptr(), 0xb8u) = static_cast<f32>(ftmp_33);
    const u32 tmp_43 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb8u));
    fieldAt<be<f32>>(local_buf.ptr(), 0xb0u) = static_cast<f32>(ftmp_37);
    fieldAt<be<f32>>(local_buf.ptr(), 0xb4u) = static_cast<f32>(ftmp_38);
    const u32 tmp_44 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb0u));
    const u32 tmp_45 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xb4u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x98u) = tmp_44;
    fieldAt<be<u32>>(local_buf.ptr(), 0x9cu) = tmp_45;
    fieldAt<be<u32>>(local_buf.ptr(), 0xa0u) = tmp_43;
    const u32 res_46 =
        botw::abi::call<u32>(0x02b67ea8u, tmp_1, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                             (reinterpret_cast<u8*>(local_buf.ptr()) + 0x98u), 0u, 0xffffffffu);
    if (res_46 != 0u) {
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x10137728u>("\347\235\241\347\234\240"), nullptr);
        return;
    } else {
        const u32 tmp_47 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
        const u32 tmp_48 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x38u) = tmp_47;
        const u32 tmp_49 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x8u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x3cu) = tmp_48;
        fieldAt<be<u32>>(local_buf.ptr(), 0x40u) = tmp_49;
        u32 loop_val_50 = 0xfu;
        u32 loop_val_51 = 0xffffffffu;
        u32 loop_val_52 = 1u;
        u32 loop_exit_67 = 0u;
        while (true) {
            const f32 ftmp_68 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = (loop_val_52 ^ 0x80000000u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x43300000u;
            const f64 ftmp_70 = static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x10u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_68);
            const f32 ftmp_72 = static_cast<f32>(botw::global_at<be<f32>, 0x104e636cu>());
            const f32 ftmp_74 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
            const f32 ftmp_76 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_74);
            fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_76);
            botw::abi::call<void>(
                0x037ce568u, local_buf.ptr(),
                static_cast<f32>(static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(
                        (static_cast<f64>(ftmp_70) - static_cast<f64>(4503601774854144.0)))) *
                    static_cast<f64>(ftmp_72))));
            const f32 ftmp_81 =
                static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
            const f32 ftmp_83 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
            const f32 ftmp_84 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
            const f32 ftmp_85 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
            const f32 ftmp_86 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                static_cast<f64>(static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
            const f32 ftmp_87 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
            const f32 ftmp_89 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x5cu) = static_cast<f32>(ftmp_85);
            fieldAt<be<f32>>(local_buf.ptr(), 0x60u) = static_cast<f32>(ftmp_86);
            const u32 tmp_91 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x5cu));
            const u32 tmp_92 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x60u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_91;
            fieldAt<be<f32>>(local_buf.ptr(), 0x64u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_89) * static_cast<f64>(ftmp_81)));
            const u32 tmp_93 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x64u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_92;
            const f32 ftmp_94 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x50u));
            const f32 ftmp_95 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x54u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_93;
            const u32 tmp_96 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
            const f32 ftmp_97 = static_cast<f32>(
                static_cast<f64>(ftmp_87) +
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x58u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x68u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_83) + static_cast<f64>(ftmp_94)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x6cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_84) + static_cast<f64>(ftmp_95)));
            const u32 tmp_101 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x6cu));
            const u32 tmp_102 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x68u));
            fieldAt<be<f32>>(local_buf.ptr(), 0x70u) = static_cast<f32>(ftmp_97);
            const u32 tmp_103 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x70u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_102;
            fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_101;
            fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_103;
            const u32 res_104 = botw::abi::call<u32>(
                0x02b67ea8u, tmp_96, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x44u), 0u, 0xffffffffu);
            if (res_104 == 0u) {
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = (loop_val_51 ^ 0x80000000u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x43300000u;
                const f32 ftmp_107 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x38u));
                const f64 ftmp_109 =
                    (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x10u))) -
                     static_cast<f64>(4503601774854144.0));
                const f32 ftmp_111 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x3cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x0u) = static_cast<f32>(ftmp_107);
                const f32 ftmp_115 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x40u));
                const f32 ftmp_117 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(ftmp_109)) *
                    static_cast<f64>(static_cast<f32>(botw::global_at<be<f32>, 0x104e636cu>())));
                fieldAt<be<f32>>(local_buf.ptr(), 0x8u) = static_cast<f32>(ftmp_115);
                fieldAt<be<f32>>(local_buf.ptr(), 0x4u) = static_cast<f32>(ftmp_111);
                botw::abi::call<void>(0x037ce568u, local_buf.ptr(), static_cast<f32>(ftmp_117));
                const f32 ftmp_124 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x20u));
                const f32 ftmp_126 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                const f32 ftmp_128 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x18u));
                const f32 ftmp_129 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x1cu));
                const f32 ftmp_130 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                const f32 ftmp_131 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u))) *
                    static_cast<f64>(static_cast<f32>(
                        fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x7cu) = static_cast<f32>(ftmp_126);
                const u32 tmp_132 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x7cu));
                fieldAt<be<f32>>(local_buf.ptr(), 0x74u) = static_cast<f32>(ftmp_130);
                fieldAt<be<f32>>(local_buf.ptr(), 0x78u) = static_cast<f32>(ftmp_131);
                const u32 tmp_133 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x74u));
                const u32 tmp_134 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x78u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x44u) = tmp_133;
                fieldAt<be<u32>>(local_buf.ptr(), 0x48u) = tmp_134;
                fieldAt<be<u32>>(local_buf.ptr(), 0x4cu) = tmp_132;
                const u32 tmp_135 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
                const f32 ftmp_140 = static_cast<f32>(
                    static_cast<f64>(ftmp_124) +
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4cu))));
                const f32 ftmp_142 = static_cast<f32>(
                    static_cast<f64>(ftmp_128) +
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x44u))));
                const f32 ftmp_143 = static_cast<f32>(
                    static_cast<f64>(ftmp_129) +
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x48u))));
                fieldAt<be<f32>>(local_buf.ptr(), 0x88u) = static_cast<f32>(ftmp_140);
                const u32 tmp_144 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x88u));
                fieldAt<be<f32>>(local_buf.ptr(), 0x80u) = static_cast<f32>(ftmp_142);
                fieldAt<be<f32>>(local_buf.ptr(), 0x84u) = static_cast<f32>(ftmp_143);
                const u32 tmp_145 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x80u));
                const u32 tmp_146 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x84u));
                fieldAt<be<u32>>(local_buf.ptr(), 0x50u) = tmp_145;
                fieldAt<be<u32>>(local_buf.ptr(), 0x54u) = tmp_146;
                fieldAt<be<u32>>(local_buf.ptr(), 0x58u) = tmp_144;
                const u32 res_147 = botw::abi::call<u32>(
                    0x02b67ea8u, tmp_135, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u),
                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x50u), 0u, 0xffffffffu);
                if (res_147 == 0u) {
                    if ((loop_val_50 + 0xffffffffu) != 0u) {
                        loop_val_50 = (loop_val_50 + 0xffffffffu);
                        loop_val_51 = (loop_val_51 + 0xffffffffu);
                        loop_val_52 = (loop_val_52 + 0x1u);
                        continue;
                    } else {
                        loop_val_50 = (loop_val_50 + 0xffffffffu);
                        loop_val_51 = (loop_val_51 + 0xffffffffu);
                        loop_val_52 = (loop_val_52 + 0x1u);
                        loop_exit_67 = 3u;
                        break;
                    }
                } else {
                    loop_exit_67 = 2u;
                    break;
                }
            } else {
                loop_exit_67 = 1u;
                break;
            }
        }
        if (loop_exit_67 == 1u) {
            const u32 tmp_148 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
            const u32 tmp_149 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_149;
            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_148;
            const u32 tmp_150 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            const f32 ftmp_151 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_152 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            const f32 ftmp_153 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_154 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_150;
            const f32 ftmp_155 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_151) - static_cast<f64>(ftmp_153)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_152) - static_cast<f64>(ftmp_154)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_155);
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u),
                                  0x20u, 0x34u, 0x27eab00u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x748u) = 0u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10137738u>("TargetPos");
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0xffffffffu);
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10137730u>("\345\233\236\350\273\242"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u)));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u),
                                  0x20u, 0x34u, 0x27eab9cu, 0u);
            return;
        } else if (loop_exit_67 == 2u) {
            const u32 tmp_159 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x18u));
            const u32 tmp_160 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
            fieldAt<be<u32>>(local_buf.ptr(), 0x24u) = tmp_159;
            fieldAt<be<u32>>(local_buf.ptr(), 0x28u) = tmp_160;
            const u32 tmp_161 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
            const f32 ftmp_162 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
            const f32 ftmp_163 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
            const f32 ftmp_164 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x24u));
            const f32 ftmp_165 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x28u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = tmp_161;
            const f32 ftmp_166 = static_cast<f32>(
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x2cu))) -
                static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u))));
            fieldAt<be<f32>>(local_buf.ptr(), 0x24u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_164) - static_cast<f64>(ftmp_162)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x28u) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_165) - static_cast<f64>(ftmp_163)));
            fieldAt<be<f32>>(local_buf.ptr(), 0x2cu) = static_cast<f32>(ftmp_166);
            botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u),
                                  0x20u, 0x34u, 0x27eab00u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x748u) = 0u;
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10137738u>("TargetPos");
            botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u),
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u), 0xffffffffu);
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10137730u>("\345\233\236\350\273\242"),
                             reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                                 (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u)));
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xc8u),
                                  0x20u, 0x34u, 0x27eab9cu, 0u);
            return;
        } else {
            aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                             rodataStr<0x10137728u>("\347\235\241\347\234\240"), nullptr);
            return;
        }
    }
}

void calc_PullOutTree_02845208(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x3cu>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
        rodataStr<0x10144054u>("\345\233\236\350\273\242");
    const u32 res_2 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    u32 val_9 = 0u;
    if (res_2 != 0u) {
        const u32 res_3 =
            botw::abi::call<u32>(0x0378da88u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
        u32 val_4 = 0u;
        if (!(res_3 != 0u)) {
            val_4 = 1u;
        }
        val_9 = val_4;
    } else {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
            rodataStr<0x1014405cu>("\347\247\273\345\213\225");
        const u32 res_5 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
        u32 val_8 = 0u;
        if (!(res_5 == 0u)) {
            const u32 res_6 =
                botw::abi::call<u32>(0x0378da88u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
            u32 val_7 = 0u;
            if (!(res_6 != 0u)) {
                val_7 = 1u;
            }
            val_8 = val_7;
        }
        val_9 = val_8;
    }
    if (val_9 != 0u) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const bool flag_10 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (flag_10) {
            const bool flag_11 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_11) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            } else {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                    rodataStr<0x10144054u>("\345\233\236\350\273\242");
                const u32 res_12 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                if (res_12 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                        rodataStr<0x1014405cu>("\347\247\273\345\213\225");
                    const u32 res_13 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                    if (res_13 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10144074u>(
                            "\347\224\237\346\210\220\345\276\205\346\251\237");
                        const u32 res_14 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                        if (res_14 != 0u) {
                            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        } else {
                            aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                            return;
                        }
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(self, 0x64u)) == 0u) {
                            botw::abi::call<void>(0x02845094u, self);
                            return;
                        } else {
                            botw::abi::call<void>(0x02844eb0u, self);
                            fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
                            botw::abi::call<void>(0x0378da14u,
                                                  (reinterpret_cast<u8*>(self) + 0x48u));
                            virtualCallThis<void>(self, 0x68u, 2u,
                                                  (reinterpret_cast<u8*>(self) + 0x48u));
                            return;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x02844d94u, self);
                    return;
                }
            }
        } else {
            const bool flag_15 =
                aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!flag_15) {
                const bool flag_16 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!flag_16) {
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                        rodataStr<0x10144074u>("\347\224\237\346\210\220\345\276\205\346\251\237");
                    const u32 res_17 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                    if (res_17 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                            rodataStr<0x1014405cu>("\347\247\273\345\213\225");
                        const u32 res_18 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                        if (res_18 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) =
                                rodataStr<0x10144064u>(
                                    "\345\274\225\343\201\215\346\212\234\343\201\215\344\270\255");
                            const u32 res_19 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                            if (!(res_19 == 0u)) {
                                const u32 res_20 = botw::abi::call<u32>(
                                    0x0378da88u, static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
                                if (!(res_20 != 0u)) {
                                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                }
                            }
                            return;
                        } else {
                            const u32 res_21 = botw::abi::call<u32>(0x02845148u, self);
                            if (res_21 == 0u) {
                                return;
                            } else {
                                if (static_cast<u32>(fieldAt<u8>(self, 0x64u)) == 0u) {
                                    botw::abi::call<void>(0x02845094u, self);
                                    return;
                                } else {
                                    botw::abi::call<void>(0x02844eb0u, self);
                                    fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
                                    botw::abi::call<void>(0x0378da14u,
                                                          (reinterpret_cast<u8*>(self) + 0x48u));
                                    virtualCallThis<void>(self, 0x68u, 2u,
                                                          (reinterpret_cast<u8*>(self) + 0x48u));
                                    return;
                                }
                            }
                        }
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(self, 0x64u)) == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                                rodataStr<0x1014405cu>("\347\247\273\345\213\225");
                            const u32 res_23 =
                                botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
                            if (res_23 == 0u) {
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x34u) =
                                    rodataStr<0x10263910u>("");
                                fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<
                                    0x10144064u>(
                                    "\345\274\225\343\201\215\346\212\234\343\201\215\344\270\255");
                                const u32 res_24 = botw::abi::call<u32>(
                                    0x037b82e8u, self,
                                    (reinterpret_cast<u8*>(local_buf.ptr()) + 0x30u));
                                if (!(res_24 == 0u)) {
                                    const u32 res_25 = botw::abi::call<u32>(
                                        0x0378da88u,
                                        static_cast<u32>(fieldAt<be<u32>>(self, 0x24u)));
                                    if (!(res_25 != 0u)) {
                                        aiSetFailed(
                                            reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                    }
                                }
                                return;
                            } else {
                                const u32 res_26 = botw::abi::call<u32>(0x02845148u, self);
                                if (res_26 == 0u) {
                                    return;
                                } else {
                                    if (static_cast<u32>(fieldAt<u8>(self, 0x64u)) == 0u) {
                                        botw::abi::call<void>(0x02845094u, self);
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x02844eb0u, self);
                                        fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
                                        botw::abi::call<void>(
                                            0x0378da14u, (reinterpret_cast<u8*>(self) + 0x48u));
                                        virtualCallThis<void>(
                                            self, 0x68u, 2u, (reinterpret_cast<u8*>(self) + 0x48u));
                                        return;
                                    }
                                }
                            }
                        } else {
                            botw::abi::call<void>(0x02844eb0u, self);
                            fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
                            botw::abi::call<void>(0x0378da14u,
                                                  (reinterpret_cast<u8*>(self) + 0x48u));
                            virtualCallThis<void>(self, 0x68u, 2u,
                                                  (reinterpret_cast<u8*>(self) + 0x48u));
                            return;
                        }
                    }
                }
            } else {
                const bool flag_27 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (flag_27) {
                    aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    return;
                } else {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) = rodataStr<0x10263910u>("");
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) =
                        rodataStr<0x10144054u>("\345\233\236\350\273\242");
                    const u32 res_28 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x18u));
                    if (res_28 == 0u) {
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                            rodataStr<0x10263910u>("");
                        fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) =
                            rodataStr<0x1014405cu>("\347\247\273\345\213\225");
                        const u32 res_29 = botw::abi::call<u32>(
                            0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x20u));
                        if (res_29 == 0u) {
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x2cu) =
                                rodataStr<0x10263910u>("");
                            fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) =
                                rodataStr<0x10144074u>(
                                    "\347\224\237\346\210\220\345\276\205\346\251\237");
                            const u32 res_30 = botw::abi::call<u32>(
                                0x037b82e8u, self,
                                (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u));
                            if (res_30 != 0u) {
                                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            } else {
                                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                                return;
                            }
                        } else {
                            if (static_cast<u32>(fieldAt<u8>(self, 0x64u)) == 0u) {
                                botw::abi::call<void>(0x02845094u, self);
                                return;
                            } else {
                                botw::abi::call<void>(0x02844eb0u, self);
                                fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
                                botw::abi::call<void>(0x0378da14u,
                                                      (reinterpret_cast<u8*>(self) + 0x48u));
                                virtualCallThis<void>(self, 0x68u, 2u,
                                                      (reinterpret_cast<u8*>(self) + 0x48u));
                                return;
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x02844d94u, self);
                        return;
                    }
                }
            }
        }
    }
}

void calc_EquipStand_02605f20(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x34u>> local_buf;
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) =
        rodataStr<0x100f5348u>("\345\276\205\346\251\237");
    const u32 res_2 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
    if (res_2 == 0u) {
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x18u) = rodataStr<0x10263910u>("");
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) =
            rodataStr<0x100f5350u>("\351\243\276\343\202\213");
        const u32 res_3 = botw::abi::call<u32>(0x037b82e8u, self,
                                               (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u));
        if (res_3 == 0u) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x20u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x1cu) =
                rodataStr<0x100f5368u>("\351\243\276\343\202\212\345\276\205\346\251\237");
            const u32 res_4 = botw::abi::call<u32>(
                0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu));
            if (res_4 == 0u) {
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x28u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x24u) =
                    rodataStr<0x100f5378u>("\351\243\276\343\202\212\347\224\237\346\210\220");
                const u32 res_5 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x24u));
                if (res_5 == 0u) {
                    fieldAt<gptr<const char>>(local_buf.ptr(), 0x30u) = rodataStr<0x10263910u>("");
                    fieldAt<be<u32>>(local_buf.ptr(), 0x2cu) = 0x100f5358u;
                    const u32 res_6 = botw::abi::call<u32>(
                        0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x2cu));
                    if (!(res_6 == 0u)) {
                        const bool flag_7 = aiIsChildFinished(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                        if (flag_7) {
                            botw::abi::call<void>(0x02605cb0u, self);
                        } else {
                            const bool flag_8 = aiIsChildFailed(
                                reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                            if (!(!flag_8)) {
                                botw::abi::call<void>(0x02605cb0u, self);
                            }
                        }
                    }
                    return;
                } else {
                    const bool flag_9 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                    if (flag_9) {
                        botw::abi::call<void>(0x02605e28u, self);
                        return;
                    } else {
                        const bool flag_10 = aiIsChildFailed(
                            reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                        if (!flag_10) {
                            return;
                        } else {
                            botw::abi::call<void>(0x02605e28u, self);
                            return;
                        }
                    }
                }
            } else {
                if (static_cast<u32>(fieldAt<u8>(self, 0x3cu)) == 0u) {
                    return;
                } else {
                    if (static_cast<u32>(fieldAt<u8>(self, 0x4cu)) != 0u) {
                        return;
                    } else {
                        if (static_cast<u32>(fieldAt<u8>(self, 0x4du)) != 0u) {
                            return;
                        } else {
                            botw::abi::call<void>(0x02605ea4u, self);
                            return;
                        }
                    }
                }
            }
        } else {
            const bool flag_11 =
                aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (flag_11) {
                botw::abi::call<void>(0x02605e28u, self);
                return;
            } else {
                const bool flag_12 =
                    aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
                if (!(!flag_12)) {
                    botw::abi::call<void>(0x02605cb0u, self);
                }
                return;
            }
        }
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x68u)) == 0u) {
            return;
        } else {
            fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
            fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            botw::abi::call<void>(0x02d41c94u, local_buf.ptr());
            const u32 res_14 = botw::abi::call<u32>(0x02d41688u, local_buf.ptr());
            botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
            if (res_14 == 0u) {
                fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
                fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
                botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
                virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
                return;
            } else {
                const u32 res_15 =
                    botw::abi::call<u32>(0x02b26b94u, res_14,
                                         static_cast<u32>(fieldAt<be<u32>>(
                                             rawPtr(fieldAt<gptr<void>>(self, 0x60u)), 0x0u)));
                if (res_15 == 0u) {
                    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
                    fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
                    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
                    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
                    return;
                } else {
                    botw::abi::call<void>(0x02605dacu, self);
                    return;
                }
            }
        }
    }
}

void calc_RailMoveObject_02846a34(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    virtualCall<void>(self, 0xcu, 35u);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* child_2 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0u) {
        return;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0339a0e0u);
        if (res_3 != 0u) {
            const u32 res_4 = botw::abi::call<u32>(0x0339a0d0u);
            if (res_4 == 0u) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
                    const u32 res_5 = botw::abi::call<u32>(0x0370d704u);
                    if (!(res_5 == 0u)) {
                        virtualCallThis<void>(self, 0x2cu, 2u,
                                              (reinterpret_cast<u8*>(self) + 0x28u));
                        botw::abi::call<void>(0x037b8798u, self,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), 1u,
                                              0u, 0u);
                    }
                }
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x10u) =
                    rodataStr<0x101442d8u>("\347\247\273\345\213\225");
                const u32 res_6 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
                if (!(res_6 == 0u)) {
                    botw::abi::call<void>(0x02846674u, self);
                    virtualCall<void>(self, 0xcu, 36u);
                }
                return;
            } else {
                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
                    const u32 res_7 = botw::abi::call<u32>(0x0370d704u);
                    if (!(res_7 == 0u)) {
                        virtualCallThis<void>(self, 0x24u, 2u,
                                              (reinterpret_cast<u8*>(self) + 0x20u));
                        botw::abi::call<void>(0x037b8798u, self,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), 1u,
                                              0u, 0u);
                    }
                }
                fieldAt<gptr<const char>>(local_buf.ptr(), 0xcu) = rodataStr<0x10263910u>("");
                fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) =
                    rodataStr<0x101442d0u>("\345\201\234\346\255\242");
                const u32 res_8 = botw::abi::call<u32>(
                    0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
                u32 val_11 = 0u;
                if (!(res_8 == 0u)) {
                    const bool flag_9 = aiIsChildChangeable(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                    u32 val_10 = 0u;
                    if (!(!flag_9)) {
                        val_10 = 1u;
                    }
                    val_11 = val_10;
                }
                if (val_11 == 0u) {
                    const bool flag_12 = aiIsChildFinished(
                        reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                    if (!flag_12) {
                        return;
                    } else {
                        const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(self, 0x40u));
                        fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_14);
                        virtualCall<void>(self, 0xcu, 36u);
                        return;
                    }
                } else {
                    botw::abi::call<void>(0x028464f8u, self);
                    virtualCall<void>(self, 0xcu, 37u);
                    return;
                }
            }
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
                rodataStr<0x101442d0u>("\345\201\234\346\255\242");
            const u32 res_16 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            u32 val_19 = 0u;
            if (!(res_16 == 0u)) {
                const bool flag_17 = aiIsChildChangeable(
                    reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                u32 val_18 = 0u;
                if (!(!flag_17)) {
                    val_18 = 1u;
                }
                val_19 = val_18;
            }
            if (val_19 == 0u) {
                const bool flag_20 =
                    aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_2));
                if (!flag_20) {
                    return;
                } else {
                    const f32 ftmp_22 = static_cast<f32>(fieldAt<be<f32>>(self, 0x40u));
                    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(ftmp_22);
                    virtualCall<void>(self, 0xcu, 36u);
                    return;
                }
            } else {
                botw::abi::call<void>(0x028464f8u, self);
                virtualCall<void>(self, 0xcu, 37u);
                return;
            }
        }
    }
}

void enter_SandwormRRoot_0288aa90(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x0294f720u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0u,
                          (reinterpret_cast<u8*>(self) + 0x180u));
    botw::abi::call<void>(0x02b54020u, tmp_1);
    fieldAt<be<u32>>(self, 0x1a0u) = 0u;
    const u32 res_2 = botw::abi::call<u32>(0x030ea2f4u, self);
    if (!(res_2 == 0u)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1014e588u;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    botw::abi::call<void>(0x025e754cu, self, params);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10488d50u>() = 1u;
        botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014e530u;
    }
    if (!(tmp_1 == nullptr)) {
        const u32 res_7 = virtualCall<u32>(tmp_1, 0xe8u, 0u);
        if (!(res_7 == 0u)) {
            if (!(tmp_1 == nullptr)) {
                const f32 ftmp_9 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x130u)), 0x0u));
                fieldAt<be<f32>>(tmp_1, 0xf3cu) = static_cast<f32>(ftmp_9);
                fieldAt<be<f32>>(tmp_1, 0xf28u) = static_cast<f32>(ftmp_9);
            }
        }
    }
    botw::abi::call<void>(0x02c1a924u, tmp_1);
    fieldAt<u8>(self, 0x158u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x13cu));
    virtualCallThis<void>(self, 0x15cu, 2u, (reinterpret_cast<u8*>(self) + 0x13cu));
    const u32 tmp_11 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<f32>>(self, 0x17cu) = static_cast<f32>(-1.0f);
    fieldAt<be<f32>>(self, 0x178u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x174u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x02b55dd8u, (reinterpret_cast<u8*>(self) + 0x198u), tmp_11,
                          static_cast<f32>(std::bit_cast<f32>(0x7f800000u)));
    const u32 res_12 =
        botw::abi::call<u32>(0x03394870u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(res_12 == 0u)) {
        const u32 tmp_13 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        fieldAt<u8>(self, 0x1a4u) = static_cast<u8>(0u);
        const u32 res_14 = botw::abi::call<u32>(0x0294ca64u, tmp_13);
        if (!(0 >= static_cast<s32>(res_14))) {
            u32 loop_val_15 = 0u;
            while (true) {
                const u32 res_16 = botw::abi::call<u32>(
                    0x0294d734u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)), loop_val_15);
                if (!(res_16 == 0u)) {
                    const u32 tmp_17 =
                        (static_cast<u32>(fieldAt<u8>(self, 0x1a4u)) |
                         ((loop_val_15 & 0x20u) ? 0u : (1u << (loop_val_15 & 0x1fu))));
                    fieldAt<u8>(self, 0x1a4u) = static_cast<u8>(tmp_17);
                }
                const u32 res_18 = botw::abi::call<u32>(
                    0x0294ca64u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
                if (static_cast<s32>((loop_val_15 + 0x1u)) < static_cast<s32>(res_18)) {
                    loop_val_15 = (loop_val_15 + 0x1u);
                    continue;
                } else {
                    loop_val_15 = (loop_val_15 + 0x1u);
                    break;
                }
            }
        }
    }
    return;
}

void calc_GanonBeamOnFloor_02635d30(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    botw::abi::call<void>(0x0272470cu, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100fc234u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 == 0u) {
        const u32 res_2 =
            botw::abi::call<u32>(0x037966a8u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)));
        if (!(res_2 == 0u)) {
            botw::abi::call<void>(0x02b73a54u, res_2, static_cast<f32>(0.980000019f));
            botw::abi::call<void>(0x02b744a0u, res_2, static_cast<f32>(0.800000012f));
        }
        return;
    } else {
        u32 val_10 = static_cast<u32>(fieldAt<u8>(self, 0x1e8u));
        u32 val_11 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            const u32 tmp_3 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
            const u32 tmp_5 =
                static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u));
            const u32 tmp_6 = static_cast<u32>(fieldAt<u8>(self, 0x1e8u));
            const u32 tmp_7 = static_cast<u32>(botw::global_at<be<u32>, 0x100fc174u>());
            const u32 tmp_8 = static_cast<u32>(botw::global_at<be<u32>, 0x100fc178u>());
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_7;
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = tmp_8;
            const u32 res_9 =
                botw::abi::call<u32>(0x0370f324u, tmp_3, 0x29u, 0u, 0u, 0u,
                                     (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 1u);
            if (!(res_9 == 0u)) {
                botw::abi::call<void>(0x026358c4u, self);
                botw::abi::call<void>(0x02b81574u, (reinterpret_cast<u8*>(self) + 0x1acu),
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            }
            val_10 = tmp_6;
            val_11 = tmp_5;
        }
        if (static_cast<u32>(fieldAt<u8>(self, 0x1e8u)) == 0u) {
            if (val_10 == 0u) {
                return;
            } else {
                botw::abi::call<void>(0x037b8798u, self, rodataStr<0x100fc23cu>("Attack_Eye_Loop"),
                                      1u, 0u, 0u);
                return;
            }
        } else {
            if (val_11 == 0u) {
                return;
            } else {
                const u32 tmp_12 = static_cast<u32>(botw::global_at<be<u32>, 0x100fc178u>());
                const u32 tmp_13 = static_cast<u32>(botw::global_at<be<u32>, 0x100fc174u>());
                fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_13;
                fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_12;
                const u32 res_14 =
                    botw::abi::call<u32>(0x0370f324u, val_11, 0x16u, 0u, 0u, 0u,
                                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 1u);
                if (res_14 != 0u) {
                    return;
                } else {
                    virtualCallThis<void>(self, 0x1a8u, 2u, (reinterpret_cast<u8*>(self) + 0x1a4u));
                    botw::abi::call<void>(0x037b8798u, self,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x1a4u)), 1u, 0u,
                                          0u);
                    return;
                }
            }
        }
    }
}

void enter_CreateActorWithTarget_025585d4(ksys::act::ai::Ai* self,
                                          ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x6acu>> local_buf;
    fieldAt<be<f32>>(self, 0x50u) = static_cast<f32>(30.0f);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(30.0f);
    fieldAt<be<f32>>(self, 0x58u) = static_cast<f32>(-1.0f);
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x2cu));
    const f32 ftmp_3 = static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u));
    fieldAt<be<f32>>(self, 0x5cu) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x60u) = static_cast<f32>(ftmp_3);
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(-1.0f);
    const f32 ftmp_5 = static_cast<f32>(fieldAt<be<f32>>(tmp_2, 0x0u));
    fieldAt<be<f32>>(self, 0x68u) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_5);
    fieldAt<be<f32>>(self, 0x70u) = static_cast<f32>(-1.0f);
    void* loop_ptr_7 = (reinterpret_cast<u8*>(self) + 0x74u);
    u32 loop_val_8 = 0u;
    while (true) {
        void* loop_ptr_19 = loop_ptr_7;
        u32 loop_val_20 = loop_val_8;
        u32 loop_exit_37 = 0u;
        while (true) {
            botw::abi::call<void>(0x0378c734u, loop_ptr_7);
            if (static_cast<s32>((loop_val_20 + 0x1u)) < 3) {
                if ((loop_val_20 + 0x1u) >= 3u) {
                    loop_ptr_19 = (reinterpret_cast<u8*>(loop_ptr_19) + 0x8u);
                    loop_val_20 = (loop_val_20 + 0x1u);
                    continue;
                } else {
                    loop_ptr_19 = (reinterpret_cast<u8*>(loop_ptr_19) + 0x8u);
                    loop_val_20 = (loop_val_20 + 0x1u);
                    loop_exit_37 = 1u;
                    break;
                }
            } else {
                loop_ptr_19 = (reinterpret_cast<u8*>(loop_ptr_19) + 0x8u);
                loop_val_20 = (loop_val_20 + 0x1u);
                loop_exit_37 = 2u;
                break;
            }
        }
        if (loop_exit_37 == 1u) {
            loop_ptr_7 = loop_ptr_19;
            loop_val_8 = loop_val_20;
            continue;
        } else {
            loop_ptr_7 = loop_ptr_19;
            loop_val_8 = loop_val_20;
            break;
        }
    }
    auto* tmp_38 = rawPtr(fieldAt<gptr<void>>(self, 0x24u));
    fieldAt<be<u32>>(self, 0x8cu) = 0u;
    auto* tmp_39 = rawPtr(fieldAt<gptr<void>>(self, 0x28u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) =
        ((static_cast<u32>(fieldAt<be<u32>>(tmp_38, 0x0u)) + 0x1u) ^ 0x80000000u);
    auto* tmp_41 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_46 = static_cast<f32>(
        static_cast<f64>(
            static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(tmp_39, 0x0u))) +
                             static_cast<f64>(2.0f))) /
        static_cast<f64>(static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x8u))) -
             static_cast<f64>(4503601774854144.0)))));
    fieldAt<be<f32>>(self, 0x90u) = static_cast<f32>(ftmp_46);
    fieldAt<be<f32>>(self, 0x94u) = static_cast<f32>(ftmp_46);
    fieldAt<be<f32>>(self, 0x98u) = static_cast<f32>(ftmp_46);
    fieldAt<be<f32>>(self, 0x9cu) = static_cast<f32>(-1.0f);
    auto* tmp_50 = rawPtr(fieldAt<gptr<void>>(tmp_41, 0x3b0u));
    const u32 tmp_51 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(tmp_41, 0x3b0u)), 0x10u)) |
         0x40u);
    fieldAt<be<u32>>(tmp_50, 0x10u) = tmp_51;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u), 0x20u,
                          0x34u, 0x2559870u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x6a8u) = 0u;
    virtualCallThis<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), self);
    const u32 tmp_53 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x1cu));
    const u32 tmp_54 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x20u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = tmp_53;
    const u32 tmp_55 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x24u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x14u) = tmp_54;
    fieldAt<be<u32>>(local_buf.ptr(), 0x18u) = tmp_55;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x100de258u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x100de264u>("\345\255\220\343\203\216\343\203\274\343\203\211"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x28u), 0x20u,
                          0x34u, 0x255990cu, 0u);
    return;
}

void enter_EnemyNoticeTerror_025d18e4(ksys::act::ai::Ai* self,
                                      ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x24u>> local_buf;
    virtualCall<void>(self, 0xcu, 33u, (reinterpret_cast<u8*>(self) + 0x34u));
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(self) + 0x50u),
                          (reinterpret_cast<u8*>(self) + 0x34u));
    const u32 tmp_1 = static_cast<u32>(fieldAt<u8>(self, 0x4cu));
    const f32 ftmp_2 = static_cast<f32>(fieldAt<be<f32>>(self, 0x44u));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(self, 0x40u));
    fieldAt<be<f32>>(self, 0x60u) = static_cast<f32>(ftmp_2);
    fieldAt<be<f32>>(self, 0x5cu) = static_cast<f32>(ftmp_4);
    const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(self, 0x48u));
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(tmp_1);
    fieldAt<be<f32>>(self, 0x64u) = static_cast<f32>(ftmp_6);
    botw::abi::call<void>(0x0378dca0u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    fieldAt<u8>(local_buf.ptr(), 0x20u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378dc60u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u),
                          (reinterpret_cast<u8*>(self) + 0x50u));
    const u32 tmp_8 = static_cast<u32>(fieldAt<u8>(self, 0x68u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(self, 0x64u));
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(self, 0x60u));
    fieldAt<be<f32>>(local_buf.ptr(), 0x1cu) = static_cast<f32>(ftmp_9);
    fieldAt<be<f32>>(local_buf.ptr(), 0x18u) = static_cast<f32>(ftmp_11);
    const f32 ftmp_13 = static_cast<f32>(fieldAt<be<f32>>(self, 0x5cu));
    fieldAt<u8>(local_buf.ptr(), 0x20u) = static_cast<u8>(tmp_8);
    fieldAt<be<f32>>(local_buf.ptr(), 0x14u) = static_cast<f32>(ftmp_13);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
    const u32 tmp_15 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_15 ^ 0x80000000u);
    const f64 ftmp_18 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(1.10000002f))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_18)));
    u32 val_20 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    if (!(static_cast<s32>(tmp_15) >=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
        val_20 = tmp_15;
    }
    u32 val_21 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    if (!(static_cast<s32>(tmp_15) <=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
        val_21 = tmp_15;
    }
    fieldAt<be<u32>>(self, 0x70u) = val_20;
    fieldAt<be<u32>>(self, 0x74u) = val_21;
    if (val_20 != val_21) {
        const u32 res_22 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_22) * static_cast<u64>((val_21 - val_20))) >>
                               32) +
              val_20) ^
             0x80000000u);
        const f32 ftmp_26 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_26);
        virtualCall<void>(self, 0xcu, 35u);
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_20 ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_31 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x6cu) = static_cast<f32>(ftmp_31);
        virtualCall<void>(self, 0xcu, 35u);
    }
    return;
}

void dtor_RemainsWindBatteryAttack_0286cb10(ksys::act::ai::Ai* self, u32 delete_flags) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    if (!(self == nullptr)) {
        fieldAt<gptr<const char>>(self, 0xcu) = rodataStr<0x1014a054u>("");
        u32 loop_val_1 = 0u;
        u32 loop_val_2 = 5u;
        u32 loop_val_3 = 0u;
        u32 loop_exit_18 = 0u;
        while (true) {
            fieldAt<u8>(local_buf.ptr(), 0x8u) = static_cast<u8>(0u);
            fieldAt<u8>(local_buf.ptr(), 0x0u) = static_cast<u8>(0u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0u;
            if (loop_val_1 >= 5u) {
                if (static_cast<s32>(static_cast<u32>(
                        fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x4u))) == -1) {
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    if ((loop_val_2 + 0xffffffffu) != 0u) {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                        loop_val_3 = (loop_val_3 + 0xcu);
                        continue;
                    } else {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                        loop_val_3 = (loop_val_3 + 0xcu);
                        loop_exit_18 = 2u;
                        break;
                    }
                } else {
                    const u32 res_19 = botw::abi::call<u32>(
                        0x0378d87cu, static_cast<u32>(fieldAt<be<u32>>(
                                         (reinterpret_cast<u8*>(self) + 0x20u), 0x0u)));
                    auto* ptr_res_20 = botw::abi::call<void*>(
                        0x0378d8dcu,
                        static_cast<u32>(
                            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x0u)),
                        static_cast<u32>(
                            fieldAt<be<u32>>((reinterpret_cast<u8*>(self) + 0x20u), 0x4u)));
                    if (!(ptr_res_20 == nullptr)) {
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10149f14u;
                        }
                        const u32 res_22 = virtualCall<u32>(ptr_res_20, 0xe8u, 0u, 0x10485cdcu);
                        void* ptr_val_23 = ptr_res_20;
                        if (!(res_22 != 0u)) {
                            ptr_val_23 = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_23);
                    }
                    if (res_19 == 0u) {
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_18 = 2u;
                            break;
                        }
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_19);
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_18 = 1u;
                            break;
                        }
                    }
                }
            } else {
                if (static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                        (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) + loop_val_3),
                        0x4u))) != -1) {
                    const u32 res_24 = botw::abi::call<u32>(
                        0x0378d87cu,
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                             loop_val_3),
                            0x0u)));
                    auto* ptr_res_25 = botw::abi::call<void*>(
                        0x0378d8dcu,
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                             loop_val_3),
                            0x0u)),
                        static_cast<u32>(fieldAt<be<u32>>(
                            (reinterpret_cast<u8*>((reinterpret_cast<u8*>(self) + 0x20u)) +
                             loop_val_3),
                            0x4u)));
                    if (!(ptr_res_25 == nullptr)) {
                        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
                            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
                            botw::global_at<be<u32>, 0x10485cdcu>() = 0x10149f14u;
                        }
                        const u32 res_27 = virtualCall<u32>(ptr_res_25, 0xe8u, 0u, 0x10485cdcu);
                        void* ptr_val_28 = ptr_res_25;
                        if (!(res_27 != 0u)) {
                            ptr_val_28 = nullptr;
                        }
                        botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), ptr_val_28);
                    }
                    if (res_24 == 0u) {
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_18 = 2u;
                            break;
                        }
                    } else {
                        botw::abi::call<void>(0x030bb69cu, res_24);
                        botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                        botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                        if ((loop_val_2 + 0xffffffffu) != 0u) {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            continue;
                        } else {
                            loop_val_1 = (loop_val_1 + 0x1u);
                            loop_val_2 = (loop_val_2 + 0xffffffffu);
                            loop_val_3 = (loop_val_3 + 0xcu);
                            loop_exit_18 = 1u;
                            break;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x031f9dc0u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x030e0984u, local_buf.ptr(), 0u);
                    botw::abi::call<void>(0x031f9d70u, local_buf.ptr(), 2u);
                    if ((loop_val_2 + 0xffffffffu) != 0u) {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                        loop_val_3 = (loop_val_3 + 0xcu);
                        continue;
                    } else {
                        loop_val_1 = (loop_val_1 + 0x1u);
                        loop_val_2 = (loop_val_2 + 0xffffffffu);
                        loop_val_3 = (loop_val_3 + 0xcu);
                        loop_exit_18 = 2u;
                        break;
                    }
                }
            }
        }
        if (loop_exit_18 == 1u) {
            botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x5cu), 2u);
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(self) + 0x20u), 5u, 0xcu,
                                  0x286dd30u, 0u);
            botw::abi::call<void>(0x0267ac0cu, self, 0u);
            if (!((delete_flags & 0x1u) == 0u)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        } else {
            botw::abi::call<void>(0x039883bcu, (reinterpret_cast<u8*>(self) + 0x5cu), 2u);
            botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(self) + 0x20u), 5u, 0xcu,
                                  0x286dd30u, 0u);
            botw::abi::call<void>(0x0267ac0cu, self, 0u);
            if (!((delete_flags & 0x1u) == 0u)) {
                botw::abi::call<void>(0x0308e6d0u, self);
            }
        }
    }
    return;
}

void enter_TargetPosLostCheck_0292c860(ksys::act::ai::Ai* self,
                                       ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x694u>> local_buf;
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_2 ^ 0x80000000u);
    const f64 ftmp_5 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(1.10000002f))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_5)));
    u32 val_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    if (!(static_cast<s32>(tmp_2) >=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
        val_7 = tmp_2;
    }
    u32 val_8 = tmp_2;
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) <=
          static_cast<s32>(tmp_2))) {
        val_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    }
    fieldAt<be<u32>>(self, 0x38u) = val_7;
    fieldAt<be<u32>>(self, 0x3cu) = val_8;
    if (val_7 != val_8) {
        const u32 res_10 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_10) * static_cast<u64>((val_8 - val_7))) >>
                               32) +
              val_7) ^
             0x80000000u);
        const f32 ftmp_11 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_11);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x292cf74u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_7 ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_15 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x34u) = static_cast<f32>(ftmp_15);
        botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                              0x34u, 0x292cf74u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x690u) = 0u;
    }
    const u32 tmp_19 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0x10263910u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x8u) = rodataStr<0x1016889cu>("TargetPos");
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), tmp_19,
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101688a8u>("\347\231\272\350\246\213\350\241\214\345\213\225"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), 0x20u,
                          0x34u, 0x292d010u, 0u);
    return;
}

void enter_SandwormRoot_02888e08(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    auto* tmp_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const f32 ftmp_4 =
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x134u)), 0x0u));
    fieldAt<be<f32>>(self, 0x190u) = static_cast<f32>(ftmp_4);
    botw::abi::call<void>(0x0294f720u, tmp_1, 0u, (reinterpret_cast<u8*>(self) + 0x17cu));
    botw::abi::call<void>(0x02b54020u, tmp_3);
    fieldAt<be<u32>>(self, 0x19cu) = 0u;
    const u32 res_6 = botw::abi::call<u32>(0x030ea2f4u, self);
    if (!(res_6 == 0u)) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
              0u)) {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) = rodataStr<0x1014e204u>("SwimNormal");
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0x10263910u;
            botw::abi::call<void>(0x0370dcf8u);
        }
    }
    botw::abi::call<void>(0x025e754cu, self, params);
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488d50u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10488d50u>() = 1u;
        botw::global_at<be<u32>, 0x1048a3b0u>() = 0x1014e1a8u;
    }
    if (!(tmp_3 == nullptr)) {
        const u32 res_11 = virtualCall<u32>(tmp_3, 0xe8u, 0u);
        if (!(res_11 == 0u)) {
            if (!(tmp_3 == nullptr)) {
                const f32 ftmp_13 = static_cast<f32>(
                    fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x130u)), 0x0u));
                fieldAt<be<f32>>(tmp_3, 0xf3cu) = static_cast<f32>(ftmp_13);
                fieldAt<be<f32>>(tmp_3, 0xf28u) = static_cast<f32>(ftmp_13);
            }
        }
    }
    botw::abi::call<void>(0x02c1a924u, tmp_3);
    fieldAt<u8>(self, 0x154u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x138u));
    virtualCallThis<void>(self, 0x158u, 2u, (reinterpret_cast<u8*>(self) + 0x138u));
    fieldAt<be<f32>>(self, 0x178u) = static_cast<f32>(-1.0f);
    const u32 tmp_15 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<be<f32>>(self, 0x174u) = static_cast<f32>(0.0f);
    fieldAt<be<f32>>(self, 0x170u) = static_cast<f32>(0.0f);
    botw::abi::call<void>(0x02b55dd8u, (reinterpret_cast<u8*>(self) + 0x194u), tmp_15,
                          static_cast<f32>(std::bit_cast<f32>(0x7f800000u)));
    return;
}

void handlePendingChildChange_GoronHeroDescendentRoot_0266d8c8(void* self) {
    botw::GuestLocal<LocalStorage<0x6a0u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    fieldAt<u8>(self, 0x48u) = static_cast<u8>(1u);
    botw::abi::call<void>(0x0339c020u, tmp_1, 0u);
    fieldAt<u8>(self, 0x144u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x128u));
    virtualCallThis<void>(self, 0x148u, 2u, (reinterpret_cast<u8*>(self) + 0x128u));
    botw::abi::call<void>(0x02e1cb18u, 0u, (reinterpret_cast<u8*>(self) + 0x3cu));
    auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10105130u;
    const u32 res_3 = botw::abi::call<u32>(
        0x03985f28u, static_cast<u32>(fieldAt<be<u32>>(tmp_2, 0x330u)), local_buf.ptr());
    auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = res_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = res_3;
    auto* tmp_5 = rawPtr(fieldAt<gptr<void>>(tmp_4, 0x394u));
    botw::abi::call<void>(0x037114d0u, rawPtr(fieldAt<gptr<void>>(tmp_4, 0x394u)), 0u);
    botw::abi::call<void>(0x03718858u, static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x98u)),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 3u);
    botw::abi::call<void>(0x03717e4cu, static_cast<u32>(fieldAt<be<u32>>(tmp_5, 0x98u)));
    botw::abi::call<void>(0x037b8798u, self, rodataStr<0x10105138u>("Crouch"), 1u, 2u, 0u);
    botw::abi::call<void>(0x0266b744u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x266f268u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x69cu) = 0u;
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10105148u;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu),
                          (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u), local_buf.ptr(),
                          0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10105140u>("\351\200\200\351\201\277"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu)));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x1cu), 0x20u,
                          0x34u, 0x266f304u, 0u);
    return;
}

void leave_MiniGolemSleep_0276963c(ksys::act::ai::Ai* self) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x10128cb4u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_5 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                fieldAt<be<u32>>(ptr_val_4, 0xa18u) = 0u;
            }
        }
    }
    auto* ptr_res_6 =
        botw::abi::call<void*>(0x037966a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(ptr_res_6 == nullptr)) {
        const u32 tmp_8 = (static_cast<u32>(fieldAt<be<u32>>(ptr_res_6, 0xe8u)) & 0xfffff3ffu);
        fieldAt<be<u32>>(ptr_res_6, 0xe8u) = tmp_8;
    }
    void* ptr_val_11 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488914u>()) != 0u)) {
        auto* tmp_9 = rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x3cu)), 0x0u));
        botw::global_at<be<u32>, 0x10488914u>() = 1u;
        botw::global_at<be<u32>, 0x10488918u>() = 0x10128cc4u;
        ptr_val_11 = tmp_9;
    }
    if (!(ptr_val_11 == nullptr)) {
        const u32 res_12 = virtualCall<u32>(ptr_val_11, 0x0u, 0u);
        if (!(res_12 == 0u)) {
            if (!(ptr_val_11 == nullptr)) {
                if (!(0 >=
                      static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(ptr_val_11, 0x4u))))) {
                    u32 loop_val_13 = 0u;
                    u32 loop_val_14 = 0u;
                    while (true) {
                        u32 val_30 = static_cast<u32>(fieldAt<be<u32>>(ptr_val_11, 0x8u));
                        if (!(loop_val_14 >=
                              static_cast<u32>(fieldAt<be<u32>>(ptr_val_11, 0x4u)))) {
                            val_30 = (static_cast<u32>(fieldAt<be<u32>>(ptr_val_11, 0x8u)) +
                                      loop_val_13);
                        }
                        botw::abi::call<void>(0x02b31a1cu, val_30);
                        if (static_cast<s32>((loop_val_14 + 0x1u)) <
                            static_cast<s32>(
                                static_cast<u32>(fieldAt<be<u32>>(ptr_val_11, 0x4u)))) {
                            loop_val_13 = (loop_val_13 + 0x6cu);
                            loop_val_14 = (loop_val_14 + 0x1u);
                            continue;
                        } else {
                            loop_val_13 = (loop_val_13 + 0x6cu);
                            loop_val_14 = (loop_val_14 + 0x1u);
                            break;
                        }
                    }
                }
            }
        }
    }
    botw::abi::call<void>(0x0339bd58u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    fieldAt<u8>(self, 0x5cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x40u));
    virtualCallThis<void>(self, 0x60u, 2u, (reinterpret_cast<u8*>(self) + 0x40u));
    botw::abi::call<void>(0x028e8524u, self);
    return;
}

void enter_RailMoveObjectOneWay_028478fc(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x02847630u, self);
    fieldAt<u8>(self, 0x41u) = static_cast<u8>(0u);
    fieldAt<u8>(self, 0x42u) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x38u) = static_cast<f32>(0.0f);
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)) == 0u) {
        botw::abi::call<void>(0x028477d4u, self);
        return;
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0339a0d0u);
        if (res_3 == 0u) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
                const u32 res_4 = botw::abi::call<u32>(0x0370d704u);
                if (!(res_4 == 0u)) {
                    virtualCallThis<void>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
                    botw::abi::call<void>(0x037b8798u, self,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), 0u, 0u,
                                          0u);
                }
            }
            fieldAt<u8>(self, 0x40u) = static_cast<u8>(0u);
            botw::abi::call<void>(0x028477d4u, self);
            return;
        } else {
            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
                const u32 res_5 = botw::abi::call<u32>(0x0370d704u);
                if (!(res_5 == 0u)) {
                    virtualCallThis<void>(self, 0x24u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
                    botw::abi::call<void>(0x037b8798u, self,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), 1u, 0u,
                                          0u);
                }
            }
            const f32 ftmp_6 = static_cast<f32>(fieldAt<be<f32>>(self, 0x38u));
            fieldAt<u8>(self, 0x41u) = static_cast<u8>(1u);
            fieldAt<u8>(self, 0x40u) = static_cast<u8>(1u);
            fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(
                static_cast<f32>(static_cast<f64>(ftmp_6) + static_cast<f64>(1.0f)));
            botw::abi::call<void>(0x02847680u, self);
            return;
        }
    }
}

void enter_RailMoveObject_0284616c(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    botw::abi::call<void>(0x0284610cu, self);
    virtualCall<void>(self, 0xcu, 34u);
    fieldAt<be<f32>>(self, 0x3cu) = static_cast<f32>(0.0f);
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x34u)) == 0u) {
        if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
            const u32 res_3 = botw::abi::call<u32>(0x0370d704u);
            if (!(res_3 == 0u)) {
                virtualCallThis<void>(self, 0x2cu, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
                botw::abi::call<void>(0x037b8798u, self,
                                      static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), 1u, 0u, 0u);
            }
        }
        virtualCall<void>(self, 0xcu, 36u);
        return;
    } else {
        const u32 res_4 = botw::abi::call<u32>(0x0339a0d0u);
        if (res_4 != 0u) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
                const u32 res_5 = botw::abi::call<u32>(0x0370d704u);
                if (!(res_5 == 0u)) {
                    virtualCallThis<void>(self, 0x24u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
                    botw::abi::call<void>(0x037b8798u, self,
                                          static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), 1u, 0u,
                                          0u);
                }
            }
            const f32 ftmp_9 =
                static_cast<f32>(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))) +
                                 static_cast<f64>(1.0f));
            fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_9);
            virtualCall<void>(self, 0xcu, 37u);
            return;
        } else {
            const u32 res_11 = botw::abi::call<u32>(0x0339a0e0u);
            if (res_11 != 0u) {
                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
                    const u32 res_12 = botw::abi::call<u32>(0x0370d704u);
                    if (!(res_12 == 0u)) {
                        virtualCallThis<void>(self, 0x2cu, 2u,
                                              (reinterpret_cast<u8*>(self) + 0x28u));
                        botw::abi::call<void>(0x037b8798u, self,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x28u)), 1u,
                                              0u, 0u);
                    }
                }
                virtualCall<void>(self, 0xcu, 36u);
                return;
            } else {
                if (!(static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x394u)) == 0u)) {
                    const u32 res_13 = botw::abi::call<u32>(0x0370d704u);
                    if (!(res_13 == 0u)) {
                        virtualCallThis<void>(self, 0x24u, 2u,
                                              (reinterpret_cast<u8*>(self) + 0x20u));
                        botw::abi::call<void>(0x037b8798u, self,
                                              static_cast<u32>(fieldAt<be<u32>>(self, 0x20u)), 1u,
                                              0u, 0u);
                    }
                }
                const f32 ftmp_17 = static_cast<f32>(
                    static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x3cu))) +
                    static_cast<f64>(1.0f));
                fieldAt<be<f32>>(self, 0x40u) = static_cast<f32>(ftmp_17);
                virtualCall<void>(self, 0xcu, 37u);
                return;
            }
        }
    }
}

void enter_HiddenOctarockNormal_026acabc(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x025c2408u, self);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x2a4u));
    fieldAt<u8>(self, 0x2c4u) = static_cast<u8>(0u);
    const f64 ftmp_2 = std::bit_cast<f64>(static_cast<u64>(
        static_cast<u32>(static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(tmp_1, 0x0u))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_2)));
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) >=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
    }
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) <=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
    }
    const u32 tmp_4 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(self, 0x2ccu) = tmp_5;
    fieldAt<be<u32>>(self, 0x2d0u) = tmp_4;
    if (tmp_5 != tmp_4) {
        const u32 res_6 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_6) * static_cast<u64>((tmp_4 - tmp_5))) >>
                               32) +
              tmp_5) ^
             0x80000000u);
        auto* tmp_7 = rawPtr(fieldAt<gptr<void>>(self, 0x2acu));
        const f32 ftmp_8 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x2c8u) = static_cast<f32>(ftmp_8);
        if (!(static_cast<u32>(fieldAt<u8>(tmp_7, 0x0u)) != 0u)) {
            botw::abi::call<void>(0x026aca34u, self);
        }
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_5 ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        auto* tmp_12 = rawPtr(fieldAt<gptr<void>>(self, 0x2acu));
        const f32 ftmp_13 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x2c8u) = static_cast<f32>(ftmp_13);
        if (static_cast<u32>(fieldAt<u8>(tmp_12, 0x0u)) == 0u) {
            botw::abi::call<void>(0x026aca34u, self);
        } else {
        }
    }
    void* ptr_val_19 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x104867bcu>()) != 0u)) {
        auto* tmp_18 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x104867bcu>() = 1u;
        botw::global_at<be<u32>, 0x104867b8u>() = 0x1010e760u;
        ptr_val_19 = tmp_18;
    }
    if (!(ptr_val_19 == nullptr)) {
        virtualCall<void>(ptr_val_19, 0xe8u, 0u);
    }
    return;
}

void calc_WolfLinkLeadToTarget_02993fd8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x18u>> local_buf;
    botw::abi::call<void>(0x0272a508u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x14u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x10u) = 0x10175df0u;
    const u32 res_1 =
        botw::abi::call<u32>(0x037b82e8u, self, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x10u));
    if (res_1 == 0u) {
        if (!(static_cast<u32>(fieldAt<u8>(self, 0x64u)) == 0u)) {
            const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x60u));
            fieldAt<be<u32>>(local_buf.ptr(), 0xcu) = 0xdu;
            botw::abi::call<void>(0x024b7c10u, tmp_2,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu));
            fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
        }
        const u32 res_4 =
            botw::abi::call<u32>(0x02b83794u, 0u, static_cast<u32>(fieldAt<be<u32>>(self, 0x60u)),
                                 static_cast<f32>(-1.0f));
        if (!(res_4 != 0u)) {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        }
        return;
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x64u)) == 0u) {
            const u32 tmp_5 = static_cast<u32>(fieldAt<be<u32>>(self, 0x60u));
            fieldAt<u8>(self, 0x64u) = static_cast<u8>(1u);
            fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = 0xdu;
            botw::abi::call<void>(0x024b7c10u, tmp_5,
                                  (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u));
            fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = 0xdu;
            auto* tmp_9 =
                (reinterpret_cast<u8*>(
                     (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x60u))) + 0xeb8u)) +
                 static_cast<u32>(
                     static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x4u))) *
                     12));
            fieldAt<be<f32>>(tmp_9, 0x8u) = static_cast<f32>(-1.0f);
            return;
        } else {
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0xdu;
            if (!(static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(
                      (reinterpret_cast<u8*>(
                           (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(self, 0x60u))) +
                            0xeb8u)) +
                       static_cast<u32>(static_cast<s32>(static_cast<u32>(
                                            fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) *
                                        12)),
                      0x0u))) > static_cast<f64>(1.1920929e-07f))) {
                aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            } else {
            }
            return;
        }
    }
}

void enter_PriestBossShadowCloneEnemyRoot_0283bc3c(ksys::act::ai::Ai* self,
                                                   ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x028003fcu, self, params);
    if (!(static_cast<u32>(fieldAt<be<u32>>(self, 0x174u)) != 0u)) {
        auto* ptr_res_1 = virtualCall<void*>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0xe8u, 126u);
        virtualCall<void>(ptr_res_1, 0x1cu, 10u, 2u, (reinterpret_cast<u8*>(self) + 0x16cu),
                          static_cast<u32>(fieldAt<be<u32>>(
                              rawPtr(fieldAt<gptr<void>>(ptr_res_1, 0x1cu)), 0x5cu)));
    }
    botw::abi::call<void>(0x0379a7a8u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485ce0u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10485ce0u>() = 1u;
        botw::global_at<be<u32>, 0x10485ce4u>() = 0x10142b48u;
        ptr_val_4 = tmp_2;
    }
    if (!(ptr_val_4 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_val_4 == nullptr)) {
                auto* ptr_res_7 = virtualCall<void*>(ptr_val_4, 0xe8u, 158u);
                if (!(static_cast<u32>(botw::global_at<be<u32>, 0x1048651cu>()) != 0u)) {
                    botw::global_at<be<u32>, 0x1048651cu>() = 1u;
                    botw::global_at<be<u32>, 0x10486520u>() = 0x10142b58u;
                }
                if (!(ptr_res_7 == nullptr)) {
                    const u32 res_10 = virtualCall<u32>(ptr_res_7, 0xcu, 0u);
                    if (!(res_10 == 0u)) {
                        if (!(ptr_res_7 == nullptr)) {
                            fieldAt<u8>(ptr_res_7, 0x7cu) = static_cast<u8>(0u);
                            botw::abi::call<void>(0x0378da14u,
                                                  (reinterpret_cast<u8*>(ptr_res_7) + 0x60u));
                            virtualCallThis<void>(ptr_res_7, 0x80u, 2u,
                                                  (reinterpret_cast<u8*>(ptr_res_7) + 0x60u));
                        }
                    }
                }
            }
        }
    }
    return;
}

void enter_TargetLostCheck_02926634(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_1 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (tmp_1 ^ 0x80000000u);
    const f64 ftmp_2 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(1.10000002f))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_2)));
    u32 val_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    if (!(static_cast<s32>(tmp_1) >=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
        val_6 = tmp_1;
    }
    u32 val_7 = tmp_1;
    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))) <=
          static_cast<s32>(tmp_1))) {
        val_7 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    }
    fieldAt<be<u32>>(self, 0x30u) = val_6;
    fieldAt<be<u32>>(self, 0x34u) = val_7;
    if (val_6 != val_7) {
        const u32 res_9 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_9) * static_cast<u64>((val_7 - val_6))) >>
                               32) +
              val_6) ^
             0x80000000u);
        const f32 ftmp_10 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_10);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1016748cu>("\347\231\272\350\246\213\350\241\214\345\213\225"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    } else {
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = (val_6 ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_12 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<be<f32>>(self, 0x2cu) = static_cast<f32>(ftmp_12);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1016748cu>("\347\231\272\350\246\213\350\241\214\345\213\225"),
                         reinterpret_cast<ksys::act::ai::InlineParamPack*>(params));
    }
    return;
}

void leave_AssassinMiddleAzitoRoot_024fb8b8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x118u>> local_buf;
    botw::abi::call<void>(0x02673080u);
    const u32 res_1 = virtualCall<u32>(self, 0xcu, 75u);
    if (!(res_1 != 0u)) {
        virtualCallThis<void>(self, 0x2e4u, 2u, (reinterpret_cast<u8*>(self) + 0x2e0u));
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x2e0u));
        virtualCallThis<void>(self, 0x2dcu, 2u, (reinterpret_cast<u8*>(self) + 0x2d8u));
        botw::abi::call<void>(0x031cf5fcu, local_buf.ptr(), tmp_2,
                              static_cast<u32>(fieldAt<be<u32>>(self, 0x2d8u)),
                              rodataStr<0x100d0484u>(""));
        botw::abi::call<void>(0x031ce010u);
        botw::abi::call<void>(0x031cf8d0u, local_buf.ptr(), 2u);
    }
    auto* ptr_res_3 =
        botw::abi::call<void*>(0x0378af4cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
        botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
        botw::global_at<be<u32>, 0x10485cdcu>() = 0x100d0124u;
    }
    if (!(ptr_res_3 == nullptr)) {
        const u32 res_6 = virtualCall<u32>(ptr_res_3, 0xe8u, 0u);
        if (!(res_6 == 0u)) {
            if (!(ptr_res_3 == nullptr)) {
                botw::abi::call<void>(0x0378b19cu, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)));
            }
        }
    }
    return;
}

void calc_MoveAndFreeFallGondola_02772f20(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02511378u, self);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x0u) =
        rodataStr<0x1012a078u>("\345\201\234\346\255\242");
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    u32 val_4 = 0u;
    if (!(res_1 != 0u)) {
        const u32 res_2 =
            virtualCallThis<u32>(self, 0x68u, 2u, (reinterpret_cast<u8*>(self) + 0x24u));
        u32 val_3 = 0u;
        if (!(res_2 == 0u)) {
            val_3 = 1u;
        }
        val_4 = val_3;
    }
    if (!(val_4 == 0u)) {
        auto* ptr_res_5 =
            botw::abi::call<void*>(0x0378de50u, (reinterpret_cast<u8*>(self) + 0x74u), 0u, 0u);
        if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10485cd8u>()) != 0u)) {
            botw::global_at<be<u32>, 0x10485cd8u>() = 1u;
            botw::global_at<be<u32>, 0x10485cdcu>() = 0x1012a024u;
        }
        void* ptr_val_8 = nullptr;
        if (ptr_res_5 == nullptr) {
            ptr_val_8 = nullptr;
        } else {
            const u32 res_6 = virtualCall<u32>(ptr_res_5, 0xe8u, 0u);
            void* ptr_val_7 = ptr_res_5;
            if (!(res_6 != 0u)) {
                ptr_val_7 = nullptr;
            }
            ptr_val_8 = ptr_val_7;
        }
        botw::abi::call<void>(0x02b38a18u, (reinterpret_cast<u8*>(self) + 0x80u), ptr_val_8);
        aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                         rodataStr<0x1012a078u>("\345\201\234\346\255\242"), nullptr);
    }
    return;
}

void enter_SeqNextMessage_02892884(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x0289849cu, self, params);
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    const u32 tmp_3 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u));
    fieldAt<u8>(self, 0x4cu) = static_cast<u8>(0u);
    u32 val_4 = tmp_3;
    if (!(static_cast<s32>(static_cast<u32>(
              fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x2cu)), 0x0u))) <= 0)) {
        val_4 = 0u;
    }
    u32 val_5 = tmp_2;
    if (!(static_cast<s32>(tmp_2) >= 0)) {
        val_5 = 0u;
    }
    fieldAt<be<u32>>(self, 0x58u) = val_4;
    fieldAt<be<u32>>(self, 0x5cu) = val_5;
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x30u));
    virtualCallThis<void>(self, 0x50u, 2u, (reinterpret_cast<u8*>(self) + 0x30u));
    if (static_cast<u32>(fieldAt<be<u32>>(self, 0x58u)) !=
        static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu))) {
        const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(self, 0x58u));
        const u32 tmp_7 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x5cu)) -
                           static_cast<u32>(fieldAt<be<u32>>(self, 0x58u)));
        const u32 res_8 = botw::abi::call<u32>(
            0x030c499cu, static_cast<u32>(botw::global_at<be<u32>, 0x1046c948u>()));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) =
            ((static_cast<u32>((static_cast<u64>(res_8) * static_cast<u64>(tmp_7)) >> 32) + tmp_6) ^
             0x80000000u);
        const f32 ftmp_9 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<u8>(self, 0x60u) = static_cast<u8>(0u);
        fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(ftmp_9);
    } else {
        const u32 tmp_14 = (static_cast<u32>(fieldAt<be<u32>>(self, 0x58u)) ^ 0x80000000u);
        fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_14;
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
        const f32 ftmp_15 = static_cast<f32>(
            (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
             static_cast<f64>(4503601774854144.0)));
        fieldAt<u8>(self, 0x60u) = static_cast<u8>(0u);
        fieldAt<be<f32>>(self, 0x54u) = static_cast<f32>(ftmp_15);
    }
    return;
}

void calc_HorseEscapeRouteRailAI_032d6d38(ksys::act::ai::Ai* self) {
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    botw::abi::call<void>(0x030ea5e4u, child_1);
    const bool flag_2 =
        aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (!flag_2) {
        const bool flag_3 =
            aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_3) {
            return;
        } else {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(self, 0x20u));
            fieldAt<be<u32>>(self, 0x7cu) =
                (static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 0x1u);
            if (static_cast<s32>((static_cast<u32>(fieldAt<be<u32>>(self, 0x7cu)) + 0x1u)) <
                static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x0u)))) {
                virtualCallThis<void>(self, 0x70u, 3u, (reinterpret_cast<u8*>(self) + 0x2cu), 0u,
                                      0u,
                                      static_cast<f32>(static_cast<f32>(fieldAt<be<f32>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))));
                botw::abi::call<void>(0x032d690cu, self, 0u);
                return;
            } else {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                return;
            }
        }
    } else {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    }
}

void calc_SeqTimeredAction_02896c9c(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    botw::abi::call<void>(0x0379241cu, (reinterpret_cast<u8*>(self) + 0x24u),
                          static_cast<f32>(1.0f));
    auto* child_1 = reinterpret_cast<const ksys::act::ai::Ai*>(self)->vcallGetCurrentChild();
    const bool flag_2 =
        aiIsChildFinished(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
    if (flag_2) {
        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        const bool flag_3 =
            aiIsChildFailed(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
        if (!flag_3) {
            const bool flag_4 =
                aiIsChildChangeable(reinterpret_cast<const ksys::act::ai::ActionBase*>(child_1));
            if (!(!flag_4)) {
                if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                          rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u))) <= 0)) {
                    const u32 tmp_6 = static_cast<u32>(
                        fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
                    const f64 ftmp_7 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(
                        static_cast<s32>(static_cast<f32>(fieldAt<be<f32>>(self, 0x24u))))));
                    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
                        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_7)));
                    if (!(static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(
                              local_buf.ptr(), 0x0u))) <= static_cast<s32>(tmp_6))) {
                        aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
                    }
                }
            }
            return;
        } else {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        }
    }
}

void enter_AssassinMiddleAzitoRoot_024fb54c(ksys::act::ai::Ai* self,
                                            ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x4u>> local_buf;
    botw::abi::call<void>(0x02673040u, self);
    auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    const u32 res_2 =
        botw::abi::call<u32>(0x0294d734u, rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 2u);
    if (!(res_2 == 0u)) {
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 3u;
        botw::abi::call<void>(0x024a0748u, res_2, local_buf.ptr());
        auto* ptr_res_3 = virtualCall<void*>(tmp_1, 0xe8u, 97u);
        if (!(ptr_res_3 == nullptr)) {
            if (static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) >= 6u) {
                fieldAt<u8>(ptr_res_3, 0xcu) = static_cast<u8>(1u);
            } else {
                auto* tmp_8 =
                    (reinterpret_cast<u8*>(ptr_res_3) +
                     (((static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u))
                        << 4u) |
                       (static_cast<u32>(
                            fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x44u)), 0x0u)) >>
                        28u)) &
                      0xfffffff0u));
                fieldAt<u8>(tmp_8, 0xcu) = static_cast<u8>(1u);
            }
            fieldAt<u8>(ptr_res_3, 0x2cu) = static_cast<u8>(0u);
        }
    }
    fieldAt<u8>(self, 0x338u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x31cu));
    virtualCallThis<void>(self, 0x33cu, 2u, (reinterpret_cast<u8*>(self) + 0x31cu));
    virtualCall<void>(self, 0xcu, 75u);
    botw::abi::call<void>(0x024fb2e0u, self,
                          rodataStr<0x100d0428u>("RegistedActorMessageBroadCastTag"));
    return;
}

void enter_TreasureBox_0293cc60(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    void* ptr_val_3 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    u32 val_4 = static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu));
    if (!(static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x38u)), 0x0u)) != 0u)) {
        auto* tmp_1 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        const u32 tmp_2 =
            static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x4fcu));
        botw::abi::call<void>(0x0293c91cu, self);
        ptr_val_3 = tmp_1;
        val_4 = tmp_2;
    }
    u32 val_6 = 0u;
    if (!(val_4 == 0u)) {
        const u32 res_5 = botw::abi::call<u32>(0x0313abccu, val_4);
        val_6 = res_5;
    }
    fieldAt<u8>(self, 0x60u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x44u));
    virtualCallThis<void>(self, 0x64u, 2u, (reinterpret_cast<u8*>(self) + 0x44u));
    const u32 res_7 = botw::abi::call<u32>(0x0379a9acu, ptr_val_3);
    if (res_7 != 0u) {
        botw::abi::call<void>(0x0293cb50u, self);
        return;
    } else {
        if (val_6 != 0u) {
            botw::abi::call<void>(0x0293cb50u, self);
            return;
        } else {
            if (static_cast<u32>(fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(self, 0x34u)), 0x0u)) ==
                0u) {
                botw::abi::call<void>(0x0293cbc4u, self);
                return;
            } else {
                botw::abi::call<void>(0x0293cb50u, self);
                return;
            }
        }
    }
}

void calc_NPCTimeline_027cc248(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x684u>> local_buf;
    botw::abi::call<void>(0x03276ff0u, self);
    if (!(rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)) ==
          nullptr)) {
        if (!(static_cast<u32>(fieldAt<u8>(
                  rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)),
                  0xacu)) == 0u)) {
            void* ptr_val_3 =
                rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u));
            if (!(static_cast<u32>(
                      fieldAt<u8>(rawPtr(fieldAt<gptr<void>>(
                                      rawPtr(fieldAt<gptr<void>>(
                                          rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u)),
                                      0x50u)),
                                  0x0u)) == static_cast<u32>(botw::global_at<u8, 0x10263a00u>()))) {
                auto* tmp_1 =
                    rawPtr(fieldAt<gptr<void>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x404u));
                botw::abi::call<void>(0x0420cbd8u, local_buf.ptr(), 0x20u, 0x34u, 0x27cc510u);
                fieldAt<be<u32>>(local_buf.ptr(), 0x680u) = 0u;
                virtualCall<void>(self, 0xcu, 35u, (reinterpret_cast<u8*>(tmp_1) + 0x50u),
                                  local_buf.ptr());
                virtualCallThis<void>(tmp_1, 0x54u, 2u, (reinterpret_cast<u8*>(tmp_1) + 0x50u));
                botw::abi::call<void>(0x037b8284u, self,
                                      static_cast<u32>(fieldAt<be<u32>>(tmp_1, 0x50u)),
                                      local_buf.ptr());
                botw::abi::call<void>(0x0420cd64u, local_buf.ptr(), 0x20u, 0x34u, 0x27cc5acu, 0u);
                ptr_val_3 = tmp_1;
            }
            fieldAt<u8>(ptr_val_3, 0xacu) = static_cast<u8>(0u);
        }
    }
    return;
}

void calc_AttackGraveChaseWithSensor_02506e74(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x2cu>> local_buf;
    botw::abi::call<void>(0x02505ed8u, self);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x3cu));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
    virtualCallThis<void>(self, 0x48u, 2u, (reinterpret_cast<u8*>(self) + 0x44u));
    auto* ptr_res_3 = botw::abi::call<void*>(0x037a7f44u, tmp_1, tmp_2,
                                             static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)));
    if (ptr_res_3 == nullptr) {
        aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
        return;
    } else {
        if (rawPtr(fieldAt<gptr<void>>(ptr_res_3, 0x64u)) != nullptr) {
            auto* tmp_4 = rawPtr(fieldAt<gptr<void>>(ptr_res_3, 0x64u));
            botw::abi::call<void>(
                0x034cefacu, local_buf.ptr(),
                (reinterpret_cast<u8*>(rawPtr(fieldAt<gptr<void>>(ptr_res_3, 0x64u))) + 0x34u),
                static_cast<u32>(
                    fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(ptr_res_3, 0x64u)), 0x8u)));
            botw::abi::call<void>(0x034cf0b4u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x14u),
                                  (reinterpret_cast<u8*>(tmp_4) + 0x34u),
                                  static_cast<u32>(fieldAt<be<u32>>(tmp_4, 0x8u)));
            if (!(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u)) ==
                  static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u)))) {
                aiSetFinished(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            }
            return;
        } else {
            aiSetFailed(reinterpret_cast<ksys::act::ai::ActionBase*>(self));
            return;
        }
    }
}

void enter_HorseRideMoveTo_026c64a4(ksys::act::ai::Ai* self,
                                    ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x690u>> local_buf;
    botw::abi::call<void>(0x0420cbd8u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c6d50u);
    fieldAt<be<u32>>(local_buf.ptr(), 0x688u) = 0u;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x30u));
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10111c8cu;
    botw::abi::call<void>(0x030ec7dcu, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), tmp_1,
                          local_buf.ptr(), 0xffffffffu);
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x10111c84u>("\346\214\207\344\273\244"),
                     reinterpret_cast<ksys::act::ai::InlineParamPack*>(
                         (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u)));
    fieldAt<u8>(self, 0x50u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x34u));
    virtualCallThis<void>(self, 0x54u, 2u, (reinterpret_cast<u8*>(self) + 0x34u));
    fieldAt<u8>(self, 0x74u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x58u));
    virtualCallThis<void>(self, 0x78u, 2u, (reinterpret_cast<u8*>(self) + 0x58u));
    botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0x8u), 0x20u,
                          0x34u, 0x26c6decu, 0u);
    return;
}

bool handleMessage_StalPartNormal_028fe360(ksys::act::ai::Ai* self, const ksys::Message* message) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (static_cast<f64>(static_cast<f32>(fieldAt<be<f32>>(self, 0x90u))) >
        static_cast<f64>(1.1920929e-07f)) {
        return false;
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x58u)) != 0u) {
            return false;
        } else {
            fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
            fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1015eda4u;
            const u32 res_4 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
            if ((res_4 ^ 0x1u) == 0u) {
                return false;
            } else {
                const u32 res_5 = botw::abi::call<u32>(
                    0x02b33cd4u, (reinterpret_cast<u8*>(self) + 0x3cu), message);
                if (res_5 == 0u) {
                    return false;
                } else {
                    const u32 res_6 =
                        botw::abi::call<u32>(0x0378daccu, (reinterpret_cast<u8*>(self) + 0x30u),
                                             (reinterpret_cast<u8*>(self) + 0x60u));
                    if (!(res_6 == 0u)) {
                        fieldAt<u8>(self, 0x58u) = static_cast<u8>(0u);
                        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x3cu));
                        virtualCallThis<void>(self, 0x5cu, 2u,
                                              (reinterpret_cast<u8*>(self) + 0x3cu));
                    }
                    return true;
                }
            }
        }
    }
}

void enter_KeyLockedShutter_026e511c(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
    const u32 res_2 = botw::abi::call<u32>(0x0339a0d8u);
    if (res_2 != 0u) {
        botw::abi::call<void>(0x026e50fcu);
        fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
        virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
    } else {
        const u32 res_3 = botw::abi::call<u32>(0x0379a9acu, tmp_1);
        if (res_3 == 0u) {
            botw::abi::call<void>(0x026e510cu);
            fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
            virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
        } else {
            botw::abi::call<void>(0x026e50fcu);
            fieldAt<u8>(self, 0x3cu) = static_cast<u8>(0u);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x20u));
            virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
        }
    }
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x10116d48u;
    botw::abi::call<void>(0x0339bd38u, tmp_1);
    return;
}

void calc_LinkageEnemyNormal_027300c8(ksys::act::ai::Ai* self) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    virtualCall<void>(self, 0xcu, 25u);
    fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x1011fa70u;
    const u32 res_1 = botw::abi::call<u32>(0x037b82e8u, self, local_buf.ptr());
    if (res_1 != 0u) {
        botw::abi::call<void>(0x025c6a20u, self);
        return;
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x2c0u)) == 0u) {
            botw::abi::call<void>(0x025c6a20u, self);
            return;
        } else {
            botw::abi::call<void>(0x02730004u, self, (reinterpret_cast<u8*>(self) + 0x2c8u));
            fieldAt<u8>(self, 0x2c0u) = static_cast<u8>(0u);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x2a4u));
            virtualCallThis<void>(self, 0x2c4u, 2u, (reinterpret_cast<u8*>(self) + 0x2a4u));
            return;
        }
    }
}

void enter_SiteBossBigFlameBall_028ab63c(ksys::act::ai::Ai* self,
                                         ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x1cu>> local_buf;
    botw::abi::call<void>(0x028b172cu, self);
    virtualCallThis<void>(self, 0xcu, 34u, (reinterpret_cast<u8*>(local_buf.ptr()) + 0xcu), self);
    const u32 tmp_1 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x10u));
    const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x14u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_1;
    fieldAt<be<u32>>(local_buf.ptr(), 0x8u) = tmp_2;
    const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0xcu));
    const f32 ftmp_4 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x8u));
    fieldAt<be<f32>>(self, 0x154u) = static_cast<f32>(ftmp_4);
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_3;
    auto* tmp_6 = rawPtr(fieldAt<gptr<void>>(self, 0x138u));
    const f32 ftmp_7 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x0u));
    const f32 ftmp_9 = static_cast<f32>(fieldAt<be<f32>>(local_buf.ptr(), 0x4u));
    fieldAt<be<f32>>(self, 0x14cu) = static_cast<f32>(ftmp_7);
    fieldAt<be<f32>>(self, 0x150u) = static_cast<f32>(ftmp_9);
    const f32 ftmp_11 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x0u));
    fieldAt<be<f32>>(self, 0x158u) = static_cast<f32>(ftmp_11);
    auto* tmp_13 = rawPtr(fieldAt<gptr<void>>(self, 0x144u));
    const f32 ftmp_14 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x4u));
    fieldAt<be<f32>>(self, 0x15cu) = static_cast<f32>(ftmp_14);
    const f32 ftmp_16 = static_cast<f32>(fieldAt<be<f32>>(tmp_6, 0x8u));
    fieldAt<be<f32>>(self, 0x160u) = static_cast<f32>(ftmp_16);
    const f32 ftmp_18 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x0u));
    fieldAt<be<f32>>(self, 0x164u) = static_cast<f32>(ftmp_18);
    auto* tmp_20 = rawPtr(fieldAt<gptr<void>>(self, 0x140u));
    const f32 ftmp_21 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x4u));
    fieldAt<be<f32>>(self, 0x168u) = static_cast<f32>(ftmp_21);
    const f32 ftmp_23 = static_cast<f32>(fieldAt<be<f32>>(tmp_13, 0x8u));
    fieldAt<be<f32>>(self, 0x16cu) = static_cast<f32>(ftmp_23);
    const f32 ftmp_25 = static_cast<f32>(fieldAt<be<f32>>(tmp_20, 0x0u));
    fieldAt<be<f32>>(self, 0x148u) = static_cast<f32>(ftmp_25);
    return;
}

bool init_AttackGraveChaseWithSensor_02506d04(ksys::act::ai::Ai* self, sead::Heap* heap) {
    const u32 res_1 = botw::abi::call<u32>(0x02505cb8u);
    if (res_1 == 0u) {
        return false;
    } else {
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x0u));
        virtualCallThis<void>(self, 0x40u, 2u, (reinterpret_cast<u8*>(self) + 0x3cu));
        const u32 tmp_3 = static_cast<u32>(fieldAt<be<u32>>(self, 0x3cu));
        virtualCallThis<void>(self, 0x48u, 2u, (reinterpret_cast<u8*>(self) + 0x44u));
        const u32 res_4 = botw::abi::call<u32>(0x037a7f44u, tmp_2, tmp_3,
                                               static_cast<u32>(fieldAt<be<u32>>(self, 0x44u)));
        if (res_4 != 0u) {
            return true;
        } else {
            return false;
        }
    }
}

void enter_CommonPickedItem_02550c38(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    const u32 res_1 = botw::abi::call<u32>(0x02550c28u, self);
    if (!(res_1 != 0u)) {
        fieldAt<be<u32>>(self, 0x84u) = 1u;
        fieldAt<be<u32>>(self, 0x78u) = 1u;
    }
    fieldAt<u8>(self, 0x64u) = static_cast<u8>(0u);
    fieldAt<be<u32>>(self, 0x6cu) = 0x1800029u;
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x48u));
    virtualCallThis<void>(self, 0x68u, 2u, (reinterpret_cast<u8*>(self) + 0x48u));
    virtualCall<void>(self, 0xcu, 33u);
    virtualCall<void>(self, 0xcu, 36u);
    virtualCall<void>(self, 0xcu, 37u);
    return;
}

void leave_IceMakerBlock_026cf8d0(ksys::act::ai::Ai* self) {
    botw::abi::call<void>(0x0294f828u, static_cast<u32>(fieldAt<be<u32>>(self, 0x0u)),
                          (reinterpret_cast<u8*>(self) + 0x20u));
    u32 loop_val_1 = 0u;
    void* loop_ptr_2 = (reinterpret_cast<u8*>(self) + 0x40u);
    while (true) {
        u32 loop_val_18 = loop_val_1;
        void* loop_ptr_19 = loop_ptr_2;
        u32 loop_exit_35 = 0u;
        while (true) {
            if (!(static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0x0u)) == 0u)) {
                const u32 tmp_36 = static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0x0u));
                const u32 res_37 = botw::abi::call<u32>(
                    0x03485c18u, static_cast<u32>(fieldAt<be<u32>>(loop_ptr_2, 0x0u)));
                if (!(res_37 == 0u)) {
                    botw::abi::call<void>(0x03485f68u, tmp_36);
                }
            }
            if (static_cast<s32>((loop_val_18 + 0x1u)) < 2) {
                if ((loop_val_18 + 0x1u) >= 2u) {
                    loop_val_18 = (loop_val_18 + 0x1u);
                    loop_ptr_19 = (reinterpret_cast<u8*>(loop_ptr_19) + 0x4u);
                    continue;
                } else {
                    loop_val_18 = (loop_val_18 + 0x1u);
                    loop_ptr_19 = (reinterpret_cast<u8*>(loop_ptr_19) + 0x4u);
                    loop_exit_35 = 1u;
                    break;
                }
            } else {
                loop_val_18 = (loop_val_18 + 0x1u);
                loop_ptr_19 = (reinterpret_cast<u8*>(loop_ptr_19) + 0x4u);
                loop_exit_35 = 2u;
                break;
            }
        }
        if (loop_exit_35 == 1u) {
            loop_val_1 = loop_val_18;
            loop_ptr_2 = loop_ptr_19;
            continue;
        } else {
            loop_val_1 = loop_val_18;
            loop_ptr_2 = loop_ptr_19;
            break;
        }
    }
    const u32 res_38 = botw::abi::call<u32>(0x030ea310u, self);
    if (!(res_38 != 0u)) {
        botw::abi::call<void>(0x026cf824u, self);
    }
    return;
}

void dtor_BowShoot_02526730(ksys::act::ai::Ai* self, u32 delete_flags) {
    if (!(self == nullptr)) {
        fieldAt<be<u32>>(self, 0xcu) = 0x100d6d68u;
        if (!((reinterpret_cast<u8*>(self) + 0x24u) == (reinterpret_cast<u8*>(self) + 0xc4u))) {
            void* loop_ptr_1 = (reinterpret_cast<u8*>(self) + 0x24u);
            while (true) {
                botw::abi::call<void>(0x0378c734u, loop_ptr_1);
                if ((reinterpret_cast<u8*>(loop_ptr_1) + 0x8u) !=
                    (reinterpret_cast<u8*>(self) + 0xc4u)) {
                    loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x8u);
                    continue;
                } else {
                    loop_ptr_1 = (reinterpret_cast<u8*>(loop_ptr_1) + 0x8u);
                    break;
                }
            }
        }
        botw::abi::call<void>(0x0420cd64u, (reinterpret_cast<u8*>(self) + 0x24u), 0x14u, 8u,
                              0x252b7d0u, 0u);
        botw::abi::call<void>(0x037b7d90u, self, 0u);
        if (!((delete_flags & 0x1u) == 0u)) {
            botw::abi::call<void>(0x0308e6d0u, self);
        }
    }
    return;
}

void enter_SimpleASBridge_028a1a8c(ksys::act::ai::Ai* self,
                                   ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0x8u>> local_buf;
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x394u)) ==
          0u)) {
        virtualCallThis<void>(self, 0x24u, 2u, (reinterpret_cast<u8*>(self) + 0x20u));
        const u32 tmp_2 = static_cast<u32>(fieldAt<be<u32>>(self, 0x20u));
        fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = tmp_2;
        fieldAt<gptr<const char>>(local_buf.ptr(), 0x4u) = rodataStr<0x10263910u>("");
        botw::abi::call<void>(0x0370dcf8u);
    }
    aiChangeChildRaw(reinterpret_cast<ksys::act::ai::Ai*>(self),
                     rodataStr<0x101531ccu>("\351\200\232\345\270\270"), nullptr);
    return;
}

void enter_EnemyFortressMgrTag_025adaf8(ksys::act::ai::Ai* self,
                                        ksys::act::ai::InlineParamPack* params) {
    botw::GuestLocal<LocalStorage<0xcu>> local_buf;
    botw::abi::call<void>(0x02b0f790u, (reinterpret_cast<u8*>(self) + 0x30u), 0u);
    const u32 tmp_2 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u));
    const u32 tmp_3 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x20u)), 0x0u)) ^
         0x80000000u);
    const f64 ftmp_4 = std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(
        static_cast<f32>(fieldAt<be<f32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_3;
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_4)));
    const u32 tmp_6 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    const f64 ftmp_7 = static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u));
    fieldAt<be<u32>>(self, 0x2c4u) = tmp_2;
    fieldAt<be<u32>>(self, 0x2c8u) = tmp_6;
    fieldAt<be<u32>>(self, 0x2d0u) = 0xffffffffu;
    fieldAt<u8>(self, 0x2ccu) = static_cast<u8>(0u);
    fieldAt<be<f32>>(self, 0x2c0u) = static_cast<f32>(
        static_cast<f32>((static_cast<f64>(ftmp_7) - static_cast<f64>(4503601774854144.0))));
    botw::abi::call<void>(0x025ada9cu, self);
    return;
}

bool init_AnimalRangeKeepMoveWithLOS_024d8614(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488100u>() = 1u;
        botw::global_at<be<u32>, 0x10488104u>() = 0x100ca8d8u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    fieldAt<gptr<void>>(self, 0x64u) = ptr_val_7;
    return (((ptr_val_7 != nullptr) ? 1u : 0u) != 0u);
}

bool init_WolfLinkChainAttack_0298eda0(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488100u>() = 1u;
        botw::global_at<be<u32>, 0x10488104u>() = 0x10175300u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    fieldAt<gptr<void>>(self, 0x84u) = ptr_val_7;
    return (((ptr_val_7 != nullptr) ? 1u : 0u) != 0u);
}

bool init_WolfLinkFollowWait_02992bdc(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488100u>() = 1u;
        botw::global_at<be<u32>, 0x10488104u>() = 0x10175970u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    fieldAt<gptr<void>>(self, 0x28u) = ptr_val_7;
    return (((ptr_val_7 != nullptr) ? 1u : 0u) != 0u);
}

bool init_WolfLinkRushAttack_0299d3b0(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488100u>() = 1u;
        botw::global_at<be<u32>, 0x10488104u>() = 0x10176a88u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    fieldAt<gptr<void>>(self, 0x30u) = ptr_val_7;
    return (((ptr_val_7 != nullptr) ? 1u : 0u) != 0u);
}

bool init_WolfLinkSeqAttack_0299e544(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488100u>() = 1u;
        botw::global_at<be<u32>, 0x10488104u>() = 0x10176cbcu;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    fieldAt<gptr<void>>(self, 0x34u) = ptr_val_7;
    return (((ptr_val_7 != nullptr) ? 1u : 0u) != 0u);
}

bool init_WolfLinkWarp_029a0b28(ksys::act::ai::Ai* self, sead::Heap* heap) {
    void* ptr_val_4 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
    if (!(static_cast<u32>(botw::global_at<be<u32>, 0x10488100u>()) != 0u)) {
        auto* tmp_2 = rawPtr(fieldAt<gptr<void>>(self, 0x0u));
        botw::global_at<be<u32>, 0x10488100u>() = 1u;
        botw::global_at<be<u32>, 0x10488104u>() = 0x10177158u;
        ptr_val_4 = tmp_2;
    }
    void* ptr_val_7 = nullptr;
    if (ptr_val_4 == nullptr) {
        ptr_val_7 = nullptr;
    } else {
        const u32 res_5 = virtualCall<u32>(ptr_val_4, 0xe8u, 0u);
        void* ptr_val_6 = ptr_val_4;
        if (!(res_5 != 0u)) {
            ptr_val_6 = nullptr;
        }
        ptr_val_7 = ptr_val_6;
    }
    fieldAt<gptr<void>>(self, 0x68u) = ptr_val_7;
    return (((ptr_val_7 != nullptr) ? 1u : 0u) != 0u);
}

bool handleMessage_FriendCallAction_0262a4f4(ksys::act::ai::Ai* self,
                                             const ksys::Message* message) {
    botw::abi::call<void>(0x02b33e4cu, (reinterpret_cast<u8*>(self) + 0x54u), message);
    const u32 res_1 =
        botw::abi::call<u32>(0x0378daccu, static_cast<u32>(fieldAt<be<u32>>(self, 0x30u)),
                             (reinterpret_cast<u8*>(self) + 0x54u));
    if (res_1 == 0u) {
        fieldAt<u8>(self, 0x70u) = static_cast<u8>(0u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x54u));
        virtualCallThis<u32>(self, 0x74u, 2u, (reinterpret_cast<u8*>(self) + 0x54u));
        return false;
    } else {
        return true;
    }
}

bool handleMessage_GuardianMiniChangeWeapon_02689ce0(ksys::act::ai::Ai* self,
                                                     const ksys::Message* message) {
    const u32 res_1 =
        botw::abi::call<u32>(0x02b333e8u, (reinterpret_cast<u8*>(self) + 0x58u), message);
    if (res_1 == 0u) {
        return false;
    } else {
        if (static_cast<u32>(fieldAt<u8>(self, 0x8cu)) == 0u) {
            return false;
        } else {
            fieldAt<u8>(self, 0x74u) = static_cast<u8>(0u);
            botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x58u));
            virtualCallThis<u32>(self, 0x78u, 2u, (reinterpret_cast<u8*>(self) + 0x58u));
            botw::abi::call<void>(0x02689becu, self);
            return true;
        }
    }
}

bool init_AssassinShooterBattle_02501e3c(ksys::act::ai::Ai* self, sead::Heap* heap) {
    botw::GuestLocal<LocalStorage<0x10u>> local_buf;
    const u32 tmp_2 =
        (static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u)) ^
         0x80000000u);
    const u32 tmp_3 =
        static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x24u)), 0x0u));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) = 0x43300000u;
    fieldAt<be<u32>>(local_buf.ptr(), 0x4u) = tmp_2;
    const f64 ftmp_6 =
        std::bit_cast<f64>(static_cast<u64>(static_cast<u32>(static_cast<s32>(static_cast<f32>(
            static_cast<f64>(static_cast<f32>(
                (static_cast<f64>(static_cast<f64>(fieldAt<be<f64>>(local_buf.ptr(), 0x0u))) -
                 static_cast<f64>(4503601774854144.0)))) *
            static_cast<f64>(1.20000005f))))));
    fieldAt<be<u32>>(local_buf.ptr(), 0x0u) =
        static_cast<u32>(std::bit_cast<u64>(static_cast<f64>(ftmp_6)));
    u32 val_8 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    if (!(static_cast<s32>(tmp_3) >=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
        val_8 = tmp_3;
    }
    u32 val_9 = static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u));
    if (!(static_cast<s32>(tmp_3) <=
          static_cast<s32>(static_cast<u32>(fieldAt<be<u32>>(local_buf.ptr(), 0x0u))))) {
        val_9 = tmp_3;
    }
    fieldAt<be<u32>>(self, 0x40u) = val_8;
    fieldAt<be<u32>>(self, 0x44u) = val_9;
    return true;
}

void enter_HorseRideTurn_026c8fac(ksys::act::ai::Ai* self, ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x68u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x4cu));
    virtualCallThis<void>(self, 0x6cu, 2u, (reinterpret_cast<u8*>(self) + 0x4cu));
    fieldAt<u8>(self, 0x44u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x28u));
    virtualCallThis<void>(self, 0x48u, 2u, (reinterpret_cast<u8*>(self) + 0x28u));
    botw::abi::call<void>(0x026c8f04u, self);
    return;
}

bool init_SimpleLiftableDLC_028a57f4(ksys::act::ai::Ai* self, sead::Heap* heap) {
    fieldAt<u8>(self, 0x40u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x24u));
    virtualCallThis<u32>(self, 0x44u, 2u, (reinterpret_cast<u8*>(self) + 0x24u));
    fieldAt<u8>(self, 0x6cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x50u));
    virtualCallThis<u32>(self, 0x70u, 2u, (reinterpret_cast<u8*>(self) + 0x50u));
    return true;
}

void leave_EnemyRecognizeTargetBase_025e0acc(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<u8>(self, 0x94u)) == 0u)) {
        botw::abi::call<void>(0x02b38a6cu, (reinterpret_cast<u8*>(self) + 0x58u),
                              (reinterpret_cast<u8*>(self) + 0xa8u), 1u);
        fieldAt<u8>(self, 0x94u) = static_cast<u8>(0u);
        botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x78u));
        virtualCallThis<void>(self, 0x98u, 2u, (reinterpret_cast<u8*>(self) + 0x78u));
    }
    return;
}

void leave_EnemyNormal_025c6c00(ksys::act::ai::Ai* self) {
    if (!(static_cast<u32>(fieldAt<be<u32>>(rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)) ==
          0u)) {
        botw::abi::call<void>(0x0317be7cu, static_cast<u32>(fieldAt<be<u32>>(
                                               rawPtr(fieldAt<gptr<void>>(self, 0x0u)), 0x38cu)));
    }
    botw::abi::call<void>(0x025c239cu, self, 1u);
    fieldAt<u8>(self, 0x10cu) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0xf0u));
    virtualCallThis<void>(self, 0x110u, 2u, (reinterpret_cast<u8*>(self) + 0xf0u));
    return;
}

void enter_FriendCallAction_02629cf0(ksys::act::ai::Ai* self,
                                     ksys::act::ai::InlineParamPack* params) {
    fieldAt<u8>(self, 0x70u) = static_cast<u8>(0u);
    botw::abi::call<void>(0x0378da14u, (reinterpret_cast<u8*>(self) + 0x54u));
    virtualCallThis<void>(self, 0x74u, 2u, (reinterpret_cast<u8*>(self) + 0x54u));
    botw::abi::call<void>(0x02629a94u, self);
    return;
}
BOTW_EXPORT(0x027ea4a8, &enter_PreSleepCheck_027ea4a8);
BOTW_EXPORT(0x02845208, &calc_PullOutTree_02845208);
BOTW_EXPORT(0x02605f20, &calc_EquipStand_02605f20);
BOTW_EXPORT(0x02846a34, &calc_RailMoveObject_02846a34);
BOTW_EXPORT(0x0288aa90, &enter_SandwormRRoot_0288aa90);
BOTW_EXPORT(0x02635d30, &calc_GanonBeamOnFloor_02635d30);
BOTW_EXPORT(0x025585d4, &enter_CreateActorWithTarget_025585d4);
BOTW_EXPORT(0x025d18e4, &enter_EnemyNoticeTerror_025d18e4);
BOTW_EXPORT(0x0286cb10, &dtor_RemainsWindBatteryAttack_0286cb10);
BOTW_EXPORT(0x0292c860, &enter_TargetPosLostCheck_0292c860);
BOTW_EXPORT(0x02888e08, &enter_SandwormRoot_02888e08);
BOTW_EXPORT(0x0266d8c8, &handlePendingChildChange_GoronHeroDescendentRoot_0266d8c8);
BOTW_EXPORT(0x0276963c, &leave_MiniGolemSleep_0276963c);
BOTW_EXPORT(0x028478fc, &enter_RailMoveObjectOneWay_028478fc);
BOTW_EXPORT(0x0284616c, &enter_RailMoveObject_0284616c);
BOTW_EXPORT(0x026acabc, &enter_HiddenOctarockNormal_026acabc);
BOTW_EXPORT(0x02993fd8, &calc_WolfLinkLeadToTarget_02993fd8);
BOTW_EXPORT(0x0283bc3c, &enter_PriestBossShadowCloneEnemyRoot_0283bc3c);
BOTW_EXPORT(0x02926634, &enter_TargetLostCheck_02926634);
BOTW_EXPORT(0x024fb8b8, &leave_AssassinMiddleAzitoRoot_024fb8b8);
BOTW_EXPORT(0x02772f20, &calc_MoveAndFreeFallGondola_02772f20);
BOTW_EXPORT(0x02892884, &enter_SeqNextMessage_02892884);
BOTW_EXPORT(0x032d6d38, &calc_HorseEscapeRouteRailAI_032d6d38);
BOTW_EXPORT(0x02896c9c, &calc_SeqTimeredAction_02896c9c);
BOTW_EXPORT(0x024fb54c, &enter_AssassinMiddleAzitoRoot_024fb54c);
BOTW_EXPORT(0x0293cc60, &enter_TreasureBox_0293cc60);
BOTW_EXPORT(0x027cc248, &calc_NPCTimeline_027cc248);
BOTW_EXPORT(0x02506e74, &calc_AttackGraveChaseWithSensor_02506e74);
BOTW_EXPORT(0x026c64a4, &enter_HorseRideMoveTo_026c64a4);
BOTW_EXPORT(0x028fe360, &handleMessage_StalPartNormal_028fe360);
BOTW_EXPORT(0x026e511c, &enter_KeyLockedShutter_026e511c);
BOTW_EXPORT(0x027300c8, &calc_LinkageEnemyNormal_027300c8);
BOTW_EXPORT(0x028ab63c, &enter_SiteBossBigFlameBall_028ab63c);
BOTW_EXPORT(0x02506d04, &init_AttackGraveChaseWithSensor_02506d04);
BOTW_EXPORT(0x02550c38, &enter_CommonPickedItem_02550c38);
BOTW_EXPORT(0x026cf8d0, &leave_IceMakerBlock_026cf8d0);
BOTW_EXPORT(0x02526730, &dtor_BowShoot_02526730);
BOTW_EXPORT(0x028a1a8c, &enter_SimpleASBridge_028a1a8c);
BOTW_EXPORT(0x025adaf8, &enter_EnemyFortressMgrTag_025adaf8);
BOTW_EXPORT(0x024d8614, &init_AnimalRangeKeepMoveWithLOS_024d8614);
BOTW_EXPORT(0x0298eda0, &init_WolfLinkChainAttack_0298eda0);
BOTW_EXPORT(0x02992bdc, &init_WolfLinkFollowWait_02992bdc);
BOTW_EXPORT(0x0299d3b0, &init_WolfLinkRushAttack_0299d3b0);
BOTW_EXPORT(0x0299e544, &init_WolfLinkSeqAttack_0299e544);
BOTW_EXPORT(0x029a0b28, &init_WolfLinkWarp_029a0b28);
BOTW_EXPORT(0x0262a4f4, &handleMessage_FriendCallAction_0262a4f4);
BOTW_EXPORT(0x02689ce0, &handleMessage_GuardianMiniChangeWeapon_02689ce0);
BOTW_EXPORT(0x02501e3c, &init_AssassinShooterBattle_02501e3c);
BOTW_EXPORT(0x026c8fac, &enter_HorseRideTurn_026c8fac);
BOTW_EXPORT(0x028a57f4, &init_SimpleLiftableDLC_028a57f4);
BOTW_EXPORT(0x025e0acc, &leave_EnemyRecognizeTargetBase_025e0acc);
BOTW_EXPORT(0x025c6c00, &leave_EnemyNormal_025c6c00);
BOTW_EXPORT(0x02629cf0, &enter_FriendCallAction_02629cf0);

} // namespace uking::ai
