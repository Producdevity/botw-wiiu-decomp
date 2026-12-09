// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionInvisibleKorokMove.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void InvisibleKorokMove::loadParams_() {
    getDynamicParam(&mSpeed_d, "Speed");
    getDynamicParam(&mIsBezier_d, "IsBezier");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool InvisibleKorokMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104896b8u, 0x104896bcu, 0x10072608u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100725f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100725e8u>>(type);
}

BOTW_EXPORT(0x022abab4, &constructAction<InvisibleKorokMove, 0x10072640u>);
BOTW_EXPORT(0x022abb40, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022abd48, &InvisibleKorokMove::loadParams_);
BOTW_EXPORT(0x022ac72c, &InvisibleKorokMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
