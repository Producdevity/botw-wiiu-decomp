// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionResetChemicalStateNeutral.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ResetChemicalStateNeutral::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a300u, 0x1048a304u, 0x10095614u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100955f4u>>(type);
}

bool ResetChemicalStateNeutral::oneShot_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c);
    if (res_1 == 0) {
        return true;
    }
    botw::abi::call<void>(0x03195b04u, res_1);
    return true;
}

BOTW_EXPORT(0x02386f14, &ResetChemicalStateNeutral::oneShot_);
BOTW_EXPORT(0x02386e5c, &constructAction<ResetChemicalStateNeutral, 0x1009562cu>);
BOTW_EXPORT(0x02386ec0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02387044, &ResetChemicalStateNeutral::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
