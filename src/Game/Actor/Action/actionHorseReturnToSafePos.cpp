// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseReturnToSafePos.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct HorseSafePosCompView {
    BOTW_PAD(0x00, 0x08);
    u8 mSub08[0xf8]{};
    be<u32> mFlags100{};
};
BOTW_CHECK_OFFSET(HorseSafePosCompView, mSub08, 0x08);
BOTW_CHECK_OFFSET(HorseSafePosCompView, mFlags100, 0x100);

struct HorseSafePosActorView {
    BOTW_PAD(0x00, 0xc4c);
    be<u8> mFlagsC4c{};
};
BOTW_CHECK_OFFSET(HorseSafePosActorView, mFlagsC4c, 0xc4c);

} // namespace

void HorseReturnToSafePos::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u8 sentinel = detail::readGlobal<u8>(0x10263a00u);
    const u8 first_ch = static_cast<u8>(*mASName_s.cstr());
    if (first_ch != sentinel) {
        auto* comp = detail::vcallAt<HorseSafePosCompView*>(detail::ptrOf(mActor), 0xe8, 0x41c);
        if (comp != nullptr) {
            botw::abi::call<void>(0x032fe034u, comp->mSub08, &mASName_s, 0u);
            botw::abi::call<void>(0x0331e314u, &comp->mFlags100);
            comp->mFlags100 = 0x200u;
        }
    }
    mIsActive = 1;
    mTimer = detail::readGlobal<f32>(0x1006ca9cu);
}

void HorseReturnToSafePos::leave_() {
    if (auto* comp = detail::vcallAt<HorseSafePosCompView*>(detail::ptrOf(mActor), 0xe8, 0x41c)) {
        botw::abi::call<void>(0x032fdfbcu, comp->mSub08, 0u);
        botw::abi::call<void>(0x0331e264u, &comp->mFlags100);
        comp->mFlags100 = static_cast<u32>(comp->mFlags100) & ~0x200u;
    }
    if (auto* horse =
            dynamicCastActor<HorseSafePosActorView, 0x10487250u, 0x1048724cu, 0x1006ca88u>(
                detail::ptrOf(mActor))) {
        horse->mFlagsC4c = static_cast<u8>(static_cast<u8>(horse->mFlagsC4c) & ~8u);
    }
}

bool HorseReturnToSafePos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489450u, 0x10489454u, 0x1006ca58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006ca48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006ca38u>>(type);
}

bool HorseReturnToSafePos::init_(sead::Heap* heap) { return true; }

void HorseReturnToSafePos::loadParams_() {
    getStaticParam(&mStartFadeOutFrame_s, "StartFadeOutFrame");
    getStaticParam(&mHiddenFrames_s, "HiddenFrames");
    getStaticParam(&mASName_s, "ASName");
}

bool HorseReturnToSafePos::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) != 0x03000010u)
        return false;
    mTimer = 0.0f;
    return true;
}

BOTW_EXPORT(0x02285e84, &HorseReturnToSafePos::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022857b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02285808, &HorseReturnToSafePos::init_);
BOTW_EXPORT(0x02285810, &HorseReturnToSafePos::enter_);
BOTW_EXPORT(0x02285ba8, &HorseReturnToSafePos::leave_);
BOTW_EXPORT(0x02285ca0, &HorseReturnToSafePos::handleMessage_);
BOTW_EXPORT(0x02285d18, &HorseReturnToSafePos::loadParams_);

} // namespace uking::action
