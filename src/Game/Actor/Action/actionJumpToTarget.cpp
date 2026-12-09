// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpToTarget.h"

namespace uking::action {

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

BOTW_EXPORT(0x022c00bc, &JumpToTarget::loadParams_);

BOTW_EXPORT(0x022c0058, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022c059cu>);
BOTW_EXPORT(0x022c031c, &JumpToTarget::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
