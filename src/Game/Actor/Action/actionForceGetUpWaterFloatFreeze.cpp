// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForceGetUpWaterFloatFreeze.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForceGetUpWaterFloatFreeze::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488754u, 0x10488758u, 0x10049aa4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048874cu, 0x10488750u, 0x10049a94u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488744u, 0x10488748u, 0x10049a84u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x10049a74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049a64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10049a54u>>(type);
}

bool ForceGetUpWaterFloatFreeze::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245f004u, this, heap);
}
void ForceGetUpWaterFloatFreeze::leave_() { botw::abi::tail_call<void>(0x0245d8b4u, this); }

void ForceGetUpWaterFloatFreeze::loadParams_() {
    botw::abi::call<void>(0x0245da40u, this);
    getStaticParam(&mASName_s, "ASName");
}

void ForceGetUpWaterFloatFreeze::calc_() {
    u32 val_1 = detail::readField<u32>(this, 0x48);
    if (static_cast<s32>(val_1) == 2) {
        botw::abi::call<void>(0x0245d800u, this);
        return;
    }
    if (static_cast<s32>(val_1) != 1) {
        detail::writeField<u32>(this, 0x48, static_cast<u32>(1u));
        return;
    }
    botw::abi::call<void>(0x0339e0c0u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u));
    botw::abi::call<void>(0x0339e1a4u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u));
    u32 val_2 = detail::readField<u32>(this, 0x48);
    detail::writeField<u32>(this, 0x48, static_cast<u32>((val_2 + 1u)));
}

BOTW_EXPORT(0x021de144, &ForceGetUpWaterFloatFreeze::calc_);
BOTW_EXPORT(0x021de1f4, &ForceGetUpWaterFloatFreeze::loadParams_);
BOTW_EXPORT(0x021ddf90, &ForceGetUpWaterFloatFreeze::init_);
BOTW_EXPORT(0x021de1f0, &ForceGetUpWaterFloatFreeze::leave_);
BOTW_EXPORT(0x021ddf3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0245d6d0u>);
BOTW_EXPORT(0x021de33c, &ForceGetUpWaterFloatFreeze::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
