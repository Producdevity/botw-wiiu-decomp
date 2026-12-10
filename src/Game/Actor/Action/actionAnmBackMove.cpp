// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmBackMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AnmBackMove::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool AnmBackMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487508u, 0x1048750cu, 0x10018b7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10018b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10018b5cu>>(type);
}

void AnmBackMove::enter_(ksys::act::ai::InlineParamPack* params) {
    void* ptr_1 = detail::readPtr(this, 0x18);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_4 = detail::readField<u32>(this, 0x18);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x020ccd88, &AnmBackMove::enter_);
BOTW_EXPORT(0x020ccd2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020cd060, &AnmBackMove::loadParams_);
BOTW_EXPORT(0x020cd1e8, &AnmBackMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
