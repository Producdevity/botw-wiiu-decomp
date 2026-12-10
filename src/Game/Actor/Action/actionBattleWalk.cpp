// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBattleWalk.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool BattleWalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048794cu, 0x10487950u, 0x100241b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x100241a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10024194u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10024184u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10024174u>>(type);
}

void BattleWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100241c8u), 0u, 0u, 0u, -1.0f);
    botw::abi::call<void>(0x022f89fcu, this);
}

BOTW_EXPORT(0x02110568, &BattleWalk::enter_);
BOTW_EXPORT(0x0211067c, &BattleWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02110504, &constructActionWithPad<BattleWalk, 0x100241d8u, 0x022f88ccu, 0x80u>);

} // namespace uking::action
