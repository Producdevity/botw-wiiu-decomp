// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBindActionForManyActor.h"

namespace uking::action {

bool BindActionForManyActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a00u, 0x10487a04u, 0x100259c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x100259b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025988u>>(type);
}

void BindActionForManyActor::leave_() { botw::abi::tail_call<void>(0x0326182cu, this); }

void BindActionForManyActor::loadParams_() {
    botw::abi::call<void>(0x032613e4u, this);
    getDynamicParam(&mIsKeepParentActor_d, "IsKeepParentActor");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

BOTW_EXPORT(0x02117804, &BindActionForManyActor::loadParams_);
BOTW_EXPORT(0x02117800, &BindActionForManyActor::leave_);
BOTW_EXPORT(0x0211809c, &BindActionForManyActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
