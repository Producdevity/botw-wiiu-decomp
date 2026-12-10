// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSubAnmBlownOff.h"

#include "Game/Actor/Action/actionCommon.h"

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

void SubAnmBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020cd678u, this);
    detail::vcallAt<void>(&mSubAS_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x60);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, val_2, -1.0f);
}

void SubAnmBlownOff::leave_() {
    void* ptr_1 = detail::readPtr(this, 0x68);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        botw::abi::call<void>(0x020cdb00u, this);
        return;
    }
    detail::vcallAt<void>(&mLeaveSubAS_s, 0x4, 0x1c);
    u32 val_4 = detail::readField<u32>(this, 0x68);
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mSubASSlot_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_4, 0u, 0u, val_5, -1.0f);
    botw::abi::call<void>(0x020cdb00u, this);
}

BOTW_EXPORT(0x02403fc8, &SubAnmBlownOff::enter_);
BOTW_EXPORT(0x02404030, &SubAnmBlownOff::leave_);
BOTW_EXPORT(0x024040b0, &SubAnmBlownOff::loadParams_);
BOTW_EXPORT(0x02403fc4, &SubAnmBlownOff::init_);
BOTW_EXPORT(0x0240402c, &SubAnmBlownOff::calc_);
BOTW_EXPORT(0x02403f70, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020cd3d0u>);
BOTW_EXPORT(0x024041ec, &SubAnmBlownOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
