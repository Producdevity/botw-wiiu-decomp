// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShutterCloseWait.h"

namespace uking::action {

bool ShutterCloseWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a614u, 0x1048a618u, 0x1009e5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009e5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e5a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e594u>>(type);
}

void ShutterCloseWait::loadParams_() { getStaticParam(&mASName_s, "ASName"); }

BOTW_EXPORT(0x023b4ff0, &ShutterCloseWait::loadParams_);
BOTW_EXPORT(0x023b5110, &ShutterCloseWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b520c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
