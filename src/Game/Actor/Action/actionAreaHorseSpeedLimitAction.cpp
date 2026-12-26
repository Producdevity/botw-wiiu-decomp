// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaHorseSpeedLimitAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AreaHorseSpeedLimitAction::destroy(AreaHorseSpeedLimitAction* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x1029e9e4u);
    detail::writeField<u32>(self, 0x18, 0x1029eaf4u);

    if (void* buf = detail::readPtr(self, 0x20)) {
        void* heap = botw::abi::call<void*>(0x030a9eb8u, detail::readGlobalPtr(0x1046c8b0u), buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, buf);
        detail::writeField<u32>(self, 0x1c, 0u);
        detail::writeField<u32>(self, 0x20, 0u);
    }

    detail::writeField<u32>(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool AreaHorseSpeedLimitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbc8u, 0x10492970u, 0x1029e9ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1029e9bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029e9acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029e99cu>>(type);
}

bool AreaHorseSpeedLimitAction::init_(sead::Heap* heap) {
    constexpr u32 kSpeedLimitParam = 0x23;
    constexpr u32 kHorseParam = 0x25;
    return initAreaActionParams<2>(mAreaParams, heap, {kSpeedLimitParam, kHorseParam});
}

BOTW_EXPORT(0x0327f0c0, &AreaHorseSpeedLimitAction::destroy);
BOTW_EXPORT(0x0327f490, &AreaHorseSpeedLimitAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0327f2ac, &AreaHorseSpeedLimitAction::init_);

} // namespace uking::action
