// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMini2ndBattleAttack.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

GuardianMini2ndBattleAttack*
GuardianMini2ndBattleAttack::construct(GuardianMini2ndBattleAttack* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<GuardianMini2ndBattleAttack*>(detail::allocObject(0x84u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x037b7cf0u, self, arg);
    detail::writeGuestPtr(self, 0x0c, 0x101080c4u);

    detail::writeGuestPtr(self, 0x20, 0x10263a00u);
    detail::writeGuestPtr(self, 0x24, 0x10263910u);
    detail::writeField<u32>(self, 0x28, 0u);
    detail::writeField<u32>(self, 0x2c, 0u);

    const u32 f1 = detail::readGlobal<u32>(0x10107f78u);
    const u32 f2 = detail::readGlobal<u32>(0x10107f7cu);
    for (s32 off = 0x30; off <= 0x38; off += 4)
        detail::writeField<u32>(self, off, f1);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x3c));
    detail::writeField<u32>(self, 0x48, f1);
    detail::writeField<u32>(self, 0x4c, f1);
    detail::writeField<u32>(self, 0x50, f2);

    const u32 self_addr = detail::guestAddrOf(self);
    for (s32 off = 0x54; off <= 0x60; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x64, 0x10107f30u);
    detail::writeField<u32>(self, 0x68, self_addr);
    detail::writeGuestPtr(self, 0x64, 0x101081d4u);

    for (s32 off = 0x6c; off <= 0x78; off += 4)
        detail::writeField<u32>(self, off, 0u);
    detail::writeGuestPtr(self, 0x7c, 0x10107f30u);
    detail::writeField<u32>(self, 0x80, self_addr);
    detail::writeGuestPtr(self, 0x7c, 0x101081fcu);
    return self;
}

bool GuardianMini2ndBattleAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c454u, 0x1048c458u, 0x10107f58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10107f20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10107f10u>>(type);
}

void GuardianMini2ndBattleAttack::loadParams_() {
    getStaticParam(&mAscendingCurrentName_s, "AscendingCurrentName");
    getStaticParam(&mAscendingCurrentTime_s, "AscendingCurrentTime");
    getAITreeVariable(&mGuardianMiniChanceTimeState_a, "GuardianMiniChanceTimeState");
}

BOTW_EXPORT(0x0267ccf0, &GuardianMini2ndBattleAttack::construct);
BOTW_EXPORT(0x0267dfa0, &GuardianMini2ndBattleAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0267db2c, &GuardianMini2ndBattleAttack::loadParams_);

} // namespace uking::ai
