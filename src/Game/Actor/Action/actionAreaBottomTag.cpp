// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAreaBottomTag.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void AreaBottomTag::destroy(AreaBottomTag* self, u32 flags) {
    if (!self)
        return;
    detail::writeField<u32>(self, 0x0c, 0x1001bc78u);
    detail::writeField<u32>(self, 0x18, 0x1001bd90u);
    if (void* buf = detail::readPtr(self, 0x20)) {
        void* heap_mgr = detail::readGlobalPtr(0x1046c8b0u);
        void* heap = botw::abi::call<void*>(0x030a9eb8u, heap_mgr, buf);
        detail::vcallAt<void>(heap, 0x0c, 0x3c, detail::readPtr(self, 0x20));
        detail::writeField<u32>(self, 0x1c, 0u);
        detail::writeField<u32>(self, 0x20, 0u);
    }
    detail::writeField<u32>(self, 0x18, 0x1029e914u);
    botw::abi::call<void>(0x030eb73cu, detail::addOffset(self, 4), 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool AreaBottomTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487634u, 0x10487638u, 0x1001bc60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x1001bc50u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001bc40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001bc30u>>(type);
}

void AreaBottomTag::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void AreaBottomTag::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

BOTW_EXPORT(0x020dd834, &AreaBottomTag::destroy);
BOTW_EXPORT(0x020ddc7c, &AreaBottomTag::enter_);
BOTW_EXPORT(0x020ddc80, &AreaBottomTag::calc_);
BOTW_EXPORT(0x020ddd74, &AreaBottomTag::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
