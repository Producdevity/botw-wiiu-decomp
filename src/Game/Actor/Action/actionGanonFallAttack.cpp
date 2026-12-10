// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonFallAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GanonFallAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fa4u, 0x10488fa0u, 0x1005fdb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005fda8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005fd98u>>(type);
}

bool GanonFallAttack::init_(sead::Heap* heap) { return true; }

void GanonFallAttack::loadParams_() {
    getStaticParam(&mIsEmitShockWave_s, "IsEmitShockWave");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void GanonFallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        detail::setFailed(this);
        return;
    }
    botw::abi::call<void>(0x02b7f998u, detail::fieldPtr(this, 0x34), detail::ptrOf(mActor));
    detail::writeField<u8>(this, 0x19, static_cast<u8>(0u));
    detail::writeField<f32>(this, 0x28, 0.0f);
    detail::writeField<u8>(this, 0x18, static_cast<u8>(1u));
    detail::writeField<f32>(this, 0x2c, 0.0f);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x1005fe20u), 0u, 0u, 0u, -1.0f);
    auto* gval_2 = detail::readGlobalPtr(0x10488f34u);
    if (gval_2 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_3 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4, static_cast<u32>((val_4 | 8u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1005fe08u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_5 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_5 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4, static_cast<u32>((val_6 | 8u)));
        return;
    }
}

void GanonFallAttack::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        auto* gval_2 = detail::readGlobalPtr(0x10488f34u);
        if (gval_2 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_3 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_4 & 0xfffffff7u)));
            return;
        } else {
            detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1005fe08u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_5 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_5 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_6 & 0xfffffff7u)));
            return;
        }
    } else {
        botw::abi::call<void>(0x0344ae90u, res_1, detail::globalPtr(0x10549dd0u));
        botw::abi::call<void>(0x0344afc8u, res_1, detail::globalPtr(0x10549dd0u));
        auto* gval_7 = detail::readGlobalPtr(0x10488f34u);
        if (gval_7 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_8 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_8 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_9 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_9 & 0xfffffff7u)));
            return;
        } else {
            detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x1005fe08u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 res_10 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10488f38u));
            if (res_10 == 0) {
                return;
            }
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                    static_cast<u32>((val_11 & 0xfffffff7u)));
            return;
        }
    }
}

BOTW_EXPORT(0x02242e98, &GanonFallAttack::enter_);
BOTW_EXPORT(0x02243ab4, &GanonFallAttack::leave_);
BOTW_EXPORT(0x0224421c, &GanonFallAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02242e90, &GanonFallAttack::init_);
BOTW_EXPORT(0x02243b84, &GanonFallAttack::loadParams_);

} // namespace uking::action
