// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerCutAfterJust.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerCutAfterJust::loadParams_() {
    getStaticParam(&mSlowContTime_s, "SlowContTime");
    getStaticParam(&mLastCutAcceptTime_s, "LastCutAcceptTime");
    getStaticParam(&mLastCutAcceptTimeLSword_s, "LastCutAcceptTimeLSword");
    getStaticParam(&mLastCutAcceptTimeSpear_s, "LastCutAcceptTimeSpear");
    getStaticParam(&mForceSlowTime_s, "ForceSlowTime");
}

bool PlayerCutAfterJust::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe88u, 0x10490efcu, 0x101c9e58u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101c9e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101c9e08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101c9df8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101c9de8u>>(type);
}

bool PlayerCutAfterJust::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02c6c910, &PlayerCutAfterJust::isChangeable);
BOTW_EXPORT(0x02c6c3e4, &PlayerCutAfterJust::loadParams_);

BOTW_EXPORT(0x02c6c77c, &PlayerCutAfterJust::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c6c8bc, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
