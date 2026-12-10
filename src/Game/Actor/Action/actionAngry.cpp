// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAngry.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Angry::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104873a4u, 0x104873a8u, 0x10016ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x10016cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10016cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10016cb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016ca0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016c90u>>(type);
}

void Angry::calc_() { botw::abi::tail_call<void>(0x0234565cu, this); }
void Angry::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }
void Angry::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

BOTW_EXPORT(0x020c10bc, &Angry::calc_);
BOTW_EXPORT(0x020c10c0, &Angry::leave_);
BOTW_EXPORT(0x020c10c4, &Angry::loadParams_);
BOTW_EXPORT(0x020c11a0, &Angry::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020c1328, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x020c0ff0, &constructActionWithPad<Angry, 0x10016cfcu, 0x023455c0u, 0x8u>);

} // namespace uking::action
