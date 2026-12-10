// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitOnObj.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool WaitOnObj::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae4cu, 0x1048ae50u, 0x100b7fd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a9bcu, 0x1048a9b8u, 0x100b7fc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7fb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7fa0u>>(type);
}

bool WaitOnObj::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x024014f0u, this, heap);
}
void WaitOnObj::leave_() { botw::abi::tail_call<void>(0x02401d90u, this); }

void WaitOnObj::loadParams_() {
    botw::abi::call<void>(0x02401e04u, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mASName_s, "ASName");
}

void WaitOnObj::calc_() {
    botw::abi::call<void>(0x0240183cu, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mTime_s), 0x0);
    if (static_cast<s32>(val_1) <= 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(this, 0xac);
    if (fval_2 <= 1.1920929e-07f) {
        detail::setFinished(this);
        return;
    }
    botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0xac));
}

BOTW_EXPORT(0x0244a974, &WaitOnObj::calc_);
BOTW_EXPORT(0x0244a9ec, &WaitOnObj::loadParams_);
BOTW_EXPORT(0x0244a854, &WaitOnObj::init_);
BOTW_EXPORT(0x0244a9e8, &WaitOnObj::leave_);
BOTW_EXPORT(0x0244a800, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02401490u>);
BOTW_EXPORT(0x0244ab28, &WaitOnObj::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
