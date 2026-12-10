// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGelEnemyFreeze.h"

namespace uking::action {

bool GelEnemyFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489004u, 0x10489008u, 0x10061848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487b40u, 0x10487b44u, 0x10061838u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10061818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10061808u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100617f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100617e8u>>(type);
}

bool GelEnemyFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231b00u, this, heap);
}
void GelEnemyFreeze::calc_() { botw::abi::tail_call<void>(0x02232060u, this); }

void GelEnemyFreeze::loadParams_() {
    botw::abi::call<void>(0x02232514u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x0224f614, &GelEnemyFreeze::loadParams_);
BOTW_EXPORT(0x0224f484, &GelEnemyFreeze::init_);
BOTW_EXPORT(0x0224f570, &GelEnemyFreeze::calc_);
BOTW_EXPORT(0x0224f430, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022319d8u>);
BOTW_EXPORT(0x0224f930, &GelEnemyFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
