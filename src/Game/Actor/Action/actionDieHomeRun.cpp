// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDieHomeRun.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct DieHomeRunActorView {
    BOTW_PAD(0x00, 0x214);
    be<f32> mPosY{};
};
BOTW_CHECK_OFFSET(DieHomeRunActorView, mPosY, 0x214);

} // namespace

void DieHomeRun::calc_() {
    botw::abi::call<void>(0x0215fa90u, this);
    auto* actor = reinterpret_cast<DieHomeRunActorView*>(detail::ptrOf(mActor));
    const f32 diff = static_cast<f32>(actor->mPosY) - static_cast<f32>(mStartY);
    if (!(diff < static_cast<f32>(*detail::ptrOf(mFallHeight_s))) &&
        !(static_cast<f32>(*detail::ptrOf(mToStarHeight_s)) < diff)) {
        botw::abi::call<void>(0x0379241cu, &mTimer, detail::readGlobal<f32>(0x10032028u));
        if (!(static_cast<f32>(mTimer) < detail::readGlobal<f32>(0x10032020u)))
            return;
        if (botw::abi::call<u32>(0x02c1b5c4u, actor, 0u) == 0 &&
            botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) == 0)
            return;
    }
    mEndState = 2;
    detail::setFinished(this);
}

void DieHomeRun::loadParams_() {
    botw::abi::call<void>(0x0215faccu, this); // base::loadParams_
    getStaticParam(&mToStarHeight_s, "ToStarHeight");
    getStaticParam(&mFallHeight_s, "FallHeight");
}

bool DieHomeRun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ee8u, 0x10487eecu, 0x10032010u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487ec8u, 0x10487eccu, 0x10032000u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x10031ff0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x10031fe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031fc0u>>(type);
}

bool DieHomeRun::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0215fa58u, this, heap);
}
void DieHomeRun::leave_() { botw::abi::tail_call<void>(0x0215fa94u, this); }

BOTW_EXPORT(0x02160bfc, &DieHomeRun::init_);
BOTW_EXPORT(0x02160c54, &DieHomeRun::calc_);
BOTW_EXPORT(0x02160d14, &DieHomeRun::leave_);
BOTW_EXPORT(0x02160d18, &DieHomeRun::loadParams_);

BOTW_EXPORT(0x02160ba8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0215fa04u>);
BOTW_EXPORT(0x02160e7c, &DieHomeRun::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
