// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOnCliffWait.h"

namespace uking::action {

void OnCliffWait::loadParams_() {
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mAngReduceRatio_s, "AngReduceRatio");
    getStaticParam(&mASName_s, "ASName");
}

bool OnCliffWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f4cu, 0x10489f50u, 0x10089af4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10089ae4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10089ad4u>>(type);
}

BOTW_EXPORT(0x02341598, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02341794, &OnCliffWait::loadParams_);
BOTW_EXPORT(0x0234191c, &OnCliffWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
