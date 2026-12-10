// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwimNoticeTurn.h"

namespace uking::action {

bool SwimNoticeTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048aac8u, 0x1048aac4u, 0x100ad750u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100ad740u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ad730u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ad720u>>(type);
}

void SwimNoticeTurn::leave_() { botw::abi::tail_call<void>(0x0245cc48u, this); }

void SwimNoticeTurn::loadParams_() {
    botw::abi::call<void>(0x0245cc9cu, this);
    getStaticParam(&mAngSpd_s, "AngSpd");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x024120c4, &SwimNoticeTurn::loadParams_);
BOTW_EXPORT(0x024120c0, &SwimNoticeTurn::leave_);
BOTW_EXPORT(0x02412538, &SwimNoticeTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
