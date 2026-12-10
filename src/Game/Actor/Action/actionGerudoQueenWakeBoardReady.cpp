// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGerudoQueenWakeBoardReady.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void GerudoQueenWakeBoardReady::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const u64 handle =
        botw::abi::call<u64>(0x031abb78u, detail::ptrOf(mActor), detail::globalPtr(0x10062034u));
    mEffectHandleHi = static_cast<u32>(handle >> 32);
    mEffectHandleLo = static_cast<u32>(handle);
    const f32 blend = detail::readGlobal<f32>(0x10062030u);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10062040u), 0u, 0u, 0u, blend);
}

bool GerudoQueenWakeBoardReady::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489034u, 0x10489038u, 0x10062008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10061ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10061fe8u>>(type);
}

BOTW_EXPORT(0x0225226c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022522c8, &GerudoQueenWakeBoardReady::enter_);
BOTW_EXPORT(0x022525b4, &GerudoQueenWakeBoardReady::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
