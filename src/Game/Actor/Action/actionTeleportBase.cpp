// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTeleportBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void TeleportBase::loadParams_() {
    getStaticParam(&mWaitTime_s, "WaitTime");
    getStaticParam(&mTimeRand_s, "TimeRand");
    getStaticParam(&mIsUseChangePos_s, "IsUseChangePos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mEffectName_s, "EffectName");
    getStaticParam(&mIsLifeGageKeep_s, "IsLifeGageKeep");
}

bool TeleportBase::init_(sead::Heap* heap) { return true; }

bool TeleportBase::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487038u, 0x10487034u, 0x100b0910u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b0900u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b08f0u>>(type);
}

void TeleportBase::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u32>(this, 0x44, static_cast<u32>(0u));
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsLifeGageKeep_s), 0x0);
    botw::abi::call<void>(0x02b62e68u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x38), val_1,
                          0u);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
    if (val_2 == 0) {
        void* ptr_3 = detail::readPtr(this, 0x20);
        const u8 gval_4 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_5 = detail::readField<u8>(ptr_3, 0x0);
        if (static_cast<u32>(val_5) == static_cast<u32>(gval_4)) {
            u32 res_6 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_6 != 0) {
                return;
            }
            u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_7 != 0) {
                return;
            }
            detail::writeField<u32>(this, 0x44, static_cast<u32>(4u));
            detail::setFailed(this);
            return;
        } else {
            detail::vcallAt<void>(&mEffectName_s, 0x4, 0x1c);
            botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), mEffectName_s.cstr(), 0x2u,
                                  0x0u);
            u32 res_9 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_9 != 0) {
                return;
            }
            u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_10 != 0) {
                return;
            }
            detail::writeField<u32>(this, 0x44, static_cast<u32>(4u));
            detail::setFailed(this);
            return;
        }
    } else {
        u16 val_11 = detail::readField<u16>(detail::globalPtr(val_2), 0x26);
        detail::writeField<u16>(detail::globalPtr(val_2), 0x26, static_cast<u16>((val_11 | 1u)));
        void* ptr_12 = detail::readPtr(this, 0x20);
        const u8 gval_13 = detail::readGlobal<u8>(0x10263a00u);
        u8 val_14 = detail::readField<u8>(ptr_12, 0x0);
        if (static_cast<u32>(val_14) == static_cast<u32>(gval_13)) {
            u32 res_15 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_15 != 0) {
                return;
            }
            u32 val_16 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_16 != 0) {
                return;
            }
            detail::writeField<u32>(this, 0x44, static_cast<u32>(4u));
            detail::setFailed(this);
            return;
        } else {
            detail::vcallAt<void>(&mEffectName_s, 0x4, 0x1c);
            botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor), mEffectName_s.cstr(), 0x2u,
                                  0x0u);
            u32 res_18 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_18 != 0) {
                return;
            }
            u32 val_19 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_19 != 0) {
                return;
            }
            detail::writeField<u32>(this, 0x44, static_cast<u32>(4u));
            detail::setFailed(this);
            return;
        }
    }
}

void TeleportBase::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsLifeGageKeep_s), 0x0);
    botw::abi::call<void>(0x02b63234u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x38), val_1);
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x3b0);
    if (val_2 == 0) {
        return;
    }
    u16 val_3 = detail::readField<u16>(detail::globalPtr(val_2), 0x26);
    detail::writeField<u16>(detail::globalPtr(val_2), 0x26,
                            static_cast<u16>((val_3 & 0xfffffffeu)));
}

BOTW_EXPORT(0x024211fc, &TeleportBase::enter_);
BOTW_EXPORT(0x02421a50, &TeleportBase::leave_);
BOTW_EXPORT(0x02421aa8, &TeleportBase::loadParams_);

BOTW_EXPORT(0x024211a0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x024211f4, &TeleportBase::init_);
BOTW_EXPORT(0x0242233c, &TeleportBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
