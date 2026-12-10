// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionShutterCloseWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ShutterCloseWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a614u, 0x1048a618u, 0x1009e5c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1009e5b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009e5a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009e594u>>(type);
}

void ShutterCloseWait::loadParams_() { getStaticParam(&mASName_s, "ASName"); }

void ShutterCloseWait::enter_(ksys::act::ai::InlineParamPack* params) {
    void* ptr_1 = detail::readPtr(this, 0x10);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        mFlags.set(Flag_Changeable);
        return;
    }
    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c, params);
    u32 val_5 = detail::readField<u32>(this, 0x10);
    botw::abi::call<void>(0x037946f0u, this, val_5, 0u, 0u, 0u, -1.0f);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x023b4f1c, &ShutterCloseWait::enter_);
BOTW_EXPORT(0x023b4ff0, &ShutterCloseWait::loadParams_);
BOTW_EXPORT(0x023b5110, &ShutterCloseWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023b520c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
