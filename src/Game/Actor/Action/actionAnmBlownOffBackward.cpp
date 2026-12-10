// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmBlownOffBackward.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AnmBlownOffBackward::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048751cu, 0x10487518u, 0x10018f44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487514u, 0x10487510u, 0x10018f34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018f24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018f14u>>(type);
}

bool AnmBlownOffBackward::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020cd424u, this, heap);
}
void AnmBlownOffBackward::calc_() { botw::abi::tail_call<void>(0x020cd870u, this); }
void AnmBlownOffBackward::leave_() { botw::abi::tail_call<void>(0x020cdb00u, this); }
void AnmBlownOffBackward::loadParams_() { botw::abi::tail_call<void>(0x020cdb04u, this); }

void AnmBlownOffBackward::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020cd678u, this);
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x5c), detail::ptrOf(mActor));
}

BOTW_EXPORT(0x020cdf80, &AnmBlownOffBackward::enter_);
BOTW_EXPORT(0x020cdf7c, &AnmBlownOffBackward::init_);
BOTW_EXPORT(0x020cdfb8, &AnmBlownOffBackward::calc_);
BOTW_EXPORT(0x020cdfbc, &AnmBlownOffBackward::leave_);
BOTW_EXPORT(0x020cdfc0, &AnmBlownOffBackward::loadParams_);
BOTW_EXPORT(0x020cdf28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020cd3d0u>);
BOTW_EXPORT(0x020ce224, &AnmBlownOffBackward::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x020cdeb4,
            &constructActionWithPad<AnmBlownOffBackward, 0x10018f70u, 0x020cd2a4u, 0x70u>);

} // namespace uking::action
