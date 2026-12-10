// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCBuyItem.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCBuyItem::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c98u, 0x10489c9cu, 0x10081ef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10081ed0u>>(type);
}

bool NPCBuyItem::oneShot_() {
    botw::abi::call<void>(0x03075d54u, this);
    return true;
}

BOTW_EXPORT(0x0230e7a4, &NPCBuyItem::oneShot_);
BOTW_EXPORT(0x0230e6ec, &constructAction<NPCBuyItem, 0x10081f14u>);
BOTW_EXPORT(0x0230e750, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230ea8c, &NPCBuyItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
