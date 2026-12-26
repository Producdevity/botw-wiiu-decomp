// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeChoiceNumMsgFor3DShop.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ChangeChoiceNumMsgFor3DShop::oneShot_() {
    const s32 choice_num = botw::abi::call<s32>(0x02e1aabcu, 0u);
    if (void* ui_mgr = detail::readGlobalPtr(0x1047b054u); ui_mgr != nullptr)
        botw::abi::call<void>(0x035ff248u, ui_mgr, static_cast<u32>(choice_num > 1), choice_num);
    return true;
}

bool ChangeChoiceNumMsgFor3DShop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487b88u, 0x10487b8cu, 0x10029ac0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10029ab0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10029aa0u>>(type);
}

BOTW_EXPORT(0x0213574c, &constructAction<ChangeChoiceNumMsgFor3DShop, 0x10029ad8u>);
BOTW_EXPORT(0x021357b0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02135804, &ChangeChoiceNumMsgFor3DShop::oneShot_);
BOTW_EXPORT(0x02135940, &ChangeChoiceNumMsgFor3DShop::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
