// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTowingBrake.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool TowingBrake::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ad04u, 0x1048ad08u, 0x100b3520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b3510u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b3500u>>(type);
}

void TowingBrake::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    u32 res_2 = botw::abi::call<u32>(0x0370f0d8u, val_1, 0x42u, 10u);
    if (res_2 == 0) {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100b353cu), 0u, 0u, 0u, -1.0f);
        return;
    } else {
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100b3534u), 1u, 0u, 0u, -1.0f);
        return;
    }
}

BOTW_EXPORT(0x0242e0c4, &TowingBrake::enter_);
BOTW_EXPORT(0x0242e004, &constructAction<TowingBrake, 0x100b3564u>);
BOTW_EXPORT(0x0242e068, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0242e498, &TowingBrake::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
