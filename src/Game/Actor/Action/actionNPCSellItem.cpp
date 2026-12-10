// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCSellItem.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NPCSellItem::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e08u, 0x10489e0cu, 0x10085e54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10085e44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10085e34u>>(type);
}

bool NPCSellItem::oneShot_() {
    botw::abi::call<void>(0x03075d40u, this);
    return true;
}

BOTW_EXPORT(0x0232192c, &NPCSellItem::oneShot_);
BOTW_EXPORT(0x02321874, &constructAction<NPCSellItem, 0x10085e78u>);
BOTW_EXPORT(0x023218d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02321c14, &NPCSellItem::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
