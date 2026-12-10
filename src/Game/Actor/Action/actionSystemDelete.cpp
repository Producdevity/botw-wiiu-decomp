// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSystemDelete.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SystemDelete::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab34u, 0x1048ab38u, 0x100aebecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aebdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aebccu>>(type);
}

void SystemDelete::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::tail_call<void>(0x0378a374u, detail::ptrOf(mActor), 0u);
}

BOTW_EXPORT(0x02419678, &SystemDelete::enter_);
BOTW_EXPORT(0x024195b8, &constructAction<SystemDelete, 0x100aec04u>);
BOTW_EXPORT(0x0241961c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02419770, &SystemDelete::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
