// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDrivenHoverBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AnmDrivenHoverBase::loadParams_() {
    getStaticParam(&mMoveYLimit_s, "MoveYLimit");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mBaseHeight_d, "BaseHeight");
}

bool AnmDrivenHoverBase::init_(sead::Heap* heap) { return true; }

bool AnmDrivenHoverBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487540u, 0x10487544u, 0x1001953cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001952cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001951cu>>(type);
}

void AnmDrivenHoverBase::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x24), res_1);
}

BOTW_EXPORT(0x020cf9d4, &AnmDrivenHoverBase::leave_);
BOTW_EXPORT(0x020cfa10, &AnmDrivenHoverBase::loadParams_);

BOTW_EXPORT(0x020cf5ec, &AnmDrivenHoverBase::init_);
BOTW_EXPORT(0x020cfebc, &AnmDrivenHoverBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
