// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRideCommand.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void HorseRideCommand::loadParams_() {
    botw::abi::call<void>(0x0229a324u, this); // base::loadParams_
    getStaticParam(&mCommandTiming_s, "CommandTiming");
}

bool HorseRideCommand::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104894f8u, 0x104894fcu, 0x1006e0a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894f0u, 0x104894f4u, 0x1006e098u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e8u, 0x104894ecu, 0x1006e088u>,
        sead::RuntimeTypeInfo::TypeNode<0x104894e0u, 0x104894e4u, 0x1006e078u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006e068u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006e058u>>(type);
}

bool HorseRideCommand::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0229a2a0u, this, heap);
}
void HorseRideCommand::leave_() { botw::abi::tail_call<void>(0x0229a320u, this); }

void HorseRideCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* ptr_1 = detail::readPtr(this, 0x1c);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        botw::abi::call<void>(0x02297cccu, this);
        detail::setFinished(this);
        return;
    } else {
        botw::abi::call<void>(0x0229a2a4u, this);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mCommandTiming_s), 0x0);
        if (static_cast<s32>(val_4) != 1) {
            return;
        }
        botw::abi::call<void>(0x02297cccu, this);
        return;
    }
}

BOTW_EXPORT(0x02297d30, &HorseRideCommand::enter_);
BOTW_EXPORT(0x02297cc8, &HorseRideCommand::init_);
BOTW_EXPORT(0x02297e00, &HorseRideCommand::leave_);
BOTW_EXPORT(0x02297e04, &HorseRideCommand::loadParams_);

BOTW_EXPORT(0x02297c74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0229a24cu>);
BOTW_EXPORT(0x02297f4c, &HorseRideCommand::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02297c08, &constructActionWithPad<HorseRideCommand, 0x1006e0d0u, 0x0229a1e8u, 0x18u>);

} // namespace uking::action
