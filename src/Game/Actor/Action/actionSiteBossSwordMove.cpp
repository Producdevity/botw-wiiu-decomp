// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossSwordMove::loadParams_() {
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mIsCloseMove_d, "IsCloseMove");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

bool SiteBossSwordMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7fcu, 0x1048a7f8u, 0x100a5864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a5854u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a5844u>>(type);
}

bool SiteBossSwordMove::isFinished() const {
    f32 fval_1 = detail::readField<f32>(this, 0x38);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mAppearFrame_s), 0x0);
    if (!(fval_1 < fval_2)) {
        return true;
    }
    u8 val_3 = detail::readField<u8>(this, 0xb);
    return ((val_3 & 1u)) != 0;
}

void SiteBossSwordMove::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_2 & 0xffffffdfu)));
        auto* gval_3 = detail::readGlobalPtr(0x10487aa4u);
        if (gval_3 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        } else {
            detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a58b4u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        }
    } else {
        botw::abi::call<void>(0x0344bafcu, res_1);
        botw::abi::call<void>(0x03448a68u, res_1, 1u);
        botw::abi::call<void>(0x0344e9e0u, res_1, 1u);
        u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_4 & 0xffffffdfu)));
        auto* gval_5 = detail::readGlobalPtr(0x10487aa4u);
        if (gval_5 != nullptr) {
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        } else {
            detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
            detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a58b4u));
            if (detail::ptrOf(mActor) == nullptr) {
                return;
            }
            detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
            return;
        }
    }
}

BOTW_EXPORT(0x023e09b0, &SiteBossSwordMove::isFinished);
BOTW_EXPORT(0x023e156c, &SiteBossSwordMove::leave_);
BOTW_EXPORT(0x023e095c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023e1628, &SiteBossSwordMove::loadParams_);
BOTW_EXPORT(0x023e25a0, &SiteBossSwordMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
