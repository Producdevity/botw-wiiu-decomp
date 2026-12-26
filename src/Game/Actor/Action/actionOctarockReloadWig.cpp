// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOctarockReloadWig.h"

#include "Game/Actor/Action/actionCommon.h"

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

void OctarockReloadWig::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::writeField<u8>(this, 0x48, static_cast<u8>(0u));
    botw::abi::tail_call<void>(0x022a1f04u, this, params);
}

bool OctarockReloadWig::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        u32 val_2 = detail::readField<u32>(this, 0x38);
        if (static_cast<s32>(val_2) != 3) {
            return ((0u & 0xffu)) != 0;
        }
        return ((1u & 0xffu)) != 0;
    } else {
        u32 res_3 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
        if (res_3 == 0) {
            return ((0u & 0xffu)) != 0;
        }
        u32 val_4 = detail::readField<u32>(this, 0x38);
        if (static_cast<s32>(val_4) != 3) {
            return ((0u & 0xffu)) != 0;
        }
        return ((1u & 0xffu)) != 0;
    }
}

bool OctarockReloadWig::isFailed() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 2u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 val_2 = detail::readField<u32>(this, 0x38);
    if (((val_2 ^ 4u) == 0 ? 1u : 0u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x0233fb78, &OctarockReloadWig::enter_);
BOTW_EXPORT(0x0233fe50, &OctarockReloadWig::isFinished);
BOTW_EXPORT(0x0233febc, &OctarockReloadWig::isFailed);
BOTW_EXPORT(0x0233fb74, &OctarockReloadWig::init_);
BOTW_EXPORT(0x0233fb20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022a1e88u>);
BOTW_EXPORT(0x0233feec, &OctarockReloadWig::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
