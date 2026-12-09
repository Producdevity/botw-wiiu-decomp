// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBowlPin.h"

namespace uking::ai {

bool BowlPin::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b6c8u, 0x1048b6c4u, 0x100d6840u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d6830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d6820u>>(type);
}

bool BowlPin::init_(sead::Heap* heap) { return true; }

void BowlPin::leave_() {}

void BowlPin::loadParams_() { getStaticParam(&mDegree_s, "Degree"); }

BOTW_EXPORT(0x0252637c, &BowlPin::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02525bb0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02525c04, &BowlPin::init_);
BOTW_EXPORT(0x02526250, &BowlPin::leave_);
BOTW_EXPORT(0x02526254, &BowlPin::loadParams_);

} // namespace uking::ai
