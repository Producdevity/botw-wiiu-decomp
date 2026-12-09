// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSetJustAvoidFromBone.h"

namespace uking::action {

void ForkSetJustAvoidFromBone::loadParams_() {
    botw::abi::call<void>(0x0221e060u, this); // uking::action::ForkSetJustAvoid::loadParams_
    getStaticParam(&mTransBaseBoneName_s, "TransBaseBoneName");
    getStaticParam(&mRotBaseBoneName_s, "RotBaseBoneName");
    getStaticParam(&mBaseDir_s, "BaseDir");
}

bool ForkSetJustAvoidFromBone::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488db8u, 0x10488db4u, 0x100592dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488db0u, 0x10488dacu, 0x100592ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100592bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100592acu>>(type);
}

bool ForkSetJustAvoidFromBone::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221dd5cu, this, heap);
}
void ForkSetJustAvoidFromBone::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0221dd64u, this, params);
}
void ForkSetJustAvoidFromBone::calc_() { botw::abi::tail_call<void>(0x0221de3cu, this); }
void ForkSetJustAvoidFromBone::leave_() { botw::abi::tail_call<void>(0x0221e05cu, this); }

BOTW_EXPORT(0x0221e84c, &ForkSetJustAvoidFromBone::init_);
BOTW_EXPORT(0x0221e850, &ForkSetJustAvoidFromBone::enter_);
BOTW_EXPORT(0x0221e854, &ForkSetJustAvoidFromBone::calc_);
BOTW_EXPORT(0x0221e858, &ForkSetJustAvoidFromBone::leave_);
BOTW_EXPORT(0x0221e85c, &ForkSetJustAvoidFromBone::loadParams_);

BOTW_EXPORT(0x0221e7f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221dd08u>);
BOTW_EXPORT(0x0221edf8, &ForkSetJustAvoidFromBone::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
