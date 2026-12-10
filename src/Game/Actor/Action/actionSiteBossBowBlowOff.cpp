// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowBlowOff.h"

namespace uking::action {

void SiteBossBowBlowOff::loadParams_() {
    botw::abi::call<void>(0x022ce468u, this); // base::loadParams_
    getStaticParam(&mAddForceRecoverTime_s, "AddForceRecoverTime");
    getStaticParam(&mIsRemoveCharacterController_s, "IsRemoveCharacterController");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
}

bool SiteBossBowBlowOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6b4u, 0x1048a6b8u, 0x100a0298u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898bcu, 0x104898c0u, 0x100a0288u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x100a0278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x100a0268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0238u>>(type);
}

bool SiteBossBowBlowOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022ce3c0u, this, heap);
}

BOTW_EXPORT(0x023bda54, &SiteBossBowBlowOff::init_);
BOTW_EXPORT(0x023bdcf8, &SiteBossBowBlowOff::loadParams_);

BOTW_EXPORT(0x023bda00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022ce36cu>);
BOTW_EXPORT(0x023be378, &SiteBossBowBlowOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
