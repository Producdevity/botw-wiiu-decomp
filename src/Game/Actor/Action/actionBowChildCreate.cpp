// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBowChildCreate.h"

namespace uking::action {

void BowChildCreate::loadParams_() {
    getDynamicParam(&mID_d, "ID");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

bool BowChildCreate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ab4u, 0x10487ab8u, 0x10027a1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100279fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100279ecu>>(type);
}

BOTW_EXPORT(0x02126c10, &BowChildCreate::loadParams_);
BOTW_EXPORT(0x02127304, &BowChildCreate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
