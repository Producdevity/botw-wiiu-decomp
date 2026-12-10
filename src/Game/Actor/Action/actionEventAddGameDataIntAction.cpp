// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAddGameDataIntAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool EventAddGameDataIntAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd44u, 0x10492920u, 0x1029ad10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029ad00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029acf0u>>(type);
}

void EventAddGameDataIntAction::loadParams_() {
    getDynamicParam(&mIsSignInversion_d, "IsSignInversion");
    getDynamicParam(&mGameDataIntDstName_d, "GameDataIntDstName");
    getDynamicParam(&mGameDataIntSrcName_d, "GameDataIntSrcName");
}

void EventAddGameDataIntAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    void* ptr_1 = detail::readPtr(this, 0x1c);
    const u8 gval_2 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_3 = detail::readField<u8>(ptr_1, 0x0);
    if (static_cast<u32>(val_3) == static_cast<u32>(gval_2)) {
        detail::setFailed(this);
        mFlags.set(Flag_Changeable);
        return;
    }
    void* ptr_5 = detail::readPtr(this, 0x14);
    u8 val_6 = detail::readField<u8>(ptr_5, 0x0);
    if (static_cast<u32>(val_6) != static_cast<u32>(gval_2)) {
        detail::writeField<u8>(this, 0x24, static_cast<u8>(1u));
        return;
    }
    detail::setFailed(this);
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x03269224, &EventAddGameDataIntAction::enter_);
BOTW_EXPORT(0x032693d8, &EventAddGameDataIntAction::loadParams_);
BOTW_EXPORT(0x032691c8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03269bc0, &EventAddGameDataIntAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
