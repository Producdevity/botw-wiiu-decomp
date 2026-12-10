// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBecomeSpeaker.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BecomeSpeaker::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104879a0u, 0x104879a4u, 0x10024cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024cb0u>>(type);
}

bool BecomeSpeaker::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046407cu);
    botw::abi::call<void>(0x02dc8934u, gval_1, detail::ptrOf(mActor));
    return true;
}

BOTW_EXPORT(0x02113a20, &BecomeSpeaker::oneShot_);
BOTW_EXPORT(0x02113968, &constructAction<BecomeSpeaker, 0x10024ce8u>);
BOTW_EXPORT(0x021139cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02113b40, &BecomeSpeaker::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
