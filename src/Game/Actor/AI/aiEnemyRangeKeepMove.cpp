// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEnemyRangeKeepMove.h"

#include <algorithm>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

using PosCheckerTypeNode = sead::RuntimeTypeInfo::TypeNode<0x104877e8u, 0x104877e4u, 0x100efc98u>;
using VelRotCheckerTypeNode =
    sead::RuntimeTypeInfo::TypeNode<0x1048b3d0u, 0x1048b3d4u, 0x100efcf8u>;

void startRangeTimer(EnemyRangeKeepMove::RangeTimer& timer) {
    u32 time = static_cast<u32>(static_cast<s32>(timer.min));
    const u32 max = static_cast<u32>(static_cast<s32>(timer.max));
    if (time != max)
        time += globalRandom()->getU32(max - time);
    timer.value = static_cast<f32>(static_cast<s32>(time));
}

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

bool EnemyRangeKeepMove::init_(sead::Heap* heap) {
    const f32 init_threshold = detail::readGlobal<f32>(0x100efd4cu);
    if (static_cast<s32>(*rawPtr(mPosVibrateFrame_s)) > 0) {
        mPosVibrateChecker = nullptr;
        auto* slot = static_cast<gptr<void>*>(rawPtr(mRefPosVibrateCheckerForAI_a));
        if (slot == nullptr)
            return false;
        void* obj = rawPtr(*slot);
        if (obj == nullptr) {
            obj = botw::abi::call<void*>(0x0308e5a0u, 0xb0u, heap, 4u);
            if (obj == nullptr)
                return false;
            detail::writeField<u32>(obj, 0x00, 0x100efcb8u);
            void* inner = detail::fieldPtr(obj, 0x04);
            botw::abi::call<void>(0x0420cbd8u, inner, 10u, 0xcu, 0x025db3f4u);
            detail::writeField<u8>(inner, 0x8c, 0u);
            detail::writeField<u32>(inner, 0x7c, 0u);
            const u32 v50 = detail::readGlobal<u32>(0x100efd50u);
            detail::writeField<u32>(inner, 0x78, v50);
            detail::writeField<u32>(inner, 0x80, detail::readGlobal<u32>(0x100efd48u));
            detail::writeField<u32>(inner, 0x84, detail::readGlobal<u32>(0x100efd54u));
            detail::writeField<u32>(inner, 0x88, v50);
            void* vec_pair = detail::fieldPtr(inner, 0x90);
            const u32 v58 = detail::readGlobal<u32>(0x100efd58u);
            const u32 v5c = detail::readGlobal<u32>(0x100efd5cu);
            detail::writeField<u32>(vec_pair, 0x0c, v5c);
            detail::writeField<u32>(vec_pair, 0x00, v58);
            detail::writeField<u32>(vec_pair, 0x10, v5c);
            detail::writeField<u32>(vec_pair, 0x14, v5c);
            detail::writeField<u32>(vec_pair, 0x04, v58);
            detail::writeField<u32>(vec_pair, 0x08, v58);
            detail::writeField<u32>(obj, 0xac, 1u);
            detail::writeField<u32>(obj, 0x00, 0x100efcd8u);
            *slot = obj;
            mPosVibrateChecker = slot;
        } else {
            void* casted = dynamicCast<PosCheckerTypeNode>(obj, 0u);
            if (casted == nullptr)
                return false;
            fieldAt<be<s32>>(casted, 0xacu) = static_cast<s32>(fieldAt<be<s32>>(casted, 0xacu)) + 1;
            mPosVibrateChecker = slot;
        }

        void* pos_obj = dynamicCast<PosCheckerTypeNode>(rawPtr(*rawPtr(mPosVibrateChecker)), 0u);
        void* pos_inner = pos_obj ? detail::fieldPtr(pos_obj, 0x04) : nullptr;
        detail::writeField<u32>(pos_inner, 0x84, detail::readGlobal<u32>(0x100efd4cu));

        void* pos_obj2 = dynamicCast<PosCheckerTypeNode>(rawPtr(*rawPtr(mPosVibrateChecker)), 0u);
        void* pos_inner2 = pos_obj2 ? detail::fieldPtr(pos_obj2, 0x04) : nullptr;
        const f32 frames = static_cast<f32>(static_cast<s32>(*rawPtr(mPosVibrateFrame_s)));
        if (frames > detail::readGlobal<f32>(0x100efd48u))
            detail::writeField<f32>(pos_inner2, 0x88, frames);
    }

    if (static_cast<s32>(*rawPtr(mRotVelVibrateFrame_s)) > 0) {
        mVelRotVibrateChecker = nullptr;
        auto* slot = static_cast<gptr<void>*>(rawPtr(mRefVelRotVibrateCheckerforAI_a));
        if (slot == nullptr)
            return false;
        void* obj = rawPtr(*slot);
        if (obj == nullptr) {
            obj = botw::abi::call<void*>(0x0308e5a0u, 0x1cu, heap, 4u);
            if (obj == nullptr)
                return false;
            detail::writeField<u32>(obj, 0x00, 0x100efd08u);
            void* inner = detail::fieldPtr(obj, 0x04);
            detail::writeField<u8>(inner, 0x10, 0u);
            detail::writeField<u32>(inner, 0x08, 5u);
            detail::writeField<u32>(inner, 0x0c, 5u);
            const u32 v68 = detail::readGlobal<u32>(0x100efd68u);
            detail::writeField<u32>(inner, 0x04, v68);
            detail::writeField<u32>(inner, 0x00, v68);
            detail::writeField<u32>(obj, 0x18, 1u);
            detail::writeField<u32>(obj, 0x00, 0x100efd28u);
            *slot = obj;
            mVelRotVibrateChecker = slot;
        } else {
            void* casted = dynamicCast<VelRotCheckerTypeNode>(obj, 0u);
            if (casted == nullptr)
                return false;
            fieldAt<be<s32>>(casted, 0x18u) = static_cast<s32>(fieldAt<be<s32>>(casted, 0x18u)) + 1;
            mVelRotVibrateChecker = slot;
        }

        void* rot_obj =
            dynamicCast<VelRotCheckerTypeNode>(rawPtr(*rawPtr(mVelRotVibrateChecker)), 0u);
        void* rot_inner = rot_obj ? detail::fieldPtr(rot_obj, 0x04) : nullptr;
        botw::abi::call<void>(0x02b52dfcu, rot_inner,
                              static_cast<s32>(*rawPtr(mRotVelVibrateFrame_s)), init_threshold);
    }

    return true;
}

void EnemyRangeKeepMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlagA1 = 0u;

    const s32 leave_min = static_cast<s32>(*rawPtr(mLeaveTimerMin_s));
    mLeaveTimer.min = leave_min;
    mLeaveTimer.max = leave_min;

    const s32 back_max = static_cast<s32>(*rawPtr(mBackTimeMax_s));
    const s32 back_min = static_cast<s32>(*rawPtr(mBackTimeMin_s));
    mBackTimer.min = std::min(back_min, back_max);
    mBackTimer.max = std::max(back_min, back_max);

    mSideTimer.min = 10;
    mSideTimer.max = 30;

    startRangeTimer(mLeaveTimer);
    startRangeTimer(mBackTimer);
    startRangeTimer(mSideTimer);

    botw::abi::call<void>(0x025d8af0u, this);
    mFlagA0 = 0u;
    if (botw::abi::call<u32>(0x025d8d40u, this) != 0u) {
        botw::abi::call<void>(0x025d8e80u, this);
        return;
    }

    if (botw::abi::call<u32>(0x025d8f40u, this) != 0u &&
        botw::abi::call<u32>(0x025d9080u, this) == 0u) {
        botw::abi::call<void>(0x025d91a0u, this);
        return;
    }

    const s32 state = botw::abi::call<s32>(0x025d8580u, this);
    if (state == -5) {
        mFlagA1 = 1u;
        botw::abi::call<void>(0x025d91a0u, this);
        return;
    }
    if (state == 0) {
        botw::abi::call<void>(0x025d940cu, this);
        return;
    }
    botw::abi::call<void>(0x025d930cu, this);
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

BOTW_EXPORT(0x025d7ca0, &EnemyRangeKeepMove::init_);
BOTW_EXPORT(0x025d9580, &EnemyRangeKeepMove::enter_);
BOTW_EXPORT(0x025daecc, &EnemyRangeKeepMove::loadParams_);
BOTW_EXPORT(0x025daec8, &EnemyRangeKeepMove::leave_);
BOTW_EXPORT(0x025db8cc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025dbba4, &EnemyRangeKeepMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025dbcc8, &EnemyRangeKeepMove::destroy);
BOTW_EXPORT(0x02699bb4, &EnemyRangeKeepMove::isChangeable);

} // namespace uking::ai
