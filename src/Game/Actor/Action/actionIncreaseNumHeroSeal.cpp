// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIncreaseNumHeroSeal.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void IncreaseNumHeroSeal::loadParams_() {
    getDynamicParam(&mRelicPattern_d, "RelicPattern");
    getDynamicParam(&mValue_d, "Value");
}

bool IncreaseNumHeroSeal::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048701cu, 0x10487020u, 0x1000ee38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000ee28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000ee18u>>(type);
}

void IncreaseNumHeroSeal::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x03075320u, res_2);
    if (res_3 != 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0208076c, &IncreaseNumHeroSeal::calc_);
BOTW_EXPORT(0x020805c0, &constructAction<IncreaseNumHeroSeal, 0x1000eed4u>);
BOTW_EXPORT(0x02080630, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020807e0, &IncreaseNumHeroSeal::loadParams_);
BOTW_EXPORT(0x02080f28, &IncreaseNumHeroSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
