// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNavMoveTarget.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

[[maybe_unused]] f32 navQuietNan() {
    auto& guard = botw::global_at<be<u32>, 0x10485d38u>();
    if (static_cast<u32>(guard) == 0u) {
        guard = 1u;
        botw::global_at<be<u32>, 0x10486b1cu>() = 0x7fc00000u;
    }
    const f32 v = static_cast<f32>(botw::global_at<be<f32>, 0x10486b1cu>());
    return static_cast<f32>(static_cast<f64>(v));
}

} // namespace

void NavMoveTarget::leave_() {
    void* holder = rawPtr(fieldAt<gptr<void>>(this, 0x25cu));
    if (holder == nullptr)
        return;
    if (void* nav = rawPtr(fieldAt<gptr<void>>(holder, 0x0u)); nav != nullptr) {
        u8* mutex = static_cast<u8*>(nav) + 0x198u;
        botw::abi::call<void>(0x030bb668u, mutex);
        auto& flags = fieldAt<be<u32>>(nav, 0x1d4u);
        flags = (static_cast<u32>(flags) | 0x00010000u) & 0xffdfefffu;
        fieldAt<u8>(nav, 0x248u) = 0u;
        const f32 nan1 = navQuietNan();
        fieldAt<be<f32>>(nav, 0x15cu) = nan1;
        fieldAt<be<f32>>(nav, 0x160u) = nan1;
        fieldAt<be<f32>>(nav, 0x164u) = nan1;
        const f32 nan2 = navQuietNan();
        fieldAt<be<f32>>(nav, 0x168u) = nan2;
        fieldAt<be<f32>>(nav, 0x16cu) = nan2;
        fieldAt<be<f32>>(nav, 0x170u) = nan2;
        fieldAt<be<f32>>(nav, 0x1f0u) = 0.0f;
        fieldAt<be<f32>>(nav, 0x1f4u) = 0.0f;
        fieldAt<be<f32>>(nav, 0x1f8u) = 0.0f;
        fieldAt<be<f32>>(nav, 0x280u) = 0.0f;
        fieldAt<u8>(nav, 0x197u) = 0u;
        botw::abi::call<void>(0x030bb69cu, mutex);
    }
    fieldAt<be<s32>>(rawPtr(fieldAt<gptr<void>>(this, 0x25cu)), 0x4u) = -1;
}

void NavMoveTarget::loadParams_() {
    getStaticParam(&mVibrateCheckTime_s, "VibrateCheckTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mReachTargetArea_s, "ReachTargetArea");
    getStaticParam(&mRepathTime_s, "RepathTime");
    getStaticParam(&mTooFarDist_s, "TooFarDist");
    getStaticParam(&mUseCharacterRadius_s, "UseCharacterRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateCheckerForAI_a, "RefPosVibrateCheckerForAI");
    getAITreeVariable(&mRefVelRotVibrateCheckerforAI_a, "RefVelRotVibrateCheckerforAI");
    getStaticParam(&mIsLastLineReachCheck_s, "IsLastLineReachCheck");
    getStaticParam(&mRotVibrateCheckTime_s, "RotVibrateCheckTime");
}

bool NavMoveTarget::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool NavMoveTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b82cu, 0x1048b828u, 0x1012b95cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012b94cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012b93cu>>(type);
}

BOTW_EXPORT(0x02780ac4, &NavMoveTarget::loadParams_);
BOTW_EXPORT(0x02783620, &NavMoveTarget::leave_);

BOTW_EXPORT(0x02780a88, &NavMoveTarget::isChangeable);
BOTW_EXPORT(0x02784014, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027842ec, &NavMoveTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
