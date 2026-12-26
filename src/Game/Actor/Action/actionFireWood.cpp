// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFireWood.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

struct FireWoodEnvMgrView {
    BOTW_PAD(0x00, 0x175b0);
    be<u32> mPauseCount{};
    BOTW_PAD(0x175b4, 0x1c);
    be<u32> mFlags{};
};
BOTW_CHECK_OFFSET(FireWoodEnvMgrView, mPauseCount, 0x175b0);
BOTW_CHECK_OFFSET(FireWoodEnvMgrView, mFlags, 0x175d0);

} // namespace

bool FireWood::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880e0u, 0x104880e4u, 0x10046164u>,
        sead::RuntimeTypeInfo::TypeNode<0x104880d8u, 0x104880dcu, 0x10046154u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046144u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046134u>>(type);
}

bool FireWood::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d052cu, this, heap);
}

void FireWood::calc_() {
    botw::abi::call<void>(0x021d0650u, this);
    if (static_cast<u8>(mIsLit) == 0)
        return;
    auto* mgr = detail::readGlobalPtr<FireWoodEnvMgrView>(0x1046d3acu);
    if (!mgr)
        return;
    if (static_cast<u32>(mgr->mPauseCount) != 0)
        return;
    if ((static_cast<u32>(mgr->mFlags) & 0x100u) != 0)
        return;
    botw::abi::call<void>(0x021d0b00u, this, 0);
}

void FireWood::leave_() { botw::abi::tail_call<void>(0x021d06a0u, this); }

bool FireWood::handleMessage_(const ksys::Message* message) {
    constexpr u32 kFireBurnBaseHandleMessage = 0x021d0760u;
    constexpr u32 kIgnite = 0x0180001cu;
    if (actor::getMessageType(message) != kIgnite || detail::readField<u8>(this, 0x18) == 0u ||
        detail::vcallAt<u32>(this, 0x0c, 0x10c) == 0u) {
        return botw::abi::call<bool>(kFireBurnBaseHandleMessage, this, message);
    }
    if (botw::abi::call<u32>(0x021d0d20u, this) == 0u)
        return false;
    botw::abi::call<void>(0x021d0b00u, this, 1);
    return true;
}

BOTW_EXPORT(0x021d0afc, &FireWood::init_);
BOTW_EXPORT(0x021d0c54, &FireWood::calc_);
BOTW_EXPORT(0x021d0cc4, &FireWood::leave_);
BOTW_EXPORT(0x021d0aa8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d04d8u>);
BOTW_EXPORT(0x021d181c, &FireWood::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021d0d28, &FireWood::handleMessage_);

} // namespace uking::action
