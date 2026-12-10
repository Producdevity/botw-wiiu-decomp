// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBecomePreActor.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BecomePreActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487998u, 0x1048799cu, 0x10024b98u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024b88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024b78u>>(type);
}

void BecomePreActor::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x0379f010u, detail::ptrOf(mActor), 1u, 0u);
}

BOTW_EXPORT(0x021137b0, &BecomePreActor::enter_);
BOTW_EXPORT(0x021136f0, &constructAction<BecomePreActor, 0x10024bb0u>);
BOTW_EXPORT(0x02113754, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021138ac, &BecomePreActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
