// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBurnDamage.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BurnDamage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b00u, 0x10487b04u, 0x1002894cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487af8u, 0x10487afcu, 0x1002893cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104876f0u, 0x104876f4u, 0x1002892cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1002891cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1002890cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100288fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100288ecu>>(type);
}

bool BurnDamage::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0242a610u, this, heap);
}
void BurnDamage::leave_() { botw::abi::tail_call<void>(0x0242a694u, this); }
void BurnDamage::loadParams_() { botw::abi::tail_call<void>(0x0242a698u, this); }

BOTW_EXPORT(0x02130050, &BurnDamage::init_);
BOTW_EXPORT(0x021300e8, &BurnDamage::leave_);
BOTW_EXPORT(0x021300ec, &BurnDamage::loadParams_);
BOTW_EXPORT(0x021303b8, &BurnDamage::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0212ffec, &constructActionWithPad<BurnDamage, 0x10028970u, 0x0242a57cu, 0x24u>);

} // namespace uking::action
