#include "Game/Actor/AI/aiSeqPredictOctarockAttack.h"

namespace uking::ai {

void SeqPredictOctarockAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    auto copyF32 = [](f32 v) { return static_cast<f32>(static_cast<f64>(v)); };
    mSavedTargetPos.x = copyF32(mTargetPos_d->x);
    mSavedTargetPos.y = copyF32(mTargetPos_d->y);
    mSavedTargetPos.z = copyF32(mTargetPos_d->z);
    mSavedTargetVel.x = copyF32(mTargetVel_d->x);
    mSavedTargetVel.y = copyF32(mTargetVel_d->y);
    mSavedTargetVel.z = copyF32(mTargetVel_d->z);
    mIsFirstFrame = true;
    botw::abi::call<void>(0x02893830u, this, params);
}

bool SeqPredictOctarockAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d970u, 0x1048d974u, 0x101503e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101503d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101503c8u>>(type);
}

void SeqPredictOctarockAttack::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetVel_d, "TargetVel");
}

BOTW_EXPORT(0x028937a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289390c, &SeqPredictOctarockAttack::enter_);
BOTW_EXPORT(0x028941b4, &SeqPredictOctarockAttack::loadParams_);
BOTW_EXPORT(0x0289494c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02894988, &aiPostLeave);
BOTW_EXPORT(0x02894994, &SeqPredictOctarockAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
