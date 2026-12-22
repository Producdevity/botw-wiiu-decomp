#include "Game/Actor/AI/aiZoraHeroRelicBattleRidePlayer.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

ZoraHeroRelicBattleRidePlayer*
ZoraHeroRelicBattleRidePlayer::construct(ZoraHeroRelicBattleRidePlayer* self, const InitArg* arg) {
    if (!self) {
        self = botw::abi::call<ZoraHeroRelicBattleRidePlayer*>(kOperatorNew, 0x80u);
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kAiCtor, self, arg);
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(0x10177fecu);
    fieldAt<be<u32>>(self, 0x20u) = 0u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x24u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x30u);
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x3cu);

    fieldAt<be<u32>>(self, 0x68u) = 0x10177f00u;
    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x48u);
    fieldAt<be<s32>>(self, 0x54u) = -1;
    fieldAt<be<s32>>(self, 0x58u) = -1;
    fieldAt<be<u32>>(self, 0x5cu) = 0u;
    fieldAt<be<u32>>(self, 0x60u) = 0u;
    fieldAt<u8>(self, 0x64u) = 0u;
    fieldAt<be<u32>>(self, 0x68u) = 0x101acf38u;

    botw::abi::call<void>(0x0378dca0u, reinterpret_cast<u8*>(self) + 0x6cu);
    fieldAt<be<u32>>(self, 0x78u) = 0u;
    fieldAt<u8>(self, 0x7cu) = 0u;
#else
    (void)arg;
#endif
    return self;
}

bool ZoraHeroRelicBattleRidePlayer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3c8u, 0x1048e3ccu, 0x10177ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10177ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10177ec0u>>(type);
}

BOTW_EXPORT(0x029a9c90, &ZoraHeroRelicBattleRidePlayer::construct);
BOTW_EXPORT(0x029ab064, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029ab0a0, &aiPostLeave);
BOTW_EXPORT(0x029ab0b0, &ZoraHeroRelicBattleRidePlayer::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
