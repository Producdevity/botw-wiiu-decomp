// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitTimer.h"

namespace uking::action {

void WaitTimer::loadParams_() { getStaticParam(&mWaitFrame_s, "WaitFrame"); }

bool WaitTimer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae54u, 0x1048ae58u, 0x100b8138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8118u>>(type);
}

BOTW_EXPORT(0x0244ac9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244ae5c, &WaitTimer::loadParams_);
BOTW_EXPORT(0x0244af3c, &WaitTimer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
