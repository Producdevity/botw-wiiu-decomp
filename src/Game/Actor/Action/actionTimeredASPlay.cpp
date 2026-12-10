// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TimeredASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x100b2618u>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x100b2608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100b25f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100b25e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b25d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b25c8u>>(type);
}

void TimeredASPlay::loadParams_() {
    botw::abi::call<void>(0x024468d0u, this);
    getStaticParam(&mASName_s, "ASName");
}

void TimeredASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0244694cu, this);
    void* ptr_1 = detail::readPtr(this, 0x2c);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x2c);
    botw::abi::call<void>(0x037946f0u, this, val_4, 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0242a618, &TimeredASPlay::enter_);
BOTW_EXPORT(0x0242a698, &TimeredASPlay::loadParams_);
BOTW_EXPORT(0x0242a78c, &TimeredASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0242a90c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
