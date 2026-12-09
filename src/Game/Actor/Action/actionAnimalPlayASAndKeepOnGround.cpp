// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnimalPlayASAndKeepOnGround.h"

namespace uking::action {

void AnimalPlayASAndKeepOnGround::loadParams_() {
    botw::abi::call<void>(0x02357398u, this); // base::loadParams_
    getStaticParam(&mDownImpulseScale_s, "DownImpulseScale");
    getStaticParam(&mIsUseDownImpulse_s, "IsUseDownImpulse");
    getAITreeVariable(&mIsChangeableStateFreeFall_a, "IsChangeableStateFreeFall");
}

bool AnimalPlayASAndKeepOnGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874d4u, 0x104874d0u, 0x100182a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x10018298u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x10018288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018268u>>(type);
}

bool AnimalPlayASAndKeepOnGround::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023572e4u, this, heap);
}

BOTW_EXPORT(0x020c83e4, &AnimalPlayASAndKeepOnGround::init_);
BOTW_EXPORT(0x020c88b4, &AnimalPlayASAndKeepOnGround::loadParams_);

BOTW_EXPORT(0x020c8390, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357290u>);
BOTW_EXPORT(0x020c8a44, &AnimalPlayASAndKeepOnGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
