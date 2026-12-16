// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseManeGrabbedAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct GrabASSub98View {
    BOTW_PAD(0x00, 0x18);
    be<s32> mVal18{};
};
BOTW_CHECK_OFFSET(GrabASSub98View, mVal18, 0x18);

struct GrabASListView {
    BOTW_PAD(0x00, 0x94);
    be<s32> mCount94{};
    gptr<GrabASSub98View> mSub98{};
};
BOTW_CHECK_OFFSET(GrabASListView, mCount94, 0x94);
BOTW_CHECK_OFFSET(GrabASListView, mSub98, 0x98);

struct GrabParamEntryView {
    BOTW_PAD(0x00, 0x60);
    be<u32> mVal60{};
};
BOTW_CHECK_OFFSET(GrabParamEntryView, mVal60, 0x60);

struct GrabParamTableView {
    BOTW_PAD(0x000, 0x240);
    be<u32> mCount{};
    gptr<gptr<GrabParamEntryView>> mEntries{};
};
BOTW_CHECK_OFFSET(GrabParamTableView, mCount, 0x240);
BOTW_CHECK_OFFSET(GrabParamTableView, mEntries, 0x244);

struct GrabParamOwnerView {
    BOTW_PAD(0x00, 0x78);
    gptr<GrabParamTableView> mTable{};
};
BOTW_CHECK_OFFSET(GrabParamOwnerView, mTable, 0x78);

struct GrabSelfActorView {
    BOTW_PAD(0x000, 0x394);
    gptr<GrabASListView> mASList{};
    BOTW_PAD(0x398, 0x1b0);
    u8 mSub548[0x04]{};
};
BOTW_CHECK_OFFSET(GrabSelfActorView, mASList, 0x394);
BOTW_CHECK_OFFSET(GrabSelfActorView, mSub548, 0x548);

struct GrabHorseActorView {
    BOTW_PAD(0x000, 0x04);
    u8 mSub4[0x32c]{};
    gptr<void> mModel330{};
    BOTW_PAD(0x334, 0x60);
    gptr<GrabASListView> mASList{};
    BOTW_PAD(0x398, 0x04);
    gptr<GrabParamOwnerView> mParamOwner{};
};
BOTW_CHECK_OFFSET(GrabHorseActorView, mSub4, 0x04);
BOTW_CHECK_OFFSET(GrabHorseActorView, mModel330, 0x330);
BOTW_CHECK_OFFSET(GrabHorseActorView, mASList, 0x394);
BOTW_CHECK_OFFSET(GrabHorseActorView, mParamOwner, 0x39c);

struct GrabRiderActorView {
    BOTW_PAD(0x000, 0x330);
    gptr<void> mModel330{};
};
BOTW_CHECK_OFFSET(GrabRiderActorView, mModel330, 0x330);

struct GrabHorseCtrlView {
    BOTW_PAD(0x000, 0x100);
    u8 mSub100[0x04]{};
};
BOTW_CHECK_OFFSET(GrabHorseCtrlView, mSub100, 0x100);

struct GrabSlotPair {
    gptr<void> mFirst{};
    gptr<void> mSecond{};
};
BOTW_CHECK_SIZE(GrabSlotPair, 0x08);

struct GrabTransformBuf {
    u8 data[0x34]{};
};
BOTW_CHECK_SIZE(GrabTransformBuf, 0x34);

} // namespace

void HorseManeGrabbedAction::calc_() {
    auto* self_actor = dynamicCastActor<GrabSelfActorView, 0x10486894u, 0x10486890u, 0x102a8044u>(
        detail::ptrOf(mActor));
    if (!self_actor) {
        detail::setFailed(this);
        return;
    }
    auto* horse = botw::abi::call<GrabHorseActorView*>(0x033047ccu, self_actor);
    auto* rider_raw = botw::abi::call<ksys::act::Actor*>(0x0378de50u, self_actor->mSub548, 0, 0);
    auto* rider =
        dynamicCastActor<GrabRiderActorView, 0x10485cd8u, 0x10485cdcu, 0x102a8014u>(rider_raw);

    if (horse) {
        botw::abi::call<void>(0x0370e494u, detail::ptrOf(self_actor->mASList),
                              detail::ptrOf(horse->mASList), 0, 0, 0, 4);
        if (detail::ptrOf(horse->mModel330) != nullptr) {
            if ((static_cast<u8>(mGrabFlags) & 1u) == 0) {
                botw::GuestLocal<GrabTransformBuf> xf;
                botw::abi::call<void>(0x020225b4u, xf.ptr(), detail::globalPtr(0x1054d2ccu));
                botw::GuestLocal<sead::SafeString> s1(detail::globalPtr<const char>(0x102a80b4u));
                botw::GuestLocal<sead::SafeString> s2(detail::globalPtr<const char>(0x102a80b0u));
                botw::abi::call<void>(0x03859eb8u, detail::ptrOf(mSlots), horse, s1.ptr(),
                                      self_actor, s2.ptr(), detail::globalPtr(0x10549864u), 1);

                const u32 count = static_cast<u32>(mSlotCount);
                auto* base = detail::ptrOf(mSlots);
                botw::GuestLocal<GrabSlotPair> pair;
                pair->mFirst = (count < 2u) ? &base[count] : &base[2];
                pair->mSecond = base;
                botw::abi::call<void>(0x0385a734u, mBindSub10, horse, self_actor, pair.ptr(), 1);
                mGrabFlags = static_cast<u8>(mGrabFlags) | 1u;
            }
        } else if ((static_cast<u8>(mGrabFlags) & 1u) != 0) {
            botw::abi::call<void>(0x03859e7cu, detail::ptrOf(mSlots));
            for (u32 i = 2u; i < 12u; ++i) {
                auto* base = detail::ptrOf(mSlots);
                auto* slot = (i < static_cast<u32>(mSlotCount)) ? &base[i] : base;
                botw::abi::call<void>(0x03859e7cu, slot);
            }
            mGrabFlags = static_cast<u8>(mGrabFlags) & static_cast<u8>(~1u);
        }
    } else if ((static_cast<u8>(mGrabFlags) & 1u) != 0) {
        botw::abi::call<void>(0x03859e7cu, detail::ptrOf(mSlots));
        for (u32 i = 2u; i < 12u; ++i) {
            auto* base = detail::ptrOf(mSlots);
            auto* slot = (i < static_cast<u32>(mSlotCount)) ? &base[i] : base;
            botw::abi::call<void>(0x03859e7cu, slot);
        }
        mGrabFlags = static_cast<u8>(mGrabFlags) & static_cast<u8>(~1u);
    }

    if (rider && detail::ptrOf(rider->mModel330) != nullptr) {
        if ((static_cast<u8>(mGrabFlags) & 2u) == 0) {
            botw::GuestLocal<GrabTransformBuf> xf;
            botw::abi::call<void>(0x020225b4u, xf.ptr(), detail::globalPtr(0x1054d2d8u));
            auto* base = detail::ptrOf(mSlots);
            auto* slot = (static_cast<u32>(mSlotCount) > 1u) ? &base[1] : base;
            botw::GuestLocal<sead::SafeString> s1(detail::globalPtr<const char>(0x102a80c4u));
            botw::GuestLocal<sead::SafeString> s2(detail::globalPtr<const char>(0x102a80bcu));
            botw::abi::call<void>(0x03859eb8u, slot, rider, s1.ptr(), self_actor, s2.ptr(),
                                  xf.ptr(), 0);
            mGrabFlags = static_cast<u8>(mGrabFlags) | 2u;
        }
    } else if ((static_cast<u8>(mGrabFlags) & 2u) != 0) {
        auto* base = detail::ptrOf(mSlots);
        auto* slot = (static_cast<u32>(mSlotCount) > 1u) ? &base[1] : base;
        botw::abi::call<void>(0x03859e7cu, slot);
        mGrabFlags = static_cast<u8>(mGrabFlags) & static_cast<u8>(~2u);
    }
}

bool HorseManeGrabbedAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdd4u, 0x10492ce4u, 0x102a8034u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8004u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a7ff4u>>(type);
}

BOTW_EXPORT(0x032c9878, &HorseManeGrabbedAction::calc_);
BOTW_EXPORT(0x032c9cd8, &HorseManeGrabbedAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
