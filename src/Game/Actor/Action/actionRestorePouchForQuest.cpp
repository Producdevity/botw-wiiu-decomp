// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRestorePouchForQuest.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool RestorePouchForQuest::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a340u, 0x1048a344u, 0x10095f84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095f74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095f64u>>(type);
}

bool RestorePouchForQuest::oneShot_() {
    botw::abi::call<void>(0x0307deb8u, this);
    return true;
}

BOTW_EXPORT(0x02389c44, &RestorePouchForQuest::oneShot_);
BOTW_EXPORT(0x02389b8c, &constructAction<RestorePouchForQuest, 0x10095fa8u>);
BOTW_EXPORT(0x02389bf0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02389f2c, &RestorePouchForQuest::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
