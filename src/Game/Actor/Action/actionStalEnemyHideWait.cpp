// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStalEnemyHideWait.h"

namespace uking::action {

bool StalEnemyHideWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a920u, 0x1048a924u, 0x100a88c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a88b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a88a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a8898u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a8888u>>(type);
}

void StalEnemyHideWait::calc_() { botw::abi::tail_call<void>(0x023fe96cu, this); }

void StalEnemyHideWait::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x023f4c38, &StalEnemyHideWait::loadParams_);
BOTW_EXPORT(0x023f4b94, &StalEnemyHideWait::calc_);
BOTW_EXPORT(0x023f4960, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023f4d6c, &StalEnemyHideWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
