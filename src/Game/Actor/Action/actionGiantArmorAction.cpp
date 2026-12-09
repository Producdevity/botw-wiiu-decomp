// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantArmorAction.h"

namespace uking::action {

void GiantArmorAction::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mUseRestart_s, "UseRestart");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mEndAS_s, "EndAS");
}

bool GiantArmorAction::init_(sead::Heap* heap) { return true; }

bool GiantArmorAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890b8u, 0x104890bcu, 0x10063428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10063418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10063408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100633f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100633e8u>>(type);
}

void GiantArmorAction::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }

BOTW_EXPORT(0x02257db4, &GiantArmorAction::leave_);
BOTW_EXPORT(0x02257db8, &GiantArmorAction::loadParams_);

BOTW_EXPORT(0x022579d0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02257a24, &GiantArmorAction::init_);
BOTW_EXPORT(0x02257f54, &GiantArmorAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
