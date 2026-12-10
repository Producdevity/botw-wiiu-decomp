// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCheckHorseCustomizeEdit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CheckHorseCustomizeEdit::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c30u, 0x10487c34u, 0x1002b278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002b268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002b258u>>(type);
}

bool CheckHorseCustomizeEdit::oneShot_() {
    botw::abi::call<void>(0x03076cb0u, this);
    return true;
}

BOTW_EXPORT(0x0213ea20, &CheckHorseCustomizeEdit::oneShot_);
BOTW_EXPORT(0x0213e968, &constructAction<CheckHorseCustomizeEdit, 0x1002b29cu>);
BOTW_EXPORT(0x0213e9cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213ed08, &CheckHorseCustomizeEdit::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
