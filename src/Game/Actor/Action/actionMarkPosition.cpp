// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMarkPosition.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void MarkPosition::loadParams_() {
    getDynamicParam(&mPositionX_d, "PositionX");
    getDynamicParam(&mPositionY_d, "PositionY");
    getDynamicParam(&mPositionZ_d, "PositionZ");
}

bool MarkPosition::init_(sead::Heap* heap) { return true; }

bool MarkPosition::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489a48u, 0x10489a4cu, 0x1007be38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007be28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007be18u>>(type);
}

BOTW_EXPORT(0x022f4710, &MarkPosition::loadParams_);

BOTW_EXPORT(0x022f45d4, &constructAction<MarkPosition, 0x1007be80u>);
BOTW_EXPORT(0x022f4660, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022f4708, &MarkPosition::init_);
BOTW_EXPORT(0x022f4f14, &MarkPosition::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
