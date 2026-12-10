// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormJumpTackle.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SandwormJumpTackle::loadParams_() {
    botw::abi::call<void>(0x022bf6d8u, this); // uking::action::JumpTackle::loadParams_
    getStaticParam(&mPosReduceRate_s, "PosReduceRate");
    getStaticParam(&mGravityScale_s, "GravityScale");
    getStaticParam(&mAtkColName_s, "AtkColName");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

bool SandwormJumpTackle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3ccu, 0x1048a3d0u, 0x10097b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489024u, 0x10489028u, 0x10097ae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097aa8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097a98u>>(type);
}

bool SandwormJumpTackle::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x022bf118u, this, heap);
    if (res_1 == 0) {
        return false;
    }
    u32 res_2 = botw::abi::call<u32>(0x02b534e4u, detail::fieldPtr(this, 0x70), heap);
    if (res_2 != 0) {
        return true;
    }
    return false;
}

BOTW_EXPORT(0x02394a14, &SandwormJumpTackle::init_);
BOTW_EXPORT(0x0239517c, &SandwormJumpTackle::loadParams_);

BOTW_EXPORT(0x02395a0c, &SandwormJumpTackle::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
