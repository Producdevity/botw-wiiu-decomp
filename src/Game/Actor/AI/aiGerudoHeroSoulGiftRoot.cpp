// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGerudoHeroSoulGiftRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

GerudoHeroSoulGiftRoot* GerudoHeroSoulGiftRoot::construct(GerudoHeroSoulGiftRoot* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<GerudoHeroSoulGiftRoot*>(action::detail::allocObject(0xa4u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026a7e70u, self, arg);
    const u32 actor_raw = action::detail::readField<u32>(self, 0x0);
    action::detail::writeField<u32>(self, 0x64, 0u);
    action::detail::writeField<u32>(self, 0x68, 10u);
    action::detail::writeField<u8>(self, 0x6c, 0u);
    action::detail::writeField<u8>(self, 0x6d, 0u);
    action::detail::setVtable(self, 0xc, 0x100ffd94u);

    action::detail::writeGuestPtr(self, 0x70, actor_raw + 0x3d4u);
    action::detail::writeField<u32>(self, 0x74, 0x0800009bu);
    action::detail::writeField<u8>(self, 0x78, 0u);
    action::detail::setVtable(self, 0x7c, 0x100ffd00u);
    action::detail::setVtable(self, 0x7c, 0x100ffd40u);

    action::detail::writeGuestPtr(self, 0x80, actor_raw + 0x3d4u);
    action::detail::writeField<u32>(self, 0x84, 0x0800001du);
    action::detail::writeField<u8>(self, 0x88, 0u);
    action::detail::setVtable(self, 0x8c, 0x100ffd00u);
    action::detail::setVtable(self, 0x8c, 0x100ffd18u);

    botw::abi::call<void>(0x0378dca0u, action::detail::addOffset(self, 0x90));
    action::detail::writeField<u32>(self, 0x9c, action::detail::readGlobal<u32>(0x100ffd58u));
    action::detail::writeField<u32>(self, 0xa0, 0u);
    return self;
}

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

BOTW_EXPORT(0x0264d5f0, &GerudoHeroSoulGiftRoot::construct);
BOTW_EXPORT(0x0264dd9c, &GerudoHeroSoulGiftRoot::loadParams_);

BOTW_EXPORT(0x0264d7dc, &GerudoHeroSoulGiftRoot::init_);
BOTW_EXPORT(0x0264e15c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0264e1a4, &GerudoHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
