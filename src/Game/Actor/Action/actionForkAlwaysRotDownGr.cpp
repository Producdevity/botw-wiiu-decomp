// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysRotDownGr.h"

namespace uking::action {

void ForkAlwaysRotDownGr::loadParams_() { getStaticParam(&mGroundRotAngle_s, "GroundRotAngle"); }

bool ForkAlwaysRotDownGr::init_(sead::Heap* heap) { return true; }

bool ForkAlwaysRotDownGr::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488824u, 0x10488828u, 0x1004bb64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004bb54u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004bb44u>>(type);
}

BOTW_EXPORT(0x021e60ac, &ForkAlwaysRotDownGr::loadParams_);

BOTW_EXPORT(0x021e5e4c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e5ea0, &ForkAlwaysRotDownGr::init_);
BOTW_EXPORT(0x021e61e0, &ForkAlwaysRotDownGr::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
