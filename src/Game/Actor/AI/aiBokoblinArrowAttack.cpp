// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBokoblinArrowAttack.h"

#include <cmath>

#include "Game/Actor/AI/aiActorView.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

[[maybe_unused]] f32 ppcInvSqrt(f32 x) {
    const f32 r0 = static_cast<f32>(1.0 / std::sqrt(static_cast<double>(x)));
    return std::fmaf(-(r0 * r0), x, 3.0f) * (r0 * 0.5f);
}

} // namespace

bool BokoblinArrowAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b660u, 0x1048b65cu, 0x100d5204u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d51f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d51e4u>>(type);
}

void BokoblinArrowAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (botw::abi::call<bool>(0x02517228u, this) &&
        !botw::abi::call<bool>(0x025172e0u, this, 0u, nullptr, 2.5f)) {
        botw::abi::call<void>(0x0251736cu, this);
        return;
    }

    if (botw::abi::call<bool>(0x02517430u, this)) {
        const auto* actor = actorView(rawPtr(mActor));
        const f32 cliff_dist = *rawPtr(mCliffCheckDist_s);
        botw::GuestLocal<sead::Vector3f> check_pos;
        check_pos->x = static_cast<f32>(actor->mPosX) +
                       static_cast<f32>(fieldAt<be<f32>>(actor, 0x200u)) * cliff_dist;
        check_pos->y = static_cast<f32>(actor->mPosY) +
                       static_cast<f32>(fieldAt<be<f32>>(actor, 0x210u)) * cliff_dist;
        check_pos->z = static_cast<f32>(actor->mPosZ) +
                       static_cast<f32>(fieldAt<be<f32>>(actor, 0x220u)) * cliff_dist;
        if (!botw::abi::call<bool>(0x0251752cu, this, check_pos.ptr(), 1.0f)) {
            botw::GuestLocal<sead::Vector3f> safe_pos;
            if (botw::abi::call<bool>(0x025172e0u, this, 1u, safe_pos.ptr(),
                                      static_cast<f32>(*rawPtr(mCliffCheckDist_s)))) {
                const auto* actor_now = actorView(rawPtr(mActor));
                const f32 dx = static_cast<f32>(actor_now->mPosX) - static_cast<f32>(safe_pos->x);
                const f32 dz = static_cast<f32>(actor_now->mPosZ) - static_cast<f32>(safe_pos->z);
                const f32 dist_sq = std::fmaf(dx, dx, dz * dz);
                const f32 dist =
                    (dist_sq > 0.0f) ? (ppcInvSqrt(dist_sq) * dist_sq) : (0.0f * dist_sq);
                if (!(dist < 0.5f)) {
                    botw::abi::call<void>(0x025175e0u, this, safe_pos.ptr());
                    return;
                }
            }
        }
    }

    if (botw::abi::call<bool>(0x02517694u, this) &&
        !botw::abi::call<bool>(0x025172e0u, this, 1u, nullptr, 0.5f) &&
        botw::abi::call<bool>(0x025176a0u, this)) {
        botw::abi::call<void>(0x025175e0u, this, rawPtr(mTargetPos_d));
        return;
    }

    botw::abi::call<void>(0x025179b8u, this);
}

void BokoblinArrowAttack::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBackWalkStartDist_s, "BackWalkStartDist");
    getStaticParam(&mBackWalkEndDist_s, "BackWalkEndDist");
    getStaticParam(&mCliffCheckDist_s, "CliffCheckDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool BokoblinArrowAttack::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool BokoblinArrowAttack::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

BOTW_EXPORT(0x0251890c, &BokoblinArrowAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025189c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02517a7c, &BokoblinArrowAttack::enter_);
BOTW_EXPORT(0x02517044, &BokoblinArrowAttack::loadParams_);

BOTW_EXPORT(0x02517008, &BokoblinArrowAttack::isChangeable);

BOTW_EXPORT(0x02518a1c, &BokoblinArrowAttack::isFinished);

} // namespace uking::ai
