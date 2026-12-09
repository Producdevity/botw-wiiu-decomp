// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeachPlayerInAreaForRefActor.h"

namespace uking::action {

bool TeachPlayerInAreaForRefActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abc4u, 0x1048abc8u, 0x100b05fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b05d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b05c4u>>(type);
}

bool TeachPlayerInAreaForRefActor::init_(sead::Heap* heap) { return true; }

void TeachPlayerInAreaForRefActor::leave_() {}

void TeachPlayerInAreaForRefActor::loadParams_() { getStaticParam(&mNextTimer_s, "NextTimer"); }

BOTW_EXPORT(0x02420aac, &TeachPlayerInAreaForRefActor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02420720, &TeachPlayerInAreaForRefActor::init_);
BOTW_EXPORT(0x02420974, &TeachPlayerInAreaForRefActor::leave_);
BOTW_EXPORT(0x02420978, &TeachPlayerInAreaForRefActor::loadParams_);

} // namespace uking::action
