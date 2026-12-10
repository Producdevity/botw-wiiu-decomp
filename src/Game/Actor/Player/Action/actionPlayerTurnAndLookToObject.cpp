// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTurnAndLookToObject.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerTurnAndLookToObject::loadParams_() {
    botw::abi::call<void>(0x02caf1f8u, this); // base::loadParams_
    getDynamicParam(&mIsUseSlowTurn_d, "IsUseSlowTurn");
    getDynamicParam(&mIsTurnToLookAtPos_d, "IsTurnToLookAtPos");
}

bool PlayerTurnAndLookToObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1049008cu, 0x10491130u, 0x101db57cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0c4u, 0x1048a0c8u, 0x101db56cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x101db55cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db54cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db4d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db4c4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db4b4u>>(type);
}

bool PlayerTurnAndLookToObject::isChangeable() const { return false; }

bool PlayerTurnAndLookToObject::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02caf1f4u, this, heap);
}

void PlayerTurnAndLookToObject::calc_() {
    botw::abi::call<void>(0x02432950u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_2 != 0) {
        if (res_1 == 0) {
            return;
        }
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        return;
    } else {
        u32 res_3 = detail::vcallAt<u32>(this, 0xc, 0x24);
        if (res_3 == 0) {
            if (res_1 == 0) {
                return;
            }
            detail::vcallAt<void>(this, 0xc, 0x14c, res_1);
            return;
        } else {
            if (res_1 == 0) {
                return;
            }
            botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
            return;
        }
    }
}

void PlayerTurnAndLookToObject::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0344a2b8u, res_1, 1.0f);
    botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02ceac5c, &PlayerTurnAndLookToObject::calc_);
BOTW_EXPORT(0x02cead24, &PlayerTurnAndLookToObject::leave_);
BOTW_EXPORT(0x02ceaa84, &PlayerTurnAndLookToObject::init_);
BOTW_EXPORT(0x02cead7c, &PlayerTurnAndLookToObject::loadParams_);

BOTW_EXPORT(0x02ceaa30, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02caf05cu>);
BOTW_EXPORT(0x02cec0fc, &PlayerTurnAndLookToObject::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cec2c0, &PlayerTurnAndLookToObject::isChangeable);

} // namespace uking::action
