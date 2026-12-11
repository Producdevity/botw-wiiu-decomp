#include "Game/Actor/AI/aiEnemyNoticeActiveEnemy.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void EnemyNoticeActiveEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u32 min_time = static_cast<u32>(mMinTime);
    const u32 max_time = static_cast<u32>(mMaxTime);
    if (min_time == max_time) {
        mTimer = static_cast<f32>(static_cast<s32>(min_time));
    } else {
        const u32 span = max_time - min_time;
        const u32 val = randomU32(globalRandom(), span) + min_time;
        mTimer = static_cast<f32>(static_cast<s32>(val));
    }
    botw::abi::call<void>(0x025cc93cu, this);
}

void EnemyNoticeActiveEnemy::leave_() { botw::abi::call<void>(0x02950880u, rawPtr(mActor)); }

bool EnemyNoticeActiveEnemy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bd7cu, 0x1048bd80u, 0x100ee1c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ee1b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ee1a8u>>(type);
}

void EnemyNoticeActiveEnemy::loadParams_() {
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x025cc8d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025cca10, &EnemyNoticeActiveEnemy::enter_);
BOTW_EXPORT(0x025cd02c, &EnemyNoticeActiveEnemy::leave_);
BOTW_EXPORT(0x025cd034, &EnemyNoticeActiveEnemy::loadParams_);
BOTW_EXPORT(0x025cdb38, &aiHandlePendingChildChange);
BOTW_EXPORT(0x025cdb74, &aiPostLeave);
BOTW_EXPORT(0x025cdb80, &EnemyNoticeActiveEnemy::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
