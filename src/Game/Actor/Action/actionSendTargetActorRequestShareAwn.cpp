// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSendTargetActorRequestShareAwn.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

SendTargetActorRequestShareAwn*
SendTargetActorRequestShareAwn::construct(SendTargetActorRequestShareAwn* self,
                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<SendTargetActorRequestShareAwn*>(detail::allocObject(0x38u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x0239c8c0u, self, arg);
    const u32 actor_addr = detail::readField<u32>(self, 0x00);
    detail::writeField<u32>(self, 0x0c, 0x100995e4u);

    detail::writeField<u8>(self, 0x20, 0u);
    detail::writeField<u32>(self, 0x18, actor_addr + 0x3d4u);
    detail::writeField<u32>(self, 0x24, 0x1009959cu);
    detail::writeField<u32>(self, 0x1c, 0x080000bfu);
    detail::writeField<u32>(self, 0x24, 0x100995c4u);
    botw::abi::call<void>(0x0378dca0u, detail::addOffset(self, 0x28));
    detail::writeField<u32>(self, 0x34, 0u);
    detail::writeField<u32>(self, 0x34, 1u);
    botw::abi::call<void>(0x0378dce8u, detail::addOffset(self, 0x28),
                          detail::readPtr<u8>(self, 0x0), 0u);
    botw::abi::call<void>(0x04005140u);
    detail::writeField<u32>(self, 0x34, 0u);
    return self;
}

bool SendTargetActorRequestShareAwn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a45cu, 0x1048a460u, 0x100995b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a454u, 0x1048a458u, 0x1009958cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a41cu, 0x1048a420u, 0x1009957cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009956cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009955cu>>(type);
}

bool SendTargetActorRequestShareAwn::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0239c980u, this, heap);
}
void SendTargetActorRequestShareAwn::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0239c984u, this, params);
}
void SendTargetActorRequestShareAwn::calc_() { botw::abi::tail_call<void>(0x0239c988u, this); }
void SendTargetActorRequestShareAwn::leave_() { botw::abi::tail_call<void>(0x0239c98cu, this); }
void SendTargetActorRequestShareAwn::loadParams_() {
    botw::abi::tail_call<void>(0x0239c990u, this);
}

BOTW_EXPORT(0x0239cf24, &SendTargetActorRequestShareAwn::construct);
BOTW_EXPORT(0x0239d0c4, &SendTargetActorRequestShareAwn::init_);
BOTW_EXPORT(0x0239d0c8, &SendTargetActorRequestShareAwn::enter_);
BOTW_EXPORT(0x0239d0cc, &SendTargetActorRequestShareAwn::calc_);
BOTW_EXPORT(0x0239d0d0, &SendTargetActorRequestShareAwn::leave_);
BOTW_EXPORT(0x0239d0d4, &SendTargetActorRequestShareAwn::loadParams_);
BOTW_EXPORT(0x0239d238, &SendTargetActorRequestShareAwn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
