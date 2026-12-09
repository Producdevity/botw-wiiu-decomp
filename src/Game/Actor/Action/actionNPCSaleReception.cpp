// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSaleReception.h"

namespace uking::action {

void NPCSaleReception::loadParams_() { getDynamicParam(&mTableName_d, "TableName"); }

bool NPCSaleReception::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489df0u, 0x10489df4u, 0x10085a20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085a10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085a00u>>(type);
}

BOTW_EXPORT(0x02320524, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023208bc, &NPCSaleReception::loadParams_);
BOTW_EXPORT(0x02320ea8, &NPCSaleReception::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
