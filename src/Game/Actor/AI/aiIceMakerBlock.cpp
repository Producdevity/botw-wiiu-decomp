// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiIceMakerBlock.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void IceMakerBlock::loadParams_() {
    getStaticParam(&mSubRigidStartOffset_s, "SubRigidStartOffset");
    getStaticParam(&mSubRigidEndOffset_s, "SubRigidEndOffset");
    getStaticParam(&mSubRigidExOffset_s, "SubRigidExOffset");
}

bool IceMakerBlock::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6a8u, 0x1048c6a4u, 0x10112d50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10112d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10112d20u>>(type);
}

BOTW_EXPORT(0x026cf974, &IceMakerBlock::loadParams_);

BOTW_EXPORT(0x026cffc8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d01d4, &IceMakerBlock::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
