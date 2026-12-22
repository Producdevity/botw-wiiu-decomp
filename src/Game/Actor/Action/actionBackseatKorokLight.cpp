// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackseatKorokLight.h"

#include <cmath>

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

namespace {

void initDefaultSafeString(sead::SafeString* str) {
#if BOTW_GUEST_LAYOUT
    str->mStringTop = gptr<const char>::from_raw(0x10263a00u);
    str->mVtable = gptr<const void>::from_raw(sead::SafeString::kWiiUVtable);
#else
    str->mStringTop = "";
#endif
}

} // namespace

BackseatKorokLight* BackseatKorokLight::construct(BackseatKorokLight* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<BackseatKorokLight*>(detail::allocObject(0x60u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0379468cu, self, arg);
    detail::writeGuestPtr(self, 0xc, 0x1001fbdcu);
    self->mAppearDist_s = nullptr;
    self->mDisappearDist_s = nullptr;
    initDefaultSafeString(&self->mGroundWaitASName_s);
    initDefaultSafeString(&self->mGroundAppearASName_s);
    initDefaultSafeString(&self->mGroundDisappearASName_s);
    initDefaultSafeString(&self->mFlyWaitASName_s);
    initDefaultSafeString(&self->mFlyAppearASName_s);
    initDefaultSafeString(&self->mFlyDisappearASName_s);
    initDefaultSafeString(&self->mPlacementType_m);
    self->mFlag52 = 0u;
    self->mIsVisible = 1u;
    self->mIsGround = 1u;
    return self;
}

void BackseatKorokLight::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(actor, 0x54) != 1u) {
        const f32 ax = detail::readField<f32>(actor, 0x204);
        const f32 az = detail::readField<f32>(actor, 0x224);
        void* player_pos = botw::abi::call<void*>(0x02b62a40u);
        const f32 px = detail::readField<f32>(player_pos, 0x00);
        const f32 pz = detail::readField<f32>(player_pos, 0x08);
        const f32 dz = az - pz;
        const f32 dx = ax - px;
        const f32 dist_sq = std::fma(dx, dx, dz * dz);
        const f32 dis = static_cast<f32>(*detail::ptrOf(mDisappearDist_s));
        detail::writeField<u8>(this, 0x51, (dist_sq < dis * dis) ? 1u : 0u);
        const f32 app = static_cast<f32>(*detail::ptrOf(mAppearDist_s));
        if (dist_sq > app * app) {
            detail::writeField<u8>(this, 0x52, 1u);
            void* act2 = detail::ptrOf(mActor);
            detail::writeField<u32>(act2, 0x364, detail::readField<u32>(act2, 0x364) & ~0x20u);
        } else {
            detail::writeField<u8>(this, 0x52, 0u);
        }
    }

    void* act3 = detail::ptrOf(mActor);
    detail::writeField<f32>(this, 0x58, detail::readField<f32>(act3, 0x214));
    detail::writeField<f32>(this, 0x54, detail::readField<f32>(act3, 0x204));
    detail::writeField<f32>(this, 0x5c, detail::readField<f32>(act3, 0x224));
    const f32 blend = detail::readGlobal<f32>(0x1001fb28u);
    if (detail::readField<u8>(this, 0x50) != 0u) {
        detail::vcallAt<void>(&mGroundWaitASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mGroundWaitASName_s, 0), 0u, 0u,
                              0u, blend);
    } else {
        detail::vcallAt<void>(&mFlyWaitASName_s, 0x04, 0x1c);
        botw::abi::call<void>(0x037946f0u, this, detail::readPtr(&mFlyWaitASName_s, 0), 0u, 0u, 0u,
                              blend);
    }
}

bool BackseatKorokLight::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877fcu, 0x10487800u, 0x1001fac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001fab8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001faa8u>>(type);
}

void BackseatKorokLight::leave_() {}

void BackseatKorokLight::loadParams_() {
    getStaticParam(&mAppearDist_s, "AppearDist");
    getStaticParam(&mDisappearDist_s, "DisappearDist");
    getStaticParam(&mGroundWaitASName_s, "GroundWaitASName");
    getStaticParam(&mGroundAppearASName_s, "GroundAppearASName");
    getStaticParam(&mGroundDisappearASName_s, "GroundDisappearASName");
    getStaticParam(&mFlyWaitASName_s, "FlyWaitASName");
    getStaticParam(&mFlyAppearASName_s, "FlyAppearASName");
    getStaticParam(&mFlyDisappearASName_s, "FlyDisappearASName");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
}

BOTW_EXPORT(0x020f89a4, &BackseatKorokLight::construct);
BOTW_EXPORT(0x020f8b34, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020f9050, &BackseatKorokLight::enter_);
BOTW_EXPORT(0x020f97b8, &BackseatKorokLight::leave_);
BOTW_EXPORT(0x020f97bc, &BackseatKorokLight::loadParams_);
BOTW_EXPORT(0x020f9a04, &BackseatKorokLight::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
