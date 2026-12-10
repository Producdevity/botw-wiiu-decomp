// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEscape.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool Escape::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048828cu, 0x10488290u, 0x1003b780u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x1003b770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1003b760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003b750u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003b740u>>(type);
}

void Escape::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022f89fcu, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1003b794u), 1u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02195c80, &Escape::enter_);
BOTW_EXPORT(0x02195d84, &Escape::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02195c1c, &constructActionWithPad<Escape, 0x1003b7a0u, 0x022f88ccu, 0x80u>);

} // namespace uking::action
