// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseVanish.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct VanishParamEntryView {
    BOTW_PAD(0x00, 0x2c);
    be<s32> mField2c{};
};
BOTW_CHECK_OFFSET(VanishParamEntryView, mField2c, 0x2c);

struct VanishParamHolderView {
    BOTW_PAD(0x00, 0x240);
    be<u32> mCount240{};
    gptr<gptr<VanishParamEntryView>> mArr244{};
};
BOTW_CHECK_OFFSET(VanishParamHolderView, mCount240, 0x240);
BOTW_CHECK_OFFSET(VanishParamHolderView, mArr244, 0x244);

struct VanishSub39cView {
    BOTW_PAD(0x00, 0x78);
    gptr<VanishParamHolderView> mHolder78{};
};
BOTW_CHECK_OFFSET(VanishSub39cView, mHolder78, 0x78);

struct VanishActorView {
    BOTW_PAD(0x00, 0x39c);
    gptr<VanishSub39cView> mSub39c{};
    BOTW_PAD(0x3a0, 0x15c);
    be<u32> mField4fc{};
};
BOTW_CHECK_OFFSET(VanishActorView, mSub39c, 0x39c);
BOTW_CHECK_OFFSET(VanishActorView, mField4fc, 0x4fc);

struct VanishSub41cView {
    BOTW_PAD(0x00, 0x100);
    be<u32> mFlags100{};
};
BOTW_CHECK_OFFSET(VanishSub41cView, mFlags100, 0x100);

} // namespace

void HorseVanish::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));

    auto* actor = reinterpret_cast<VanishActorView*>(detail::ptrOf(mActor));
    if (static_cast<u32>(actor->mField4fc) != 0u) {
        botw::abi::call<void>(0x0379f010u, actor, 1, 0);
    } else {
        auto* sub = detail::vcallAt<const be<u8>*>(actor, 0xe8, 0x43c);
        if (sub != nullptr && static_cast<u8>(*sub) == 0u) {
            botw::abi::call<void>(0x037970d4u, detail::ptrOf(mActor), 0);
        } else {
            botw::abi::call<void>(0x03797a04u, detail::ptrOf(mActor), 1, 0, 0);
        }
    }

    actor = reinterpret_cast<VanishActorView*>(detail::ptrOf(mActor));
    auto* holder = detail::ptrOf(detail::ptrOf(actor->mSub39c)->mHolder78);
    const u32 idx = static_cast<u32>(holder->mCount240) > 52u ? 52u : 0u;
    auto* entry = detail::ptrOf(detail::ptrOf(holder->mArr244)[idx]);
    if (static_cast<s32>(entry->mField2c) == 9) {
        botw::GuestLocal<sead::SafeString> key;
        *reinterpret_cast<be<u32>*>(key.ptr()) = 0x1006fbe8u;
        *(reinterpret_cast<be<u32>*>(key.ptr()) + 1) = 0x10263910u;
        botw::abi::call<void>(0x032002d4u, detail::readGlobalPtr(0x1046d5b0u), 0, key.ptr());
    }

    if (auto* sub41c = detail::vcallAt<VanishSub41cView*>(detail::ptrOf(mActor), 0xe8, 0x41c)) {
        sub41c->mFlags100 = 512u;
    }
    if (auto* sub30c = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x30c)) {
        botw::abi::call<void>(0x03195b04u, sub30c);
    }
}

bool HorseVanish::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104895b0u, 0x104895b4u, 0x1006fbb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006fba8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006fb98u>>(type);
}

BOTW_EXPORT(0x0229e600, &constructAction<HorseVanish, 0x1006fc08u>);
BOTW_EXPORT(0x0229e664, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0229e6c0, &HorseVanish::enter_);
BOTW_EXPORT(0x0229e994, &HorseVanish::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
