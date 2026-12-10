// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CWRotDirSwitchOff.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DgnObj_DLC_CWRotDirSwitchOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ebcu, 0x10486ec0u, 0x1000ced8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000cec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000ceb8u>>(type);
}

void DgnObj_DLC_CWRotDirSwitchOff::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    botw::abi::tail_call<void>(0x0339a0c4u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02076848, &DgnObj_DLC_CWRotDirSwitchOff::enter_);
BOTW_EXPORT(0x02076788, &constructAction<DgnObj_DLC_CWRotDirSwitchOff, 0x1000cef0u>);
BOTW_EXPORT(0x020767ec, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02076944, &DgnObj_DLC_CWRotDirSwitchOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
