// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenDungeonSmallTitleSetLabel.h"

namespace uking::action {

void OpenDungeonSmallTitleSetLabel::loadParams_() {
    getStaticParam(&mMstxt_s, "Mstxt");
    getDynamicParam(&mSubMstxt_d, "SubMstxt");
    getDynamicParam(&mLabelName_d, "LabelName");
}

bool OpenDungeonSmallTitleSetLabel::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489fccu, 0x10489fd0u, 0x1008b7ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008b7bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008b7acu>>(type);
}

BOTW_EXPORT(0x023483c4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023486dc, &OpenDungeonSmallTitleSetLabel::loadParams_);
BOTW_EXPORT(0x02348fd0, &OpenDungeonSmallTitleSetLabel::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
