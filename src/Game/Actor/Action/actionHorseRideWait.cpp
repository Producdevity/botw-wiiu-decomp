// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseRideWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489590u, 0x10489594u, 0x1006f778u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006f768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f748u>>(type);
}

bool HorseRideWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02296accu, this, heap);
}
void HorseRideWait::leave_() { botw::abi::tail_call<void>(0x02296adcu, this); }

void HorseRideWait::loadParams_() {
    botw::abi::call<void>(0x02296ae0u, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void HorseRideWait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x02296ad4u, this, params);
    mFlags.set(Flag_Changeable);
    auto* rng = detail::ptrOf(*reinterpret_cast<const gptr<void>*>(detail::globalPtr(0x1046c948u)));
    const u32 randMax = static_cast<u32>(static_cast<s32>(*detail::ptrOf(mTimeRand_s)));
    const u32 r = botw::abi::call<u32>(0x030c499cu, rng);
    const u32 randOffset =
        static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(randMax)) >> 32);
    const f32 waitTime = static_cast<f32>(
        static_cast<s32>(static_cast<u32>(static_cast<s32>(*detail::ptrOf(mTime_s))) + randOffset));
    mTimer = waitTime;
    mInitTimer = waitTime;
    mElapsed = -1.0f;
    botw::abi::call<void>(0x02296894u, this, detail::globalPtr(0x1006f79cu), 1u);
}

void HorseRideWait::calc_() {
    botw::abi::call<void>(0x02296ad8u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mTime_s), 0x0);
    if (static_cast<s32>(val_1) <= 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(this, 0x20);
    if (fval_2 <= 1.1920929e-07f) {
        detail::setFinished(this);
        return;
    }
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x20));
}

BOTW_EXPORT(0x0229d310, &HorseRideWait::enter_);
BOTW_EXPORT(0x0229d3c0, &HorseRideWait::calc_);
BOTW_EXPORT(0x0229d438, &HorseRideWait::loadParams_);
BOTW_EXPORT(0x0229d30c, &HorseRideWait::init_);
BOTW_EXPORT(0x0229d434, &HorseRideWait::leave_);
BOTW_EXPORT(0x0229d2b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02296800u>);
BOTW_EXPORT(0x0229d554, &HorseRideWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
