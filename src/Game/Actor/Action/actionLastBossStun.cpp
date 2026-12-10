// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLastBossStun.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LastBossStun::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489928u, 0x10489924u, 0x1007871cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007870cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100786fcu>>(type);
}

bool LastBossStun::init_(sead::Heap* heap) { return true; }

void LastBossStun::loadParams_() {
    getStaticParam(&mStunTime_s, "StunTime");
    getStaticParam(&mAddStunTime_s, "AddStunTime");
    getStaticParam(&mShockWaveDownTime_s, "ShockWaveDownTime");
}

void LastBossStun::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10488f34u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_3 & 0xfffffff7u)));
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1007876cu));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_5 & 0xfffffff7u)));
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x022decac, &LastBossStun::leave_);
BOTW_EXPORT(0x022df110, &LastBossStun::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022de18c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022de1e0, &LastBossStun::init_);
BOTW_EXPORT(0x022ded3c, &LastBossStun::loadParams_);

} // namespace uking::action
