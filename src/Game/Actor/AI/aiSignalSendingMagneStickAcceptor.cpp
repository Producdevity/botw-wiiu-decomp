// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSignalSendingMagneStickAcceptor.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool SignalSendingMagneStickAcceptor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da60u, 0x1048da64u, 0x1015302cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015301cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015300cu>>(type);
}

bool SignalSendingMagneStickAcceptor::init_(sead::Heap* heap) { return true; }

void SignalSendingMagneStickAcceptor::leave_() {}

void SignalSendingMagneStickAcceptor::loadParams_() {
    getMapUnitParam(&mMagneStickMaxSearchDistance_m, "MagneStickMaxSearchDistance");
}

BOTW_EXPORT(0x028a1934, &SignalSendingMagneStickAcceptor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028a1398, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028a13ec, &SignalSendingMagneStickAcceptor::init_);
BOTW_EXPORT(0x028a1808, &SignalSendingMagneStickAcceptor::leave_);
BOTW_EXPORT(0x028a180c, &SignalSendingMagneStickAcceptor::loadParams_);

BOTW_EXPORT(0x028a132c, (&constructAiZero<SignalSendingMagneStickAcceptor, kAiCtor, 0x10153088u>));

} // namespace uking::ai
