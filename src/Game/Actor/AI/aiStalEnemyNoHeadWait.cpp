// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalEnemyNoHeadWait.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

bool isChildFinishedOrFailed(const ksys::act::ai::ActionBase* child) {
    return virtualCall<u32>(child, 0x0Cu, 4u) != 0u || virtualCall<u32>(child, 0x0Cu, 3u) != 0u;
}

bool isChildAnyDone(const ksys::act::ai::ActionBase* child) {
    return virtualCall<u32>(child, 0x0Cu, 5u) != 0u || isChildFinishedOrFailed(child);
}

void setTargetPosParam(ksys::act::ai::ActionBase* child, void* target_pos) {
    botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
    setter->delta = 0;
    setter->index = -1;
    setter->fn_or_vptr_off = 0x028ef2f8u;
    botw::GuestLocal<sead::SafeString> key(botw::global_ptr_at<const char, 0x1015d198u>());
    child->setDynamicParamImpl<0x028ef82cu>(target_pos, key.ptr(), setter.ptr());
}

} // namespace

void StalEnemyNoHeadWait::calc_() {
    auto* child = vcallGetCurrentChild();

    if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015d1a4u>())) {
        if (fieldAt<u8>(rawPtr(mIsExistLivingHead_d), 0x0u) == 0u && isChildAnyDone(child)) {
            botw::abi::call<void>(0x028ee668u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        if (fieldAt<u8>(rawPtr(mIsExistActiveActor_d), 0x0u) == 0u && isChildAnyDone(child)) {
            botw::abi::call<void>(0x028ee558u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        if (isChildFinishedOrFailed(child)) {
            botw::abi::call<void>(0x028ee4b0u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        setTargetPosParam(child, rawPtr(mTargetPos_d));
        botw::abi::call<void>(0x028ee6c0u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015d1b4u>())) {
        botw::GuestLocal<u8> active_val(fieldAt<u8>(rawPtr(mIsExistActiveActor_d), 0x0u));
        botw::GuestLocal<ksys::act::ai::GhsPmf> setter;
        setter->delta = 0;
        setter->index = -1;
        setter->fn_or_vptr_off = 0x028ef360u;
        botw::GuestLocal<sead::SafeString> key(botw::global_ptr_at<const char, 0x1015d1c4u>());
        child->setDynamicParamImpl<0x028ef978u>(active_val.ptr(), key.ptr(), setter.ptr());

        if (fieldAt<u8>(rawPtr(mIsExistLivingHead_d), 0x0u) == 0u && isChildAnyDone(child)) {
            botw::abi::call<void>(0x028ee668u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        if (fieldAt<u8>(rawPtr(mIsExistActiveActor_d), 0x0u) != 0u && isChildAnyDone(child)) {
            botw::abi::call<void>(0x028ee4b0u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        if (isChildFinishedOrFailed(child)) {
            botw::abi::call<void>(0x028ee558u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        setTargetPosParam(child, rawPtr(mTargetPos_d));
        botw::abi::call<void>(0x028ee6c0u, this);
        return;
    }

    if (aiIsCurrentChildRaw(this, botw::global_ptr_at<const char, 0x1015d1d0u>())) {
        if (fieldAt<u8>(rawPtr(mIsExistActiveActor_d), 0x0u) != 0u) {
            botw::abi::call<void>(0x028ee4b0u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        if (fieldAt<u8>(rawPtr(mIsExistLivingHead_d), 0x0u) != 0u) {
            botw::abi::call<void>(0x028ee558u, this);
            botw::abi::call<void>(0x028ee6c0u, this);
            return;
        }
        if (isChildFinishedOrFailed(child)) {
            botw::abi::call<void>(0x028ee668u, this);
        }
    }

    botw::abi::call<void>(0x028ee6c0u, this);
}

bool StalEnemyNoHeadWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc2cu, 0x1048dc28u, 0x1015d110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015d100u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015d0f0u>>(type);
}

bool StalEnemyNoHeadWait::init_(sead::Heap* heap) { return true; }

void StalEnemyNoHeadWait::leave_() {}

void StalEnemyNoHeadWait::loadParams_() {
    getStaticParam(&mRebootDistance_s, "RebootDistance");
    getStaticParam(&mRebootTimer_s, "RebootTimer");
    getDynamicParam(&mIsExistLivingHead_d, "IsExistLivingHead");
    getDynamicParam(&mIsExistActiveActor_d, "IsExistActiveActor");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x028ee848, &StalEnemyNoHeadWait::calc_);
BOTW_EXPORT(0x028efb0c, &StalEnemyNoHeadWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028ee454, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028ee4a8, &StalEnemyNoHeadWait::init_);
BOTW_EXPORT(0x028eee50, &StalEnemyNoHeadWait::leave_);
BOTW_EXPORT(0x028eee54, &StalEnemyNoHeadWait::loadParams_);

} // namespace uking::ai
