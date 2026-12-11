// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTimeredHorseRideViewWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool TimeredHorseRideViewWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ac94u, 0x1048ac98u, 0x100b2778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489560u, 0x10489564u, 0x100b2768u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x100b2758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b2748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b2738u>>(type);
}

bool TimeredHorseRideViewWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0229cbc8u, this, heap);
}
void TimeredHorseRideViewWait::leave_() { botw::abi::tail_call<void>(0x0229cc78u, this); }

void TimeredHorseRideViewWait::loadParams_() {
    botw::abi::call<void>(0x0229ccacu, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
}

void TimeredHorseRideViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0229cbccu, this, params);
    auto* rng = detail::readGlobalPtr<void>(0x1046c948u);
    u32 rand_range = static_cast<u32>(static_cast<s32>(*mTimeRand_s));
    s32 base_time = static_cast<s32>(*mTime_s);
    u32 raw = botw::abi::call<u32>(0x030c499cu, rng);
    u32 offset = static_cast<u32>((static_cast<u64>(raw) * static_cast<u64>(rand_range)) >> 32);
    mTimer = static_cast<f32>(static_cast<s32>(offset + static_cast<u32>(base_time)));
}

void TimeredHorseRideViewWait::calc_() {
    botw::abi::call<void>(0x0229cc40u, this);
    botw::abi::call<void>(0x0379241cu, &mTimer, -1.0f);
    if (static_cast<f32>(mTimer) > 0.0f) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0242aa34, &TimeredHorseRideViewWait::enter_);
BOTW_EXPORT(0x0242aabc, &TimeredHorseRideViewWait::calc_);
BOTW_EXPORT(0x0242ab18, &TimeredHorseRideViewWait::loadParams_);
BOTW_EXPORT(0x0242aa30, &TimeredHorseRideViewWait::init_);
BOTW_EXPORT(0x0242ab14, &TimeredHorseRideViewWait::leave_);
BOTW_EXPORT(0x0242a9dc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0229cb74u>);
BOTW_EXPORT(0x0242ac34, &TimeredHorseRideViewWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
