// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetLinkTagBasic.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetLinkTagBasic::loadParams_() { getStaticParam(&mIsOn_s, "IsOn"); }

bool SetLinkTagBasic::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a51cu, 0x1048a520u, 0x1009bb08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009baf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009bae8u>>(type);
}

BOTW_EXPORT(0x023a7188, &constructAction<SetLinkTagBasic, 0x1009bb28u>);
BOTW_EXPORT(0x023a71f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a72b0, &SetLinkTagBasic::loadParams_);
BOTW_EXPORT(0x023a73d0, &SetLinkTagBasic::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
