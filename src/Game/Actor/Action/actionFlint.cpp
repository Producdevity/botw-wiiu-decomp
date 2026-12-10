// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlint.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void Flint::loadParams_() {
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mLife_s, "Life");
    getStaticParam(&mSetDelete_s, "SetDelete");
}

bool Flint::init_(sead::Heap* heap) { return true; }

bool Flint::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048864cu, 0x10488650u, 0x10046ba4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046b6cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046b5cu>>(type);
}

void Flint::leave_() { botw::abi::tail_call<void>(0x021d3e14u, this); }

void Flint::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mSetDelete_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x021d3c24u, this);
}

BOTW_EXPORT(0x021d3cdc, &Flint::enter_);
BOTW_EXPORT(0x021d3ec8, &Flint::leave_);
BOTW_EXPORT(0x021d3ecc, &Flint::loadParams_);

BOTW_EXPORT(0x021d3c1c, &Flint::init_);
BOTW_EXPORT(0x021d40fc, &Flint::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
