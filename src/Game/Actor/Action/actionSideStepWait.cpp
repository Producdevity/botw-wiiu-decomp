// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSideStepWait.h"

#include <array>

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

void startStepWaitPhase(SideStepWait* self, void* actor, const gptr<const be<f32>>& dist,
                        const gptr<const be<f32>>& height, u8 next_state) {
    botw::abi::call<void>(0x023b7ef8u, self);
    botw::abi::call<void>(0x023b7f08u, self);
    void* as_list = detail::readPtr(actor, 0x394);
    botw::GuestLocal<std::array<be<u32>, 2>> any_frame{};
    (*any_frame)[0] = detail::readGlobal<u32>(0x1009eee0u);
    (*any_frame)[1] = detail::readGlobal<u32>(0x1009eee4u);
    if (botw::abi::call<u32>(0x0370f324u, as_list, 0x44u, 0u, 0u, 0u, any_frame.ptr(), 1u) != 0u) {
        botw::abi::call<void>(0x023b8064u, self, static_cast<f32>(*detail::ptrOf(dist)),
                              static_cast<f32>(*detail::ptrOf(height)));
        detail::writeField<u8>(self, 0x80, next_state);
    }
    detail::writeField<u8>(self, 0x81, static_cast<u8>(1u));
}

void advanceStepWaitPhase(SideStepWait* self, u8 next_state) {
    if (botw::abi::call<u32>(0x023b825cu, self) != 0u)
        detail::writeField<u8>(self, 0x80, next_state);
    detail::writeField<u8>(self, 0x81, static_cast<u8>(0u));
}

} // namespace

bool SideStepWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a668u, 0x1048a664u, 0x1009ef08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009eef8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009eee8u>>(type);
}

void SideStepWait::loadParams_() {
    getStaticParam(&mFirstStepDist_s, "FirstStepDist");
    getStaticParam(&mSecondStepDist_s, "SecondStepDist");
    getStaticParam(&mThirdStepDist_s, "ThirdStepDist");
    getStaticParam(&mFourthStepDist_s, "FourthStepDist");
    getStaticParam(&mGravity_s, "Gravity");
    getStaticParam(&mFirstStepHeight_s, "FirstStepHeight");
    getStaticParam(&mSecondStepHeight_s, "SecondStepHeight");
    getStaticParam(&mThirdStepHeight_s, "ThirdStepHeight");
    getStaticParam(&mFourthStepHeight_s, "FourthStepHeight");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
}

void SideStepWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
    f32 fres_2 = botw::abi::call<f32>(0x023b7dc8u, this);
    detail::writeField<f32>(this, 0x78, fres_2);
    f32 fres_3 = botw::abi::call<f32>(0x023b7e30u, this);
    detail::writeField<f32>(this, 0x7c, fres_3);
    detail::writeField<u8>(this, 0x81, static_cast<u8>(1u));
    botw::abi::call<void>(0x023b7e78u, this);
    detail::writeField<u8>(this, 0x80, static_cast<u8>(0u));
}

void SideStepWait::leave_() {
    f32 fval_1 = detail::readField<f32>(this, 0x78);
    botw::abi::call<void>(0x023b7f18u, this, fval_1);
    f32 fval_2 = detail::readField<f32>(this, 0x7c);
    botw::abi::call<void>(0x023b8014u, this, fval_2);
}

bool SideStepWait::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x81);
    return (val_1) != 0;
}

void SideStepWait::calc_() {
    const s8 state = static_cast<s8>(detail::readField<u8>(this, 0x80));
    switch (state) {
    case 0:
        startStepWaitPhase(this, detail::ptrOf(mActor), mFirstStepDist_s, mFirstStepHeight_s, 1u);
        break;
    case 1:
        advanceStepWaitPhase(this, 2u);
        break;
    case 2:
        startStepWaitPhase(this, detail::ptrOf(mActor), mSecondStepDist_s, mSecondStepHeight_s, 3u);
        break;
    case 3:
        advanceStepWaitPhase(this, 4u);
        break;
    case 4:
        startStepWaitPhase(this, detail::ptrOf(mActor), mThirdStepDist_s, mThirdStepHeight_s, 5u);
        break;
    case 5:
        advanceStepWaitPhase(this, 6u);
        break;
    case 6:
        startStepWaitPhase(this, detail::ptrOf(mActor), mFourthStepDist_s, mFourthStepHeight_s, 7u);
        break;
    case 7:
        advanceStepWaitPhase(this, 0u);
        break;
    default:
        break;
    }
}

BOTW_EXPORT(0x023b7e98, &SideStepWait::enter_);
BOTW_EXPORT(0x023b8268, &SideStepWait::calc_);
BOTW_EXPORT(0x023b8520, &SideStepWait::leave_);
BOTW_EXPORT(0x023b889c, &SideStepWait::isChangeable);
BOTW_EXPORT(0x023b87e0, &SideStepWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b7d74, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023b855c, &SideStepWait::loadParams_);

} // namespace uking::action
