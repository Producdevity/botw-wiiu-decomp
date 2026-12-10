// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitExpandChemicalField.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkEmitExpandChemicalField::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a74u, 0x10488a78u, 0x10051564u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x10051554u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051544u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051534u>>(type);
}

bool ForkEmitExpandChemicalField::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02200024u, this, heap);
}
void ForkEmitExpandChemicalField::calc_() { botw::abi::tail_call<void>(0x0220003cu, this); }
void ForkEmitExpandChemicalField::leave_() { botw::abi::tail_call<void>(0x02200040u, this); }
void ForkEmitExpandChemicalField::loadParams_() { botw::abi::tail_call<void>(0x02200044u, this); }

void ForkEmitExpandChemicalField::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0220002cu, this);
    botw::abi::call<void>(0x022002a4u, this, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8));
}

BOTW_EXPORT(0x021ffc8c, &ForkEmitExpandChemicalField::enter_);
BOTW_EXPORT(0x021ffc88, &ForkEmitExpandChemicalField::init_);
BOTW_EXPORT(0x021ffcc8, &ForkEmitExpandChemicalField::calc_);
BOTW_EXPORT(0x021ffccc, &ForkEmitExpandChemicalField::leave_);
BOTW_EXPORT(0x021ffcd0, &ForkEmitExpandChemicalField::loadParams_);
BOTW_EXPORT(0x021ffc34, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021fffd0u>);
BOTW_EXPORT(0x021ffdb4, &ForkEmitExpandChemicalField::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021ffbd0,
            &constructActionWithPad<ForkEmitExpandChemicalField, 0x1005157cu, 0x021ffeb0u, 0x38u>);

} // namespace uking::action
