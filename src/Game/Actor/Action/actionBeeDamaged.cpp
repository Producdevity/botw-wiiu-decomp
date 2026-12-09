// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBeeDamaged.h"

namespace uking::action {

bool BeeDamaged::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104879c4u, 0x104879c0u, 0x10024f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024f60u>>(type);
}

bool BeeDamaged::init_(sead::Heap* heap) { return true; }

void BeeDamaged::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mSubActorSpeed_s, "SubActorSpeed");
    getStaticParam(&mAddYSpeed_s, "AddYSpeed");
}

BOTW_EXPORT(0x02114eec, &BeeDamaged::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021142fc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02114350, &BeeDamaged::init_);
BOTW_EXPORT(0x02114b90, &BeeDamaged::loadParams_);

} // namespace uking::action
