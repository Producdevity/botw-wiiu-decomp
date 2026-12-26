// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitForEventAction.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct HorseEventActorView {
    BOTW_PAD(0x000, 0x394);
    gptr<void> mASList{};
};
BOTW_CHECK_OFFSET(HorseEventActorView, mASList, 0x394);

struct HorseEventNavView {
    BOTW_PAD(0x00, 0x08);
    u8 mSub8[0x05]{};
    be<u8> mFlagD{};
    BOTW_PAD(0x0e, 0x1c);
    be<s8> mByte2A{};
};
BOTW_CHECK_OFFSET(HorseEventNavView, mSub8, 0x08);
BOTW_CHECK_OFFSET(HorseEventNavView, mFlagD, 0x0d);
BOTW_CHECK_OFFSET(HorseEventNavView, mByte2A, 0x2a);

} // namespace

void HorseWaitForEventAction::loadParams_() {
    getDynamicParam(&mIsAngryEnable_d, "IsAngryEnable");
    getDynamicParam(&mIsEatEnable_d, "IsEatEnable");
    getDynamicParam(&mIsLoveEnable_d, "IsLoveEnable");
    getDynamicParam(&mHasToCue_d, "HasToCue");
    getDynamicParam(&mIsNoMorph_d, "IsNoMorph");
}

bool HorseWaitForEventAction::init_(sead::Heap* heap) { return true; }

void HorseWaitForEventAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const auto* target_name = detail::globalPtr<const sead::SafeString>(0x1054d5e8u);
    if (!detail::readBool(*detail::ptrOf(mHasToCue_d))) {
        const auto* actor = reinterpret_cast<const HorseEventActorView*>(detail::ptrOf(mActor));
        const auto* cur_name = botw::abi::call<const sead::SafeString*>(
            0x0370e458u, detail::ptrOf(actor->mASList), 0, 0);
        detail::vcallAt<void>(cur_name, 0x04, 0x1c);
        detail::vcallAt<void>(cur_name, 0x04, 0x1c);
        detail::vcallAt<void>(target_name, 0x04, 0x1c);
        const char* s1 = cur_name->cstr();
        const char* s2 = target_name->cstr();
        if (s1 == s2)
            return;
        const u8 term = detail::readGlobal<u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 c1 = static_cast<u8>(s1[i]);
            const u8 c2 = static_cast<u8>(s2[i]);
            if (c1 != c2)
                break;
            if (c1 == term)
                return;
        }
    }

    botw::abi::call<void>(0x032d49a0u, this);
    auto* nav = detail::vcallAt<HorseEventNavView*>(detail::ptrOf(mActor), 0xe8, 0x424);
    const f32 kNeg1 = detail::readGlobal<f32>(0x102a97dcu);
    const auto* actor = reinterpret_cast<const HorseEventActorView*>(detail::ptrOf(mActor));
    if (detail::readBool(*detail::ptrOf(mHasToCue_d)) &&
        detail::readBool(*detail::ptrOf(mIsNoMorph_d))) {
        botw::abi::call<void>(0x0370d910u, detail::ptrOf(actor->mASList), 0, 0, 1);
        botw::abi::call<void>(0x0370dcf8u, detail::ptrOf(actor->mASList), target_name, 0, 0, 1,
                              detail::readGlobal<f32>(0x102a97d8u), kNeg1);
        if (nav) {
            botw::abi::call<void>(0x032fdfbcu, nav->mSub8, 0);
            botw::abi::call<void>(0x032e1408u, nav);
        }
        return;
    }

    if (nav) {
        s32 param8 = 0;
        if (static_cast<u8>(nav->mFlagD) == 0) {
            param8 = botw::abi::call<s32>(0x032f9420u, nav->mSub8);
        } else {
            param8 = static_cast<s32>(static_cast<s8>(nav->mByte2A));
        }
        botw::abi::call<void>(0x0370dcfcu, detail::ptrOf(actor->mASList), target_name, 0, 0, 0,
                              param8);
        botw::abi::call<void>(0x032fdfbcu, nav->mSub8, 0);
        botw::abi::call<void>(0x032e1408u, nav);
    } else {
        botw::abi::call<void>(0x0370dcf8u, detail::ptrOf(actor->mASList), target_name, 0, 0, 1,
                              kNeg1, kNeg1);
    }
}

void HorseWaitForEventAction::leave_() {}

bool HorseWaitForEventAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdfcu, 0x10492d10u, 0x102a97c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a97b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a97a8u>>(type);
}

void HorseWaitForEventAction::calc_() {
    botw::abi::call<void>(0x032d49a0u, this);
    auto* horse = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x424);
    auto* actor = actor::actorView(mActor);
    auto* as_list = detail::ptrOf(actor->mASList);
    if (auto* controller = botw::abi::call<void*>(0x037966a8u, actor))
        botw::abi::call<void>(0x03309c1cu, horse, as_list, controller);
}

BOTW_EXPORT(0x032d4dac, &HorseWaitForEventAction::loadParams_);

BOTW_EXPORT(0x032d48b0, &constructAction<HorseWaitForEventAction, 0x102a982cu>);
BOTW_EXPORT(0x032d4944, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d4998, &HorseWaitForEventAction::init_);
BOTW_EXPORT(0x032d4aa8, &HorseWaitForEventAction::enter_);
BOTW_EXPORT(0x032d4da8, &HorseWaitForEventAction::leave_);
BOTW_EXPORT(0x032d5600, &HorseWaitForEventAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d4d38, &HorseWaitForEventAction::calc_);

} // namespace uking::action
