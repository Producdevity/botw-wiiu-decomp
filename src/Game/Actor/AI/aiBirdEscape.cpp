// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiBirdEscape.h"
#include "Game/Actor/AI/aiSkeleton.h"

#include <cstring>
#include <limits>

namespace uking::ai {

namespace {

struct BirdActorVtableView {
    BOTW_PAD(0x0, 0xe8);
    be<u32> mVtable;
};
BOTW_CHECK_OFFSET(BirdActorVtableView, mVtable, 0xe8);

struct BirdSub43CView {
    BOTW_PAD(0x0, 0x4);
    be<u32> mField4;
};
BOTW_CHECK_OFFSET(BirdSub43CView, mField4, 0x4);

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

void BirdEscape::calc_() {
    constexpr f32 kEps = std::numeric_limits<f32>::epsilon();
    if (static_cast<f32>(mTimer) > kEps) {
        botw::abi::call<void>(0x037924b4u, &mTimer);
        if (!(static_cast<f32>(mTimer) > kEps)) {
#if BOTW_GUEST_LAYOUT
            auto* actor =
                reinterpret_cast<BirdActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
            const u32 fn1 =
                *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x43cu);
            if (botw::abi::call<void*>(fn1, actor) != nullptr) {
                actor =
                    reinterpret_cast<BirdActorVtableView*>(static_cast<ksys::act::Actor*>(mActor));
                const u32 fn2 =
                    *botw::guest_to_host<be<u32>>(static_cast<u32>(actor->mVtable) + 0x43cu);
                auto* sub = botw::abi::call<BirdSub43CView*>(fn2, actor);
                sub->mField4 = 0u;
            }
#endif
            botw::abi::call<void>(0x037979f8u, static_cast<ksys::act::Actor*>(mActor), 4, 0, 0);
        }
    }

    auto* child = vcallSelf<ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (vcallSelf<s32, 0x2cu>(child) == 0 && vcallSelf<s32, 0x24u>(child) == 0) {
        vcallSelf<void, 0x34u>(child);
        return;
    }

    {
        botw::GuestLocal<sead::SafeString> k1(sead::SafeString::fromGuestAddr(0x100d4c60u));
        if (botw::abi::call<s32>(0x037b82e8u, this, k1.ptr()) != 0) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x100d4c58u, "Escape"),
                                  static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
            return;
        }
    }

    {
        botw::GuestLocal<sead::SafeString> k2(sead::SafeString::fromGuestAddr(0x100d4c58u));
        if (botw::abi::call<s32>(0x037b82e8u, this, k2.ptr()) != 0 &&
            readRawBool(mIsUseEscapeEnd_s) != 0u) {
            botw::abi::call<void>(0x037b8284u, this, guestCString(0x100d4c6cu, "EscapeEnd"),
                                  static_cast<ksys::act::ai::InlineParamPack*>(nullptr));
            return;
        }
    }

    botw::abi::call<void>(0x030ea2ccu, this);
}

bool BirdEscape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b648u, 0x1048b644u, 0x100d4bf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d4be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d4bd4u>>(type);
}

void BirdEscape::loadParams_() {
    getStaticParam(&mForceEndTimer_s, "ForceEndTimer");
    getStaticParam(&mIsUseEscapeBefore_s, "IsUseEscapeBefore");
    getStaticParam(&mIsUseEscapeEnd_s, "IsUseEscapeEnd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getMapUnitParam(&mIsLocatorCreate_m, "IsLocatorCreate");
}

bool BirdEscape::isChangeable() const { return false; }

BOTW_EXPORT(0x02514600, &BirdEscape::calc_);
BOTW_EXPORT(0x02514e74, &BirdEscape::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x025148e0, &BirdEscape::loadParams_);

BOTW_EXPORT(0x02514f30, &BirdEscape::isChangeable);

} // namespace uking::ai
