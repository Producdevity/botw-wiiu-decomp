// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEat.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void Eat::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mIsHeal_s, "IsHeal");
}

bool Eat::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880f8u, 0x104880fcu, 0x100370b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100370a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10037098u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10037088u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10037078u>>(type);
}

BOTW_EXPORT(0x0217c274, &Eat::loadParams_);

BOTW_EXPORT(0x0217bfd0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0217c3d0, &Eat::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0217bf64, &constructActionWithPad<Eat, 0x100370f0u, 0x023fe8ecu, 0x8u>);

} // namespace uking::action
