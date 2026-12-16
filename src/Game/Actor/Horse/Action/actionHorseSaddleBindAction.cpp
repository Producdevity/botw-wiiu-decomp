// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSaddleBindAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct SaddleParamEntryView {
    BOTW_PAD(0x00, 0x3c);
    be<u8> mFlag3c{};
};
BOTW_CHECK_OFFSET(SaddleParamEntryView, mFlag3c, 0x3c);

struct SaddleParamTableView {
    BOTW_PAD(0x000, 0x240);
    be<u32> mCount{};
    gptr<gptr<SaddleParamEntryView>> mEntries{};
};
BOTW_CHECK_OFFSET(SaddleParamTableView, mCount, 0x240);
BOTW_CHECK_OFFSET(SaddleParamTableView, mEntries, 0x244);

struct SaddleParamOwnerView {
    BOTW_PAD(0x00, 0x78);
    gptr<SaddleParamTableView> mTable{};
};
BOTW_CHECK_OFFSET(SaddleParamOwnerView, mTable, 0x78);

struct SaddleSelfActorView {
    BOTW_PAD(0x000, 0x39c);
    gptr<SaddleParamOwnerView> mParamOwner{};
    BOTW_PAD(0x3a0, 0x1a8);
    u8 mSub548[0x14]{};
    be<u8> mFlags55c{};
};
BOTW_CHECK_OFFSET(SaddleSelfActorView, mParamOwner, 0x39c);
BOTW_CHECK_OFFSET(SaddleSelfActorView, mSub548, 0x548);
BOTW_CHECK_OFFSET(SaddleSelfActorView, mFlags55c, 0x55c);

struct SaddleHorseActorView {
    BOTW_PAD(0x000, 0x56c);
    u8 mSub56c[0x244]{};
    be<u32> mFlags7b0{};
};
BOTW_CHECK_OFFSET(SaddleHorseActorView, mSub56c, 0x56c);
BOTW_CHECK_OFFSET(SaddleHorseActorView, mFlags7b0, 0x7b0);

} // namespace

void HorseSaddleBindAction::loadParams_() {
    botw::abi::call<void>(0x032d0290u, this); // base::loadParams_
    getDynamicParam(&mIsLeftBind_d, "IsLeftBind");
    getDynamicParam(&mIsRightBind_d, "IsRightBind");
    getDynamicParam(&mIsZelda_d, "IsZelda");
    getDynamicParam(&mRider_d, "Rider");
    getDynamicParam(&mHorse_d, "Horse");
}

bool HorseSaddleBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdecu, 0x10492d00u, 0x102a8c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fde8u, 0x10492cfcu, 0x102a8c1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8becu>>(type);
}

bool HorseSaddleBindAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032cfbe8u, this, heap);
}

void HorseSaddleBindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* self_actor = dynamicCastActor<SaddleSelfActorView, 0x10486894u, 0x10486890u, 0x102a8c3cu>(
        detail::ptrOf(mActor));
    if (self_actor) {
        auto* horse_raw =
            botw::abi::call<ksys::act::Actor*>(0x0378de50u, detail::ptrOf(mHorse_d), 0, 0);
        auto* horse_mid =
            dynamicCastActor<ksys::act::Actor, 0x10485cd8u, 0x10485cdcu, 0x102a8c0cu>(horse_raw);
        auto* horse = dynamicCastActor<SaddleHorseActorView, 0x1048688cu, 0x104868f0u, 0x102a8c3cu>(
            horse_mid);
        if (horse) {
            auto* rider_raw =
                botw::abi::call<ksys::act::Actor*>(0x0378de50u, detail::ptrOf(mRider_d), 0, 0);
            auto* rider = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x102a8c0cu>(rider_raw);
            botw::abi::call<void>(0x0378dce8u, self_actor->mSub548, rider, 0);
            botw::abi::call<void>(0x033047c0u, self_actor, horse);
            u8 flags = static_cast<u8>(self_actor->mFlags55c);
            if (detail::readBool(*detail::ptrOf(mIsLeftBind_d)))
                flags |= 1u;
            else
                flags &= static_cast<u8>(~1u);
            self_actor->mFlags55c = flags;
            if (detail::readBool(*detail::ptrOf(mIsRightBind_d)))
                flags |= 2u;
            else
                flags &= static_cast<u8>(~2u);
            self_actor->mFlags55c = flags;
            if (botw::abi::call<s32>(0x0378da88u, horse->mSub56c) == 0) {
                const auto* actor =
                    reinterpret_cast<const SaddleSelfActorView*>(detail::ptrOf(mActor));
                const auto* tbl = detail::ptrOf(detail::ptrOf(actor->mParamOwner)->mTable);
                const auto* entries = detail::ptrOf(tbl->mEntries);
                const auto* elem = static_cast<u32>(tbl->mCount) > 53u ? detail::ptrOf(entries[53])
                                                                       : detail::ptrOf(entries[0]);
                if (static_cast<u8>(elem->mFlag3c) != 0)
                    horse->mFlags7b0 = static_cast<u32>(horse->mFlags7b0) | 0x10u;
                horse->mFlags7b0 = static_cast<u32>(horse->mFlags7b0) | 0x20u;
            }
        }
    }
    botw::abi::call<void>(0x032cfbf0u, this, params);
}

void HorseSaddleBindAction::calc_() { botw::abi::tail_call<void>(0x032cfc2cu, this); }

BOTW_EXPORT(0x032cea80, &HorseSaddleBindAction::init_);
BOTW_EXPORT(0x032cea84, &HorseSaddleBindAction::enter_);
BOTW_EXPORT(0x032ced74, &HorseSaddleBindAction::calc_);
BOTW_EXPORT(0x032ceeb4, &HorseSaddleBindAction::loadParams_);

BOTW_EXPORT(0x032cea2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032cfb3cu>);
BOTW_EXPORT(0x032cf4e0, &HorseSaddleBindAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
