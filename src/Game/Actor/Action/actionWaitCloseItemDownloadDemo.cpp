// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaitCloseItemDownloadDemo.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool WaitCloseItemDownloadDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048adfcu, 0x1048ae00u, 0x100b71bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b71acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b719cu>>(type);
}

void WaitCloseItemDownloadDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0307d6a8u, this, params);
}

BOTW_EXPORT(0x02446d58, &WaitCloseItemDownloadDemo::enter_);
BOTW_EXPORT(0x02446c98, &constructAction<WaitCloseItemDownloadDemo, 0x100b71e0u>);
BOTW_EXPORT(0x02446cfc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02447094, &WaitCloseItemDownloadDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
