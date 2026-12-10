// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyMoveBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LevelFlyMoveBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x10079288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079268u>>(type);
}

void LevelFlyMoveBase::leave_() {
    botw::abi::call<void>(0x02b616f0u, detail::fieldPtr(this, 0xb8), detail::ptrOf(mActor));
    u32 res_1 =
        botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0xb8), detail::ptrOf(mActor));
    botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0xb8), res_1);
    botw::abi::call<void>(0x02b1512cu, detail::fieldPtr(this, 0xc0));
}

BOTW_EXPORT(0x022e2a1c, &LevelFlyMoveBase::leave_);
BOTW_EXPORT(0x022e3718, &LevelFlyMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
