// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiReflectableThrown.h"
#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

namespace {

struct ReflectableActorView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX{};
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY{};
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ{};
    BOTW_PAD(0x228, 0x34);
    u8 mVelocity[0x0c]{};
};
BOTW_CHECK_OFFSET(ReflectableActorView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ReflectableActorView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ReflectableActorView, mPosZ, 0x224);
BOTW_CHECK_OFFSET(ReflectableActorView, mVelocity, 0x25c);

f32 quietCopyF32(be<f32> src) { return static_cast<f32>(static_cast<f64>(static_cast<f32>(src))); }

} // namespace

void ReflectableThrown::loadParams_() {
    getStaticParam(&mIsReflectByGuard_s, "IsReflectByGuard");
    getStaticParam(&mIsReflectByArrow_s, "IsReflectByArrow");
    getStaticParam(&mHitColName_s, "HitColName");
    getStaticParam(&mRefSpeedRatioByJustGuard_s, "RefSpeedRatioByJustGuard");
}

bool ReflectableThrown::init_(sead::Heap* heap) { return true; }

void ReflectableThrown::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c1a410u, rawPtr(mActor), &mHitColName_s);
    void* owner = botw::abi::call<void*>(0x0378af6cu, rawPtr(mActor));
    using ActorType = sead::RuntimeTypeInfo::TypeNode<0x10485cd8u, 0x10485cdcu, 0x10147208u>;
    if (void* owner_actor = dynamicCast<ActorType>(owner, 0xe8u)) {
        const auto* pos = botw::abi::call<const sead::Vector3f*>(0x037988bcu, owner_actor);
        mStartPos.x = quietCopyF32(pos->x);
        mStartPos.y = quietCopyF32(pos->y);
        mStartPos.z = quietCopyF32(pos->z);
    } else {
        auto* actor = reinterpret_cast<const ReflectableActorView*>(rawPtr(mActor));
        mStartPos.x = quietCopyF32(actor->mPosX);
        mStartPos.y = quietCopyF32(actor->mPosY);
        mStartPos.z = quietCopyF32(actor->mPosZ);
    }
    auto* actor = reinterpret_cast<ReflectableActorView*>(rawPtr(mActor));
    mStartSpeed = botw::abi::call<f32>(0x03c6fcf0u, actor->mVelocity);
    mFlag60 = 0u;
    botw::abi::call<void>(0x0378da14u, mSubobject44);
    virtualCallThis<void>(this, 0x64u, 2u, mSubobject44);
    virtualCall<void>(this, 0x0cu, 33u);
}

bool ReflectableThrown::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d6d0u, 0x1048d6d4u, 0x101471f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101471e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101471d8u>>(type);
}

bool ReflectableThrown::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02857f58, &ReflectableThrown::loadParams_);

BOTW_EXPORT(0x02857900, &ReflectableThrown::init_);
BOTW_EXPORT(0x02857908, &ReflectableThrown::enter_);
BOTW_EXPORT(0x028581fc, &ReflectableThrown::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02858330, &ReflectableThrown::isFailed);

} // namespace uking::ai
