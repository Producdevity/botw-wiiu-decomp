// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkEmitExpandFieldWithCreate.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkEmitExpandFieldWithCreate::loadParams_() {
    botw::abi::call<void>(0x02200044u, this); // uking::action::ForkEmitExpandField::loadParams_
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mIsReuseActor_s, "IsReuseActor");
    getStaticParam(&mIsSetPartsLink_s, "IsSetPartsLink");
}

bool ForkEmitExpandFieldWithCreate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488a7cu, 0x10488a80u, 0x100518c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x104888ccu, 0x104888d0u, 0x100518b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10051894u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10051884u>>(type);
}

void ForkEmitExpandFieldWithCreate::calc_() { botw::abi::tail_call<void>(0x0220003cu, this); }
void ForkEmitExpandFieldWithCreate::leave_() { botw::abi::tail_call<void>(0x02200040u, this); }

void ForkEmitExpandFieldWithCreate::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0220002cu, this);
    botw::abi::call<void>(0x022002a4u, this, detail::fieldPtr(detail::ptrOf(mActor), 0x1f8));
}

BOTW_EXPORT(0x02200e40, &ForkEmitExpandFieldWithCreate::enter_);
BOTW_EXPORT(0x02200e7c, &ForkEmitExpandFieldWithCreate::calc_);
BOTW_EXPORT(0x02200e80, &ForkEmitExpandFieldWithCreate::leave_);
BOTW_EXPORT(0x02200e84, &ForkEmitExpandFieldWithCreate::loadParams_);

BOTW_EXPORT(0x02201088, &ForkEmitExpandFieldWithCreate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
