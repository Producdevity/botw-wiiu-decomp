// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAppearFromTarget.h"

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

using AppearSubTypeNode = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x100cbaa8u>;

struct AppearActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> posX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> posY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> posZ{};
    BOTW_PAD(0x228, 0x164);
    gptr<void> modelCtrl{};
    BOTW_PAD(0x390, 0x16c);
    gptr<void> sub4fc{};
};
BOTW_CHECK_OFFSET(AppearActorView, posX, 0x204);
BOTW_CHECK_OFFSET(AppearActorView, posY, 0x214);
BOTW_CHECK_OFFSET(AppearActorView, posZ, 0x224);
BOTW_CHECK_OFFSET(AppearActorView, modelCtrl, 0x38c);
BOTW_CHECK_OFFSET(AppearActorView, sub4fc, 0x4fc);

} // namespace

void AppearFromTarget::loadParams_() {
    getStaticParam(&mDist_s, "Dist");
    getStaticParam(&mTeraDist_s, "TeraDist");
    getMapUnitParam(&mNearCreateAppearID_m, "NearCreateAppearID");
    getAITreeVariable(&mIsStopFallCheck_a, "IsStopFallCheck");
}

bool AppearFromTarget::init_(sead::Heap* heap) { return true; }

void AppearFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    *rawPtr(mIsStopFallCheck_a) = true;
    mUseTeraDist = 0;
    mFlag4e = 0;

    auto* actor = reinterpret_cast<AppearActorView*>(rawPtr(mActor));
    if (static_cast<f32>(*rawPtr(mTeraDist_s)) > 0.0f && botw::global_at<u8, 0x10463ec4u>() == 0u) {
        mUseTeraDist = 1;
    }

    if (void* modelCtrl = rawPtr(actor->modelCtrl)) {
        botw::abi::call<void>(0x0317f94cu, modelCtrl, 1.0f);
        botw::abi::call<void>(0x0317f638u, modelCtrl);
    }

    void* rng = rawPtr(botw::global_at<gptr<void>, 0x1046c948u>());
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    mRandDelay = static_cast<u32>((static_cast<u64>(r) * 10ull) >> 32);

    auto* curActor = reinterpret_cast<AppearActorView*>(rawPtr(mActor));
    if (rawPtr(curActor->sub4fc) != nullptr) {
        botw::GuestLocal<sead::Vector3f> pos;
        pos->x = curActor->posX;
        pos->y = curActor->posY;
        pos->z = curActor->posZ;
        vcallSelf<void, 0x12cu>(this, pos.ptr());
        botw::abi::call<void>(0x024df86cu, this);
    } else {
        botw::abi::call<void>(0x024df960u, this);
    }

    void* subObj = virtualCall<void*>(actor, 0xe8u, 126);
    if (void* castObj = dynamicCast<AppearSubTypeNode>(subObj, 0x1cu))
        virtualCall<void>(castObj, 0x1cu, 10, 3, mField34);

    mFlag4c = 0;
    mMinDist = 9999.0f;
}

bool AppearFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b36cu, 0x1048b368u, 0x100cba48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cba10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cba00u>>(type);
}

bool AppearFromTarget::isChangeable() const { return false; }

BOTW_EXPORT(0x024e1284, &AppearFromTarget::loadParams_);

BOTW_EXPORT(0x024df864, &AppearFromTarget::init_);
BOTW_EXPORT(0x024dfa20, &AppearFromTarget::enter_);
BOTW_EXPORT(0x024e1c4c, &AppearFromTarget::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024e1d10, &AppearFromTarget::isChangeable);

} // namespace uking::ai
