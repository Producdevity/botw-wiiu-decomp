// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormRRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

SandwormRRoot* SandwormRRoot::construct(SandwormRRoot* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<SandwormRRoot*>(detail::allocObject(0x1a8u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x025e6eb4u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x1014e628u);

    detail::writeField<u32>(self, 0x130, 0u);
    detail::writeField<u32>(self, 0x134, 0u);
    detail::writeField<u32>(self, 0x138, 0u);

    detail::writeGuestPtr(self, 0x15c, 0x1014e478u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x13c));
    detail::writeField<u32>(self, 0x148, 0xffffffffu);
    detail::writeField<u32>(self, 0x14c, 0xffffffffu);
    detail::writeField<u32>(self, 0x150, 0u);
    detail::writeField<u32>(self, 0x154, 0u);
    detail::writeField<u8>(self, 0x158, 0u);
    detail::writeGuestPtr(self, 0x15c, 0x1014e540u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x160));
    detail::writeField<u32>(self, 0x16c, 0u);

    const u32 f_val = detail::readGlobal<u32>(0x1014e574u);
    detail::writeField<u32>(self, 0x170, detail::readField<u32>(self, 0x0));
    detail::writeField<u32>(self, 0x174, f_val);
    detail::writeField<u32>(self, 0x178, f_val);
    detail::writeField<u32>(self, 0x17c, f_val);

    for (s32 off = 0x180; off < 0x190; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x190, 0x1014e498u);
    detail::writeField<u32>(self, 0x194, detail::guestAddrOf(self));
    detail::writeGuestPtr(self, 0x190, 0x1014e798u);

    detail::writeGuestPtr(self, 0x198, 0x101af4e8u);
    detail::writeField<u32>(self, 0x19c, detail::readGlobal<u32>(0x1014e578u));
    detail::writeField<u32>(self, 0x1a0, 0u);
    detail::writeField<u8>(self, 0x1a4, 0u);
    return self;
}

void SandwormRRoot::loadParams_() {
    botw::abi::call<void>(0x025e83dcu, this); // uking::ai::EnemyRoot::loadParams_
    getStaticParam(&mSandOffset_s, "SandOffset");
    getStaticParam(&mWeakPointDamageRate_s, "WeakPointDamageRate");
    getStaticParam(&mWeakChimicalDamageRate_s, "WeakChimicalDamageRate");
}

bool SandwormRRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d890u, 0x1048d894u, 0x1014e4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104892c8u, 0x1048b1fcu, 0x1014e458u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014e448u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014e438u>>(type);
}

BOTW_EXPORT(0x0288a680, &SandwormRRoot::construct);
BOTW_EXPORT(0x0288b708, &SandwormRRoot::loadParams_);

BOTW_EXPORT(0x0288c3d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0288c58c, &SandwormRRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
