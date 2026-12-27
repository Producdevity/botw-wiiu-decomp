// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLargeAttack.h"

#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

namespace {

struct LargeAttackOffParam {
    be<u32> field00;
    be<u32> field04;
    be<u32> field08;
    be<u32> field0c;
    be<s32> field10;
    u8 flag14;
    u8 pad15[3];
    be<u32> field18;
    be<u32> field1c;
    be<u32> field20;
    be<u32> field24;
    u8 flag28;
    u8 pad29[3];
};
BOTW_CHECK_SIZE(LargeAttackOffParam, 0x2c);

} // namespace

bool LargeAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898b0u, 0x104898acu, 0x10076b58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10076b20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10076b10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10076b00u>>(type);
}

void LargeAttack::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mAttackRatio_s, "AttackRatio");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mJustAvoidSideDist_s, "JustAvoidSideDist");
    getStaticParam(&mJustAvoidBackDist_s, "JustAvoidBackDist");
    getStaticParam(&mJustAvoidAngle_s, "JustAvoidAngle");
}

void LargeAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x50), detail::ptrOf(mActor));
    detail::writeField<u32>(this, 0x74, static_cast<u32>(0u));
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10076b6cu), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x0294f720u, detail::ptrOf(mActor), 4u, detail::fieldPtr(this, 0x2c));
}

void LargeAttack::calc_() {
    void* actor = detail::ptrOf(mActor);
    void* phys = botw::abi::call<void*>(0x037966a8u, actor);
    if (phys == nullptr) {
        setFailed();
        return;
    }

    botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x50), actor);
    const f32 offset_y = botw::abi::call<f32>(
        0x02b6c000u, actor, detail::readField<s32>(detail::ptrOf(mWeaponIdx_s), 0));
    const f32 side_dist = detail::readField<f32>(detail::ptrOf(mJustAvoidSideDist_s), 0) + offset_y;
    const f32 back_dist = detail::readField<f32>(detail::ptrOf(mJustAvoidBackDist_s), 0) + offset_y;
    const f32 avoid_angle = detail::readField<f32>(detail::ptrOf(mJustAvoidAngle_s), 0);
    botw::abi::call<void>(0x0294ffa8u, actor, 0u, side_dist, back_dist, avoid_angle);

    const u32 state = detail::readField<u32>(this, 0x74);
    const f32 half_val = detail::readGlobal<f32>(0x10076b78u);
    const u32 val_b7c_bits = detail::readGlobal<u32>(0x10076b7cu);
    const f32 val_b7c = detail::readGlobal<f32>(0x10076b7cu);

    const auto applyMotionTail = [&]() {
        botw::GuestLocal<sead::Vector3f> fwd{};
        detail::writeField<u32>(fwd.ptr(), 0x00, detail::readField<u32>(actor, 0x200));
        detail::writeField<u32>(fwd.ptr(), 0x04, detail::readField<u32>(actor, 0x210));
        detail::writeField<u32>(fwd.ptr(), 0x08, detail::readField<u32>(actor, 0x220));
        botw::abi::call<void>(0x02b63230u, phys, fwd.ptr());

        const f32 cur_rate = detail::readField<f32>(this, 0x44);
        const f32 speed_scale = detail::readGlobal<f32>(0x10076b94u);
        botw::abi::call<void>(0x03448b44u, phys, cur_rate * speed_scale);
        if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
            setFinished();
        }
    };

    if (state == 0u) {
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x44), half_val);
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x44));
        botw::abi::call<void>(0x02b7f8a0u, detail::fieldPtr(this, 0x50), actor);

        const void* target_pos = detail::ptrOf(mTargetPos_d);
        botw::GuestLocal<sead::Vector3f> dir{};
        dir->x = detail::readField<f32>(target_pos, 0x00) - detail::readField<f32>(actor, 0x204);
        dir->y = detail::readField<f32>(target_pos, 0x04) - detail::readField<f32>(actor, 0x214);
        dir->z = detail::readField<f32>(target_pos, 0x08) - detail::readField<f32>(actor, 0x224);

        const f32 zero = detail::readGlobal<f32>(0x10076b84u);
        const f32 eps = detail::readGlobal<f32>(0x10076b88u);

        f32 ux = -detail::readField<f32>(phys, 0x40);
        f32 uy = -detail::readField<f32>(phys, 0x44);
        f32 uz = -detail::readField<f32>(phys, 0x48);
        f32 up_len = std::fmaf(uz, uz, std::fmaf(ux, ux, uy * uy));
        if (up_len > zero) {
            const f32 inv = detail::invSqrt(up_len);
            ux *= inv;
            uy *= inv;
            uz *= inv;
            up_len *= inv;
        }
        if (up_len < eps) {
            ux = detail::readGlobal<f32>(0x10549de8u);
            uy = detail::readGlobal<f32>(0x10549decu);
            uz = detail::readGlobal<f32>(0x10549df0u);
        }

        botw::GuestLocal<sead::Vector3f> up_local{};
        up_local->x = ux;
        up_local->y = uy;
        up_local->z = uz;

        f32 nx = -ux;
        f32 ny = -uy;
        f32 nz = -uz;
        f32 neg_len = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
        if (neg_len > zero) {
            const f32 inv = detail::invSqrt(neg_len);
            nx *= inv;
            ny *= inv;
            nz *= inv;
            neg_len *= inv;
        }
        if (neg_len < eps) {
            nx = detail::readGlobal<f32>(0x10549de8u);
            ny = detail::readGlobal<f32>(0x10549decu);
            nz = detail::readGlobal<f32>(0x10549df0u);
        }

        botw::GuestLocal<sead::Vector3f> neg_up{};
        neg_up->x = nx;
        neg_up->y = ny;
        neg_up->z = nz;

        botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), neg_up.ptr());
        const f32 dx = static_cast<f32>(dir->x);
        const f32 dy = static_cast<f32>(dir->y);
        const f32 dz = static_cast<f32>(dir->z);
        const f32 dir_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
        if (dir_sq > zero) {
            const f32 inv = detail::invSqrt(dir_sq);
            dir->x = dx * inv;
            dir->y = dy * inv;
            dir->z = dz * inv;
        }

        const f32 rot_spd = detail::readField<f32>(detail::ptrOf(mRotSpd_s), 0);
        const f32 rot_scale = detail::readGlobal<f32>(0x10076b8cu);
        const f32 rot_rate = detail::readGlobal<f32>(0x10076b90u);
        botw::abi::call<void>(0x02b7fe28u, detail::fieldPtr(this, 0x50), dir.ptr(), up_local.ptr(),
                              1u, rot_rate, rot_spd, rot_spd * rot_scale);
        botw::abi::call<void>(0x02b81480u, detail::fieldPtr(this, 0x50), phys);

        botw::GuestLocal<sead::SafeString> empty_str(sead::SafeString::fromGuestAddr(0x10263a00u));
        if (botw::abi::call<u32>(0x02953430u, actor, empty_str.ptr(), 0u, 0u) != 0u) {
            const s32 weapon_idx = detail::readField<s32>(detail::ptrOf(mWeaponIdx_s), 0);
            const f32 attack_ratio = detail::readField<f32>(detail::ptrOf(mAttackRatio_s), 0);
            botw::abi::call<void>(0x0294d048u, actor, weapon_idx, 2u, empty_str.ptr(), 0u, 1u, 1u,
                                  0u, 1u, attack_ratio, val_b7c);
            detail::writeField<u32>(this, 0x74, 1u);
        }
        applyMotionTail();
        return;
    }

    if (state == 1u) {
        botw::abi::call<void>(0x037940ecu, detail::fieldPtr(this, 0x44), half_val);
        botw::abi::call<void>(0x03793fccu, detail::fieldPtr(this, 0x44));
        botw::abi::call<void>(0x02b744a0u, phys, half_val);

        if (botw::abi::call<u32>(0x02953484u, actor, 0u, 0u, 0u) != 0u) {
            botw::GuestLocal<LargeAttackOffParam> off{};
            off->field00 = 1u;
            off->field04 = 0u;
            off->field08 = val_b7c_bits;
            off->field0c = val_b7c_bits;
            off->field10 = -1;
            off->flag14 = 0;
            off->field18 = 1u;
            off->field1c = 1u;
            off->field20 = 0u;
            off->field24 = 1u;
            off->flag28 = 0;
            const s32 weapon_idx = detail::readField<s32>(detail::ptrOf(mWeaponIdx_s), 0);
            botw::abi::call<void>(0x0294cbccu, actor, weapon_idx, off.ptr());
        }
        applyMotionTail();
        return;
    }

    applyMotionTail();
}

BOTW_EXPORT(0x022cce74, &LargeAttack::enter_);
BOTW_EXPORT(0x022ccee0, &LargeAttack::calc_);
BOTW_EXPORT(0x022cd664, &LargeAttack::loadParams_);
BOTW_EXPORT(0x022cdb34, &LargeAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
