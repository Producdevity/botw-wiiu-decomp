// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossThunderSign.h"

namespace uking::action {

bool LastBossThunderSign::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489944u, 0x10489948u, 0x10078d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10078cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10078ce4u>>(type);
}

bool LastBossThunderSign::init_(sead::Heap* heap) { return true; }

void LastBossThunderSign::leave_() {}

void LastBossThunderSign::loadParams_() { getStaticParam(&mSignTime_s, "SignTime"); }

BOTW_EXPORT(0x022e0bac, &LastBossThunderSign::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022e0980, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022e09d4, &LastBossThunderSign::init_);
BOTW_EXPORT(0x022e0a88, &LastBossThunderSign::leave_);
BOTW_EXPORT(0x022e0a8c, &LastBossThunderSign::loadParams_);

} // namespace uking::action
