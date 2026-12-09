// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRuinGuardianRoot.h"

namespace uking::ai {

bool RuinGuardianRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d800u, 0x1048d804u, 0x1014bdb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014bda4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014bd94u>>(type);
}

bool RuinGuardianRoot::init_(sead::Heap* heap) { return true; }

void RuinGuardianRoot::leave_() {}

void RuinGuardianRoot::loadParams_() {
    getStaticParam(&mSweepFrame_s, "SweepFrame");
    getStaticParam(&mDropThreshold_s, "DropThreshold");
}

BOTW_EXPORT(0x0287954c, &RuinGuardianRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028791e0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02879234, &RuinGuardianRoot::init_);
BOTW_EXPORT(0x02879400, &RuinGuardianRoot::leave_);
BOTW_EXPORT(0x02879404, &RuinGuardianRoot::loadParams_);

} // namespace uking::ai
