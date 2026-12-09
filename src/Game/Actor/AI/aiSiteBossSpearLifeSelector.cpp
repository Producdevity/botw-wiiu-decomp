// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSiteBossSpearLifeSelector.h"

namespace uking::ai {

bool SiteBossSpearLifeSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048db68u, 0x1048db6cu, 0x1015973cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015972cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015971cu>>(type);
}

void SiteBossSpearLifeSelector::leave_() {}

void SiteBossSpearLifeSelector::loadParams_() {
    getStaticParam(&mPatternChangeLife2_s, "PatternChangeLife2");
    getStaticParam(&mPatternChangeLife3_s, "PatternChangeLife3");
}

BOTW_EXPORT(0x028d3978, &SiteBossSpearLifeSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028d2d1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028d3550, &SiteBossSpearLifeSelector::leave_);
BOTW_EXPORT(0x028d3554, &SiteBossSpearLifeSelector::loadParams_);

} // namespace uking::ai
