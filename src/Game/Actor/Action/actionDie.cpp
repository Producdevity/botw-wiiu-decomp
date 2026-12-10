// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDie.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Die::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ec8u, 0x10487eccu, 0x100319b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x100319a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x10031990u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10031980u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10031970u>>(type);
}

bool Die::isChangeable() const { return false; }

bool Die::init_(sead::Heap* heap) { return botw::abi::tail_call<bool>(0x0211bb9cu, this, heap); }
void Die::calc_() { botw::abi::tail_call<void>(0x0211bd70u, this); }
void Die::loadParams_() { botw::abi::tail_call<void>(0x0211bf18u, this); }

BOTW_EXPORT(0x0215fa58, &Die::init_);
BOTW_EXPORT(0x0215fa90, &Die::calc_);
BOTW_EXPORT(0x0215facc, &Die::loadParams_);
BOTW_EXPORT(0x0215fa04, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0211bb00u>);
BOTW_EXPORT(0x0215fbc4, &Die::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02160e74, &Die::isChangeable);

BOTW_EXPORT(0x0215f9a0, &constructActionWithPad<Die, 0x100319c8u, 0x0211ba28u, 0xc4u>);

} // namespace uking::action
