// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyGrabbedByMagnet.h"

namespace uking::ai {

void TrolleyGrabbedByMagnet::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

bool TrolleyGrabbedByMagnet::init_(sead::Heap* heap) { return true; }

bool TrolleyGrabbedByMagnet::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0d4u, 0x1048e0d0u, 0x1016bfa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016bf94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016bf84u>>(type);
}

BOTW_EXPORT(0x0293fecc, &TrolleyGrabbedByMagnet::loadParams_);

BOTW_EXPORT(0x0293f95c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0293f9b0, &TrolleyGrabbedByMagnet::init_);
BOTW_EXPORT(0x029406e8, &TrolleyGrabbedByMagnet::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
