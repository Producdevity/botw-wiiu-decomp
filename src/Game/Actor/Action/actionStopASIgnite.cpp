// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopASIgnite.h"

namespace uking::action {

void StopASIgnite::loadParams_() {
    botw::abi::call<void>(0x02344994u, this); // base::loadParams_
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteVelocityDir_s, "IgniteVelocityDir");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getDynamicParam(&mIgniteHandle_d, "IgniteHandle");
    getAITreeVariable(&mGeneratedActorLink_a, "GeneratedActorLink");
}

bool StopASIgnite::init_(sead::Heap* heap) { return true; }

bool StopASIgnite::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a98cu, 0x1048a988u, 0x100a9bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100a9bb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100a9ba0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a9b90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a9b80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a9b70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9b60u>>(type);
}

void StopASIgnite::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x02344914u, this, params);
}
void StopASIgnite::leave_() { botw::abi::tail_call<void>(0x02344990u, this); }

BOTW_EXPORT(0x023fd8f8, &StopASIgnite::enter_);
BOTW_EXPORT(0x023fd984, &StopASIgnite::leave_);
BOTW_EXPORT(0x023fd988, &StopASIgnite::loadParams_);

BOTW_EXPORT(0x023fd8f0, &StopASIgnite::init_);
BOTW_EXPORT(0x023fe2f0, &StopASIgnite::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
