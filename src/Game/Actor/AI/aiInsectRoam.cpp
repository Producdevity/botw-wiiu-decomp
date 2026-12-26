#include "Game/Actor/AI/aiInsectRoam.h"
#include "Game/Actor/actorHelpers.h"
#include "Game/Actor/Action/actionVector.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

sead::Vector3f getFrontDir(const uking::actor::ActorView& actor) {
    return {static_cast<f32>(actor.mMtx[0][2]), static_cast<f32>(actor.mMtx[1][2]),
            static_cast<f32>(actor.mMtx[2][2])};
}

} // namespace

namespace {

struct SafeStringView {
    gptr<const char> cstr{};
    be<u32> vtable{};
};
BOTW_CHECK_SIZE(SafeStringView, 0x08);

template <u32 Addr> bool isCurrentChild(void* self, const char* fallback) {
    botw::GuestLocal<SafeStringView> name;
    name->vtable = 0x10263910u;
    name->cstr = rodataStr<Addr>(fallback);
    return botw::abi::call<u32>(0x037b82e8u, self, name.ptr()) != 0;
}

} // namespace

void InsectRoam::calc_() {
    void* child = vcallSelf<void*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0cu, 4) != 0 || virtualCall<u32>(child, 0x0cu, 3) != 0) {
        if (isCurrentChild<0x10113c98u>(this, "Move")) {
            mFlag34 = virtualCall<u8>(child, 0x0cu, 3);
            botw::abi::call<void>(0x026d32b8u, this);
        } else {
            (void)isCurrentChild<0x10113ca8u>(this, "Wait");
            botw::abi::call<void>(0x026d39a8u, this);
        }
    }

    if (!isCurrentChild<0x10113c98u>(this, "Move"))
        return;
    if (!(static_cast<f32>(*rawPtr(mWaitTime_s)) > 0.0f))
        return;

    botw::abi::call<void>(0x037924b4u, &mWaitTimer);
    constexpr f32 kEps = 1.1920928955078125e-07f;
    if (static_cast<f32>(mWaitTimer) > kEps)
        return;

    if (virtualCall<u32>(child, 0x0cu, 5) == 0)
        return;

    mField70 = 0.0f;
    mField6c = 0.0f;
    mField74 = -1.0f;
    mFlag34 = 1;
    botw::abi::call<void>(0x026d32b8u, this);
}

bool InsectRoam::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6e0u, 0x1048c6dcu, 0x10113c18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113c08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113bf8u>>(type);
}

void InsectRoam::loadParams_() {
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRnd_s, "TerritoryRadiusRnd");
    getStaticParam(&mMoveDist_s, "MoveDist");
    getStaticParam(&mWaitTime_s, "MoveSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void InsectRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kStartMove = 0x026d32b8u;
    (void)params;
    const f32 radius_rnd = *mTerritoryRadiusRnd_s;
    const f32 random = uking::actor::globalRandom()->getF32();
    const f32 radius = *mTerritoryRadius_s;
    mFlag34 = 0;
    const auto* actor = uking::actor::actorView(mActor);
    mTerritoryRadius = std::fma(random, radius_rnd, radius);
    mMoveDir = getFrontDir(*actor);
    detail::normalize(mMoveDir);
    mTerritoryCenter = actor->getPosition();
    mFrontDir = getFrontDir(*actor);
    mTargetPos = mTerritoryCenter;
    mField6c = 0.0f;
    mField70 = 0.0f;
    mField74 = 1.0f;
    mWaitTimer = 0.0f;
    mField7c = 0.0f;
    mField80 = -1.0f;
    botw::abi::call<void>(kStartMove, this);
}

BOTW_EXPORT(0x026d325c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d3aa0, &InsectRoam::calc_);
BOTW_EXPORT(0x026d3c44, &InsectRoam::loadParams_);
BOTW_EXPORT(0x026d41a8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026d41e4, &aiPostLeave);
BOTW_EXPORT(0x026d41f0, &InsectRoam::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d32c8, &InsectRoam::enter_);

} // namespace uking::ai
