// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAppearDeathCounter.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool AppearDeathCounter::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104875b0u, 0x104875b4u, 0x1001a288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001a278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001a268u>>(type);
}

void AppearDeathCounter::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x1046d3acu);
    if (gval_1 != nullptr) {
        detail::setFinished(this);
        mFlags.set(Flag_Changeable);
        return;
    } else {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
}

void AppearDeathCounter::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    detail::vcallAt<void>(this, 0xc, 0x24);
}

BOTW_EXPORT(0x020d44bc, &AppearDeathCounter::enter_);
BOTW_EXPORT(0x020d4518, &AppearDeathCounter::calc_);
BOTW_EXPORT(0x020d43fc, &constructAction<AppearDeathCounter, 0x1001a48cu>);
BOTW_EXPORT(0x020d4460, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020d4d2c, &AppearDeathCounter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
