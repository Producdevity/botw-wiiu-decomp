// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNpcSwimMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void NpcSwimMove::loadParams_() {
    getStaticParam(&mRotRadPerSec_s, "RotRadPerSec");
    getStaticParam(&mWallHitTime_s, "WallHitTime");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mFinHeight_s, "FinHeight");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatRadius_s, "FloatRadius");
    getStaticParam(&mFloatCycleTime_s, "FloatCycleTime");
    getStaticParam(&mChangeDepthSpeed_s, "ChangeDepthSpeed");
    getStaticParam(&mIsClampRotVel_s, "IsClampRotVel");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAddCalcStickX_s, "AddCalcStickX");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool NpcSwimMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489e1cu, 0x10489e18u, 0x100860fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100860ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100860dcu>>(type);
}

void NpcSwimMove::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_2 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_2);
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_3 == 0) {
            u32 res_4 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_4);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_5 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_5);
            return;
        }
        u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_6 & 0xefffffffu)));
        u32 res_7 =
            botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_7);
        return;
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x1008612cu));
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_8 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                             detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_8);
            return;
        }
        u32 res_9 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104868f8u));
        if (res_9 == 0) {
            u32 res_10 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                              detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_10);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_11 = botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c),
                                              detail::ptrOf(mActor));
            botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_11);
            return;
        }
        u32 val_12 = detail::readField<u32>(detail::ptrOf(mActor), 0xb34);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xb34,
                                static_cast<u32>((val_12 & 0xefffffffu)));
        u32 res_13 =
            botw::abi::call<u32>(0x02b61950u, detail::fieldPtr(this, 0x4c), detail::ptrOf(mActor));
        botw::abi::call<void>(0x02b616bcu, detail::fieldPtr(this, 0x4c), res_13);
        return;
    }
}

BOTW_EXPORT(0x023247d4, &NpcSwimMove::leave_);
BOTW_EXPORT(0x02324884, &NpcSwimMove::loadParams_);
BOTW_EXPORT(0x02324f10, &NpcSwimMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
