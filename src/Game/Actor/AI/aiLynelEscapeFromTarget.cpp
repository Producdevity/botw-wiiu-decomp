// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLynelEscapeFromTarget.h"
#include "Game/Actor/AI/aiGuest.h"
#include "botw/globals.h"

namespace uking::ai {

namespace {

struct LynelEscapeVec3 {
    be<f32> x{};
    be<f32> y{};
    be<f32> z{};
};
BOTW_CHECK_SIZE(LynelEscapeVec3, 0x0c);

} // namespace

void LynelEscapeFromTarget::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mSpaceDistMin_s, "SpaceDistMin");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getStaticParam(&mMoveDistMin_s, "MoveDistMin");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelEscapeFromTarget::init_(sead::Heap* heap) { return true; }

void LynelEscapeFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 keepTime = static_cast<s32>(*mKeepTime_s);
    mTimerMin38 = keepTime;
    mTimerMax3C = keepTime;
    mTimer34 = static_cast<f32>(keepTime);

    botw::GuestLocal<LynelEscapeVec3> dst;
    if (botw::abi::call<s32>(0x02742524u, this, dst.ptr()) != 0)
        botw::abi::call<void>(0x027426a0u, this, dst.ptr());
    else
        botw::abi::call<void>(0x02742754u, this);
}

void LynelEscapeFromTarget::leave_() {}

bool LynelEscapeFromTarget::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cae8u, 0x1048cae4u, 0x10122118u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10122108u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101220f8u>>(type);
}

BOTW_EXPORT(0x02742c1c, &LynelEscapeFromTarget::loadParams_);

BOTW_EXPORT(0x02742384, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027423d8, &LynelEscapeFromTarget::init_);
BOTW_EXPORT(0x027427fc, &LynelEscapeFromTarget::enter_);
BOTW_EXPORT(0x02742c18, &LynelEscapeFromTarget::leave_);
BOTW_EXPORT(0x027431c8, &LynelEscapeFromTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
