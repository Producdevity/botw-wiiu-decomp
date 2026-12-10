// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDungeonEntranceASPlay.h"

namespace uking::action {

bool DungeonEntranceASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488060u, 0x10488064u, 0x100356ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f8cu, 0x10487f90u, 0x100356dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100356ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100356bcu>>(type);
}

bool DungeonEntranceASPlay::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0233c838u, this, heap);
}

void DungeonEntranceASPlay::leave_() { botw::abi::tail_call<void>(0x0233c900u, this); }

void DungeonEntranceASPlay::loadParams_() {
    botw::abi::call<void>(0x0233c904u, this); // base::loadParams_
    getStaticParam(&mSetDgnName_s, "SetDgnName");
}

void DungeonEntranceASPlay::calc_() { botw::abi::tail_call<void>(0x0233c8b4u, this); }

BOTW_EXPORT(0x02172170, &DungeonEntranceASPlay::calc_);
BOTW_EXPORT(0x02172480, &DungeonEntranceASPlay::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021720a8, &DungeonEntranceASPlay::init_);
BOTW_EXPORT(0x02172174, &DungeonEntranceASPlay::leave_);
BOTW_EXPORT(0x02172178, &DungeonEntranceASPlay::loadParams_);

} // namespace uking::action
