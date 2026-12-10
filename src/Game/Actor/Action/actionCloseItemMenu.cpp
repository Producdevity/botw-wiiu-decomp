// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCloseItemMenu.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CloseItemMenu::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cd0u, 0x10487cd4u, 0x1002c9ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002c9dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002c9ccu>>(type);
}

bool CloseItemMenu::oneShot_() {
    botw::abi::call<void>(0x0307d9d8u, this);
    return true;
}

BOTW_EXPORT(0x02146550, &CloseItemMenu::oneShot_);
BOTW_EXPORT(0x02146498, &constructAction<CloseItemMenu, 0x1002ca10u>);
BOTW_EXPORT(0x021464fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02146838, &CloseItemMenu::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
