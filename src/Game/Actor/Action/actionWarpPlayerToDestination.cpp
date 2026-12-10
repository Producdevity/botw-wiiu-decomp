// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPlayerToDestination.h"

namespace uking::action {

bool WarpPlayerToDestination::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aec4u, 0x1048aec8u, 0x100b9600u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487e98u, 0x10487e9cu, 0x100b95f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b95e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b95d0u>>(type);
}

bool WarpPlayerToDestination::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0215c3e0u, this, heap);
}
void WarpPlayerToDestination::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0215c3e8u, this, params);
}
void WarpPlayerToDestination::calc_() { botw::abi::tail_call<void>(0x0215c714u, this); }
void WarpPlayerToDestination::leave_() { botw::abi::tail_call<void>(0x0215c9f0u, this); }

void WarpPlayerToDestination::loadParams_() {
    botw::abi::call<void>(0x0215c9f4u, this);
    getDynamicParam(&mDestinationX_d, "DestinationX");
    getDynamicParam(&mDestinationY_d, "DestinationY");
    getDynamicParam(&mDestinationZ_d, "DestinationZ");
    getDynamicParam(&mDirectionY_d, "DirectionY");
}

BOTW_EXPORT(0x024521ac, &WarpPlayerToDestination::loadParams_);
BOTW_EXPORT(0x0245219c, &WarpPlayerToDestination::init_);
BOTW_EXPORT(0x024521a0, &WarpPlayerToDestination::enter_);
BOTW_EXPORT(0x024521a4, &WarpPlayerToDestination::calc_);
BOTW_EXPORT(0x024521a8, &WarpPlayerToDestination::leave_);
BOTW_EXPORT(0x02452148, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215c38cu>);
BOTW_EXPORT(0x0245298c, &WarpPlayerToDestination::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
