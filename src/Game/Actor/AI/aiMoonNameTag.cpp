// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMoonNameTag.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool MoonNameTag::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ccbcu, 0x1048ccc0u, 0x101290e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101290d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101290c8u>>(type);
}

bool MoonNameTag::init_(sead::Heap* heap) { return true; }

void MoonNameTag::leave_() {}

void MoonNameTag::loadParams_() { getMapUnitParam(&mMoonNameType_m, "MoonNameType"); }

BOTW_EXPORT(0x0276a580, &MoonNameTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0276a28c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0276a2e0, &MoonNameTag::init_);
BOTW_EXPORT(0x0276a468, &MoonNameTag::leave_);
BOTW_EXPORT(0x0276a46c, &MoonNameTag::loadParams_);

BOTW_EXPORT(0x0276a220, (&constructAiZero<MoonNameTag, kAiCtor, 0x10129130u>));

} // namespace uking::ai
