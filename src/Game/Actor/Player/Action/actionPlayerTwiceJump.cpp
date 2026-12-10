// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTwiceJump.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerTwiceJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490094u, 0x10491138u, 0x101dbb50u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fe68u, 0x10490edcu, 0x101dbb40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dbb30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dbb20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dbb10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dbb00u>>(type);
}

void PlayerTwiceJump::loadParams_() {
    botw::abi::call<void>(0x02c8d6c4u, this);
    getStaticParam(&mJumpHeight_s, "JumpHeight");
}

bool PlayerTwiceJump::isFinished() const {
    return botw::abi::tail_call<bool>(0x02d82148u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02ced614, &PlayerTwiceJump::isFinished);
BOTW_EXPORT(0x02ced874, &PlayerTwiceJump::loadParams_);
BOTW_EXPORT(0x02cedb80, &PlayerTwiceJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cedd00, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02ced5a8, &constructActionWithPad<PlayerTwiceJump, 0x101dbb88u, 0x02c8cc68u, 0x10u>);

} // namespace uking::action
