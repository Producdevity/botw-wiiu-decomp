// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionElectricBlownOff.h"

namespace uking::action {

void ElectricBlownOff::loadParams_() {
    botw::abi::call<void>(0x0211bf18u, this); // uking::action::BlownOff::loadParams_
    getStaticParam(&mVoltage_s, "Voltage");
    getStaticParam(&mMaxTimer_s, "MaxTimer");
    getStaticParam(&mMaxKeepTimer_s, "MaxKeepTimer");
    getStaticParam(&mElectricActorName_s, "ElectricActorName");
    getStaticParam(&mElectricActorKey_s, "ElectricActorKey");
}

BOTW_EXPORT(0x02180708, &ElectricBlownOff::loadParams_);

} // namespace uking::action
