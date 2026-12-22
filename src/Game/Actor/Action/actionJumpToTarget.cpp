// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpToTarget.h"

#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

JumpToTarget* JumpToTarget::construct(JumpToTarget* self, const InitArg* arg) {
    if (!self) {
        self = static_cast<JumpToTarget*>(detail::allocObject(0x88u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x022c0478u, self, arg);
    detail::writeField<u32>(self, 0x0c, 0x100745b8u);
    for (s32 off = 0x70; off <= 0x80; off += 8) {
        detail::writeField<u32>(self, off, 0x10263a00u);
        detail::writeField<u32>(self, off + 4, 0x10263910u);
    }
    return self;
}

void JumpToTarget::loadParams_() {
    botw::abi::call<void>(0x022c0f2cu, this); // base::loadParams_
    getStaticParam(&mPreJumpAS_s, "PreJumpAS");
    getStaticParam(&mJumpAS_s, "JumpAS");
    getStaticParam(&mLandAS_s, "LandAS");
}

bool JumpToTarget::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487764u, 0x10487760u, 0x10074588u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048775cu, 0x10487758u, 0x10074578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10074568u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10074558u>>(type);
}

bool JumpToTarget::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022c05f0u, this, heap);
}
void JumpToTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x022c0714u, this, params);
}
void JumpToTarget::calc_() { botw::abi::tail_call<void>(0x022c0b94u, this); }
void JumpToTarget::leave_() { botw::abi::tail_call<void>(0x022c0f24u, this); }

BOTW_EXPORT(0x022bff5c, &JumpToTarget::construct);
BOTW_EXPORT(0x022c00ac, &JumpToTarget::init_);
BOTW_EXPORT(0x022c00b0, &JumpToTarget::enter_);
BOTW_EXPORT(0x022c00b4, &JumpToTarget::calc_);
BOTW_EXPORT(0x022c00b8, &JumpToTarget::leave_);
BOTW_EXPORT(0x022c00bc, &JumpToTarget::loadParams_);

BOTW_EXPORT(0x022c0058, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c059cu>);
BOTW_EXPORT(0x022c031c, &JumpToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
