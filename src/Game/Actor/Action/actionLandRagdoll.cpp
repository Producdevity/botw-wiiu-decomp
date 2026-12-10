// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLandRagdoll.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LandRagdoll::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898a4u, 0x104898a8u, 0x1007676cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x1007675cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007673cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007672cu>>(type);
}

bool LandRagdoll::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0236adf8u, this, heap);
}
void LandRagdoll::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0236b44cu, this, params);
}
void LandRagdoll::calc_() { botw::abi::tail_call<void>(0x0236b7f8u, this); }
void LandRagdoll::loadParams_() { botw::abi::tail_call<void>(0x0236c0a4u, this); }

BOTW_EXPORT(0x022cbd88, &LandRagdoll::init_);
BOTW_EXPORT(0x022cbd8c, &LandRagdoll::enter_);
BOTW_EXPORT(0x022cbd90, &LandRagdoll::calc_);
BOTW_EXPORT(0x022cbe34, &LandRagdoll::loadParams_);
BOTW_EXPORT(0x022cbd34, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0236ac44u>);
BOTW_EXPORT(0x022cbf38, &LandRagdoll::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022cbcd0, &constructActionWithPad<LandRagdoll, 0x10076794u, 0x0236aa4cu, 0x9cu>);

} // namespace uking::action
