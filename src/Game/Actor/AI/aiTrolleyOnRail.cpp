// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTrolleyOnRail.h"

namespace uking::ai {

void TrolleyOnRail::loadParams_() {
    getDynamicParam(&mRailDist_d, "RailDist");
    getDynamicParam(&mVelocityReduce_d, "VelocityReduce");
    getDynamicParam(&mRailPos_d, "RailPos");
    getDynamicParam(&mRailDir_d, "RailDir");
}

bool TrolleyOnRail::init_(sead::Heap* heap) { return true; }

bool TrolleyOnRail::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e0dcu, 0x1048e0d8u, 0x1016c124u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016c114u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016c104u>>(type);
}

BOTW_EXPORT(0x02941230, &TrolleyOnRail::loadParams_);

BOTW_EXPORT(0x0294084c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029408a0, &TrolleyOnRail::init_);
BOTW_EXPORT(0x02941bb4, &TrolleyOnRail::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
