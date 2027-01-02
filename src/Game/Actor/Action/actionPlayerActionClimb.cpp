// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerActionClimb.h"

#include <bit>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

bool safeStringEqual(const sead::SafeString& lhs, const sead::SafeString& rhs) {
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const char* a = lhs.cstr();
    rhs.callAssureTermination();
    const char* b = rhs.cstr();
    if (a == b)
        return true;
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 ca = static_cast<u8>(a[i]);
        const u8 cb = static_cast<u8>(b[i]);
        if (ca != cb)
            return false;
        if (ca == nul)
            return true;
    }
    return false;
}

bool isCurrentAS(void* as_list, u32 str_addr) {
    const auto* cur_as = botw::abi::call<const sead::SafeString*>(0x0370e458u, as_list, 0u, 0u);
    botw::GuestLocal<sead::SafeString> target(sead::SafeString::fromGuestAddr(str_addr));
    return safeStringEqual(*cur_as, *target);
}

void copyVec3Global(void* base, s32 offset, u32 global_addr) {
    detail::writeField<u32>(base, offset + 0x0, detail::readGlobal<u32>(global_addr + 0x0u));
    detail::writeField<u32>(base, offset + 0x4, detail::readGlobal<u32>(global_addr + 0x4u));
    detail::writeField<u32>(base, offset + 0x8, detail::readGlobal<u32>(global_addr + 0x8u));
}

void copyMatrix34fIdent(void* base, s32 offset) {
    detail::copyWords(detail::fieldPtr(base, offset), detail::globalPtr(0x10549864u), 12u);
}

} // namespace

PlayerActionClimb* PlayerActionClimb::construct(PlayerActionClimb* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<PlayerActionClimb*>(detail::allocObject(0x278u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x102b458cu);

    detail::writeField<u32>(self, 0x18, 0u);
    detail::writeField<u8>(self, 0x1d, 0u);
    detail::writeField<u32>(self, 0x10, 0xffffffffu);
    detail::writeField<u32>(self, 0x14, 0u);
    detail::writeField<u8>(self, 0x1c, 0u);

    const u32 g_db0_0 = detail::readGlobal<u32>(0x10549db0u);
    const u32 g_db0_1 = detail::readGlobal<u32>(0x10549db4u);
    const u32 g_3fd8 = detail::readGlobal<u32>(0x102b3fd8u);
    const u32 g_402c = detail::readGlobal<u32>(0x102b402cu);
    const u32 g_4030 = detail::readGlobal<u32>(0x102b4030u);
    const u32 g_4034 = detail::readGlobal<u32>(0x102b4034u);

    detail::writeField<u32>(self, 0x5c, g_db0_0);
    detail::writeField<u32>(self, 0x60, g_db0_1);
    detail::writeField<u32>(self, 0x64, g_402c);
    detail::writeField<u32>(self, 0x68, g_402c);
    detail::writeField<u32>(self, 0x6c, g_402c);
    detail::writeField<u32>(self, 0x70, g_402c);
    detail::writeField<u32>(self, 0x74, g_3fd8);

    void* sub = detail::addOffset(self, 0x78);
    detail::writeField<u32>(sub, 0x00, 0u);
    detail::writeField<u32>(sub, 0x04, 0u);
    detail::writeField<u32>(sub, 0x08, 0u);
    detail::writeField<u32>(sub, 0x0c, 0u);
    detail::writeField<u32>(sub, 0x10, g_db0_0);
    detail::writeField<u32>(sub, 0x14, g_db0_1);
    detail::writeField<u32>(sub, 0x18, g_402c);
    detail::writeField<u8>(sub, 0x1c, 0u);
    detail::writeField<u8>(sub, 0x1d, 0u);
    detail::writeField<u8>(sub, 0x1e, 0u);
    detail::writeField<u8>(sub, 0x1f, 0u);
    detail::writeField<u8>(sub, 0x20, 0u);
    detail::writeField<u8>(sub, 0x21, 0u);
    detail::writeField<u8>(sub, 0x22, 0u);
    detail::writeField<u8>(sub, 0x23, 1u);
    detail::writeField<u8>(sub, 0x24, 0u);
    copyVec3Global(sub, 0x28, 0x10549dd0u);
    copyVec3Global(sub, 0x34, 0x10549dd0u);
    copyMatrix34fIdent(sub, 0x40);
    copyMatrix34fIdent(sub, 0x70);
    detail::writeField<u32>(sub, 0xa0, g_3fd8);

    detail::writeField<u8>(self, 0x11c, 0u);
    detail::writeField<u8>(self, 0x11d, 0u);
    detail::writeField<u32>(self, 0x120, g_402c);
    detail::writeField<u32>(self, 0x124, g_3fd8);
    detail::writeField<u32>(self, 0x128, g_4030);
    detail::writeField<u8>(self, 0x12c, 0u);
    detail::writeField<u8>(self, 0x12d, 0u);

    detail::writeField<u32>(self, 0x130, g_402c);
    detail::writeField<u32>(self, 0x134, g_402c);
    detail::writeField<u32>(self, 0x138, g_402c);

    detail::writeField<u32>(self, 0x15c, g_402c);
    detail::writeField<u32>(self, 0x160, g_402c);
    detail::writeField<u32>(self, 0x164, g_4034);
    detail::writeField<u32>(self, 0x168, g_402c);
    detail::writeField<u32>(self, 0x16c, 0u);
    detail::writeField<u32>(self, 0x170, g_402c);
    detail::writeField<u32>(self, 0x174, g_3fd8);
    copyVec3Global(self, 0x178, 0x10549dd0u);
    detail::writeField<u8>(self, 0x184, 0u);
    copyVec3Global(self, 0x188, 0x10549dd0u);
    detail::writeField<u32>(self, 0x194, g_db0_0);
    detail::writeField<u32>(self, 0x198, g_db0_1);
    detail::writeField<u8>(self, 0x19c, 0u);
    copyVec3Global(self, 0x1a0, 0x10549dd0u);
    detail::writeField<u8>(self, 0x1ac, 0u);
    detail::writeField<u8>(self, 0x1ad, 0u);
    detail::writeField<u32>(self, 0x1b0, g_402c);
    detail::writeField<u32>(self, 0x1b4, g_402c);
    detail::writeField<u8>(self, 0x1b8, 1u);
    detail::writeField<u32>(self, 0x1bc, 0u);

    for (s32 off = 0x1c0; off < 0x278; off += 4)
        detail::writeField<u32>(self, off, 0u);

    return self;
}

bool PlayerActionClimb::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe40u, 0x1049325cu, 0x102b401cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b400cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b3ffcu>>(type);
}

bool PlayerActionClimb::init_(sead::Heap* heap) { return true; }

void PlayerActionClimb::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
#if BOTW_GUEST_LAYOUT
    constexpr u32 kZeroBits = 0x00000000u;
    constexpr u32 kOneBits = 0x3f800000u;
    constexpr u32 kHalfTurnBits = 0x43340000u;
    constexpr f32 kVerticalSpeedScale = 30.0f;
    constexpr f32 kMinHorizontalLen = 1.1920928955078125e-07f;

    detail::writeField<u32>(this, 0x18, 0u);
    detail::writeField<u8>(this, 0x1c, 0u);
    detail::writeField<u32>(this, 0x14, 0u);
    detail::writeField<u32>(this, 0x70,
                            detail::readField<u32>(detail::ptrOf(mChargeJumpScaleMax_s), 0));
    detail::writeField<u32>(
        this, 0x74, detail::readField<u32>(detail::ptrOf(mStaminaScaleTriggerJumpLv3_s), 0));
    detail::writeField<u32>(this, 0x128, kHalfTurnBits);
    detail::writeField<u32>(this, 0x124, kOneBits);
    detail::writeField<u8>(this, 0x11c, 0u);
    detail::writeField<u8>(this, 0x12c, 0u);
    detail::writeField<u32>(this, 0x6c, kZeroBits);
    detail::writeField<u8>(this, 0x12d, 0u);
    detail::writeField<u8>(this, 0x11d, 0u);
    detail::writeField<u32>(this, 0x134, kZeroBits);
    detail::writeField<u32>(this, 0x138, detail::readField<u32>(detail::ptrOf(mEndWaitRate_s), 0));
    detail::writeField<u32>(this, 0x130, kZeroBits);

    const f32 slip_count = botw::abi::call<f32>(0x0334100cu, this);
    const u32 slip_bits = std::bit_cast<u32>(slip_count);

    detail::writeField<u32>(this, 0x13c, kZeroBits);
    detail::writeField<u32>(this, 0x140, kZeroBits);
    detail::writeField<u32>(this, 0x144, kZeroBits);
    detail::writeField<u32>(this, 0x148, kOneBits);
    detail::writeField<u32>(this, 0x14c, kZeroBits);
    detail::writeField<u32>(this, 0x150, kZeroBits);
    detail::writeField<u32>(this, 0x154, kZeroBits);
    detail::writeField<u32>(this, 0x158, kOneBits);
    detail::writeField<u32>(this, 0x15c, slip_bits);
    detail::writeField<u32>(this, 0x160, slip_bits);
    detail::writeField<u32>(this, 0x168, kZeroBits);
    detail::writeField<u32>(this, 0x16c, 0u);
    detail::writeField<u32>(this, 0x170, kZeroBits);
    detail::writeField<u32>(this, 0x174, kOneBits);
    detail::writeField<u32>(this, 0x178, kZeroBits);
    detail::writeField<u32>(this, 0x17c, kZeroBits);
    detail::writeField<u32>(this, 0x180, kZeroBits);
    detail::writeField<u8>(this, 0x184, 0u);
    detail::writeField<u32>(this, 0x188, kZeroBits);
    detail::writeField<u32>(this, 0x18c, kZeroBits);
    detail::writeField<u32>(this, 0x190, kZeroBits);
    detail::writeField<u32>(this, 0x194, kZeroBits);
    detail::writeField<u32>(this, 0x198, kZeroBits);
    detail::writeField<u8>(this, 0x19c, 0u);
    detail::writeField<u32>(this, 0x1a0, kZeroBits);
    detail::writeField<u32>(this, 0x1a4, kZeroBits);
    detail::writeField<u32>(this, 0x1a8, kZeroBits);
    detail::writeField<u8>(this, 0x1ac, 0u);
    detail::writeField<u8>(this, 0x1ad, 0u);
    detail::writeField<u32>(this, 0x1b0, kZeroBits);
    detail::writeField<u32>(this, 0x1b4, kZeroBits);

    void* ctrl = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x40c);
    void* ctrl_sub14 = detail::vcallAt<void*>(ctrl, 0x00, 0x14);
    botw::GuestLocal<sead::Vector2f> stick_dir{};
    botw::abi::call<void>(0x03341088u, this, stick_dir.ptr(), detail::fieldPtr(ctrl_sub14, 0x118));

    void* phys = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    botw::GuestLocal<sead::Vector3f> vel{};
    botw::abi::call<void>(0x0344a890u, phys, vel.ptr());

    const u8 enable_start_anm = detail::readField<u8>(detail::ptrOf(mEnableStartAnm_d), 0);
    const u8 from_parashawl = detail::readField<u8>(detail::ptrOf(mFromParashawl_d), 0);
    u32 start_state = 1u;
    if (enable_start_anm == 0u || botw::abi::call<u32>(0x0344a464u, phys) == 0u) {
        start_state = 3u;
        if (botw::abi::call<u32>(0x033411f8u, this, stick_dir.ptr()) != 0u)
            start_state = 2u;
    }

    void* ctrl_sub74 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
    void* sub68 = detail::readPtr(ctrl_sub74, 0x68);
    const u32 wall_kind = detail::readField<u32>(sub68, 0x134);
    if (detail::readField<u8>(detail::ptrOf(mEnableClimbDown_d), 0) != 0u) {
        start_state = 7u;
    } else if (wall_kind == 1u && from_parashawl == 0u) {
        start_state = 5u;
    }

    botw::abi::call<void>(0x03341228u, this, start_state, 1u);
    const f32 speed_y_rate = std::fabs(static_cast<f32>(vel->y)) / kVerticalSpeedScale;
    botw::abi::call<void>(0x03713060u, detail::readPtr(detail::ptrOf(mActor), 0x394), 10u, 0u,
                          speed_y_rate);
    botw::abi::call<void>(0x03351800u, sub68);

    detail::writeField<u32>(sub68, 0x34, detail::readField<u32>(sub68, 0x34) | 0x01000000u);
    if (detail::vcallAt<u32>(ctrl, 0x00, 0xdc) != 0u) {
        detail::writeField<u8>(this, 0x11d, 1u);
        detail::writeField<u8>(this, 0x11c, 1u);
        detail::writeField<u32>(sub68, 0x34, detail::readField<u32>(sub68, 0x34) | 0x00000200u);
    }
    detail::writeField<u32>(this, 0x120, kZeroBits);

    botw::GuestLocal<be<u32>> motion_mode(2u);
    botw::abi::call<void>(0x0344a898u, phys, motion_mode.ptr());
    botw::abi::call<void>(0x0344bac4u, phys);
    detail::writeField<u32>(phys, 0xe8, detail::readField<u32>(phys, 0xe8) & ~0x8u);

    botw::GuestLocal<sead::Vector3f> wall_dir{};
    copyVec3Global(wall_dir.ptr(), 0, 0x10549dd0u);
    const u32 use_wall_query = (detail::readField<u8>(this, 0x11c) == 0u &&
                                detail::readField<u8>(detail::ptrOf(mEnableClimbDown_d), 0) == 0u)
                                   ? 1u
                                   : 0u;
    u32 use_neg_normal = 0u;
    if (use_wall_query != 0u) {
        void* wall_sub74_a = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
        void* wall_info_a = detail::readPtr(wall_sub74_a, 0x74);
        const u32 use_alt_query = (detail::readField<u32>(wall_info_a, 0x1b8) >> 4) & 1u;
        void* wall_sub74_b = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
        void* wall_info_b = detail::readPtr(wall_sub74_b, 0x74);
        if (use_alt_query != 0u)
            botw::abi::call<void>(0x033503bcu, wall_info_b, wall_dir.ptr());
        else
            botw::abi::call<void>(0x0335044cu, wall_info_b, wall_dir.ptr());
    } else if (start_state == 7u) {
        void* wall_sub74_a = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
        void* wall_info_a = detail::readPtr(wall_sub74_a, 0x74);
        if (((detail::readField<u32>(wall_info_a, 0x1b8) >> 1) & 1u) != 0u) {
            void* wall_sub74_b = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
            void* wall_info_b = detail::readPtr(wall_sub74_b, 0x74);
            wall_dir->x = -detail::readField<f32>(wall_info_b, 0x17c);
            wall_dir->y = -detail::readField<f32>(wall_info_b, 0x180);
            wall_dir->z = -detail::readField<f32>(wall_info_b, 0x184);
            use_neg_normal = 1u;
        }
    }
    botw::abi::call<void>(0x03358448u, sub68, phys, wall_dir.ptr(), use_wall_query, use_neg_normal);

    detail::writeField<u32>(sub68, 0x34, detail::readField<u32>(sub68, 0x34) | 2u);
    if (start_state == 7u) {
        detail::writeField<u32>(sub68, 0x34, detail::readField<u32>(sub68, 0x34) | 0x100u);
        void* climb_sub74 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
        void* wall_info = detail::readPtr(climb_sub74, 0x74);
        const f32 target_x = detail::readField<f32>(wall_info, 0x170);
        const f32 target_z = detail::readField<f32>(wall_info, 0x178);

        botw::GuestLocal<detail::LocalStorage<0x30>> phys_mtx{};
        botw::abi::call<void>(0x0344e6a0u, phys, phys_mtx.ptr());

        const f32 pos_x = detail::readField<f32>(phys_mtx.ptr(), 0x0c);
        const f32 pos_y = detail::readField<f32>(phys_mtx.ptr(), 0x1c);
        const f32 pos_z = detail::readField<f32>(phys_mtx.ptr(), 0x2c);

        f32 dir_x = target_x - pos_x;
        f32 dir_y = 0.0f;
        f32 dir_z = target_z - pos_z;
        const f32 len_sq = std::fmaf(dir_x, dir_x, dir_z * dir_z);
        f32 len = len_sq;
        if (len_sq > 0.0f) {
            const f32 inv_len = detail::invSqrt(len_sq);
            dir_x *= inv_len;
            dir_y *= inv_len;
            dir_z *= inv_len;
            len = len_sq * inv_len;
        }

        const f32 wn_z = detail::readField<f32>(wall_info, 0x184);
        bool use_wall_normal = true;
        if (len > kMinHorizontalLen) {
            const f32 wn_x = detail::readField<f32>(wall_info, 0x17c);
            const f32 wn_y = detail::readField<f32>(wall_info, 0x180);
            const f32 dot = std::fmaf(dir_z, wn_z, dir_x * wn_x + dir_y * wn_y);
            if (!(dot < 0.0f))
                use_wall_normal = false;
        }
        if (use_wall_normal) {
            dir_x = detail::readField<f32>(wall_info, 0x17c);
            dir_y = detail::readField<f32>(wall_info, 0x180);
            dir_z = wn_z;
        }

        detail::writeField<f32>(sub68, 0xbc, pos_x);
        detail::writeField<f32>(sub68, 0xc0, pos_y);
        detail::writeField<f32>(sub68, 0xc4, pos_z);
        detail::writeField<f32>(sub68, 0xc8, dir_x);
        detail::writeField<f32>(sub68, 0xcc, dir_y);
        detail::writeField<f32>(sub68, 0xd0, dir_z);
        detail::writeField<u32>(sub68, 0xd4, detail::readField<u32>(wall_info, 0x170));
        detail::writeField<u32>(sub68, 0xd8, detail::readField<u32>(wall_info, 0x174));
        detail::writeField<u32>(sub68, 0xdc, detail::readField<u32>(wall_info, 0x178));
        detail::writeField<u32>(sub68, 0xe0, detail::readField<u32>(wall_info, 0x17c));
        detail::writeField<u32>(sub68, 0xe4, detail::readField<u32>(wall_info, 0x180));
        detail::writeField<u32>(sub68, 0xe8, detail::readField<u32>(wall_info, 0x184));
        detail::writeField<f32>(sub68, 0xec, -dir_x);
        detail::writeField<f32>(sub68, 0xf0, -dir_y);
        detail::writeField<f32>(sub68, 0xf4, -dir_z);
        detail::writeField<f32>(sub68, 0xf8, dir_x);
        detail::writeField<f32>(sub68, 0xfc, dir_y);
        detail::writeField<f32>(sub68, 0x100, dir_z);
    }

    botw::abi::call<void>(0x03485c18u, detail::readPtr(sub68, 0x38));
    botw::abi::call<void>(0x03485e4cu, detail::readPtr(sub68, 0x38));
    void* sub38 = detail::readPtr(sub68, 0x38);
    const f32 phys_val_f = botw::abi::call<f32>(0x0344e9d8u, phys);
    botw::abi::call<void>(0x0348d05cu, sub38, phys_val_f);
    botw::abi::call<void>(0x0348d10cu, sub38, 1u);
    const u32 phys_val_u = botw::abi::call<u32>(0x0344eb68u, phys);
    botw::abi::call<void>(0x0348d300u, sub38, phys_val_u);
    botw::abi::call<void>(0x0344e9e0u, phys, 0u);

    detail::writeField<u32>(this, 0x5c, kZeroBits);
    detail::writeField<u32>(this, 0x60, kZeroBits);
    detail::writeField<u32>(this, 0x64, kZeroBits);
    detail::writeField<u8>(this, 0x1d, 0u);
    botw::abi::call<void>(0x033412d8u, this, detail::fieldPtr(this, 0x78),
                          static_cast<u32>(from_parashawl));

    void* ctrl_sub74_end = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
    botw::abi::call<void>(0x0335d4b8u, ctrl_sub74_end);
    botw::abi::call<void>(0x03341418u, this);
    botw::abi::call<void>(0x03341460u, this);
    detail::writeField<u32>(sub68, 0x34, detail::readField<u32>(sub68, 0x34) & 0xfeffffffu);
#endif
}

void PlayerActionClimb::calc_() {
    void* state_78 = detail::fieldPtr(this, 0x78);
    void* sub80 = detail::readPtr(this, 0x80);
    detail::writeField<u32>(sub80, 0x34, detail::readField<u32>(sub80, 0x34) | 0x01000000u);

    if (((detail::readField<u32>(detail::readPtr(this, 0x80), 0x34) >> 23) & 1u) != 0u) {
        detail::setFailed(this);
        void* sub80_end = detail::readPtr(state_78, 0x08);
        detail::writeField<u32>(sub80_end, 0x34,
                                detail::readField<u32>(sub80_end, 0x34) & 0xfeffffffu);
        return;
    }

    if (detail::readField<u8>(this, 0x12d) == 0u) {
        botw::abi::call<void>(0x03343494u, this, state_78);
        botw::abi::call<void>(0x03344078u, this, state_78);
        botw::abi::call<void>(0x03344accu, this, state_78);
        const u32 r_271c = botw::abi::call<u32>(0x0334271cu, this, state_78);
        const u32 r_31d0 = botw::abi::call<u32>(0x033431d0u, this, state_78, r_271c);
        botw::abi::call<void>(0x03345410u, this, state_78, r_31d0);
        botw::abi::call<void>(0x033454ecu, this, state_78);
        botw::abi::call<void>(0x03346064u, this,
                              static_cast<u32>(detail::readField<u8>(this, 0x99)));
        botw::abi::call<void>(0x03346204u, this, state_78);
        botw::abi::call<void>(0x033477dcu, this, state_78);
    } else {
        botw::abi::call<void>(0x03346418u, this, state_78, 1u);
        bool should_fail = false;
        if (!(detail::readField<f32>(this, 0x130) < detail::readGlobal<f32>(0x102b3fd8u))) {
            void* as_list = detail::readPtr(detail::ptrOf(mActor), 0x394);
            if (isCurrentAS(as_list, 0x102b4184u) || isCurrentAS(as_list, 0x102b418cu) ||
                isCurrentAS(as_list, 0x102b419cu)) {
                if (botw::abi::call<u32>(0x0370e3bcu, as_list, 0u, 0u) != 0u)
                    should_fail = true;
            }
        }
        if (should_fail)
            detail::setFailed(this);
    }

    void* sub80_end = detail::readPtr(state_78, 0x08);
    detail::writeField<u32>(sub80_end, 0x34, detail::readField<u32>(sub80_end, 0x34) & 0xfeffffffu);
}

void PlayerActionClimb::leave_() {
    void* actor = detail::ptrOf(mActor);
    void* ctrl = detail::vcallAt<void*>(actor, 0xe8, 0x40c);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    void* ctrl_sub74 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
    void* sub68 = detail::readPtr(ctrl_sub74, 0x68);
    void* sub38 = detail::readPtr(sub68, 0x38);

    detail::writeField<u32>(sub68, 0x34, detail::readField<u32>(sub68, 0x34) | 0x01000000u);
    botw::GuestLocal<detail::LocalStorage<0x34>> buf50{};
    botw::abi::call<void>(0x03488a30u, sub38, buf50.ptr());

    const u32 changeable = detail::vcallAt<u32>(this, 0x0c, 0x2c);
    void* ctrl_sub74_2 = detail::vcallAt<void*>(ctrl, 0x00, 0x74);
    botw::abi::call<void>(0x0335d628u, ctrl_sub74_2, (changeable ^ 1u) & 0xffu);

    botw::GuestLocal<sead::Vector3f> vec_8c{};
    botw::abi::call<void>(0x0344a890u, phys, vec_8c.ptr());
    botw::GuestLocal<be<u32>> flag_90(static_cast<u32>(detail::readField<u8>(this, 0x12d)));
    botw::abi::call<void>(0x0344a898u, phys, flag_90.ptr());
    detail::writeField<u32>(phys, 0xe8, detail::readField<u32>(phys, 0xe8) | 8u);
    if (detail::readField<u8>(this, 0x19c) != 0u)
        botw::abi::call<void>(0x0344ae90u, phys, vec_8c.ptr());

    botw::abi::call<void>(0x033518e8u, sub68);
    botw::abi::call<void>(0x0348d10cu, sub38, 0u);
    botw::abi::call<void>(0x0344e9e0u, phys, 1u);

    botw::GuestLocal<detail::LocalStorage<0x30>> mtx_80{};
    botw::abi::call<void>(0x0344e6a0u, phys, mtx_80.ptr());
    botw::GuestLocal<sead::Vector3f> vec_a8{};
    detail::writeField<u32>(vec_a8.ptr(), 0x0, detail::readField<u32>(mtx_80.ptr(), 0x08));
    detail::writeField<u32>(vec_a8.ptr(), 0x4, detail::readField<u32>(mtx_80.ptr(), 0x18));
    detail::writeField<u32>(vec_a8.ptr(), 0x8, detail::readField<u32>(mtx_80.ptr(), 0x28));
    botw::abi::call<void>(0x0344a29cu, phys, vec_a8.ptr());
    botw::abi::call<void>(0x0344bafcu, phys);
    botw::abi::call<void>(0x0344ec48u, phys, detail::globalPtr(0x10549dd0u));

    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0u) {
        botw::GuestLocal<sead::Vector3f> vec_9c{};
        botw::abi::call<void>(0x0344a890u, phys, vec_9c.ptr());
        const u32 g_402c = detail::readGlobal<u32>(0x102b402cu);
        detail::writeField<u32>(vec_9c.ptr(), 0x0, g_402c);
        detail::writeField<u32>(vec_9c.ptr(), 0x8, g_402c);
        botw::abi::call<void>(0x0344ae90u, phys, vec_9c.ptr());
    }

    botw::abi::call<void>(0x03351794u, sub68);
    botw::abi::call<void>(0x03347c64u, this);
}

void PlayerActionClimb::loadParams_() {
    getStaticParam(&mLockingAfterJumpCnt_s, "LockingAfterJumpCnt");
    getStaticParam(&mChargeJumpLevel1Frame_s, "ChargeJumpLevel1Frame");
    getStaticParam(&mChageJumpLevel2Frame_s, "ChageJumpLevel2Frame");
    getStaticParam(&mRayCastOffsetY_s, "RayCastOffsetY");
    getStaticParam(&mEndGroundAngle_s, "EndGroundAngle");
    getStaticParam(&mBodyFixedOffset_s, "BodyFixedOffset");
    getStaticParam(&mRayCastLength_s, "RayCastLength");
    getStaticParam(&mDashAnmSpdRate_s, "DashAnmSpdRate");
    getStaticParam(&mFlickThresholdMin_s, "FlickThresholdMin");
    getStaticParam(&mFlickThresholdMax_s, "FlickThresholdMax");
    getStaticParam(&mFlickWaitToOverMaxTime_s, "FlickWaitToOverMaxTime");
    getStaticParam(&mFlickOverMaxToReturnTime_s, "FlickOverMaxToReturnTime");
    getStaticParam(&mStaminaDownAlways_s, "StaminaDownAlways");
    getStaticParam(&mStaminaDownTriggerJump_s, "StaminaDownTriggerJump");
    getStaticParam(&mStaminaDownWait_s, "StaminaDownWait");
    getStaticParam(&mForceStartMoveVelYMin_s, "ForceStartMoveVelYMin");
    getStaticParam(&mChargeJumpScaleMin_s, "ChargeJumpScaleMin");
    getStaticParam(&mChargeJumpScaleMax_s, "ChargeJumpScaleMax");
    getStaticParam(&mStaminaDownScaleInRain_s, "StaminaDownScaleInRain");
    getStaticParam(&mStaminaScaleTriggerJumpLv1_s, "StaminaScaleTriggerJumpLv1");
    getStaticParam(&mStaminaScaleTriggerJumpLv2_s, "StaminaScaleTriggerJumpLv2");
    getStaticParam(&mStaminaScaleTriggerJumpLv3_s, "StaminaScaleTriggerJumpLv3");
    getStaticParam(&mJumpScaleWhenLitteleStamina_s, "JumpScaleWhenLitteleStamina");
    getStaticParam(&mNoiseMaxSpeedMove_s, "NoiseMaxSpeedMove");
    getStaticParam(&mNoiseMaxValueMove_s, "NoiseMaxValueMove");
    getStaticParam(&mNoiseMaxValueJump_s, "NoiseMaxValueJump");
    getStaticParam(&mFallLimitWallAngle_s, "FallLimitWallAngle");
    getStaticParam(&mStaminaRateMovingUp_s, "StaminaRateMovingUp");
    getStaticParam(&mStaminaRateMovingSide_s, "StaminaRateMovingSide");
    getStaticParam(&mStaminaRateMovingDown_s, "StaminaRateMovingDown");
    getStaticParam(&mStaminaRateSlopeCenter_s, "StaminaRateSlopeCenter");
    getStaticParam(&mStaminaRateSlopeMin_s, "StaminaRateSlopeMin");
    getStaticParam(&mStaminaRateSlopeMax_s, "StaminaRateSlopeMax");
    getStaticParam(&mBodyDiffLengthMaxNormal_s, "BodyDiffLengthMaxNormal");
    getStaticParam(&mBodyDiffLengthMaxJump_s, "BodyDiffLengthMaxJump");
    getStaticParam(&mEndWaitRate_s, "EndWaitRate");
    getStaticParam(&mBaseCountSlipInRain_s, "BaseCountSlipInRain");
    getStaticParam(&mRandomCountSlipInRain_s, "RandomCountSlipInRain");
    getStaticParam(&mBaseSpeedSlipInRain_s, "BaseSpeedSlipInRain");
    getStaticParam(&mRandomSpeedSlipInRain_s, "RandomSpeedSlipInRain");
    getStaticParam(&mDownStaminaSlipInRain_s, "DownStaminaSlipInRain");
    getStaticParam(&mOcclusionCheckLength_s, "OcclusionCheckLength");
    getStaticParam(&mStaminaDownAlwaysMaxSpeed_s, "StaminaDownAlwaysMaxSpeed");
#if BOTW_GUEST_LAYOUT
    const auto load_bool_dynamic = [this](gptr<be<bool>>* out, const char* key_name) {
        botw::GuestLocal<gptr<be<bool>>> fallback(botw::abi::call<be<bool>*>(kGetDefaultBool));
        botw::GuestLocal<ksys::act::ai::GhsPmf> getter(ksys::act::ai::GhsPmf{0, -1, 0x0334876cu});
        botw::GuestCString name(key_name);
        botw::GuestLocal<sead::SafeString> key(name.cstr());
        getDynamicParamImpl<0x03348848u, false>(out, key.ptr(), getter.ptr(), fallback.ptr());
    };
    load_bool_dynamic(&mEnableStartAnm_d, "EnableStartAnm");
    load_bool_dynamic(&mEnableClimbDown_d, "EnableClimbDown");
    load_bool_dynamic(&mFromParashawl_d, "FromParashawl");
#else
    getDynamicParam(&mEnableStartAnm_d, "EnableStartAnm");
    getDynamicParam(&mEnableClimbDown_d, "EnableClimbDown");
    getDynamicParam(&mFromParashawl_d, "FromParashawl");
#endif
}

BOTW_EXPORT(0x03340bf0, &PlayerActionClimb::construct);
BOTW_EXPORT(0x033489e0, &PlayerActionClimb::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03348a9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03341004, &PlayerActionClimb::init_);
BOTW_EXPORT(0x0334149c, &PlayerActionClimb::enter_);
BOTW_EXPORT(0x033478e0, &PlayerActionClimb::calc_);
BOTW_EXPORT(0x03347ca0, &PlayerActionClimb::leave_);
BOTW_EXPORT(0x03347e58, &PlayerActionClimb::loadParams_);

} // namespace uking::action
