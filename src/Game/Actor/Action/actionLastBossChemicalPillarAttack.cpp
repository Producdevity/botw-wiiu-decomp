// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossChemicalPillarAttack.h"

#include <array>
#include <cmath>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionMath.h"

namespace uking::action {

void LastBossChemicalPillarAttack::loadParams_() {
    getStaticParam(&mPillarNum_s, "PillarNum");
    getStaticParam(&mAttackEndWait_s, "AttackEndWait");
    getStaticParam(&mCreateInterval_s, "CreateInterval");
    getStaticParam(&mPillarYOffset_s, "PillarYOffset");
}

bool LastBossChemicalPillarAttack::init_(sead::Heap* heap) { return true; }

void LastBossChemicalPillarAttack::leave_() {}

bool LastBossChemicalPillarAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898c8u, 0x104898c4u, 0x100770f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007706cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007705cu>>(type);
}

bool LastBossChemicalPillarAttack::isChangeable() const {
    u32 res_1 = botw::abi::call<u32>(0x02b62bc8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0x44);
    if (static_cast<s32>(res_2) == 9) {
        return true;
    }
    u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0x44);
    if (static_cast<s32>(res_3) == 10) {
        return true;
    }
    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0x1c, 0x44);
    if (static_cast<s32>(res_4) != 0x16) {
        return false;
    }
    return true;
}

void LastBossChemicalPillarAttack::calc_() {
    const u32 anim_finished = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    const f32 neg_one = detail::readGlobal<f32>(0x10077170u);
    if (anim_finished != 0u) {
        if (mFlag2e != 0u) {
            detail::setFinished(this);
            return;
        }
        if (mFlag2c != 0u) {
            mFlag2c = 0u;
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100771b8u), 0u, 0u, 0u,
                                  neg_one);
        }
        return;
    }

    if (void* const dmg_obj = botw::abi::call<void*>(0x02b62bc8u, detail::ptrOf(mActor));
        dmg_obj != nullptr && detail::vcallAt<s32>(dmg_obj, 0x1c, 0x44) == 0xc) {
        mFlag2c = 1u;
        botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), detail::globalPtr(0x100771dcu),
                              2u, 0u);
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100771ecu), 0u, 0u, 0u,
                              neg_one);
    }

    botw::abi::call<void>(0x037924b4u, &mCreateTimer);
    const f32 zero_f = detail::readGlobal<f32>(0x100771a0u);
    if (!(static_cast<f32>(mCreateTimer) > zero_f)) {
        botw::abi::call<void>(0x037924b4u, &mEndWaitTimer);
        if (static_cast<u32>(mPillarCount) < 16u && static_cast<f32>(mEndWaitTimer) > zero_f) {
            const u32 pillar_idx = detail::vcallAt<u32>(this, 0x0c, 0x10c);
            botw::abi::call<void>(0x022ced1cu, this, pillar_idx);
            mPillarCount = static_cast<u32>(mPillarCount) + 1u;
            const u32 interval_bits = detail::readField<u32>(detail::ptrOf(mCreateInterval_s), 0);
            const u32 wait_bits = detail::readGlobal<u32>(0x100771a4u);
            const u32 neg_one_bits = detail::readGlobal<u32>(0x10077170u);
            detail::writeField<u32>(this, 0x30, interval_bits);
            detail::writeField<u32>(this, 0x34, interval_bits);
            detail::writeField<u32>(this, 0x38, neg_one_bits);
            detail::writeField<u32>(this, 0x3c, wait_bits);
            detail::writeField<u32>(this, 0x40, wait_bits);
            detail::writeField<u32>(this, 0x44, neg_one_bits);
        } else {
            if (botw::abi::call<u32>(0x022ce994u, this) != 0u ||
                !(static_cast<f32>(mEndWaitTimer) > zero_f)) {
                if (mFlag2e == 0u && mFlag2c == 0u) {
                    mFlag2e = 1u;
                    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100771c8u), 1u, 0u,
                                          0u, neg_one);
                }
                return;
            }
        }
    }

    if (detail::readGlobal<u8>(0x10463090u) != 0u) {
        botw::GuestLocal<std::array<u8, 12>> player_handle{};
        botw::abi::call<void>(0x02d41c94u, player_handle.ptr());
        const u32 hit = botw::abi::call<u32>(0x02af75d8u, player_handle.ptr(), 0x18u);
        if (hit != 0u) {
            if (mFlag2c == 0u) {
                mFlag2e = 1u;
                botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100771c8u), 1u, 0u, 0u,
                                      neg_one);
            }
            mPillarCount = 16u;
            botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);
            return;
        }
        botw::abi::call<void>(0x031f9d70u, player_handle.ptr(), 2u);
    }

    void* const body = botw::abi::call<void*>(0x037966a8u, detail::ptrOf(mActor));
    if (body == nullptr) {
        detail::setFailed(this);
        return;
    }

    botw::abi::call<void>(0x0344ae90u, body, detail::globalPtr(0x10549dd0u));
    const f32 nx = -detail::readField<f32>(body, 0x40);
    const f32 ny = -detail::readField<f32>(body, 0x44);
    const f32 nz = -detail::readField<f32>(body, 0x48);
    const f32 sq_len = std::fmaf(nz, nz, std::fmaf(nx, nx, ny * ny));
    const f32 eps = detail::readGlobal<f32>(0x1007716cu);

    botw::GuestLocal<sead::Vector3f> up_vec{};
    up_vec->x = nx;
    up_vec->y = ny;
    up_vec->z = nz;

    f32 len = sq_len;
    if (sq_len > eps) {
        const f32 inv_len = detail::invSqrt(sq_len);
        up_vec->x = static_cast<f32>(nx * inv_len);
        up_vec->y = static_cast<f32>(ny * inv_len);
        up_vec->z = static_cast<f32>(nz * inv_len);
        len = static_cast<f32>(sq_len * inv_len);
    }

    if (len < zero_f) {
        detail::writeField<u32>(up_vec.ptr(), 0x0, detail::readGlobal<u32>(0x10549de8u));
        detail::writeField<u32>(up_vec.ptr(), 0x4, detail::readGlobal<u32>(0x10549decu));
        detail::writeField<u32>(up_vec.ptr(), 0x8, detail::readGlobal<u32>(0x10549df0u));
    }

    botw::GuestLocal<sead::Vector3f> up_axis{};
    detail::writeField<u32>(up_axis.ptr(), 0x0, detail::readField<u32>(up_vec.ptr(), 0x0));
    detail::writeField<u32>(up_axis.ptr(), 0x4, detail::readField<u32>(up_vec.ptr(), 0x4));
    detail::writeField<u32>(up_axis.ptr(), 0x8, detail::readField<u32>(up_vec.ptr(), 0x8));

    botw::abi::call<void>(0x02b7f8a0u, mTurnCtrl, detail::ptrOf(mActor));
    void* const target_pos = botw::abi::call<void*>(0x02b62a40u);

    botw::GuestLocal<sead::Vector3f> dir{};
    detail::writeField<u32>(dir.ptr(), 0x0, detail::readField<u32>(target_pos, 0x0));
    detail::writeField<u32>(dir.ptr(), 0x4, detail::readField<u32>(target_pos, 0x4));
    detail::writeField<u32>(dir.ptr(), 0x8, detail::readField<u32>(target_pos, 0x8));

    void* const cur_actor = detail::ptrOf(mActor);
    const f32 actor_x = detail::readField<f32>(cur_actor, 0x204);
    const f32 actor_y = detail::readField<f32>(cur_actor, 0x214);
    const f32 actor_z = detail::readField<f32>(cur_actor, 0x224);
    const f32 dx = static_cast<f32>(static_cast<f32>(dir->x) - actor_x);
    const f32 dy = static_cast<f32>(static_cast<f32>(dir->y) - actor_y);
    const f32 dz = static_cast<f32>(static_cast<f32>(dir->z) - actor_z);
    dir->x = dx;
    dir->y = dy;
    dir->z = dz;

    const f32 dir_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
    if (dir_sq > eps) {
        const f32 inv_dir_len = detail::invSqrt(dir_sq);
        dir->x = static_cast<f32>(dx * inv_dir_len);
        dir->y = static_cast<f32>(dy * inv_dir_len);
        dir->z = static_cast<f32>(dz * inv_dir_len);
    }

    botw::abi::call<void>(0x037cfcc4u, dir.ptr(), dir.ptr(), up_axis.ptr());
    botw::abi::call<void>(0x02b7fe28u, mTurnCtrl, dir.ptr(), up_axis.ptr(), 1u,
                          detail::readGlobal<f32>(0x100771b0u),
                          detail::readGlobal<f32>(0x100771b4u), eps);
    botw::abi::call<void>(0x02b81480u, mTurnCtrl, body);
}

BOTW_EXPORT(0x022ce83c, &LastBossChemicalPillarAttack::isChangeable);
BOTW_EXPORT(0x022ceda0, &LastBossChemicalPillarAttack::calc_);
BOTW_EXPORT(0x022cf394, &LastBossChemicalPillarAttack::loadParams_);

BOTW_EXPORT(0x022ce7e8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022ce8e0, &LastBossChemicalPillarAttack::init_);
BOTW_EXPORT(0x022cf390, &LastBossChemicalPillarAttack::leave_);
BOTW_EXPORT(0x022cfcd0, &LastBossChemicalPillarAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
