// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOctarockReloadWig.h"

namespace uking::action {

bool OctarockReloadWig::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f14u, 0x10489f18u, 0x10089328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489610u, 0x10489614u, 0x10089308u>,
        sead::RuntimeTypeInfo::TypeNode<0x104877bcu, 0x104877c0u, 0x100892f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100892e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100892d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100892c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100892b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100892a8u>>(type);
}

bool OctarockReloadWig::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022a1ef0u, this, heap);
}

BOTW_EXPORT(0x0233fb74, &OctarockReloadWig::init_);
BOTW_EXPORT(0x0233fb20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a1e88u>);
BOTW_EXPORT(0x0233feec, &OctarockReloadWig::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
