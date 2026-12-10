// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetResetPos.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SetResetPos::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a554u, 0x1048a558u, 0x1009c3b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009c3a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009c394u>>(type);
}

void SetResetPos::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10463dc0u);
    botw::abi::tail_call<void>(0x02c1ee98u, gval_1, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x023a9400, &SetResetPos::leave_);
BOTW_EXPORT(0x023a92bc, &constructAction<SetResetPos, 0x1009c3d4u>);
BOTW_EXPORT(0x023a9320, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a94f4, &SetResetPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
