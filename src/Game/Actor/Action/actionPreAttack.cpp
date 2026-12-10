// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPreAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PreAttack::loadParams_() {
    getStaticParam(&mTurnSpd_s, "TurnSpd");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool PreAttack::init_(sead::Heap* heap) { return true; }

bool PreAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a100u, 0x1048a0fcu, 0x1008f4dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008f4a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008f494u>>(type);
}

void PreAttack::leave_() {
    botw::abi::tail_call<void>(0x0294f828u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x24));
}

BOTW_EXPORT(0x023615c4, &PreAttack::leave_);
BOTW_EXPORT(0x023615d4, &PreAttack::loadParams_);

BOTW_EXPORT(0x023611d4, &PreAttack::init_);
BOTW_EXPORT(0x02361a60, &PreAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
