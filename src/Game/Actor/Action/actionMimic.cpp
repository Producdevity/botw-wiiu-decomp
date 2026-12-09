// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMimic.h"

namespace uking::action {

bool Mimic::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a90u, 0x10489a94u, 0x1007c448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1007c438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007c428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007c418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007c408u>>(type);
}

void Mimic::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mMimicTime_s, "MimicTime");
    getStaticParam(&mMimicRate_s, "MimicRate");
    getStaticParam(&mMimicStartASName_s, "MimicStartASName");
    getStaticParam(&mMimicLoopASName_s, "MimicLoopASName");
    getStaticParam(&mMimicEndASName_s, "MimicEndASName");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

BOTW_EXPORT(0x022f6cfc, &Mimic::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022f6264, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f6ae4, &Mimic::loadParams_);

} // namespace uking::action
