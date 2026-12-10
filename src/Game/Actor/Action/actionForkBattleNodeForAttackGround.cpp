// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkBattleNodeForAttackGround.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkBattleNodeForAttackGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048899cu, 0x10488998u, 0x1004f320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f300u>>(type);
}

bool ForkBattleNodeForAttackGround::init_(sead::Heap* heap) { return true; }

void ForkBattleNodeForAttackGround::loadParams_() {
    getStaticParam(&mIsOffsetFromBaseBone_s, "IsOffsetFromBaseBone");
    getStaticParam(&mAttackPosOffset_s, "AttackPosOffset");
}

void ForkBattleNodeForAttackGround::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

void ForkBattleNodeForAttackGround::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037a4ed8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(res_1), 0xa8);
    detail::writeField<u32>(detail::globalPtr(res_1), 0xa8,
                            static_cast<u32>((val_2 & 0xffffffbfu)));
}

BOTW_EXPORT(0x021f6988, &ForkBattleNodeForAttackGround::enter_);
BOTW_EXPORT(0x021f6d9c, &ForkBattleNodeForAttackGround::leave_);
BOTW_EXPORT(0x021f6fe0, &ForkBattleNodeForAttackGround::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021f692c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f6980, &ForkBattleNodeForAttackGround::init_);
BOTW_EXPORT(0x021f6dd4, &ForkBattleNodeForAttackGround::loadParams_);

BOTW_EXPORT(0x021f68bc, &constructAction<ForkBattleNodeForAttackGround, 0x1004f380u>);

} // namespace uking::action
