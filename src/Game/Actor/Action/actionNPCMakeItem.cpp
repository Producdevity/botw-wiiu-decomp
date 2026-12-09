// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCMakeItem.h"

namespace uking::action {

void NPCMakeItem::loadParams_() {
    getDynamicParam(&mShopType_d, "ShopType");
    getDynamicParam(&mIncludePorch_d, "IncludePorch");
}

bool NPCMakeItem::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489d68u, 0x10489d6cu, 0x100844e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100844d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100844c4u>>(type);
}

bool NPCMakeItem::init_(sead::Heap* heap) { return true; }

void NPCMakeItem::leave_() {}

BOTW_EXPORT(0x0231a124, &NPCMakeItem::loadParams_);

BOTW_EXPORT(0x02319ed0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0231aa00, &NPCMakeItem::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0231aabc, &NPCMakeItem::init_);
BOTW_EXPORT(0x0231aac4, &NPCMakeItem::leave_);

} // namespace uking::action
