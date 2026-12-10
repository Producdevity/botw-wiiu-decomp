// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCarriedNoHit.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CarriedNoHit::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b68u, 0x10487b6cu, 0x100295f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b60u, 0x10487b64u, 0x100295e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100295d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100295c8u>>(type);
}

void CarriedNoHit::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02132a6cu, this);
    botw::abi::call<void>(0x02133df4u, this);
}

void CarriedNoHit::leave_() {
    botw::abi::call<void>(0x021333d0u, this);
    botw::abi::call<void>(0x02133e88u, this);
}

BOTW_EXPORT(0x02133e54, &CarriedNoHit::enter_);
BOTW_EXPORT(0x02133edc, &CarriedNoHit::leave_);
BOTW_EXPORT(0x02133da0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021329d8u>);
BOTW_EXPORT(0x02134010, &CarriedNoHit::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02133d3c, &constructActionWithPad<CarriedNoHit, 0x10029610u, 0x021328a0u, 0xe4u>);

} // namespace uking::action
