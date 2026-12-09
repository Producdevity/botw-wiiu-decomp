// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBolt.h"

namespace uking::action {

bool Bolt::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a58u, 0x10487a5cu, 0x10026accu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026a8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026a7cu>>(type);
}

bool Bolt::init_(sead::Heap* heap) { return true; }

void Bolt::leave_() {}

void Bolt::loadParams_() { getMapUnitParam(&mIsNoBindAlive_m, "IsNoBindAlive"); }

BOTW_EXPORT(0x0211d2d8, &Bolt::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211ce64, &Bolt::init_);
BOTW_EXPORT(0x0211d0e8, &Bolt::leave_);
BOTW_EXPORT(0x0211d0ec, &Bolt::loadParams_);

} // namespace uking::action
