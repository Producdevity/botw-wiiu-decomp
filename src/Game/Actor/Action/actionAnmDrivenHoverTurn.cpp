// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenHoverTurn.h"

namespace uking::action {

bool AnmDrivenHoverTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487554u, 0x10487550u, 0x100196c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487540u, 0x10487544u, 0x100196b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100196a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019698u>>(type);
}

bool AnmDrivenHoverTurn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020cf5ecu, this, heap);
}
void AnmDrivenHoverTurn::leave_() { botw::abi::tail_call<void>(0x020cf9d4u, this); }

BOTW_EXPORT(0x020d007c, &AnmDrivenHoverTurn::init_);
BOTW_EXPORT(0x020d0494, &AnmDrivenHoverTurn::leave_);
BOTW_EXPORT(0x020d0028, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020cf58cu>);
BOTW_EXPORT(0x020d094c, &AnmDrivenHoverTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
