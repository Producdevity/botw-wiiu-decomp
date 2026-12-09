// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSimpleUniqueTalk.h"

namespace uking::action {

void SimpleUniqueTalk::loadParams_() { getDynamicParam(&mMstxtName_d, "MstxtName"); }

bool SimpleUniqueTalk::init_(sead::Heap* heap) { return true; }

void SimpleUniqueTalk::leave_() {}

bool SimpleUniqueTalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6a4u, 0x1048a6a8u, 0x1009fc00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009fbf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009fbe0u>>(type);
}

BOTW_EXPORT(0x023bb15c, &SimpleUniqueTalk::loadParams_);

BOTW_EXPORT(0x023bab18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023bab6c, &SimpleUniqueTalk::init_);
BOTW_EXPORT(0x023bb158, &SimpleUniqueTalk::leave_);
BOTW_EXPORT(0x023bc1d8, &SimpleUniqueTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
