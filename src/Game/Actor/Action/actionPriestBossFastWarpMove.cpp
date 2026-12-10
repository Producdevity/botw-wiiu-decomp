// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossFastWarpMove.h"

namespace uking::action {

bool PriestBossFastWarpMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a150u, 0x1048a14cu, 0x1008ffecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487144u, 0x10487148u, 0x1008ffdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ffccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ffbcu>>(type);
}

bool PriestBossFastWarpMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023630d4u, this, heap);
}

BOTW_EXPORT(0x02364528, &PriestBossFastWarpMove::init_);
BOTW_EXPORT(0x02365ddc, &PriestBossFastWarpMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
