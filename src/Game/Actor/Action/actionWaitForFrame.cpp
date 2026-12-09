// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitForFrame.h"

namespace uking::action {

void WaitForFrame::loadParams_() {
    getStaticParam(&mValidInput_s, "ValidInput");
    getDynamicParam(&mFrame_d, "Frame");
}

bool WaitForFrame::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae14u, 0x1048ae18u, 0x100b7810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b77f0u>>(type);
}

BOTW_EXPORT(0x02448e74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02449034, &WaitForFrame::loadParams_);
BOTW_EXPORT(0x0244946c, &WaitForFrame::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
