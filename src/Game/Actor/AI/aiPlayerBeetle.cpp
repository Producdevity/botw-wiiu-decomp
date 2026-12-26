#include "Game/Actor/AI/aiPlayerBeetle.h"

namespace uking::ai {

namespace {

struct PlayerBeetleActorView {
    BOTW_PAD(0x0, 0x8d8);
    be<u32> mField8D8;
    u8 mField8DC[0x4];
    be<u32> mField8E0;
    u8 mField8E4[0x8];
    BOTW_PAD(0x8ec, 0x11f8);
    be<f32> mField1AE4;
    be<f32> mField1AE8;
};
BOTW_CHECK_OFFSET(PlayerBeetleActorView, mField8D8, 0x8d8);
BOTW_CHECK_OFFSET(PlayerBeetleActorView, mField8DC, 0x8dc);
BOTW_CHECK_OFFSET(PlayerBeetleActorView, mField8E0, 0x8e0);
BOTW_CHECK_OFFSET(PlayerBeetleActorView, mField1AE4, 0x1ae4);
BOTW_CHECK_OFFSET(PlayerBeetleActorView, mField1AE8, 0x1ae8);

const char* guestCString(u32 addr, const char* fallback) {
#if BOTW_GUEST_LAYOUT
    (void)fallback;
    return botw::guest_to_host<const char>(addr);
#else
    (void)addr;
    return fallback;
#endif
}

} // namespace

void PlayerBeetle::calc_() {
    if (botw::abi::call<s32>(0x037b84ecu, this) != 0)
        return;

    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101de6d0u));
        if (botw::abi::call<s32>(0x037b82e8u, this, key.ptr()) != 0) {
            botw::abi::call<void>(0x03079a24u, 10);
            botw::abi::call<void>(0x030ea2ccu, this);
        }
    }

    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<s32, 0x2cu>(child) != 0 || vcallSelf<s32, 0x24u>(child) != 0) {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x101de6c8u));
        if (botw::abi::call<s32>(0x037b82e8u, this, key.ptr()) != 0) {
            auto* actor =
                reinterpret_cast<PlayerBeetleActorView*>(static_cast<ksys::act::Actor*>(mActor));
            botw::abi::call<void>(0x04004fd8u, actor->mField8DC, 0, 16);
            actor =
                reinterpret_cast<PlayerBeetleActorView*>(static_cast<ksys::act::Actor*>(mActor));
            actor->mField8D8 = 0u;
            actor =
                reinterpret_cast<PlayerBeetleActorView*>(static_cast<ksys::act::Actor*>(mActor));
            actor->mField8E0 = static_cast<u32>(actor->mField8E0) | 0x00100000u;
            actor =
                reinterpret_cast<PlayerBeetleActorView*>(static_cast<ksys::act::Actor*>(mActor));
            actor->mField1AE4 = 0.0f;
            actor->mField1AE8 = 0.0f;
            botw::abi::call<void>(0x02d007b4u, this, guestCString(0x101de6d0u, "Wait"), 0x0u);
        }
    }
}

bool PlayerBeetle::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104901e8u, 0x10491190u, 0x101de6acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101de69cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101de68cu>>(type);
}

BOTW_EXPORT(0x02d006ec, (&constructAiZero<PlayerBeetle, kAiCtor, 0x101de6f4u>));
BOTW_EXPORT(0x02d0084c, &PlayerBeetle::calc_);
BOTW_EXPORT(0x02d00cf8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02d00d34, &aiPostLeave);
BOTW_EXPORT(0x02d00d50, &PlayerBeetle::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02d00e0c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
