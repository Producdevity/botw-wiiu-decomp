// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionKorokTargetMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void KorokTargetMove::loadParams_() {
    getDynamicParam(&mSpeed_d, "Speed");
    getDynamicParam(&mIsBezier_d, "IsBezier");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getMapUnitParam(&mIsTargetWarp_m, "IsTargetWarp");
}

bool KorokTargetMove::init_(sead::Heap* heap) { return true; }

void KorokTargetMove::enter_(ksys::act::ai::InlineParamPack* params) {}

void KorokTargetMove::leave_() {}

bool KorokTargetMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489880u, 0x10489884u, 0x10076288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10076278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10076268u>>(type);
}

BOTW_EXPORT(0x022c9308, &KorokTargetMove::loadParams_);

BOTW_EXPORT(0x022c9080, &constructAction<KorokTargetMove, 0x100762dcu>);
BOTW_EXPORT(0x022c9110, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022c9164, &KorokTargetMove::init_);
BOTW_EXPORT(0x022c916c, &KorokTargetMove::enter_);
BOTW_EXPORT(0x022c9304, &KorokTargetMove::leave_);
BOTW_EXPORT(0x022c9ef4, &KorokTargetMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
