// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionExplodeReserved.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ExplodeReserved::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104885f8u, 0x104885fcu, 0x100456b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048795cu, 0x10487960u, 0x100456a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10045694u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10045684u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045674u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045664u>>(type);
}

void ExplodeReserved::loadParams_() { botw::abi::tail_call<void>(0x023fe630u, this); }

void ExplodeReserved::calc_() {
    botw::abi::call<void>(0x023fe62cu, this);
    detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x35c);
}

BOTW_EXPORT(0x021cd734, &ExplodeReserved::calc_);
BOTW_EXPORT(0x021cd88c, &ExplodeReserved::loadParams_);
BOTW_EXPORT(0x021cd970, &ExplodeReserved::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021cd59c, &constructActionWithPad<ExplodeReserved, 0x100456d8u, 0x023fe510u, 0x14u>);

} // namespace uking::action
