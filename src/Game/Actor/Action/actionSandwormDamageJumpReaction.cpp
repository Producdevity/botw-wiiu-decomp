// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormDamageJumpReaction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SandwormDamageJumpReaction::loadParams_() {
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mReduceGravityRate_s, "ReduceGravityRate");
    getStaticParam(&mReduceRotRate_s, "ReduceRotRate");
    getStaticParam(&mWaitASFinish_s, "WaitASFinish");
    getStaticParam(&mWaitSandOffset_s, "WaitSandOffset");
    getStaticParam(&mASName_s, "ASName");
}

bool SandwormDamageJumpReaction::init_(sead::Heap* heap) { return true; }

void SandwormDamageJumpReaction::leave_() {}

bool SandwormDamageJumpReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3c4u, 0x1048a3c8u, 0x10097894u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097884u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097874u>>(type);
}

void SandwormDamageJumpReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    detail::writeField<u8>(this, 0x34, static_cast<u8>(1u));
    auto* gval_1 = detail::readGlobalPtr(0x10488d50u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_2 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_2 == 0) {
                void* ptr_3 = detail::readPtr(this, 0x2c);
                const u8 gval_4 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_5 = detail::readField<u8>(ptr_3, 0x0);
                if (static_cast<u32>(val_5) == static_cast<u32>(gval_4)) {
                    return;
                }
                detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                u32 val_6 = detail::readField<u32>(this, 0x2c);
                botw::abi::call<void>(0x037946f0u, this, val_6, 1u, 0u, 0u, -1.0f);
                return;
            } else {
                botw::abi::call<void>(0x0344a3e8u, res_2, 1u);
                f32 fval_7 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                botw::abi::call<void>(0x0344e840u, res_2, fval_7);
                void* ptr_8 = detail::readPtr(this, 0x2c);
                const u8 gval_9 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_10 = detail::readField<u8>(ptr_8, 0x0);
                if (static_cast<u32>(val_10) == static_cast<u32>(gval_9)) {
                    return;
                }
                detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                u32 val_11 = detail::readField<u32>(this, 0x2c);
                botw::abi::call<void>(0x037946f0u, this, val_11, 1u, 0u, 0u, -1.0f);
                return;
            }
        } else {
            u32 res_12 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x1048a3b0u));
            if (res_12 == 0) {
                u32 res_13 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                if (res_13 == 0) {
                    void* ptr_14 = detail::readPtr(this, 0x2c);
                    const u8 gval_15 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_16 = detail::readField<u8>(ptr_14, 0x0);
                    if (static_cast<u32>(val_16) == static_cast<u32>(gval_15)) {
                        return;
                    }
                    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                    u32 val_17 = detail::readField<u32>(this, 0x2c);
                    botw::abi::call<void>(0x037946f0u, this, val_17, 1u, 0u, 0u, -1.0f);
                    return;
                } else {
                    botw::abi::call<void>(0x0344a3e8u, res_13, 1u);
                    f32 fval_18 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                    botw::abi::call<void>(0x0344e840u, res_13, fval_18);
                    void* ptr_19 = detail::readPtr(this, 0x2c);
                    const u8 gval_20 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_21 = detail::readField<u8>(ptr_19, 0x0);
                    if (static_cast<u32>(val_21) == static_cast<u32>(gval_20)) {
                        return;
                    }
                    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                    u32 val_22 = detail::readField<u32>(this, 0x2c);
                    botw::abi::call<void>(0x037946f0u, this, val_22, 1u, 0u, 0u, -1.0f);
                    return;
                }
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 res_23 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                    if (res_23 == 0) {
                        void* ptr_24 = detail::readPtr(this, 0x2c);
                        const u8 gval_25 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_26 = detail::readField<u8>(ptr_24, 0x0);
                        if (static_cast<u32>(val_26) == static_cast<u32>(gval_25)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_27 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_27, 1u, 0u, 0u, -1.0f);
                        return;
                    } else {
                        botw::abi::call<void>(0x0344a3e8u, res_23, 1u);
                        f32 fval_28 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                        botw::abi::call<void>(0x0344e840u, res_23, fval_28);
                        void* ptr_29 = detail::readPtr(this, 0x2c);
                        const u8 gval_30 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_31 = detail::readField<u8>(ptr_29, 0x0);
                        if (static_cast<u32>(val_31) == static_cast<u32>(gval_30)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_32 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_32, 1u, 0u, 0u, -1.0f);
                        return;
                    }
                } else {
                    f32 fval_33 = detail::readField<f32>(detail::ptrOf(mTargetSandOffset_s), 0x0);
                    detail::writeField<u8>(detail::ptrOf(mActor), 0xf90, static_cast<u8>(1u));
                    detail::writeField<f32>(detail::ptrOf(mActor), 0xf3c, fval_33);
                    f32 fval_34 = detail::readField<f32>(detail::ptrOf(mSandOffsetSpeed_s), 0x0);
                    detail::writeField<f32>(detail::ptrOf(mActor), 0xf38, fval_34);
                    u32 res_35 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                    if (res_35 == 0) {
                        void* ptr_36 = detail::readPtr(this, 0x2c);
                        const u8 gval_37 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_38 = detail::readField<u8>(ptr_36, 0x0);
                        if (static_cast<u32>(val_38) == static_cast<u32>(gval_37)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_39 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_39, 1u, 0u, 0u, -1.0f);
                        return;
                    } else {
                        botw::abi::call<void>(0x0344a3e8u, res_35, 1u);
                        f32 fval_40 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                        botw::abi::call<void>(0x0344e840u, res_35, fval_40);
                        void* ptr_41 = detail::readPtr(this, 0x2c);
                        const u8 gval_42 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_43 = detail::readField<u8>(ptr_41, 0x0);
                        if (static_cast<u32>(val_43) == static_cast<u32>(gval_42)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_44 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_44, 1u, 0u, 0u, -1.0f);
                        return;
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10488d50u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x1048a3b0u, static_cast<u32>(0x100978e4u));
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_45 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
            if (res_45 == 0) {
                void* ptr_46 = detail::readPtr(this, 0x2c);
                const u8 gval_47 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_48 = detail::readField<u8>(ptr_46, 0x0);
                if (static_cast<u32>(val_48) == static_cast<u32>(gval_47)) {
                    return;
                }
                detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                u32 val_49 = detail::readField<u32>(this, 0x2c);
                botw::abi::call<void>(0x037946f0u, this, val_49, 1u, 0u, 0u, -1.0f);
                return;
            } else {
                botw::abi::call<void>(0x0344a3e8u, res_45, 1u);
                f32 fval_50 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                botw::abi::call<void>(0x0344e840u, res_45, fval_50);
                void* ptr_51 = detail::readPtr(this, 0x2c);
                const u8 gval_52 = detail::readGlobal<u8>(0x10263a00u);
                u8 val_53 = detail::readField<u8>(ptr_51, 0x0);
                if (static_cast<u32>(val_53) == static_cast<u32>(gval_52)) {
                    return;
                }
                detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                u32 val_54 = detail::readField<u32>(this, 0x2c);
                botw::abi::call<void>(0x037946f0u, this, val_54, 1u, 0u, 0u, -1.0f);
                return;
            }
        } else {
            u32 res_55 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x1048a3b0u));
            if (res_55 == 0) {
                u32 res_56 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                if (res_56 == 0) {
                    void* ptr_57 = detail::readPtr(this, 0x2c);
                    const u8 gval_58 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_59 = detail::readField<u8>(ptr_57, 0x0);
                    if (static_cast<u32>(val_59) == static_cast<u32>(gval_58)) {
                        return;
                    }
                    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                    u32 val_60 = detail::readField<u32>(this, 0x2c);
                    botw::abi::call<void>(0x037946f0u, this, val_60, 1u, 0u, 0u, -1.0f);
                    return;
                } else {
                    botw::abi::call<void>(0x0344a3e8u, res_56, 1u);
                    f32 fval_61 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                    botw::abi::call<void>(0x0344e840u, res_56, fval_61);
                    void* ptr_62 = detail::readPtr(this, 0x2c);
                    const u8 gval_63 = detail::readGlobal<u8>(0x10263a00u);
                    u8 val_64 = detail::readField<u8>(ptr_62, 0x0);
                    if (static_cast<u32>(val_64) == static_cast<u32>(gval_63)) {
                        return;
                    }
                    detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                    u32 val_65 = detail::readField<u32>(this, 0x2c);
                    botw::abi::call<void>(0x037946f0u, this, val_65, 1u, 0u, 0u, -1.0f);
                    return;
                }
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 res_66 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                    if (res_66 == 0) {
                        void* ptr_67 = detail::readPtr(this, 0x2c);
                        const u8 gval_68 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_69 = detail::readField<u8>(ptr_67, 0x0);
                        if (static_cast<u32>(val_69) == static_cast<u32>(gval_68)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_70 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_70, 1u, 0u, 0u, -1.0f);
                        return;
                    } else {
                        botw::abi::call<void>(0x0344a3e8u, res_66, 1u);
                        f32 fval_71 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                        botw::abi::call<void>(0x0344e840u, res_66, fval_71);
                        void* ptr_72 = detail::readPtr(this, 0x2c);
                        const u8 gval_73 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_74 = detail::readField<u8>(ptr_72, 0x0);
                        if (static_cast<u32>(val_74) == static_cast<u32>(gval_73)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_75 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_75, 1u, 0u, 0u, -1.0f);
                        return;
                    }
                } else {
                    f32 fval_76 = detail::readField<f32>(detail::ptrOf(mTargetSandOffset_s), 0x0);
                    detail::writeField<u8>(detail::ptrOf(mActor), 0xf90, static_cast<u8>(1u));
                    detail::writeField<f32>(detail::ptrOf(mActor), 0xf3c, fval_76);
                    f32 fval_77 = detail::readField<f32>(detail::ptrOf(mSandOffsetSpeed_s), 0x0);
                    detail::writeField<f32>(detail::ptrOf(mActor), 0xf38, fval_77);
                    u32 res_78 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
                    if (res_78 == 0) {
                        void* ptr_79 = detail::readPtr(this, 0x2c);
                        const u8 gval_80 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_81 = detail::readField<u8>(ptr_79, 0x0);
                        if (static_cast<u32>(val_81) == static_cast<u32>(gval_80)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_82 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_82, 1u, 0u, 0u, -1.0f);
                        return;
                    } else {
                        botw::abi::call<void>(0x0344a3e8u, res_78, 1u);
                        f32 fval_83 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
                        botw::abi::call<void>(0x0344e840u, res_78, fval_83);
                        void* ptr_84 = detail::readPtr(this, 0x2c);
                        const u8 gval_85 = detail::readGlobal<u8>(0x10263a00u);
                        u8 val_86 = detail::readField<u8>(ptr_84, 0x0);
                        if (static_cast<u32>(val_86) == static_cast<u32>(gval_85)) {
                            return;
                        }
                        detail::vcallAt<void>(&mASName_s, 0x4, 0x1c);
                        u32 val_87 = detail::readField<u32>(this, 0x2c);
                        botw::abi::call<void>(0x037946f0u, this, val_87, 1u, 0u, 0u, -1.0f);
                        return;
                    }
                }
            }
        }
    }
}

bool SandwormDamageJumpReaction::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x0239409cu, this);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x02393f6c, &SandwormDamageJumpReaction::enter_);
BOTW_EXPORT(0x02394780, &SandwormDamageJumpReaction::isFinished);
BOTW_EXPORT(0x023942d4, &SandwormDamageJumpReaction::loadParams_);

BOTW_EXPORT(0x02393f10, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02393f64, &SandwormDamageJumpReaction::init_);
BOTW_EXPORT(0x023942d0, &SandwormDamageJumpReaction::leave_);
BOTW_EXPORT(0x023946c4, &SandwormDamageJumpReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
