// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMultiVacuumRotScaleTimeByDist.h"

#include <cmath>
#include <limits>

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

struct ActorMtxPosView {
    BOTW_PAD(0x00, 0x204);
    be<f32> mPosX;
    BOTW_PAD(0x208, 0x0c);
    be<f32> mPosY;
    BOTW_PAD(0x218, 0x0c);
    be<f32> mPosZ;
};
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosX, 0x204);
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosY, 0x214);
BOTW_CHECK_OFFSET(ActorMtxPosView, mPosZ, 0x224);

inline s32 ppcFloatToS32(f32 v) {
    if (std::isnan(v) || v <= -2147483648.0f)
        return std::numeric_limits<s32>::min();
    if (v >= 2147483648.0f)
        return std::numeric_limits<s32>::max();
    return static_cast<s32>(v);
}

} // namespace

bool MultiVacuumRotScaleTimeByDist::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b98u, 0x10489b9cu, 0x1007ef10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489b8cu, 0x10489b88u, 0x1007ef00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489b84u, 0x10489b80u, 0x1007eef0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007eee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007eed0u>>(type);
}

bool MultiVacuumRotScaleTimeByDist::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02303d54u, this, heap);
}

void MultiVacuumRotScaleTimeByDist::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02303d58u, this, params);
    const auto* actor = reinterpret_cast<const ActorMtxPosView*>(detail::ptrOf(mActor));
    botw::GuestLocal<sead::Vector3f> pos{};
    pos->x = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosX)));
    pos->y = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosY)));
    pos->z = static_cast<f32>(static_cast<f64>(static_cast<f32>(actor->mPosZ)));
    const f32 dist = botw::abi::call<f32>(0x03c6fd44u, pos.ptr(), detail::ptrOf(mTargetPos));
    const f32 max_dist = *mMaxTimeDist_s;
    if (dist < max_dist) {
        const f32 scaled = (static_cast<f32>(static_cast<s32>(mRotTime)) * dist) / max_dist;
        mRotTime = ppcFloatToS32(scaled);
    }
}

void MultiVacuumRotScaleTimeByDist::leave_() { botw::abi::tail_call<void>(0x023041ccu, this); }

void MultiVacuumRotScaleTimeByDist::loadParams_() {
    botw::abi::call<void>(0x023041d0u, this); // base::loadParams_
    getStaticParam(&mMaxTimeDist_s, "MaxTimeDist");
}

void MultiVacuumRotScaleTimeByDist::calc_() { botw::abi::tail_call<void>(0x02303da0u, this); }

BOTW_EXPORT(0x023048f8, &MultiVacuumRotScaleTimeByDist::calc_);
BOTW_EXPORT(0x02304a2c, &MultiVacuumRotScaleTimeByDist::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023047f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02303d00u>);
BOTW_EXPORT(0x0230484c, &MultiVacuumRotScaleTimeByDist::init_);
BOTW_EXPORT(0x02304850, &MultiVacuumRotScaleTimeByDist::enter_);
BOTW_EXPORT(0x023048fc, &MultiVacuumRotScaleTimeByDist::leave_);
BOTW_EXPORT(0x02304900, &MultiVacuumRotScaleTimeByDist::loadParams_);

BOTW_EXPORT(
    0x0230478c,
    &constructActionWithPad<MultiVacuumRotScaleTimeByDist, 0x1007ef3cu, 0x02303c58u, 0x140u>);

} // namespace uking::action
