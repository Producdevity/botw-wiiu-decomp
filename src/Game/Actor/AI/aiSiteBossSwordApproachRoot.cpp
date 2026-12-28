// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSwordApproachRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionCommon.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

bool checkAiState(ksys::act::ai::Ai* self, u32 str_addr) {
    botw::GuestLocal<sead::SafeString> state_name(sead::SafeString::fromGuestAddr(str_addr));
    return botw::abi::call<u32>(0x037b82e8u, self, state_name.ptr()) != 0u;
}

bool isChildFinishedOrFailed(const ksys::act::ai::ActionBase* child) {
    return child->callVirtual<u32>(0x2cu) != 0u || child->callVirtual<u32>(0x24u) != 0u;
}

} // namespace

void SiteBossSwordApproachRoot::loadParams_() {
    getStaticParam(&mKeepDistance_s, "KeepDistance");
    getStaticParam(&mMoveWidth_s, "MoveWidth");
    getStaticParam(&mBaseOffsetY_s, "BaseOffsetY");
    getStaticParam(&mPredictMoveFrame_s, "PredictMoveFrame");
    getStaticParam(&mIsCloseMove_s, "IsCloseMove");
    getStaticParam(&mIsPlayRunStartAS_s, "IsPlayRunStartAS");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mOldTargetPos_d, "OldTargetPos");
}

bool SiteBossSwordApproachRoot::init_(sead::Heap* heap) { return true; }

void SiteBossSwordApproachRoot::calc_() {
    if (!vcallGetCurrentChild()) {
        setFailed();
        return;
    }

    if (checkAiState(this, 0x1015a174u)) {
        if (!isChildFinishedOrFailed(vcallGetCurrentChild()))
            return;

        const u32 val_1015a144 = detail::readGlobal<u32>(0x1015a144u);
        const u32 val_1015a0c0 = detail::readGlobal<u32>(0x1015a0c0u);
        detail::writeField<u32>(this, 0x44, val_1015a144);
        detail::writeField<u32>(this, 0x48, val_1015a0c0);
        detail::writeField<u32>(this, 0x50, val_1015a144);
        detail::writeField<u32>(this, 0x40, val_1015a144);

        if (callVirtual<u32>(0x11cu) == 0u)
            mFlag54 = 1u;

        if (botw::abi::call<u32>(0x02b62774u) == 0u)
            callVirtual<void>(0x12cu);
        else
            callVirtual<void>(0x134u);
        return;
    }

    if (checkAiState(this, 0x1015a16cu)) {
        botw::abi::call<void>(0x029508d8u, detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x02b62774u) != 0u) {
            callVirtual<void>(0x134u);
            return;
        }

        if (static_cast<f32>(mVec40.x) >
            static_cast<f32>(mTimer50) + detail::readGlobal<f32>(0x1015a168u)) {
            detail::writeField<u32>(this, 0x50, detail::readField<u32>(this, 0x40));
            if (callVirtual<u32>(0x11cu) == 0u)
                mFlag54 = 1u;

            ksys::act::ai::ActionBase* child = vcallGetCurrentChild();
            botw::GuestLocal<sead::SafeString> key_vec(
                sead::SafeString::fromGuestAddr(0x1015a184u));
            botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
            setter->delta = 0;
            setter->index = -1;
            setter->fn_or_vptr_off = 0x028dcbe8u;
            child->setDynamicParamImpl<0x028dcf20u>(&mPoints58[2], key_vec.ptr(), setter.ptr());
        }

        if (isChildFinishedOrFailed(vcallGetCurrentChild())) {
            if (mFlag54 != 0u)
                setFailed();
            else
                setFinished();
        }
        botw::abi::call<void>(0x037924b4u, &mVec40);
        return;
    }

    if (checkAiState(this, 0x1015a190u)) {
        botw::abi::call<void>(0x029508d8u, detail::ptrOf(mActor));
        if (botw::abi::call<u32>(0x02b62774u) == 0u) {
            callVirtual<void>(0x12cu);
            return;
        }
        if (isChildFinishedOrFailed(vcallGetCurrentChild()))
            setFinished();
    }

    botw::abi::call<void>(0x037924b4u, &mVec40);
}

bool SiteBossSwordApproachRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d350u, 0x1048d354u, 0x1015a0e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015a0d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015a0c4u>>(type);
}

bool SiteBossSwordApproachRoot::isChangeable() const { return true; }

BOTW_EXPORT(0x028dacac, &SiteBossSwordApproachRoot::loadParams_);

BOTW_EXPORT(0x028da320, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028da54c, &SiteBossSwordApproachRoot::init_);
BOTW_EXPORT(0x028da730, &SiteBossSwordApproachRoot::calc_);
BOTW_EXPORT(0x028dd06c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028dd0b4, &SiteBossSwordApproachRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x028dd170, &SiteBossSwordApproachRoot::isChangeable);

} // namespace uking::ai
