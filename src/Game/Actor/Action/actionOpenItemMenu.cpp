// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenItemMenu.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool OpenItemMenu::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a00cu, 0x1048a010u, 0x1008c50cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c4fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c4ecu>>(type);
}

bool OpenItemMenu::init_(sead::Heap* heap) { return true; }

void OpenItemMenu::loadParams_() { getDynamicParam(&mMenuType_d, "MenuType"); }

BOTW_EXPORT(0x0234ec88, &OpenItemMenu::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0234e604, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234e68c, &OpenItemMenu::init_);
BOTW_EXPORT(0x0234e694, &OpenItemMenu::loadParams_);

BOTW_EXPORT(0x0234e598, &constructAction<OpenItemMenu, 0x1008c53cu>);

} // namespace uking::action
