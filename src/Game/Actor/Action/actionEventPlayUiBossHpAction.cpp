// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiBossHpAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventPlayUiBossHpAction::loadParams_() { getDynamicParam(&mClipIndex_d, "ClipIndex"); }

bool EventPlayUiBossHpAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488428u, 0x1048842cu, 0x1003fd48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003fd38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003fd28u>>(type);
}

void EventPlayUiBossHpAction::leave_() {
    void* ptr_1 = detail::readPtr(this, 0x14);
    detail::vcallAt<void>(ptr_1, 0xc, 0x264);
}

BOTW_EXPORT(0x021b0878, &EventPlayUiBossHpAction::leave_);
BOTW_EXPORT(0x021b00b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021b088c, &EventPlayUiBossHpAction::loadParams_);
BOTW_EXPORT(0x021b161c, &EventPlayUiBossHpAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
