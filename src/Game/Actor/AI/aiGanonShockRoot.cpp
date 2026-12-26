// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGanonShockRoot.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cstring>

namespace uking::ai {

namespace {

constexpr actor::RuntimeType kGanonType{0x10488f34u, 0x10488f38u, 0x100fec7cu};

} // namespace

namespace detail = uking::action::detail;

namespace {

struct GanonShockCalcActorView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
    BOTW_PAD(0xec, 0xdb8);
    be<u32> mFlagsEA4;
};
BOTW_CHECK_OFFSET(GanonShockCalcActorView, mVtable, 0xe8);
BOTW_CHECK_OFFSET(GanonShockCalcActorView, mFlagsEA4, 0xea4);

u8 readRawBool(const be<bool>* ptr) {
    u8 v = 0u;
    std::memcpy(&v, ptr, sizeof(v));
    return v;
}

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

void GanonShockRoot::calc_() {
    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<s32, 0x2cu>(child) == 0 && vcallSelf<s32, 0x24u>(child) == 0)
        return;

    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x100fecbcu));
    if (botw::abi::call<s32>(0x037b82e8u, this, key.ptr()) != 0 &&
        readRawBool(mIsDoRecoverAction_s) != 0u) {
        using GanonType = sead::RuntimeTypeInfo::TypeNode<0x10488f34u, 0x10488f38u, 0x100fec7cu>;
        auto* ganon = reinterpret_cast<GanonShockCalcActorView*>(
            dynamicCast<GanonType>(rawPtr(mActor), 0xe8u));
        if (ganon != nullptr && (static_cast<u32>(ganon->mFlagsEA4) & 0x2u) != 0u) {
#if BOTW_GUEST_LAYOUT
            const u32 fn = *botw::guest_to_host<be<u32>>(static_cast<u32>(ganon->mVtable) + 0x2bcu);
            auto* sub = botw::abi::call<be<u32>*>(fn, ganon);
#else
            be<u32>* sub = nullptr;
#endif
            if (sub == nullptr || static_cast<u32>(*sub) != 0u) {
                botw::abi::call<void>(0x037b8284u, this, guestCString(0x100fecacu, "Recover"),
                                      static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
                return;
            }
        }
    }

    botw::abi::call<void>(0x030ea2ccu, this);
}

bool GanonShockRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c178u, 0x1048c17cu, 0x100fec2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fec1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fec0cu>>(type);
}

bool GanonShockRoot::init_(sead::Heap* heap) { return true; }

void GanonShockRoot::loadParams_() {
    getStaticParam(&mIsDoRecoverAction_s, "IsDoRecoverAction");
    getStaticParam(&mIsGuardJust_s, "IsGuardJust");
}

void GanonShockRoot::leave_() {
    constexpr s32 kFlagsOffset = 0xea4;
    constexpr s32 kChangedFlagsOffset = 0xec8;
    constexpr u32 kIsShocked = 0x2;
    constexpr u32 kIsShockEnded = 0x4;
    constexpr u32 kIsShockedByAttack = 0x400;
    constexpr u32 kIsShockedByGuardJust = 0x800;
    auto* ganon = actor::dynamicCast<actor::ActorView, kGanonType>(detail::ptrOf(mActor));
    if (ganon == nullptr)
        return;
    u32 flags = detail::readField<u32>(ganon, kFlagsOffset);
    if ((flags & kIsShocked) == 0u)
        return;
    flags &= detail::readBool(*mIsGuardJust_s) ? ~kIsShockedByGuardJust : ~kIsShockedByAttack;
    const u16 changed = detail::readField<u16>(ganon, kChangedFlagsOffset);
    detail::writeField<u32>(ganon, kFlagsOffset, flags | kIsShockEnded);
    detail::writeField<u16>(ganon, kChangedFlagsOffset, static_cast<u16>(changed | 1u));
    if (!detail::readBool(*mIsDoRecoverAction_s))
        botw::abi::call<void>(0x024764b8u, ganon);
}

BOTW_EXPORT(0x02646198, &GanonShockRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02645930, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02645b14, &GanonShockRoot::init_);
BOTW_EXPORT(0x02645c0c, &GanonShockRoot::calc_);
BOTW_EXPORT(0x02645e74, &GanonShockRoot::loadParams_);

BOTW_EXPORT(0x026458c0, (&constructAiZero<GanonShockRoot, kAiCtor, 0x100fed00u>));
BOTW_EXPORT(0x02645d90, &GanonShockRoot::leave_);

} // namespace uking::ai
