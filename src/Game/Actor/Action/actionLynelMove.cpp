// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelMove.h"

namespace uking::action {

bool LynelMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a04u, 0x10489a00u, 0x1007b040u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873ccu, 0x104873d0u, 0x1007b030u>,
        sead::RuntimeTypeInfo::TypeNode<0x104873c4u, 0x104873c8u, 0x1007b020u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b000u>>(type);
}

bool LynelMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020c5af8u, this, heap);
}

BOTW_EXPORT(0x022ed59c, &LynelMove::init_);
BOTW_EXPORT(0x022edbb0, &LynelMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
