// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionHorseRodeo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseRodeo::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489598u, 0x1048959cu, 0x1006f8e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006f8d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006f8c0u>>(type);
}

void HorseRodeo::leave_() {
    u32 res_1 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x41c);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x032fdfbcu, (res_1 + 8u), 0u);
}

BOTW_EXPORT(0x0229dc64, &HorseRodeo::leave_);
BOTW_EXPORT(0x0229d6f0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0229dd8c, &HorseRodeo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
