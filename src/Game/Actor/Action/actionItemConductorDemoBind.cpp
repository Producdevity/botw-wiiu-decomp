// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionItemConductorDemoBind.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ItemConductorDemoBind::leave_() {}

void ItemConductorDemoBind::loadParams_() {
    getDynamicParam(&mRotOffsetX_d, "RotOffsetX");
    getDynamicParam(&mRotOffsetY_d, "RotOffsetY");
    getDynamicParam(&mRotOffsetZ_d, "RotOffsetZ");
    getDynamicParam(&mTransOffsetX_d, "TransOffsetX");
    getDynamicParam(&mTransOffsetY_d, "TransOffsetY");
    getDynamicParam(&mTransOffsetZ_d, "TransOffsetZ");
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
    getDynamicParam(&mNodeName_d, "NodeName");
}

bool ItemConductorDemoBind::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897ccu, 0x104897d0u, 0x10073868u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10073858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10073848u>>(type);
}

void ItemConductorDemoBind::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x022b85d4u, this);
    if (res_1 == 0) {
        u32 res_2 = botw::abi::call<u32>(0x022b88d0u, this);
        if (res_2 == 0) {
            botw::abi::call<void>(0x022b8e80u, this);
            detail::setFinished(this);
            return;
        } else {
            botw::abi::call<void>(0x022b8cbcu, this);
            detail::setFinished(this);
            return;
        }
    } else {
        botw::abi::call<void>(0x022b889cu, this);
        detail::setFinished(this);
        return;
    }
}

void ItemConductorDemoBind::calc_() {
    u8 val_1 = detail::readField<u8>(this, 0x40);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(val_1))) < 1u) {
        u32 res_2 = botw::abi::call<u32>(0x022b85d4u, this);
        if (res_2 != 0) {
            return;
        }
        u32 res_3 = botw::abi::call<u32>(0x022b88d0u, this);
        if (res_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x022b8cbcu, this);
        return;
    } else {
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(val_1))) == 1u) {
            u32 res_4 = botw::abi::call<u32>(0x022b88d0u, this);
            if (res_4 == 0) {
                return;
            }
            botw::abi::call<void>(0x022b8cbcu, this);
            return;
        } else {
            if (static_cast<u32>(static_cast<s32>(static_cast<s8>(val_1))) != 2u) {
                return;
            }
            u32 res_5 = botw::abi::call<u32>(0x022b85d4u, this);
            if (res_5 != 0) {
                botw::abi::call<void>(0x022b889cu, this);
                return;
            }
            u32 res_6 = botw::abi::call<u32>(0x022b88d0u, this);
            if (res_6 != 0) {
                return;
            }
            botw::abi::call<void>(0x022b8e80u, this);
            return;
        }
    }
}

BOTW_EXPORT(0x022b8eb4, &ItemConductorDemoBind::enter_);
BOTW_EXPORT(0x022b8f28, &ItemConductorDemoBind::calc_);
BOTW_EXPORT(0x022b8580, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022b8ffc, &ItemConductorDemoBind::leave_);
BOTW_EXPORT(0x022b9000, &ItemConductorDemoBind::loadParams_);
BOTW_EXPORT(0x022ba830, &ItemConductorDemoBind::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
