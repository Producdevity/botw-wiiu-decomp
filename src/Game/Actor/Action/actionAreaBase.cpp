// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaBase.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AreaBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048762cu, 0x10487630u, 0x1001bae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001bad4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001bac4u>>(type);
}

void AreaBase::loadParams_() { getMapUnitParam(&mEnableCharacterOn_m, "EnableCharacterOn"); }

void AreaBase::calc_() { botw::abi::tail_call<void>(0x020dd544u, this); }

BOTW_EXPORT(0x020dd5f0, &AreaBase::calc_);
BOTW_EXPORT(0x020dd724, &AreaBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020dd7e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020dd5f4, &AreaBase::loadParams_);

BOTW_EXPORT(0x020dd4d8, &constructAction<AreaBase, 0x1001bb30u>);

} // namespace uking::action
