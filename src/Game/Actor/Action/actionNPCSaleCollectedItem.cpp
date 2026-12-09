// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSaleCollectedItem.h"

namespace uking::action {

void NPCSaleCollectedItem::loadParams_() { getDynamicParam(&mTableName_d, "TableName"); }

bool NPCSaleCollectedItem::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489de0u, 0x10489de4u, 0x10085720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085700u>>(type);
}

BOTW_EXPORT(0x0231ef9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231f318, &NPCSaleCollectedItem::loadParams_);
BOTW_EXPORT(0x0231f900, &NPCSaleCollectedItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
