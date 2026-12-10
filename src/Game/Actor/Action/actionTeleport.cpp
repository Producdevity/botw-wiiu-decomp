// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleport.h"

namespace uking::action {

bool Teleport::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048abccu, 0x1048abd0u, 0x100b0778u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x100b0768u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b0758u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b0748u>>(type);
}

bool Teleport::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024211f4u, this, heap);
}
void Teleport::calc_() { botw::abi::tail_call<void>(0x0242169cu, this); }
void Teleport::leave_() { botw::abi::tail_call<void>(0x02421a50u, this); }

void Teleport::loadParams_() {
    botw::abi::call<void>(0x02421aa8u, this);
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mDistY_s, "DistY");
}

BOTW_EXPORT(0x02420d60, &Teleport::loadParams_);
BOTW_EXPORT(0x02420c68, &Teleport::init_);
BOTW_EXPORT(0x02420d58, &Teleport::calc_);
BOTW_EXPORT(0x02420d5c, &Teleport::leave_);
BOTW_EXPORT(0x02420c14, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024211a0u>);
BOTW_EXPORT(0x02420f70, &Teleport::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
