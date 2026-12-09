// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLinkTagCheck.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool LinkTagCheck::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca58u, 0x1048ca5cu, 0x1011fd00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011fcf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011fce0u>>(type);
}

bool LinkTagCheck::init_(sead::Heap* heap) { return true; }

void LinkTagCheck::leave_() {}

void LinkTagCheck::loadParams_() {
    getStaticParam(&mSignalType_s, "SignalType");
    getStaticParam(&mSetEnableJobTimerTiming_s, "SetEnableJobTimerTiming");
    getStaticParam(&mIsNotConnectOn_s, "IsNotConnectOn");
    getStaticParam(&mIsCheckChildEnd_s, "IsCheckChildEnd");
}

BOTW_EXPORT(0x02730d20, &LinkTagCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02730ddc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0273075c, &LinkTagCheck::init_);
BOTW_EXPORT(0x02730b94, &LinkTagCheck::leave_);
BOTW_EXPORT(0x02730b98, &LinkTagCheck::loadParams_);

BOTW_EXPORT(0x027306cc, (&constructAiZero<LinkTagCheck, kAiCtor, 0x1011fd8cu>));

} // namespace uking::ai
