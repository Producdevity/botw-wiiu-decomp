// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLargeDamageUp.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLargeDamageUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffa4u, 0x10491044u, 0x101d3924u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d3914u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d3904u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d38f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d38e4u>>(type);
}

void PlayerLargeDamageUp::calc_() {
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, 0.0f);
    detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, 0.0f);
    detail::vcallAt<void>(this, 0xc, 0x104);
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
}

void PlayerLargeDamageUp::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x850);
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x854);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x850,
                                static_cast<u32>((val_2 & 0xffffffffu)));
        detail::writeField<u32>(detail::ptrOf(mActor), 0x854,
                                static_cast<u32>((val_3 & 0xbfffffffu)));
        return;
    }
    u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x1700);
    botw::abi::call<void>(0x0344a830u, res_1, val_4);
    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x850);
    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x854);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x850, static_cast<u32>((val_5 & 0xffffffffu)));
    detail::writeField<u32>(detail::ptrOf(mActor), 0x854, static_cast<u32>((val_6 & 0xbfffffffu)));
}

bool PlayerLargeDamageUp::isChangeable() const {
    u8 val_1 = detail::readField<u8>(this, 0x10);
    return (val_1) != 0;
}

BOTW_EXPORT(0x02cad350, &PlayerLargeDamageUp::calc_);
BOTW_EXPORT(0x02cad3a4, &PlayerLargeDamageUp::leave_);
BOTW_EXPORT(0x02cad860, &PlayerLargeDamageUp::isChangeable);
BOTW_EXPORT(0x02cad6cc, &PlayerLargeDamageUp::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cad80c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cac7c4,
            &constructActionWithPad<PlayerLargeDamageUp, 0x101d3978u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
