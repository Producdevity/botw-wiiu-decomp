// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysOneColTgOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkAlwaysOneColTgOff::loadParams_() { getStaticParam(&mRigidBodyName_s, "RigidBodyName"); }

bool ForkAlwaysOneColTgOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488814u, 0x10488818u, 0x1004b8b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b8a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b898u>>(type);
}

void ForkAlwaysOneColTgOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c1a8b0u, detail::ptrOf(mActor), &mRigidBodyName_s);
    mFlags.set(Flag_Changeable);
}

void ForkAlwaysOneColTgOff::leave_() {
    botw::abi::tail_call<void>(0x02c1a6bcu, detail::ptrOf(mActor), &mRigidBodyName_s);
}

BOTW_EXPORT(0x021e5758, &ForkAlwaysOneColTgOff::enter_);
BOTW_EXPORT(0x021e579c, &ForkAlwaysOneColTgOff::leave_);
BOTW_EXPORT(0x021e56fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e57ac, &ForkAlwaysOneColTgOff::loadParams_);
BOTW_EXPORT(0x021e58cc, &ForkAlwaysOneColTgOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
