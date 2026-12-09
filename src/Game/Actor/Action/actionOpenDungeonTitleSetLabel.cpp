// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonTitleSetLabel.h"

namespace uking::action {

void OpenDungeonTitleSetLabel::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
}

bool OpenDungeonTitleSetLabel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fdcu, 0x10489fe0u, 0x1008bb58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008bb48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008bb38u>>(type);
}

BOTW_EXPORT(0x02349de8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234a104, &OpenDungeonTitleSetLabel::loadParams_);
BOTW_EXPORT(0x0234a9f8, &OpenDungeonTitleSetLabel::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
