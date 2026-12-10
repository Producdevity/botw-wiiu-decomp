// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWakeBoardGoal.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PlayerWakeBoardGoal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900b0u, 0x10491154u, 0x101dcaf8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dcae8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dcad8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dcac8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dcab8u>>(type);
}

void PlayerWakeBoardGoal::loadParams_() { getDynamicParam(&mASName_d, "ASName"); }

void PlayerWakeBoardGoal::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x394);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(detail::globalPtr(val_1), 0x10b);
    if ((val_2 & 2u) == 0u) {
        return;
    }
    botw::abi::tail_call<void>(0x0370e02cu, val_1);
}

BOTW_EXPORT(0x02cf4408, &PlayerWakeBoardGoal::leave_);
BOTW_EXPORT(0x02cf4428, &PlayerWakeBoardGoal::loadParams_);
BOTW_EXPORT(0x02cf4a0c, &PlayerWakeBoardGoal::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf4b4c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
