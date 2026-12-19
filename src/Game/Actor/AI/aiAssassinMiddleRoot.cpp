// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

AssassinMiddleRoot* AssassinMiddleRoot::construct(AssassinMiddleRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<AssassinMiddleRoot*>(detail::allocObject(0x22cu));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x100d12a0u);

    detail::writeField<u32>(self, 0x130, 0u);
    detail::writeGuestPtr(self, 0x134, 0x10263a00u);
    detail::writeGuestPtr(self, 0x138, 0x10263910u);
    detail::writeGuestPtr(self, 0x13c, 0x10263a00u);
    detail::writeGuestPtr(self, 0x140, 0x10263910u);
    detail::writeField<u32>(self, 0x144, 0u);

    botw::abi::call<void>(0x03124ee4u, detail::addOffset(self, 0x148));
    detail::writeGuestPtr(self, 0x154, 0x100d1408u);
    detail::writeField<u16>(self, 0x158, 0xffffu);
    detail::writeField<u16>(self, 0x15a, 0xffffu);
    for (s32 off = 4; off <= 0x30; off += 4)
        detail::writeField<u32>(self, 0x158 + off, detail::readGlobal<u32>(0x10549860u + off));
    detail::writeField<u32>(self, 0x18c, detail::readGlobal<u32>(0x10549e00u));
    detail::writeField<u32>(self, 0x190, detail::readGlobal<u32>(0x10549e04u));
    detail::writeField<u32>(self, 0x194, detail::readGlobal<u32>(0x10549e08u));

    botw::abi::call<void>(0x0312496cu, detail::addOffset(self, 0x198));

    const u32 actor_raw = detail::readField<u32>(self, 0x0);
    detail::writeField<u32>(self, 0x20c, actor_raw + 0x3d4u);
    detail::writeField<u32>(self, 0x210, 0x08000008u);
    detail::writeField<u8>(self, 0x214, 0u);
    detail::writeGuestPtr(self, 0x218, 0x100d117cu);
    detail::writeGuestPtr(self, 0x218, 0x100d1194u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x21c));
    detail::writeField<u32>(self, 0x228, 0u);
    return self;
}

void AssassinMiddleRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mPodModelUnitIdx_s, "PodModelUnitIdx");
    getStaticParam(&mPodNodeName_s, "PodNodeName");
    getStaticParam(&mSheathOffset_s, "SheathOffset");
    getStaticParam(&mMagicUsePartsName_s, "MagicUsePartsName");
}

bool AssassinMiddleRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025e7548u, this, heap);
}

void AssassinMiddleRoot::leave_() { botw::abi::call<void>(0x025e83d8u, this); }

bool AssassinMiddleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b480u, 0x1048b484u, 0x100d11acu>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x100d115cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d114cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d113cu>>(type);
}

BOTW_EXPORT(0x02500600, &AssassinMiddleRoot::construct);
BOTW_EXPORT(0x02500a94, &AssassinMiddleRoot::loadParams_);

BOTW_EXPORT(0x025008d0, &AssassinMiddleRoot::init_);
BOTW_EXPORT(0x02500a90, &AssassinMiddleRoot::leave_);
BOTW_EXPORT(0x02501348, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02501500, &AssassinMiddleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
