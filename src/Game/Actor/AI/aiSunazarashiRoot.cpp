// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSunazarashiRoot.h"

#include <cmath>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void SunazarashiRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::GuestCString hang_cs("Hang");
    botw::GuestLocal<sead::SafeString> hang_ss(hang_cs.cstr());
    if (*mEnableHangAlways_s)
        botw::abi::call<void>(0x0339bd18u, static_cast<ksys::act::Actor*>(mActor), hang_ss.ptr());
    else
        botw::abi::call<void>(0x0339bd38u, static_cast<ksys::act::Actor*>(mActor), hang_ss.ptr());

    if (void* p = botw::abi::call<void*>(0x037966a8u, static_cast<ksys::act::Actor*>(mActor)))
        fieldAt<be<u32>>(p, 0xE8u) = static_cast<u32>(fieldAt<be<u32>>(p, 0xE8u)) | 0x10u;

    ksys::act::Actor* actor = mActor;
    mSunazarashiReturnPos_a->x = fieldAt<be<f32>>(actor, 0x204u);
    mSunazarashiReturnPos_a->y = fieldAt<be<f32>>(actor, 0x214u);
    mSunazarashiReturnPos_a->z = fieldAt<be<f32>>(actor, 0x224u);

    fieldAt<be<f32>>(this, 0x1B4u) = 150.0f;
    fieldAt<be<f32>>(this, 0x1B8u) = 10.0f;
    fieldAt<be<f32>>(this, 0x1B0u) = 1.0f;
    fieldAt<be<f32>>(this, 0x1A8u) = 0.0f;
    fieldAt<be<f32>>(this, 0x1ACu) = 0.0f;

    botw::abi::call<void>(0x027fb254u, this, params);
}

void SunazarashiRoot::loadParams_() {
    botw::abi::call<void>(0x027fc594u, this); // uking::ai::PreyRoot::loadParams_
    getStaticParam(&mStunNoiseLevel_s, "StunNoiseLevel");
    getStaticParam(&mClashSpeed_s, "ClashSpeed");
    getStaticParam(&mClashAngle_s, "ClashAngle");
    getStaticParam(&mEnableHangAlways_s, "EnableHangAlways");
    getMapUnitParam(&mForbidSystemDeleteDistance_m, "ForbidSystemDeleteDistance");
    getAITreeVariable(&mSunazarashiReturnPos_a, "SunazarashiReturnPos");
}

void SunazarashiRoot::leave_() { botw::abi::call<void>(0x027fc514u, this); }

bool SunazarashiRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dd28u, 0x1048dd24u, 0x1016107cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bb18u, 0x1048bb1cu, 0x1016101cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016100cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10160ffcu>>(type);
}

BOTW_EXPORT(0x029085b4, &SunazarashiRoot::enter_);
BOTW_EXPORT(0x02908d34, &SunazarashiRoot::loadParams_);

BOTW_EXPORT(0x02908d30, &SunazarashiRoot::leave_);
BOTW_EXPORT(0x02909e28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02909e84, &SunazarashiRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
