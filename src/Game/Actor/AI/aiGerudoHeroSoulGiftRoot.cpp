// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGerudoHeroSoulGiftRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void GerudoHeroSoulGiftRoot::loadParams_() {
    botw::abi::call<void>(0x026a82ccu, this); // uking::ai::HeroSoulGiftRoot::loadParams_
    getStaticParam(&mMaxLength_s, "MaxLength");
}

bool GerudoHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026a7f90u, this, heap);
}

bool GerudoHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b8u, 0x1048c1bcu, 0x100ffd30u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b0u, 0x1048c1b4u, 0x100ffce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100ffcd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ffcc0u>>(type);
}

BOTW_EXPORT(0x0264dd9c, &GerudoHeroSoulGiftRoot::loadParams_);

BOTW_EXPORT(0x0264d7dc, &GerudoHeroSoulGiftRoot::init_);
BOTW_EXPORT(0x0264e15c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264e1a4, &GerudoHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
