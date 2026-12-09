// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNoticeTurn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void NoticeTurn::loadParams_() {
    botw::abi::call<void>(0x020ec0a8u, this); // base::loadParams_
    getStaticParam(&mNoDoubleNoticeTime_s, "NoDoubleNoticeTime");
}

bool NoticeTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104872f4u, 0x104872f8u, 0x10081720u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x10081710u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081700u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100816f0u>>(type);
}

BOTW_EXPORT(0x0230bb84, &NoticeTurn::loadParams_);

BOTW_EXPORT(0x0230ba64, &ksys::act::ai::ActionBase::destroyBaseDefault<0x020eba44u>);
BOTW_EXPORT(0x0230bea0, &NoticeTurn::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0230b9f8, &constructActionWithPad<NoticeTurn, 0x100817a0u, 0x020eb910u, 0x3cu>);

} // namespace uking::action
