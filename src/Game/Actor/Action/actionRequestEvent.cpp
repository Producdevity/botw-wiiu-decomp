// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRequestEvent.h"

namespace uking::action {

bool RequestEvent::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a2e0u, 0x1048a2e4u, 0x10094c84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10094c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10094bfcu>>(type);
}

bool RequestEvent::init_(sead::Heap* heap) { return true; }

void RequestEvent::leave_() {}

void RequestEvent::loadParams_() {
    getStaticParam(&mIsSelfEvent_s, "IsSelfEvent");
    getStaticParam(&mIsAddEntrySelfName_s, "IsAddEntrySelfName");
    getStaticParam(&mIsLoadEvent_s, "IsLoadEvent");
    getStaticParam(&mIsPauseOtherActors_s, "IsPauseOtherActors");
    getStaticParam(&mIsWaitRun_s, "IsWaitRun");
    getStaticParam(&mEventName_s, "EventName");
    getStaticParam(&mEntryPointName_s, "EntryPointName");
}

void RequestEvent::calc_() {}

BOTW_EXPORT(0x0238550c, &RequestEvent::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02384684, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023855c8, &RequestEvent::init_);
BOTW_EXPORT(0x02384a2c, &RequestEvent::leave_);
BOTW_EXPORT(0x02384a30, &RequestEvent::loadParams_);

BOTW_EXPORT(0x02384a28, &RequestEvent::calc_);

} // namespace uking::action
