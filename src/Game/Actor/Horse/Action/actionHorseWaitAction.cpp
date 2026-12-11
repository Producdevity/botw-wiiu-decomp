// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseWaitAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct HorseWaitActorView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> mModel;
};
BOTW_CHECK_OFFSET(HorseWaitActorView, mModel, 0x394);

} // namespace

bool HorseWaitAction::isFinished() {
    auto* actor = reinterpret_cast<HorseWaitActorView*>(detail::ptrOf(mActor));
    auto* cur =
        botw::abi::call<sead::SafeString*>(0x0370e458u, detail::ptrOf(actor->mModel), 0u, 0u);
    auto* wait_str = reinterpret_cast<sead::SafeString*>(detail::globalPtr(0x1054d5e8u));
    detail::vcallAt<void>(wait_str, 0x04, 0x1c);
    detail::vcallAt<void>(wait_str, 0x04, 0x1c);
    const char* lhs = wait_str->cstr();
    detail::vcallAt<void>(cur, 0x04, 0x1c);
    const char* rhs = cur->cstr();

    bool is_wait = (lhs == rhs);
    if (!is_wait) {
        const u8 nul = detail::readGlobal<u8>(0x10263a00u);
        for (u32 i = 0; i < 0x80001u; ++i) {
            const u8 a = static_cast<u8>(lhs[i]);
            const u8 b = static_cast<u8>(rhs[i]);
            if (a != b)
                break;
            if (a == nul) {
                is_wait = true;
                break;
            }
        }
    }

    if (mFlags.isOn(Flag_Finished))
        return true;
    if (!is_wait)
        return false;
    return botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0;
}

bool HorseWaitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104874d8u, 0x104874dcu, 0x102a95f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a95e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a95d8u>>(type);
}

bool HorseWaitAction::init_(sead::Heap* heap) { return true; }

void HorseWaitAction::leave_() {
    void* horse_unit = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, 0x16c);
    if (horse_unit != nullptr)
        botw::abi::call<void>(0x034679dcu, horse_unit);
}

void HorseWaitAction::loadParams_() {
    getStaticParam(&mUseGearType_s, "UseGearType");
    getStaticParam(&mSmoothStopFrames_s, "SmoothStopFrames");
    getStaticParam(&mSmoothStopFramesGear3_s, "SmoothStopFramesGear3");
    getStaticParam(&mMinFramesGear1_s, "MinFramesGear1");
    getStaticParam(&mIsCourbetteEnabled_s, "IsCourbetteEnabled");
    getStaticParam(&mIsLight_s, "IsLight");
}

BOTW_EXPORT(0x032d47f4, &HorseWaitAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x032d3604, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x032d3658, &HorseWaitAction::init_);
BOTW_EXPORT(0x032d44a4, &HorseWaitAction::leave_);
BOTW_EXPORT(0x032d44e0, &HorseWaitAction::loadParams_);
BOTW_EXPORT(0x032d45d4, &HorseWaitAction::isFinished);

} // namespace uking::action
