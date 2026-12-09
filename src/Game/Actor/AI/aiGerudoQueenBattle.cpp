// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGerudoQueenBattle.h"

namespace uking::ai {

bool GerudoQueenBattle::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048903cu, 0x1048c1c0u, 0x100fff60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ffee8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ffed8u>>(type);
}

void GerudoQueenBattle::loadParams_() { getStaticParam(&mRetireFrame_s, "RetireFrame"); }

BOTW_EXPORT(0x02650ad4, &GerudoQueenBattle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265012c, &GerudoQueenBattle::loadParams_);

} // namespace uking::ai
