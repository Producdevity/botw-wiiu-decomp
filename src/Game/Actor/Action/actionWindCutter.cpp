// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWindCutter.h"

namespace uking::action {

void WindCutter::loadParams_() {
    botw::abi::call<void>(0x02182104u, this); // uking::action::EmitAttackBase::loadParams_
    getStaticParam(&mLevelAtkMult_s, "LevelAtkMult");
    getStaticParam(&mLevelBaseScaleAdd_s, "LevelBaseScaleAdd");
    getStaticParam(&mLevelRangeMult_s, "LevelRangeMult");
    getStaticParam(&mLevelScaleMult_s, "LevelScaleMult");
    getStaticParam(&mIsLevelOneScaleOne_s, "IsLevelOneScaleOne");
    getMapUnitParam(&mAttackLevel_m, "AttackLevel");
    getMapUnitParam(&mAttackDirType_m, "AttackDirType");
    getAITreeVariable(&mAttackAttrEventKill_a, "AttackAttrEventKill");
}

bool WindCutter::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0acu, 0x1048a0b0u, 0x100bd438u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c38u, 0x10487c3cu, 0x100bd428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bd418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bd408u>>(type);
}

bool WindCutter::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02181b3cu, this, heap);
}

BOTW_EXPORT(0x02468d7c, &WindCutter::init_);
BOTW_EXPORT(0x02469258, &WindCutter::loadParams_);

BOTW_EXPORT(0x02468d28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02181ae8u>);
BOTW_EXPORT(0x024696e8, &WindCutter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
