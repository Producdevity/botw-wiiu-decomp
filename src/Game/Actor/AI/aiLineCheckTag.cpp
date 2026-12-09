// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLineCheckTag.h"

namespace uking::ai {

bool LineCheckTag::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca4cu, 0x1048ca48u, 0x1011f888u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011f878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011f868u>>(type);
}

void LineCheckTag::leave_() {}

void LineCheckTag::loadParams_() {
    getMapUnitParam(&mLineCheckType_m, "LineCheckType");
    getMapUnitParam(&mLineCheckVec_m, "LineCheckVec");
}

BOTW_EXPORT(0x0272fd2c, &LineCheckTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0272fbe0, &LineCheckTag::leave_);
BOTW_EXPORT(0x0272fbe4, &LineCheckTag::loadParams_);

} // namespace uking::ai
