// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitTimer.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void WaitTimer::loadParams_() { getStaticParam(&mWaitFrame_s, "WaitFrame"); }

bool WaitTimer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae54u, 0x1048ae58u, 0x100b8138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8118u>>(type);
}

void WaitTimer::calc_() {
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x14), -1.0f);
    f32 fval_1 = detail::readField<f32>(this, 0x14);
    if (fval_1 > 0.0f) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0244ae04, &WaitTimer::calc_);
BOTW_EXPORT(0x0244ac9c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244ae5c, &WaitTimer::loadParams_);
BOTW_EXPORT(0x0244af3c, &WaitTimer::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
