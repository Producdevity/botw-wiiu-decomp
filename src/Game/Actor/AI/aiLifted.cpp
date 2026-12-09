// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLifted.h"

namespace uking::ai {

bool Lifted::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca3cu, 0x1048ca38u, 0x1011f3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011f39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011f38cu>>(type);
}

void Lifted::loadParams_() { getStaticParam(&mIsGetItem_s, "IsGetItem"); }

BOTW_EXPORT(0x0272e630, &Lifted::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272e224, &Lifted::loadParams_);

} // namespace uking::ai
