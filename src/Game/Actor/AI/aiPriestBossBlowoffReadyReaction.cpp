#include "Game/Actor/AI/aiPriestBossBlowoffReadyReaction.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

PriestBossBlowoffReadyReaction*
PriestBossBlowoffReadyReaction::construct(PriestBossBlowoffReadyReaction* self,
                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<PriestBossBlowoffReadyReaction*>(detail::allocObject(0x58u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    void* actor = detail::readPtr(self, 0x0);
    detail::writeField<u32>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x0c, 0x1013c30cu);

    detail::writeField<u8>(self, 0x2c, 0u);
    detail::writeField<u32>(self, 0x24, detail::guestAddrOf(actor) + 0x3d4u);
    detail::writeField<u32>(self, 0x30, 0x1013c2acu);
    detail::writeField<u32>(self, 0x28, 0x080000dau);
    detail::writeField<u32>(self, 0x30, 0x1013c2c4u);

    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x44, 0u);
    detail::writeField<u32>(self, 0x48, 0u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x4c));
    return self;
}

bool PriestBossBlowoffReadyReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2e8u, 0x1048d2ecu, 0x1013c29cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013c28cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013c27cu>>(type);
}

BOTW_EXPORT(0x0280f55c, &PriestBossBlowoffReadyReaction::construct);
BOTW_EXPORT(0x0280f944, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0280f980, &aiPostLeave);
BOTW_EXPORT(0x0280f994, &PriestBossBlowoffReadyReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
