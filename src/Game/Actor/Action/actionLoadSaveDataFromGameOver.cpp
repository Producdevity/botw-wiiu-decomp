// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLoadSaveDataFromGameOver.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool LoadSaveDataFromGameOver::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489994u, 0x10489998u, 0x1007a0b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a0a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a090u>>(type);
}

void LoadSaveDataFromGameOver::enter_(ksys::act::ai::InlineParamPack* params) {
    u32 res_1 = botw::abi::call<u32>(0x0307417cu, this, params);
    if (res_1 >= 6u) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::abi::call<void>(0x02c2b850u, res_1, 0u);
}

BOTW_EXPORT(0x022e7204, &LoadSaveDataFromGameOver::enter_);
BOTW_EXPORT(0x022e7144, &constructAction<LoadSaveDataFromGameOver, 0x1007a0d4u>);
BOTW_EXPORT(0x022e71a8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022e752c, &LoadSaveDataFromGameOver::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
