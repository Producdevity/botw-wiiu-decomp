// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFromCDungeonToMainField.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FromCDungeonToMainField::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ee4u, 0x10488ee8u, 0x1005d530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487bbcu, 0x10487bc0u, 0x1005d520u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005d4a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005d498u>>(type);
}

bool FromCDungeonToMainField::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021399c4u, this, heap);
}
void FromCDungeonToMainField::calc_() { botw::abi::tail_call<void>(0x021399ecu, this); }
void FromCDungeonToMainField::leave_() { botw::abi::tail_call<void>(0x021399f0u, this); }
void FromCDungeonToMainField::loadParams_() { botw::abi::tail_call<void>(0x021399f4u, this); }

BOTW_EXPORT(0x02233018, &FromCDungeonToMainField::init_);
BOTW_EXPORT(0x022331a4, &FromCDungeonToMainField::calc_);
BOTW_EXPORT(0x022331a8, &FromCDungeonToMainField::leave_);
BOTW_EXPORT(0x022331ac, &FromCDungeonToMainField::loadParams_);
BOTW_EXPORT(0x02232fc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02139970u>);
BOTW_EXPORT(0x02233b78, &FromCDungeonToMainField::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02232f60,
            &constructActionWithPad<FromCDungeonToMainField, 0x1005d734u, 0x02139884u, 0x18u>);

} // namespace uking::action
