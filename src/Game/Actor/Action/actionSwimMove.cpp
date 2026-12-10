// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SwimMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aaacu, 0x1048aab0u, 0x100ad110u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489f20u, 0x10489f1cu, 0x100ad100u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100ad0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ad0e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ad0d0u>>(type);
}

bool SwimMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024104b4u, this, heap);
}
void SwimMove::calc_() { botw::abi::tail_call<void>(0x024106e4u, this); }
void SwimMove::leave_() { botw::abi::tail_call<void>(0x02410decu, this); }

void SwimMove::loadParams_() {
    botw::abi::call<void>(0x02410df0u, this);
    getStaticParam(&mASName_s, "ASName");
}

void SwimMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x024104b8u, this);
    void* ptr_1 = detail::readPtr(this, 0x9c);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x9c);
    botw::abi::call<void>(0x037946f0u, this, val_4, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0240fa48, &SwimMove::enter_);
BOTW_EXPORT(0x0240fac8, &SwimMove::loadParams_);
BOTW_EXPORT(0x0240fa44, &SwimMove::init_);
BOTW_EXPORT(0x0240fac0, &SwimMove::calc_);
BOTW_EXPORT(0x0240fac4, &SwimMove::leave_);
BOTW_EXPORT(0x0240fbbc, &SwimMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
