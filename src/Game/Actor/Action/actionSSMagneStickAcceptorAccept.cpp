// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSSMagneStickAcceptorAccept.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SSMagneStickAcceptorAccept::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048719cu, 0x104871a0u, 0x10012210u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10012200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100121f0u>>(type);
}

void SSMagneStickAcceptorAccept::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x0339a080u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02092440, &SSMagneStickAcceptorAccept::enter_);
BOTW_EXPORT(0x02092380, &constructAction<SSMagneStickAcceptorAccept, 0x10012228u>);
BOTW_EXPORT(0x020923e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0209253c, &SSMagneStickAcceptorAccept::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
