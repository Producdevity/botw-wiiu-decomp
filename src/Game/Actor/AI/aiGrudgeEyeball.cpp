// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGrudgeEyeball.h"

namespace uking::ai {

bool GrudgeEyeball::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c31cu, 0x1048c320u, 0x10105844u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010580cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101057fcu>>(type);
}

bool GrudgeEyeball::init_(sead::Heap* heap) { return true; }

void GrudgeEyeball::loadParams_() { getMapUnitParam(&mEyeballFirstState_m, "EyeballFirstState"); }

BOTW_EXPORT(0x02671468, &GrudgeEyeball::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02670c04, &GrudgeEyeball::init_);
BOTW_EXPORT(0x026712e8, &GrudgeEyeball::loadParams_);

} // namespace uking::ai
