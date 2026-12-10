// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsFireTailAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void RemainsFireTailAttack::loadParams_() {
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

bool RemainsFireTailAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a258u, 0x1048a25cu, 0x10093268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10093258u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10093248u>>(type);
}

void RemainsFireTailAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    detail::vcallAt<void>(&mASKeyName_s, 0x4, 0x1c, params);
    u32 val_1 = detail::readField<u32>(this, 0x14);
    u8 val_2 = detail::readField<u8>(detail::ptrOf(mIsIgnoreSame_s), 0x0);
    botw::abi::call<void>(0x037946f0u, this, val_1, val_2, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x0237a13c, &RemainsFireTailAttack::enter_);
BOTW_EXPORT(0x0237a0e0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0237a290, &RemainsFireTailAttack::loadParams_);
BOTW_EXPORT(0x0237a3f8, &RemainsFireTailAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
