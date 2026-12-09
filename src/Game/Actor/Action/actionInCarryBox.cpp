// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInCarryBox.h"

namespace uking::action {

void InCarryBox::loadParams_() { getAITreeVariable(&mIsInitFromCarryBox_a, "IsInitFromCarryBox"); }

bool InCarryBox::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487facu, 0x10487fb0u, 0x10071bccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10071bbcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10071bacu>>(type);
}

BOTW_EXPORT(0x022a7f10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022a82e0, &InCarryBox::loadParams_);
BOTW_EXPORT(0x022a8614, &InCarryBox::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
