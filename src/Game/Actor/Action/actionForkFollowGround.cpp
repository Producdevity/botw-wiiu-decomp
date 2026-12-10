// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFollowGround.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkFollowGround::loadParams_() {
    getStaticParam(&mUpdateFrameCountAfterNoMove_s, "UpdateFrameCountAfterNoMove");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mUpdateTargetUpDirMinAngle_s, "UpdateTargetUpDirMinAngle");
    getStaticParam(&mUpdateTargetUpDirRatio_s, "UpdateTargetUpDirRatio");
}

bool ForkFollowGround::init_(sead::Heap* heap) { return true; }

void ForkFollowGround::leave_() {}

bool ForkFollowGround::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ac0u, 0x10488abcu, 0x10052798u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10052788u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10052778u>>(type);
}

void ForkFollowGround::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        detail::vcallAt<void>(this, 0xc, 0x104, res_1);
        return;
    }
    detail::setFailed(this);
}

BOTW_EXPORT(0x02205560, &ForkFollowGround::calc_);
BOTW_EXPORT(0x022055c8, &ForkFollowGround::loadParams_);

BOTW_EXPORT(0x02205294, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022052e8, &ForkFollowGround::init_);
BOTW_EXPORT(0x022055c4, &ForkFollowGround::leave_);
BOTW_EXPORT(0x02205c3c, &ForkFollowGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
