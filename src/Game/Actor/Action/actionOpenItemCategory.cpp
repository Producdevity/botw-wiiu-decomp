// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOpenItemCategory.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void OpenItemCategory::loadParams_() { getDynamicParam(&mCategory_d, "Category"); }

bool OpenItemCategory::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ffcu, 0x1048a000u, 0x1008c254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008c244u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008c234u>>(type);
}

BOTW_EXPORT(0x0234d194, &constructAction<OpenItemCategory, 0x1008c278u>);
BOTW_EXPORT(0x0234d200, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0234d290, &OpenItemCategory::loadParams_);
BOTW_EXPORT(0x0234d6b0, &OpenItemCategory::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
