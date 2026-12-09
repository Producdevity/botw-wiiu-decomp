// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToAnchorGimmickReset.h"

namespace uking::action {

bool WarpPlayerToAnchorGimmickReset::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aebcu, 0x1048aec0u, 0x100b943cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b942cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b941cu>>(type);
}

void WarpPlayerToAnchorGimmickReset::leave_() {}

void WarpPlayerToAnchorGimmickReset::loadParams_() {
    getStaticParam(&mWaitFrameAfterReset_s, "WaitFrameAfterReset");
    getMapUnitParam(&mAnchorName_m, "AnchorName");
    getMapUnitParam(&mAnchorUniqueName_m, "AnchorUniqueName");
}

BOTW_EXPORT(0x02451ffc, &WarpPlayerToAnchorGimmickReset::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024515f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02451c9c, &WarpPlayerToAnchorGimmickReset::leave_);
BOTW_EXPORT(0x02451ca0, &WarpPlayerToAnchorGimmickReset::loadParams_);

} // namespace uking::action
