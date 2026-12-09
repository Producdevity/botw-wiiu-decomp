// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenEnduranceFloorNumber.h"

namespace uking::action {

void OpenEnduranceFloorNumber::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
    getDynamicParam(&mGameDataIntFloorNum_d, "GameDataIntFloorNum");
}

bool OpenEnduranceFloorNumber::init_(sead::Heap* heap) { return true; }

void OpenEnduranceFloorNumber::leave_() {}

bool OpenEnduranceFloorNumber::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fe4u, 0x10489fe8u, 0x1008bd24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008bd14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008bd04u>>(type);
}

BOTW_EXPORT(0x0234af90, &OpenEnduranceFloorNumber::loadParams_);

BOTW_EXPORT(0x0234abd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234ac24, &OpenEnduranceFloorNumber::init_);
BOTW_EXPORT(0x0234af8c, &OpenEnduranceFloorNumber::leave_);
BOTW_EXPORT(0x0234b9bc, &OpenEnduranceFloorNumber::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
