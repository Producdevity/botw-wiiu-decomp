// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitMessageDialogEnd.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void WaitMessageDialogEnd::calc_() {
    if (void* ui = detail::readGlobalPtr(0x1047b054u); ui != nullptr) {
        if (botw::abi::call<u32>(0x035fd78cu, ui) != 0 &&
            botw::abi::call<u32>(0x035fdcacu, ui) != 0)
            detail::setFinished(this);
    }
}

bool WaitMessageDialogEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae44u, 0x1048ae48u, 0x100b7e84u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b7e74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b7e64u>>(type);
}

BOTW_EXPORT(0x0244a44c, &constructAction<WaitMessageDialogEnd, 0x100b7e9cu>);
BOTW_EXPORT(0x0244a4b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244a510, &WaitMessageDialogEnd::calc_);
BOTW_EXPORT(0x0244a660, &WaitMessageDialogEnd::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
