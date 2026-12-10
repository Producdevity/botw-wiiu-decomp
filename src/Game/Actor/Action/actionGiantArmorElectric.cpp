// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantArmorElectric.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GiantArmorElectric::loadParams_() {
    botw::abi::call<void>(0x02257db8u, this); // uking::action::GiantArmorAction::loadParams_
    getStaticParam(&mTimeMin_s, "TimeMin");
}

bool GiantArmorElectric::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890c8u, 0x104890ccu, 0x10063780u>,
        sead::RuntimeTypeInfo::TypeNode<0x104890b8u, 0x104890bcu, 0x10063770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10063760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10063750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063740u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063730u>>(type);
}

bool GiantArmorElectric::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02257a24u, this, heap);
}
void GiantArmorElectric::leave_() { botw::abi::tail_call<void>(0x02257db4u, this); }

void GiantArmorElectric::calc_() {
    f32 fval_1 = detail::readField<f32>(this, 0x3c);
    if (!(fval_1 > 0.0f)) {
        botw::abi::call<void>(0x02257ae4u, this);
        return;
    }
    botw::abi::call<void>(0x0379241cu, detail::fieldPtr(this, 0x3c), -1.0f);
    botw::abi::call<void>(0x02257ae4u, this);
}

BOTW_EXPORT(0x02258784, &GiantArmorElectric::calc_);
BOTW_EXPORT(0x02258724, &GiantArmorElectric::init_);
BOTW_EXPORT(0x022587d8, &GiantArmorElectric::leave_);
BOTW_EXPORT(0x022587dc, &GiantArmorElectric::loadParams_);

BOTW_EXPORT(0x022586d0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022579d0u>);
BOTW_EXPORT(0x02258ba4, &GiantArmorElectric::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
