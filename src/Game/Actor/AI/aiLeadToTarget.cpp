// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLeadToTarget.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool LeadToTarget::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c928u, 0x1048c92cu, 0x1011e8fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011e8ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011e8dcu>>(type);
}

void LeadToTarget::loadParams_() {
    if (getStaticParam(&mSuccessRadius_s, "SuccessRadius")) {
        const f32 r = *mSuccessRadius_s;
        mSuccessRadiusSq = r * r;
    }
    if (getStaticParam(&mWaitDistance_s, "WaitDistance")) {
        const f32 d = *mWaitDistance_s;
        mWaitDistanceSq = d * d;
    }
    if (getStaticParam(&mResumeLeadDistance_s, "ResumeLeadDistance")) {
        const f32 d = *mResumeLeadDistance_s;
        mResumeLeadDistanceSq = d * d;
    }
    if (getStaticParam(&mOkPathFailRange_s, "OkPathFailRange")) {
        const f32 r = *mOkPathFailRange_s;
        mOkPathFailRangeSq = r * r;
    }
    getStaticParam(&mDontWaitIfLeaderIsAhead_s, "DontWaitIfLeaderIsAhead");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mLeaderActor_d, "LeaderActor");
    getStaticParam(&mWaitFramesAfterArrive_s, "WaitFramesAfterArrive");
}

bool LeadToTarget::init_(sead::Heap* heap) { return true; }

void LeadToTarget::calc_() {
    botw::GuestLocal<sead::SafeString> wait_key(sead::SafeString::fromGuestAddr(0x1011e978u));
    if (botw::abi::call<bool>(kAiIsCurrentChild, this, wait_key.ptr())) {
        if (void* actor_sub = virtualCall<void*>(rawPtr(mActor), 0xe8u, 44u)) {
            void* lock_ptr = &fieldAt<u8>(actor_sub, 0x198u);
            botw::abi::call<void>(0x030bb668u, lock_ptr);
            const u8 sub_state = fieldAt<u8>(actor_sub, 0x248u);
            botw::abi::call<void>(0x030bb69cu, lock_ptr);
            if (sub_state == 3u && botw::abi::call<u32>(0x02729cf0u, this) == 0u) {
                setFailed();
                return;
            }
        }

        if (mArrived != 0u) {
            botw::abi::call<void>(0x037924b4u, &mWaitTimer);
            if (static_cast<f32>(mWaitTimer) >
                static_cast<f32>(botw::global_at<be<f32>, 0x1011e974u>())) {
                return;
            }
            setFinished();
            return;
        }

        if (!callVirtual<bool>(0x2cu) && !callVirtual<bool>(0x24u)) {
            if (botw::abi::call<u32>(0x02729d68u, this) != 0u ||
                (fieldAt<u8>(rawPtr(mDontWaitIfLeaderIsAhead_s), 0x0u) != 0u &&
                 botw::abi::call<u32>(0x02729f40u, this, 1u) != 0u)) {
                botw::abi::call<void>(0x02729af0u, this);
            }
        }
    } else if (botw::abi::call<u32>(0x0272a138u, this) != 0u) {
        if (botw::abi::call<u32>(0x0272a1d0u, this) == 0u) {
            if (botw::abi::call<u32>(0x0272a47cu, this) != 0u) {
                botw::abi::call<void>(0x0272a4f4u, this);
                mArrived = 1u;
                botw::abi::call<void>(0x0272a3a8u, this);
            }
        } else if (fieldAt<u8>(rawPtr(mDontWaitIfLeaderIsAhead_s), 0x0u) == 0u ||
                   botw::abi::call<u32>(0x02729f40u, this, 0u) == 0u) {
            botw::abi::call<void>(0x0272a3a8u, this);
        }
    }

    auto* child = vcallGetCurrentChild();
    if (!child->callVirtual<bool>(0x2cu) && !child->callVirtual<bool>(0x24u))
        return;
    if (botw::abi::call<u32>(0x0272a138u, this) == 0u)
        return;
    if (callVirtual<bool>(0x2cu) || callVirtual<bool>(0x24u))
        return;

    if (!child->callVirtual<bool>(0x2cu)) {
        if (!child->callVirtual<bool>(0x24u))
            return;
        if (botw::abi::call<u32>(0x02729cf0u, this) == 0u) {
            setFailed();
            botw::abi::call<void>(0x0272a3a8u, this);
            return;
        }
    }

    botw::abi::call<void>(0x0272a4f4u, this);
    mArrived = 1u;
    botw::abi::call<void>(0x0272a3a8u, this);
}

void LeadToTarget::leave_() {}

BOTW_EXPORT(0x0272b1b0, &LeadToTarget::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272a87c, &LeadToTarget::loadParams_);

BOTW_EXPORT(0x02729a94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02729ae8, &LeadToTarget::init_);
BOTW_EXPORT(0x0272a508, &LeadToTarget::calc_);
BOTW_EXPORT(0x0272a878, &LeadToTarget::leave_);

} // namespace uking::ai
