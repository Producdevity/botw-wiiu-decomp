// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianSearch.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GuardianSearch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048935cu, 0x10489360u, 0x10069ee0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x10069ed0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10069ec0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10069eb0u>>(type);
}

bool GuardianSearch::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226c884u, this, heap);
}

void GuardianSearch::leave_() { botw::abi::tail_call<void>(0x0226ca34u, this); }

void GuardianSearch::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this); // base::loadParams_
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mLost_s, "Lost");
}

void GuardianSearch::calc_() {
    botw::abi::call<void>(0x0226ca30u, this);
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x14), -1.0f);
    f32 fval_1 = detail::readField<f32>(this, 0x14);
    if (fval_1 > 0.0f) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x02277f64, &GuardianSearch::calc_);
BOTW_EXPORT(0x0227830c, &GuardianSearch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02277e90, &GuardianSearch::init_);
BOTW_EXPORT(0x02277fbc, &GuardianSearch::leave_);
BOTW_EXPORT(0x02277fc0, &GuardianSearch::loadParams_);

} // namespace uking::action
