// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSetOpenState.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SetOpenState::loadParams_() { getAITreeVariable(&mIsOpenTreasureBox_a, "IsOpenTreasureBox"); }

bool SetOpenState::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a52cu, 0x1048a530u, 0x1009bd9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009bd8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009bd7cu>>(type);
}

bool SetOpenState::oneShot_() {
    if (detail::ptrOf(mActor) == nullptr) {
        return false;
    }
    u32 res_1 = botw::abi::call<u32>(0x03394870u, detail::ptrOf(mActor), 0x9dc91bb3u);
    if (res_1 == 0) {
        return false;
    }
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
    botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
    botw::abi::call<void>(0x0379a9fcu, detail::ptrOf(mActor), 1u);
    if (val_2 == 0) {
        detail::writeField<u8>(detail::ptrOf(mIsOpenTreasureBox_a), 0x0, static_cast<u8>(1u));
        return true;
    }
    botw::abi::call<void>(0x0313bb18u, val_2, 0x11u, 0x1u);
    botw::abi::call<void>(0x0307cbe8u);
    detail::writeField<u8>(detail::ptrOf(mIsOpenTreasureBox_a), 0x0, static_cast<u8>(1u));
    return true;
}

BOTW_EXPORT(0x023a7bf4, &SetOpenState::oneShot_);
BOTW_EXPORT(0x023a7b34, &constructAction<SetOpenState, 0x1009bdd4u>);
BOTW_EXPORT(0x023a7ba0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023a7cbc, &SetOpenState::loadParams_);
BOTW_EXPORT(0x023a7fb4, &SetOpenState::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
