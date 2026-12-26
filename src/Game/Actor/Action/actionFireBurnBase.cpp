// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFireBurnBase.h"
#include "Game/Actor/messageHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FireBurnBase::loadParams_() {
    getStaticParam(&mChemicalRigidOn_s, "ChemicalRigidOn");
    getMapUnitParam(&mInitBurnState_m, "InitBurnState");
}

bool FireBurnBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104880d8u, 0x104880dcu, 0x10045ff4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10045fe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10045fd4u>>(type);
}

bool FireBurnBase::init_(sead::Heap* heap) {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mInitBurnState_m), 0x0);
    if (val_1 == 0) {
        return true;
    }
    u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x30c, heap);
    if (res_2 == 0) {
        return true;
    }
    botw::abi::call<void>(0x031979fcu, res_2, 0u, 2u, 0u, 1u, 0u);
    return true;
}

void FireBurnBase::enter_(ksys::act::ai::InlineParamPack* params) {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mChemicalRigidOn_s), 0x0);
    if (val_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x021d0590u, this);
        detail::vcallAt<void>(this, 0xc, 0x104, res_2);
        return;
    }
    u32 res_3 = botw::abi::call<u32>(0x02c19618u, this, params);
    botw::abi::call<void>(0x0339d5e4u, detail::ptrOf(mActor), res_3);
    u32 res_4 = botw::abi::call<u32>(0x021d0590u, this);
    detail::vcallAt<void>(this, 0xc, 0x104, res_4);
}

void FireBurnBase::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x021d0590u, this);
    detail::vcallAt<void>(this, 0xc, 0x104, res_1);
}

bool FireBurnBase::handleMessage_(const ksys::Message* message) {
    constexpr u32 kIgniteMessage = 0x0800002bu;
    constexpr u32 kExtinguishMessage = 0x0800002cu;
    constexpr s32 kGetChemical = 0x30c;
    constexpr s32 kOnBurnStateChanged = 0x104;
    auto* chemical = detail::vcallAt<void*>(detail::ptrOf(mActor), 0xe8, kGetChemical);
    if (actor::getMessageType(message) == kIgniteMessage) {
        botw::abi::call<void>(0x031979fcu, chemical, 0, 2, 0, 1, 0);
        detail::vcallAt<void>(this, 0x0c, kOnBurnStateChanged, 1);
        return true;
    }
    if (actor::getMessageType(message) == kExtinguishMessage) {
        botw::abi::call<void>(0x031968e4u, chemical);
        detail::vcallAt<void>(this, 0x0c, kOnBurnStateChanged, 0);
        return true;
    }
    return false;
}

BOTW_EXPORT(0x021d052c, &FireBurnBase::init_);
BOTW_EXPORT(0x021d05e0, &FireBurnBase::enter_);
BOTW_EXPORT(0x021d06a0, &FireBurnBase::leave_);
BOTW_EXPORT(0x021d06ec, &FireBurnBase::loadParams_);

BOTW_EXPORT(0x021d04d8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021d0974, &FireBurnBase::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021d0760, &FireBurnBase::handleMessage_);

} // namespace uking::action
