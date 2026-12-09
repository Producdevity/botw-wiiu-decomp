// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHeroSoulGiftRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void HeroSoulGiftRoot::loadParams_() {
    getStaticParam(&mUseInitMtxForBasePos_s, "UseInitMtxForBasePos");
    getStaticParam(&mUseInitMtxForBaseRot_s, "UseInitMtxForBaseRot");
    getStaticParam(&mPosOffset_s, "PosOffset");
    getStaticParam(&mRotOffset_s, "RotOffset");
}

bool HeroSoulGiftRoot::init_(sead::Heap* heap) { return true; }

bool HeroSoulGiftRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b0u, 0x1048c1b4u, 0x1010dce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010dcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010dcc0u>>(type);
}

BOTW_EXPORT(0x026a82cc, &HeroSoulGiftRoot::loadParams_);

BOTW_EXPORT(0x026a7f3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026a7f90, &HeroSoulGiftRoot::init_);
BOTW_EXPORT(0x026a8be0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026a8c28, &HeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
