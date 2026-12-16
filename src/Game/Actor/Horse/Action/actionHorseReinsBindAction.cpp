// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseReinsBindAction.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct ReinsSelfActorView {
    BOTW_PAD(0x000, 0x548);
    u8 mSub548[0x14]{};
    be<u8> mFlags55c{};
};
BOTW_CHECK_OFFSET(ReinsSelfActorView, mSub548, 0x548);
BOTW_CHECK_OFFSET(ReinsSelfActorView, mFlags55c, 0x55c);

struct ReinsHorseActorView {
    BOTW_PAD(0x000, 0x560);
    u8 mSub560[0x250]{};
    be<u32> mFlags7b0{};
};
BOTW_CHECK_OFFSET(ReinsHorseActorView, mSub560, 0x560);
BOTW_CHECK_OFFSET(ReinsHorseActorView, mFlags7b0, 0x7b0);

} // namespace

void HorseReinsBindAction::loadParams_() {
    botw::abi::call<void>(0x032ce088u, this); // base::loadParams_
    getDynamicParam(&mIsLeftBind_d, "IsLeftBind");
    getDynamicParam(&mIsRightBind_d, "IsRightBind");
    getDynamicParam(&mRider_d, "Rider");
    getDynamicParam(&mHorse_d, "Horse");
}

bool HorseReinsBindAction::init_(sead::Heap* heap) { return true; }

void HorseReinsBindAction::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* self_actor = dynamicCastActor<ReinsSelfActorView, 0x10486894u, 0x10486890u, 0x102a87c4u>(
        detail::ptrOf(mActor));
    if (self_actor) {
        auto* horse_raw =
            botw::abi::call<ksys::act::Actor*>(0x0378de50u, detail::ptrOf(mHorse_d), 0, 0);
        auto* horse_mid =
            dynamicCastActor<ksys::act::Actor, 0x10485cd8u, 0x10485cdcu, 0x102a8784u>(horse_raw);
        auto* horse =
            dynamicCastActor<ReinsHorseActorView, 0x1048688cu, 0x104868f0u, 0x102a87c4u>(horse_mid);
        if (horse) {
            auto* rider_raw =
                botw::abi::call<ksys::act::Actor*>(0x0378de50u, detail::ptrOf(mRider_d), 0, 0);
            auto* rider = dynamicCastActor<void, 0x10485cd8u, 0x10485cdcu, 0x102a8784u>(rider_raw);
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
            if (botw::abi::call<s32>(0x0378da88u, horse->mSub560) == 0) {
                horse->mFlags7b0 = static_cast<u32>(horse->mFlags7b0) | 0x20u;
            }
        }
    }
    botw::abi::call<void>(0x032cd7e8u, this, params);
}

bool HorseReinsBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde4u, 0x10492cf8u, 0x102a87b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fde0u, 0x10492cf4u, 0x102a87a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8764u>>(type);
}

void HorseReinsBindAction::calc_() { botw::abi::tail_call<void>(0x032cd8a4u, this); }

BOTW_EXPORT(0x032cc704, &HorseReinsBindAction::enter_);
BOTW_EXPORT(0x032cc97c, &HorseReinsBindAction::calc_);
BOTW_EXPORT(0x032ccabc, &HorseReinsBindAction::loadParams_);

BOTW_EXPORT(0x032cc6fc, &HorseReinsBindAction::init_);
BOTW_EXPORT(0x032cd088, &HorseReinsBindAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
