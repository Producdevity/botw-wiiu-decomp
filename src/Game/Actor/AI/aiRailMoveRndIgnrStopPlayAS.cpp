#include "Game/Actor/AI/aiRailMoveRndIgnrStopPlayAS.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

void calc_RailMoveRandomIgnoreStop(ksys::act::ai::Ai* self);

bool RailMoveRndIgnrStopPlayAS::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028488f0u, this, heap);
}

void RailMoveRndIgnrStopPlayAS::calc_() {
    calc_RailMoveRandomIgnoreStop(this);
    auto* child = vcallGetCurrentChild();
    if (vcallSelf<u32, 0x2cu>(child) != 0u || vcallSelf<u32, 0x24u>(child) != 0u) {
        botw::GuestLocal<sead::SafeString> key(rodataStr<0x10144e48u>("ＡＳ再生"));
        if (botw::abi::call<u32>(kAiIsCurrentChild, this, key.ptr()) != 0u) {
            botw::abi::call<void>(0x02511338u, this);
        }
    }
}

void RailMoveRndIgnrStopPlayAS::leave_() { botw::abi::call<void>(0x028488fcu, this); }

void RailMoveRndIgnrStopPlayAS::loadParams_() { botw::abi::call<void>(0x02848900u, this); }

BOTW_EXPORT(0x0284b58c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0284889cu>);
BOTW_EXPORT(0x0284b5e0, &RailMoveRndIgnrStopPlayAS::init_);
BOTW_EXPORT(0x0284b5e8, &RailMoveRndIgnrStopPlayAS::calc_);
BOTW_EXPORT(0x0284b69c, &RailMoveRndIgnrStopPlayAS::leave_);
BOTW_EXPORT(0x0284b9c0, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0284b9fc, &aiPostLeave);

BOTW_EXPORT(0x0284b6a0, &RailMoveRndIgnrStopPlayAS::loadParams_);

} // namespace uking::ai
