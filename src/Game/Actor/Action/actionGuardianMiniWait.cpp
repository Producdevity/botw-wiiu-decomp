// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniWait.h"

namespace uking::action {

bool GuardianMiniWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489310u, 0x10489314u, 0x100698b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489308u, 0x1048930cu, 0x100698a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x10069898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10069888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10069878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069858u>>(type);
}

BOTW_EXPORT(0x022747b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02275640, &GuardianMiniWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
