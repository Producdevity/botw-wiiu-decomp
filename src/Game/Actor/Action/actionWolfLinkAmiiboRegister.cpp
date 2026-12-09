// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWolfLinkAmiiboRegister.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WolfLinkAmiiboRegister::loadParams_() {
    getDynamicParam(&mSpawnFlags_d, "SpawnFlags");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool WolfLinkAmiiboRegister::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b050u, 0x1048b054u, 0x100be218u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100be208u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100be1f8u>>(type);
}

BOTW_EXPORT(0x0246ce54, &constructAction<WolfLinkAmiiboRegister, 0x100be254u>);
BOTW_EXPORT(0x0246cec4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0246d044, &WolfLinkAmiiboRegister::loadParams_);
BOTW_EXPORT(0x0246d90c, &WolfLinkAmiiboRegister::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
