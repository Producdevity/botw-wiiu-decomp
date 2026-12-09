// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChmCheck.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool ChmCheck::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7ecu, 0x1048b7f0u, 0x100da5d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da5b4u>>(type);
}

bool ChmCheck::init_(sead::Heap* heap) { return true; }

void ChmCheck::leave_() {}

void ChmCheck::loadParams_() { getStaticParam(&mChmType_s, "ChmType"); }

BOTW_EXPORT(0x025417b4, &ChmCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0254145c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x025414b0, &ChmCheck::init_);
BOTW_EXPORT(0x0254169c, &ChmCheck::leave_);
BOTW_EXPORT(0x025416a0, &ChmCheck::loadParams_);

BOTW_EXPORT(0x025413f0, (&constructAiZero<ChmCheck, kAiCtor, 0x100da618u>));

} // namespace uking::ai
