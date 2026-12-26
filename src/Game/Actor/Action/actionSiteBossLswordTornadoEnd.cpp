// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossLswordTornadoEnd.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossLswordTornadoEnd::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a744u, 0x1048a748u, 0x100a2a3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a2a2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a2a1cu>>(type);
}

bool SiteBossLswordTornadoEnd::init_(sead::Heap* heap) { return true; }

void SiteBossLswordTornadoEnd::leave_() {}

void SiteBossLswordTornadoEnd::loadParams_() {
    getStaticParam(&mIsUseTornadoAttack_s, "IsUseTornadoAttack");
    getDynamicParam(&mAttackActor_d, "AttackActor");
}

void SiteBossLswordTornadoEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
    auto* gval_2 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x0248730cu, detail::ptrOf(mActor), 1u, 1u, 0u);
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a2aa0u), 0u, 3u, 0u, -1.0f);
        botw::abi::call<void>(0x024884fcu, detail::ptrOf(mActor), detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a2a8cu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x0248730cu, detail::ptrOf(mActor), 1u, 1u, 0u);
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x100a2aa0u), 0u, 3u, 0u, -1.0f);
        botw::abi::call<void>(0x024884fcu, detail::ptrOf(mActor), detail::ptrOf(mActor));
        return;
    }
}

void SiteBossLswordTornadoEnd::calc_() {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
    if (res_1 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x023ce2c8, &SiteBossLswordTornadoEnd::enter_);
BOTW_EXPORT(0x023ce3a4, &SiteBossLswordTornadoEnd::calc_);
BOTW_EXPORT(0x023cea0c, &SiteBossLswordTornadoEnd::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023ce26c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023ce2c0, &SiteBossLswordTornadoEnd::init_);
BOTW_EXPORT(0x023ce3e8, &SiteBossLswordTornadoEnd::leave_);
BOTW_EXPORT(0x023ce3ec, &SiteBossLswordTornadoEnd::loadParams_);

BOTW_EXPORT(0x023ce1fc, &constructAction<SiteBossLswordTornadoEnd, 0x100a2ae4u>);

} // namespace uking::action
