// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTimidityEnemyDrawback.h"

namespace uking::ai {

void TimidityEnemyDrawback::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mEscapeDistFromHome_s, "EscapeDistFromHome");
    getStaticParam(&mLostRange_s, "LostRange");
    getStaticParam(&mLostVMin_s, "LostVMin");
    getStaticParam(&mLostVMax_s, "LostVMax");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool TimidityEnemyDrawback::init_(sead::Heap* heap) { return true; }

void TimidityEnemyDrawback::leave_() {}

bool TimidityEnemyDrawback::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e064u, 0x1048e060u, 0x1016aa20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016aa10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016aa00u>>(type);
}

BOTW_EXPORT(0x02936ab0, &TimidityEnemyDrawback::loadParams_);

BOTW_EXPORT(0x02935fa4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02935ff8, &TimidityEnemyDrawback::init_);
BOTW_EXPORT(0x02936aac, &TimidityEnemyDrawback::leave_);
BOTW_EXPORT(0x02937230, &TimidityEnemyDrawback::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
