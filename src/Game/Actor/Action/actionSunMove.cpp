// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSunMove.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SunMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aa10u, 0x1048aa14u, 0x100ab3f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ab3e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ab3d4u>>(type);
}

void SunMove::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x1046f37cu);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    botw::abi::call<void>(0x033ee718u, gval_1, val_2);
    auto* gval_3 = detail::readGlobalPtr(0x1046f37cu);
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    botw::abi::call<void>(0x033ee8d0u, gval_3, val_4, 0u);
}

BOTW_EXPORT(0x02404e34, &SunMove::enter_);
BOTW_EXPORT(0x02404d74, &constructAction<SunMove, 0x100ab428u>);
BOTW_EXPORT(0x02404dd8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024053f8, &SunMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
