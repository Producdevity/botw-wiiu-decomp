// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelNavMeshMove.h"

namespace uking::action {

bool LynelNavMeshMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a0cu, 0x10489a08u, 0x1007b1d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104874b0u, 0x104874bcu, 0x1007b1c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007b1b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007b1a0u>>(type);
}

bool LynelNavMeshMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032ca8b0u, this, heap);
}

BOTW_EXPORT(0x022eddc4, &LynelNavMeshMove::init_);
BOTW_EXPORT(0x022ee38c, &LynelNavMeshMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
