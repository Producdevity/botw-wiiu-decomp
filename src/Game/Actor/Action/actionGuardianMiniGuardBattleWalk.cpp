// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianMiniGuardBattleWalk.h"

namespace uking::action {

bool GuardianMiniGuardBattleWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104892b8u, 0x104892bcu, 0x10068934u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487914u, 0x10487918u, 0x10068924u>,
        sead::RuntimeTypeInfo::TypeNode<0x104878a8u, 0x104878a4u, 0x10068914u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a8u, 0x104877a4u, 0x10068904u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877a0u, 0x1048779cu, 0x100688f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100688e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100688d4u>>(type);
}

void GuardianMiniGuardBattleWalk::loadParams_() {
    botw::abi::call<void>(0x0210e63cu, this);
    getStaticParam(&mASSlot_s, "ASSlot");
    getStaticParam(&mASName_s, "ASName");
}

void GuardianMiniGuardBattleWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0210e5e4u, this);
    botw::abi::call<void>(0x02270654u, this);
}

BOTW_EXPORT(0x02270744, &GuardianMiniGuardBattleWalk::enter_);
BOTW_EXPORT(0x02270778, &GuardianMiniGuardBattleWalk::loadParams_);
BOTW_EXPORT(0x02270600, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020f4538u>);
BOTW_EXPORT(0x022708e0, &GuardianMiniGuardBattleWalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
