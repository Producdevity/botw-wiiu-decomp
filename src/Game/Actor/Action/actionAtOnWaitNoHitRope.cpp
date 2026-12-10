// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAtOnWaitNoHitRope.h"

namespace uking::action {

bool AtOnWaitNoHitRope::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048773cu, 0x10487740u, 0x1001e6d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d80u, 0x10486d84u, 0x1001e6c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001e6b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001e6a4u>>(type);
}

bool AtOnWaitNoHitRope::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x020f2030u, this, heap);
}
void AtOnWaitNoHitRope::calc_() { botw::abi::tail_call<void>(0x020f21f4u, this); }
void AtOnWaitNoHitRope::leave_() { botw::abi::tail_call<void>(0x020f22bcu, this); }

void AtOnWaitNoHitRope::loadParams_() {
    botw::abi::call<void>(0x020f2374u, this);
    getStaticParam(&mAtkAttrType_s, "AtkAttrType");
}

BOTW_EXPORT(0x020f2720, &AtOnWaitNoHitRope::loadParams_);
BOTW_EXPORT(0x020f2684, &AtOnWaitNoHitRope::init_);
BOTW_EXPORT(0x020f2718, &AtOnWaitNoHitRope::calc_);
BOTW_EXPORT(0x020f271c, &AtOnWaitNoHitRope::leave_);
BOTW_EXPORT(0x020f2630, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020f2868, &AtOnWaitNoHitRope::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
