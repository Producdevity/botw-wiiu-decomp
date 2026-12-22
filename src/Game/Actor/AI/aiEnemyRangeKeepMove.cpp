// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRangeKeepMove.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using PosCheckerTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104877e8u, 0x104877e4u, 0x100efc98u>;
using VelRotCheckerTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048b3d0u, 0x1048b3d4u, 0x100efcf8u>;

template <typename Node> void releaseSharedChecker(gptr<gptr<void>>& slot, u32 ref_offset) {
    auto* var_ptr = rawPtr(slot);
    if (!var_ptr)
        return;

    if (void* obj = dynamicCast<Node>(rawPtr(*var_ptr), 0u)) {
        auto& ref_count = fieldAt<be<s32>>(obj, ref_offset);
        if (static_cast<s32>(ref_count) > 0) {
            const s32 next = static_cast<s32>(ref_count) - 1;
            ref_count = next;
            if (next <= 0) {
                *var_ptr = nullptr;
                virtualCall<void>(obj, 0u, 2u, 3u);
            }
        }
    }
    slot = nullptr;
}

} // namespace

void EnemyRangeKeepMove::destroy(EnemyRangeKeepMove* self, u32 flags) {
    if (!self)
        return;
    releaseSharedChecker<VelRotCheckerTypeNode>(self->mVelRotVibrateChecker, 0x18u);
    releaseSharedChecker<PosCheckerTypeNode>(self->mPosVibrateChecker, 0xacu);
    botw::abi::call<void>(kAiDtor, self, 0u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

void EnemyRangeKeepMove::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBackTimeMin_s, "BackTimeMin");
    getStaticParam(&mBackTimeMax_s, "BackTimeMax");
    getStaticParam(&mLeaveTimerMin_s, "LeaveTimerMin");
    getStaticParam(&mLeaveTimerMax_s, "LeaveTimerMax");
    getStaticParam(&mPosVibrateFrame_s, "PosVibrateFrame");
    getStaticParam(&mRotVelVibrateFrame_s, "RotVelVibrateFrame");
    getStaticParam(&mCloseDist_s, "CloseDist");
    getStaticParam(&mFarDist_s, "FarDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getStaticParam(&mSpaceAngle_s, "SpaceAngle");
    getStaticParam(&mNoMoveDist_s, "NoMoveDist");
    getStaticParam(&mIsCheckBack_s, "IsCheckBack");
    getStaticParam(&mIsCheckReachable_s, "IsCheckReachable");
    getAITreeVariable(&mRefPosVibrateCheckerForAI_a, "RefPosVibrateCheckerForAI");
    getAITreeVariable(&mRefVelRotVibrateCheckerforAI_a, "RefVelRotVibrateCheckerforAI");
}

void EnemyRangeKeepMove::leave_() {}

bool EnemyRangeKeepMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b3d8u, 0x1048b3dcu, 0x100efc88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100efc78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100efc68u>>(type);
}

bool EnemyRangeKeepMove::isChangeable() const { return forwardChildBool<0x34u>(this); }

BOTW_EXPORT(0x025daecc, &EnemyRangeKeepMove::loadParams_);
BOTW_EXPORT(0x025daec8, &EnemyRangeKeepMove::leave_);
BOTW_EXPORT(0x025db8cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025dbba4, &EnemyRangeKeepMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025dbcc8, &EnemyRangeKeepMove::destroy);
BOTW_EXPORT(0x02699bb4, &EnemyRangeKeepMove::isChangeable);

} // namespace uking::ai
