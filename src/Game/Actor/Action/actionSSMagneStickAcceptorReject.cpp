// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSSMagneStickAcceptorReject.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SSMagneStickAcceptorReject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104871a4u, 0x104871a8u, 0x10012348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10012328u>>(type);
}

void SSMagneStickAcceptorReject::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x0339a0c4u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x020926b8, &SSMagneStickAcceptorReject::enter_);
BOTW_EXPORT(0x020925f8, &constructAction<SSMagneStickAcceptorReject, 0x10012360u>);
BOTW_EXPORT(0x0209265c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020927b4, &SSMagneStickAcceptorReject::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
