// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForKeyInput.h"

namespace uking::action {

void WaitForKeyInput::loadParams_() { getDynamicParam(&mValidInput_d, "ValidInput"); }

bool WaitForKeyInput::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae1cu, 0x1048ae20u, 0x100b7970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7960u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7950u>>(type);
}

BOTW_EXPORT(0x0244959c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024497f0, &WaitForKeyInput::loadParams_);
BOTW_EXPORT(0x02449bcc, &WaitForKeyInput::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
