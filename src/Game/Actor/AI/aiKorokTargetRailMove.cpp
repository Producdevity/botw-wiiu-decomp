// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokTargetRailMove.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace {

struct KorokRailBodyView {
    BOTW_PAD(0x0, 0x50);
    be<u32> mFlags50;
};
BOTW_CHECK_OFFSET(KorokRailBodyView, mFlags50, 0x50);

struct KorokRailActorView {
    BOTW_PAD(0x0, 0xf4);
    gptr<KorokRailBodyView> mBodyF4;
    gptr<KorokRailBodyView> mBodyF8;
    BOTW_PAD(0xfc, 0x268);
    be<u32> mFlags364;
};
BOTW_CHECK_OFFSET(KorokRailActorView, mBodyF4, 0xf4);
BOTW_CHECK_OFFSET(KorokRailActorView, mBodyF8, 0xf8);
BOTW_CHECK_OFFSET(KorokRailActorView, mFlags364, 0x364);

} // namespace

void KorokTargetRailMove::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0339a0c4u, rawPtr(mActor));
    if (botw::abi::call<u32>(0x033aa78cu, rawPtr(mActor), 0u) != 0u) {
        mFlagA4 = 1u;
        botw::abi::call<void>(0x026ee3ecu, this, params);
    } else {
        aiChangeChildRaw(this, rodataStr<0x101190f4u>("完全停止"));
    }

    mRotSpdCur = *rawPtr(mRotSpd_s);
    mRotSpdBase = *rawPtr(mRotSpd_s);
    botw::abi::call<void>(0x02b7f998u, mSubB4, rawPtr(mActor));

    if (*reinterpret_cast<const u8*>(rawPtr(mIsNoAppearEffect_m)) != 0u) {
        mFlagD8 = 1u;
        mValDC = 0u;
        mFlagE0 = 1u;
        mState90 = 1u;
        mValE4 = -1.0f;
        return;
    }

    mState90 = 2u;
    auto* actor = reinterpret_cast<KorokRailActorView*>(rawPtr(mActor));
    actor->mFlags364 = static_cast<u32>(actor->mFlags364) | 0x20u;

    auto* a2 = reinterpret_cast<KorokRailActorView*>(rawPtr(mActor));
    auto* body1 = rawPtr(a2->mBodyF4);
    auto* body2 = rawPtr(a2->mBodyF8);
    if (body1 != nullptr && body2 != nullptr) {
        botw::abi::call<void>(0x03487920u, body1);
        botw::GuestLocal<be<u32>> k8(8u);
        botw::abi::call<void>(0x0348792cu, body1, k8.ptr());
        botw::GuestLocal<be<u32>> k9(9u);
        botw::abi::call<void>(0x0348792cu, body1, k9.ptr());
        botw::GuestLocal<be<u32>> k10(10u);
        botw::abi::call<void>(0x0348792cu, body1, k10.ptr());
        body1->mFlags50 = static_cast<u32>(body1->mFlags50) | 0x200u;

        botw::abi::call<void>(0x03487920u, body2);
        body2->mFlags50 = static_cast<u32>(body2->mFlags50) | 0x200u;
    }

    mFlagD8 = 0u;
    mFlagE0 = 1u;
    mValE4 = -1.0f;
    mValDC = 0u;
}

bool KorokTargetRailMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c820u, 0x1048c81cu, 0x101190e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c710u, 0x1048c714u, 0x101190d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101190c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101190b0u>>(type);
}

bool KorokTargetRailMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x026ee374u, this, heap);
}

void KorokTargetRailMove::loadParams_() {
    botw::abi::call<void>(0x026ef164u, this); // base::loadParams_
    getStaticParam(&mRotSpd_s, "RotSpd");
    getMapUnitParam(&mKorokTargetAppearFrame_m, "KorokTargetAppearFrame");
    getMapUnitParam(&mKorokTargetVanishFrame_m, "KorokTargetVanishFrame");
    getMapUnitParam(&mIsNoAppearEffect_m, "IsNoAppearEffect");
}

BOTW_EXPORT(0x026f2e3c, &KorokTargetRailMove::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026f1f28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026ee320u>);
BOTW_EXPORT(0x026f1f7c, &KorokTargetRailMove::init_);
BOTW_EXPORT(0x026f1f80, &KorokTargetRailMove::enter_);
BOTW_EXPORT(0x026f2ab8, &KorokTargetRailMove::loadParams_);

} // namespace uking::ai
