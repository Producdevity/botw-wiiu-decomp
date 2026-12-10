// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletExplode.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void RemainsWaterBulletExplode::loadParams_() {
    botw::abi::call<void>(0x021ccea8u, this); // uking::action::Explode::loadParams_
    getStaticParam(&mMaxDamage_s, "MaxDamage");
    getStaticParam(&mMinDamage_s, "MinDamage");
}

bool RemainsWaterBulletExplode::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a268u, 0x1048a26cu, 0x1009354cu>,
        sead::RuntimeTypeInfo::TypeNode<0x104880c0u, 0x104880c4u, 0x1009353cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1009352cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1009351cu>>(type);
}

bool RemainsWaterBulletExplode::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021ccac8u, this, heap);
}
void RemainsWaterBulletExplode::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021ccbd8u, this, params);
}
void RemainsWaterBulletExplode::calc_() { botw::abi::tail_call<void>(0x021cccd8u, this); }

void RemainsWaterBulletExplode::leave_() {
    botw::abi::call<void>(0x021cce40u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x330);
    if (val_1 == 0) {
        botw::abi::call<void>(0x0339bd58u, detail::ptrOf(mActor));
        return;
    }
    u32 val_2 = detail::readField<u32>(detail::globalPtr(val_1), 0x1c);
    if (val_2 == 0) {
        const u8 gval_3 = detail::readGlobal<u8>(0x00000012u);
        detail::writeGlobal<u8>(0x00000012u, static_cast<u8>((gval_3 | 0x20u)));
        botw::abi::call<void>(0x0339bd58u, detail::ptrOf(mActor));
        return;
    } else {
        void* ptr_4 = detail::readPtr(detail::globalPtr(val_1), 0x24);
        u32 val_5 = detail::readField<u32>(ptr_4, 0x0);
        u8 val_6 = detail::readField<u8>(detail::globalPtr(val_5), 0x12);
        detail::writeField<u8>(detail::globalPtr(val_5), 0x12, static_cast<u8>((val_6 | 0x20u)));
        botw::abi::call<void>(0x0339bd58u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x0237a9f8, &RemainsWaterBulletExplode::leave_);
BOTW_EXPORT(0x0237a9ec, &RemainsWaterBulletExplode::init_);
BOTW_EXPORT(0x0237a9f0, &RemainsWaterBulletExplode::enter_);
BOTW_EXPORT(0x0237a9f4, &RemainsWaterBulletExplode::calc_);
BOTW_EXPORT(0x0237aa5c, &RemainsWaterBulletExplode::loadParams_);

BOTW_EXPORT(0x0237a998, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021cca40u>);
BOTW_EXPORT(0x0237acb4, &RemainsWaterBulletExplode::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0237a928,
            &constructActionWithPad<RemainsWaterBulletExplode, 0x10093580u, 0x021cc944u, 0x3cu>);

} // namespace uking::action
