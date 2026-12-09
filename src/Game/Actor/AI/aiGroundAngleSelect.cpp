// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGroundAngleSelect.h"

namespace uking::ai {

bool GroundAngleSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c30cu, 0x1048c310u, 0x101054fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101054ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101054dcu>>(type);
}

bool GroundAngleSelect::init_(sead::Heap* heap) { return true; }

void GroundAngleSelect::leave_() {}

void GroundAngleSelect::loadParams_() {
    getStaticParam(&mSlopeAngle_s, "SlopeAngle");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
    getStaticParam(&mIsCheckActorMtx_s, "IsCheckActorMtx");
}

BOTW_EXPORT(0x02670370, &GroundAngleSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0266ff50, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0266ffa4, &GroundAngleSelect::init_);
BOTW_EXPORT(0x02670208, &GroundAngleSelect::leave_);
BOTW_EXPORT(0x0267020c, &GroundAngleSelect::loadParams_);

} // namespace uking::ai
