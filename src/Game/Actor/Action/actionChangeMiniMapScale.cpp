// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeMiniMapScale.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void ChangeMiniMapScale::loadParams_() { getDynamicParam(&mScaleLevel_d, "ScaleLevel"); }

bool ChangeMiniMapScale::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ba4u, 0x10487ba8u, 0x10029f40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029f30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029f20u>>(type);
}

BOTW_EXPORT(0x02136b60, &constructAction<ChangeMiniMapScale, 0x10029f64u>);
BOTW_EXPORT(0x02136bcc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02136c60, &ChangeMiniMapScale::loadParams_);
BOTW_EXPORT(0x02137080, &ChangeMiniMapScale::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
