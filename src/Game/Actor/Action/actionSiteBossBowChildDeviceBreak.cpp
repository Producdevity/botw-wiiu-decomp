// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowChildDeviceBreak.h"

namespace uking::action {

bool SiteBossBowChildDeviceBreak::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6c0u, 0x1048a6bcu, 0x100a04dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a04ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a04bcu>>(type);
}

bool SiteBossBowChildDeviceBreak::init_(sead::Heap* heap) { return true; }

void SiteBossBowChildDeviceBreak::leave_() {}

void SiteBossBowChildDeviceBreak::loadParams_() {
    getStaticParam(&mReactionTime_s, "ReactionTime");
    getStaticParam(&mIsDelete_s, "IsDelete");
}

BOTW_EXPORT(0x023be9c0, &SiteBossBowChildDeviceBreak::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023be594, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023be5e8, &SiteBossBowChildDeviceBreak::init_);
BOTW_EXPORT(0x023be854, &SiteBossBowChildDeviceBreak::leave_);
BOTW_EXPORT(0x023be858, &SiteBossBowChildDeviceBreak::loadParams_);

} // namespace uking::action
