// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniGroggy.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

struct ActorAsView {
    BOTW_PAD(0x00, 0x394);
    gptr<void> asCtrl{};
};
BOTW_CHECK_OFFSET(ActorAsView, asCtrl, 0x394);

bool safeStringsEqual(SafeStringView* lhs, SafeStringView* rhs, u8 terminator) {
    virtualCall<void>(lhs, 0x04u, 2);
    virtualCall<void>(lhs, 0x04u, 2);
    const char* lhsStr = rawPtr(lhs->cstr);
    virtualCall<void>(rhs, 0x04u, 2);
    const char* rhsStr = rawPtr(rhs->cstr);
    if (lhsStr == rhsStr)
        return true;
    const char* pL = rawPtr(lhs->cstr);
    const char* pR = rhsStr;
    for (u32 i = 0; i < 0x80001u; ++i) {
        const u8 cL = static_cast<u8>(pL[i]);
        const u8 cR = static_cast<u8>(pR[i]);
        if (cL != cR)
            return false;
        if (cL == terminator)
            return true;
    }
    return false;
}

} // namespace

bool GuardianMiniGroggy::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c4b8u, 0x1048c4b4u, 0x1010a028u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010a018u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010a008u>>(type);
}

void GuardianMiniGroggy::leave_() {
    auto* actor = reinterpret_cast<ActorAsView*>(rawPtr(mActor));
    auto* activeAs = botw::abi::call<SafeStringView*>(0x0370e458u, rawPtr(actor->asCtrl), 0, 1);

    botw::GuestLocal<SafeStringView> currentName;
    currentName->vtable = 0x10263910u;
    currentName->cstr = activeAs->cstr;

    auto* defaultAs = reinterpret_cast<SafeStringView*>(&mDefaultASName_s);
    auto* restartAs = reinterpret_cast<SafeStringView*>(&mRestartASName_s);

    const u8 terminator = botw::global_at<u8, 0x10263a00u>();
    if (!safeStringsEqual(currentName.ptr(), defaultAs, terminator) &&
        !safeStringsEqual(currentName.ptr(), restartAs, terminator)) {
        auto* curActor = reinterpret_cast<ActorAsView*>(rawPtr(mActor));
        virtualCall<void>(defaultAs, 0x04u, 2);
        botw::GuestLocal<SafeStringView> targetName;
        targetName->vtable = 0x10263910u;
        targetName->cstr = defaultAs->cstr;
        botw::abi::call<void>(0x0370dcfcu, rawPtr(curActor->asCtrl), targetName.ptr(), 0, 0, 1, 1);
    }

    botw::abi::call<void>(0x0268bd30u, this, 0);
}

void GuardianMiniGroggy::loadParams_() {
    getStaticParam(&mChanceTime_s, "ChanceTime");
    getStaticParam(&mRestartASName_s, "RestartASName");
    getStaticParam(&mDefaultASName_s, "DefaultASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0268c990, &GuardianMiniGroggy::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0268ba18, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0268c17c, &GuardianMiniGroggy::leave_);
BOTW_EXPORT(0x0268c334, &GuardianMiniGroggy::loadParams_);

} // namespace uking::ai
