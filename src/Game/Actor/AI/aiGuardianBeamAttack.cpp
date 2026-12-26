// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianBeamAttack.h"
#include "Game/Actor/messageHelpers.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool GuardianBeamAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c360u, 0x1048c35cu, 0x101068e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c358u, 0x1048c354u, 0x101068d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101068c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101068b0u>>(type);
}

void GuardianBeamAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    struct BeamTargetLinkView {
        BOTW_PAD(0x00, 0x18);
        gptr<const char> mName{};
        be<s16> mField1c{};
        be<s16> mField1e{};
        BOTW_PAD(0x20, 0x1c);
        u8 mField3c[4]{};
    };
    BOTW_CHECK_OFFSET(BeamTargetLinkView, mName, 0x18);
    BOTW_CHECK_OFFSET(BeamTargetLinkView, mField1c, 0x1c);
    BOTW_CHECK_OFFSET(BeamTargetLinkView, mField1e, 0x1e);
    BOTW_CHECK_OFFSET(BeamTargetLinkView, mField3c, 0x3c);

    botw::abi::call<void>(0x0267ac68u, this, params);
    auto* target = botw::abi::call<void*>(0x0267ad10u, this);
    aiChangeChildRaw(this, rodataStr<0x10106a14u>("待機"));
    if (!target)
        return;
    auto* sub = static_cast<BeamTargetLinkView*>(rawPtr(mField48));
    botw::abi::call<void>(0x0378dce8u, sub, target, 0u);
    virtualCall<void>(sub, 0x14u, 9u, sub);
    sub = static_cast<BeamTargetLinkView*>(rawPtr(mField48));
    auto* name = botw::abi::call<sead::SafeString*>(0x020415a4u, target);
    virtualCall<void>(name, 0x4u, 2u);
    sub->mField1e = static_cast<s16>(-1);
    sub->mName = name->cstr();
    sub->mField1c = static_cast<s16>(-1);
    auto* sub2 = static_cast<BeamTargetLinkView*>(rawPtr(mField48));
    botw::abi::call<void>(0x03c6fe5cu, &botw::global_at<u8, 0x10549864u>(), sub2->mField3c);
    botw::abi::call<void>(0x03798804u, rawPtr(mActor), rawPtr(mField48));
}

void GuardianBeamAttack::loadParams_() {
    botw::abi::call<void>(0x0267ac74u, this); // base::loadParams_
    getStaticParam(&mLightRadius_s, "LightRadius");
    getStaticParam(&mLightLength_s, "LightLength");
    getStaticParam(&mLightLengthOffset_s, "LightLengthOffset");
    getStaticParam(&mEarSpeed_s, "EarSpeed");
    getStaticParam(&mAdjustRadius_s, "AdjustRadius");
}

bool GuardianBeamAttack::handleMessage_(const ksys::Message* message) {
    constexpr u32 kStopMessage = 0x03000003u;
    constexpr u32 kELinkFadeText = 0x10106910u;
    constexpr u32 kSLinkFadeText = 0x10106928u;
    if (actor::getMessageType(message) != kStopMessage)
        return false;
    mChargeEffect.fade(kELinkFadeText);
    mChargeSound.fade(kSLinkFadeText);
    botw::abi::call<void>(0x026775d8u, this);
    return true;
}

BOTW_EXPORT(0x02677410, &GuardianBeamAttack::enter_);
BOTW_EXPORT(0x02678b5c, &GuardianBeamAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02678328, &GuardianBeamAttack::loadParams_);
BOTW_EXPORT(0x02678404, &GuardianBeamAttack::handleMessage_);

} // namespace uking::ai
