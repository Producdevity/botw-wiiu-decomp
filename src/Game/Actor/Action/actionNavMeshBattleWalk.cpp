// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNavMeshBattleWalk.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool NavMeshBattleWalk::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489ba8u, 0x10489bacu, 0x1007f0c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489128u, 0x1048912cu, 0x1007f0b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007f0a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007f094u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007f084u>>(type);
}

void NavMeshBattleWalk::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x023067f8u, this, params);
}
void NavMeshBattleWalk::calc_() { botw::abi::tail_call<void>(0x02306c54u, this); }
void NavMeshBattleWalk::leave_() { botw::abi::tail_call<void>(0x02306cb8u, this); }
void NavMeshBattleWalk::loadParams_() { botw::abi::tail_call<void>(0x02306df8u, this); }

BOTW_EXPORT(0x02304c2c, &NavMeshBattleWalk::enter_);
BOTW_EXPORT(0x02304c30, &NavMeshBattleWalk::calc_);
BOTW_EXPORT(0x02304c34, &NavMeshBattleWalk::leave_);
BOTW_EXPORT(0x02304c38, &NavMeshBattleWalk::loadParams_);
BOTW_EXPORT(0x02304cfc, &NavMeshBattleWalk::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02304bc0,
            &constructActionWithPad<NavMeshBattleWalk, 0x1007f0e4u, 0x023066e4u, 0x64u>);

} // namespace uking::action
