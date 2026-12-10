// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSubAnmBlownOff.h"

namespace uking::action {

bool SubAnmBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9e0u, 0x1048a9e4u, 0x100aae74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487514u, 0x10487510u, 0x100aae64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aae54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aae44u>>(type);
}

bool SubAnmBlownOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020cd424u, this, heap);
}
void SubAnmBlownOff::calc_() { botw::abi::tail_call<void>(0x020cd870u, this); }

void SubAnmBlownOff::loadParams_() {
    botw::abi::call<void>(0x020cdb04u, this);
    getStaticParam(&mSubASSlot_s, "SubASSlot");
    getStaticParam(&mSubAS_s, "SubAS");
    getStaticParam(&mLeaveSubAS_s, "LeaveSubAS");
}

BOTW_EXPORT(0x024040b0, &SubAnmBlownOff::loadParams_);
BOTW_EXPORT(0x02403fc4, &SubAnmBlownOff::init_);
BOTW_EXPORT(0x0240402c, &SubAnmBlownOff::calc_);
BOTW_EXPORT(0x02403f70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020cd3d0u>);
BOTW_EXPORT(0x024041ec, &SubAnmBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
