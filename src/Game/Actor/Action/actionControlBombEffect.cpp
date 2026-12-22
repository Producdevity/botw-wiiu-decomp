// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionControlBombEffect.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ControlBombEffect::destroy(ControlBombEffect* self, u32 flags) {
    if (!self)
        return;
    detail::writeField<u32>(self, 0x0c, 0x1002d194u);
    detail::writeField<u32>(self, 0x18, 0x1002d2a4u);
    if (void* buffer = detail::readPtr(self, 0x20)) {
        void* heap_mgr = detail::readGlobalPtr(0x1046c8b0u);
        void* heap = botw::abi::call<void*>(0x030a9eb8u, heap_mgr, buffer);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, buffer);
        detail::writeField<u32>(self, 0x1c, 0u);
        detail::writeField<u32>(self, 0x20, 0u);
    }
    detail::writeField<u32>(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(kOperatorDelete, self);
}

bool ControlBombEffect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487cf8u, 0x10487cfcu, 0x1002d17cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1002d16cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002d15cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002d14cu>>(type);
}

void ControlBombEffect::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void ControlBombEffect::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

BOTW_EXPORT(0x021488b4, &ControlBombEffect::destroy);
BOTW_EXPORT(0x02148b3c, &ControlBombEffect::enter_);
BOTW_EXPORT(0x02148b40, &ControlBombEffect::calc_);
BOTW_EXPORT(0x02148c34, &ControlBombEffect::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
