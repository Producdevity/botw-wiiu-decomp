// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpMainRigidBody.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void JumpMainRigidBody::destroy(JumpMainRigidBody* self, u32 flags) {
    if (self == nullptr)
        return;

    void* checker_slot = detail::readPtr(self, 0x38);
    detail::writeField<u32>(self, 0x0c, 0x1007407cu);
    if (checker_slot != nullptr) {
        void* holder = detail::readPtr(checker_slot, 0x0);
        if (detail::readGlobal<u32>(0x104877e8u) == 0u) {
            detail::writeGlobal<u32>(0x104877e8u, 1u);
            detail::writeGlobal<u32>(0x104877e4u, 0x10073facu);
        }
        if (holder != nullptr &&
            detail::vcallAt<u32>(holder, 0x0, 0x0c, detail::globalPtr(0x104877e4u)) == 0u) {
            holder = nullptr;
        }
        if (holder != nullptr) {
            s32 ref_count = detail::readField<s32>(holder, 0xac);
            if (ref_count > 0) {
                --ref_count;
                detail::writeField<s32>(holder, 0xac, ref_count);
                if (ref_count <= 0) {
                    detail::writePtr(detail::readPtr(self, 0x38), 0x0, nullptr);
                    detail::vcallAt<void>(holder, 0x0, 0x1c, 3u);
                }
            }
        }
        detail::writePtr(self, 0x38, nullptr);
    }

    botw::abi::call<void>(0x030eb73cu, detail::fieldPtr(self, 0x4), 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(0x0308e6d0u, self);
}

bool JumpMainRigidBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104897e8u, 0x104897e4u, 0x10073ee4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10073ed4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10073ec4u>>(type);
}

void JumpMainRigidBody::loadParams_() {
    getStaticParam(&mPower_s, "Power");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mIsRotJumpDir_s, "IsRotJumpDir");
    getStaticParam(&mPostBoundReactionKeys_s, "PostBoundReactionKeys");
    getStaticParam(&mJumpDir_s, "JumpDir");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

bool JumpMainRigidBody::init_(sead::Heap* heap) {
    detail::writeField<u32>(this, 0x38, static_cast<u32>(0u));
    if (detail::ptrOf(mRefPosVibrateChecker_a) == nullptr) {
        return false;
    } else {
        u32 val_1 = detail::readField<u32>(detail::ptrOf(mRefPosVibrateChecker_a), 0x0);
        if (val_1 != 0) {
            auto* gval_2 = detail::readGlobalPtr(0x104877e8u);
            if (gval_2 != nullptr) {
                u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0x0, 0xc,
                                                 detail::globalPtr(0x104877e4u));
                if (res_3 != 0) {
                    if (val_1 != 0) {
                        u32 val_4 = detail::readField<u32>(detail::globalPtr(val_1), 0xac);
                        detail::writeField<u32>(detail::globalPtr(val_1), 0xac,
                                                static_cast<u32>((val_4 + 1u)));
                        detail::writePtr(this, 0x38, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (0u != 0) {
                        auto* gval_5 = detail::readGlobalPtr(0x000000acu);
                        detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                         detail::fieldPtr(gval_5, 0x1));
                        detail::writePtr(this, 0x38, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                detail::writeGlobal<u32>(0x104877e8u, static_cast<u32>(1u));
                detail::writeGlobal<u32>(0x104877e4u, static_cast<u32>(0x10073facu));
                u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0x0, 0xc,
                                                 detail::globalPtr(0x104877e4u));
                if (res_6 != 0) {
                    if (val_1 != 0) {
                        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_1), 0xac);
                        detail::writeField<u32>(detail::globalPtr(val_1), 0xac,
                                                static_cast<u32>((val_7 + 1u)));
                        detail::writePtr(this, 0x38, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (0u != 0) {
                        auto* gval_8 = detail::readGlobalPtr(0x000000acu);
                        detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                         detail::fieldPtr(gval_8, 0x1));
                        detail::writePtr(this, 0x38, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        return false;
                    }
                }
            }
        } else {
            void* obj_9 = botw::abi::call<void*>(0x0308e5a0u, 0xb0u, heap, 4u);
            if (obj_9 == nullptr) {
                return false;
            } else {
                if (obj_9 != nullptr) {
                    detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f5cu));
                    if (detail::fieldPtr(obj_9, 0x4) != nullptr) {
                        botw::abi::call<void>(0x0420cbd8u, detail::fieldPtr(obj_9, 0x4), 10u, 12u,
                                              0x22bd9e8u);
                        detail::writeField<u8>(detail::fieldPtr(obj_9, 0x4), 0x8c,
                                               static_cast<u8>(0u));
                        detail::writeField<f32>(detail::fieldPtr(obj_9, 0x4), 0x88, 10.0f);
                        detail::writeField<f32>(detail::fieldPtr(obj_9, 0x4), 0x84, 1.0f);
                        detail::writeField<f32>(detail::fieldPtr(obj_9, 0x4), 0x78, 10.0f);
                        detail::writeField<u32>(detail::fieldPtr(obj_9, 0x4), 0x7c,
                                                static_cast<u32>(0u));
                        detail::writeField<f32>(detail::fieldPtr(obj_9, 0x4), 0x80, 0.0f);
                        if (detail::fieldPtr(detail::fieldPtr(obj_9, 0x4), 0x90) != nullptr) {
                            detail::writeField<f32>(
                                detail::fieldPtr(detail::fieldPtr(obj_9, 0x4), 0x90), 0x4,
                                3.40282347e+38f);
                            detail::writeField<f32>(
                                detail::fieldPtr(detail::fieldPtr(obj_9, 0x4), 0x90), 0xc,
                                -3.40282347e+38f);
                            detail::writeField<f32>(
                                detail::fieldPtr(detail::fieldPtr(obj_9, 0x4), 0x90), 0x0,
                                3.40282347e+38f);
                            detail::writeField<f32>(
                                detail::fieldPtr(detail::fieldPtr(obj_9, 0x4), 0x90), 0x10,
                                -3.40282347e+38f);
                            detail::writeField<f32>(
                                detail::fieldPtr(detail::fieldPtr(obj_9, 0x4), 0x90), 0x8,
                                3.40282347e+38f);
                            detail::writeField<f32>(
                                detail::fieldPtr(detail::fieldPtr(obj_9, 0x4), 0x90), 0x14,
                                -3.40282347e+38f);
                            detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                            detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_9);
                            detail::writePtr(this, 0x38, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        } else {
                            void* obj_10 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                            if (obj_10 == nullptr) {
                                detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x38,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                detail::writeField<f32>(obj_10, 0x4, 3.40282347e+38f);
                                detail::writeField<f32>(obj_10, 0xc, -3.40282347e+38f);
                                detail::writeField<f32>(obj_10, 0x0, 3.40282347e+38f);
                                detail::writeField<f32>(obj_10, 0x10, -3.40282347e+38f);
                                detail::writeField<f32>(obj_10, 0x8, 3.40282347e+38f);
                                detail::writeField<f32>(obj_10, 0x14, -3.40282347e+38f);
                                detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x38,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            }
                        }
                    } else {
                        void* obj_11 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                        if (obj_11 == nullptr) {
                            detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                            detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_9);
                            detail::writePtr(this, 0x38, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        } else {
                            botw::abi::call<void>(0x0420cbd8u, obj_11, 10u, 12u, 0x22bd9e8u);
                            detail::writeField<u8>(obj_11, 0x8c, static_cast<u8>(0u));
                            detail::writeField<f32>(obj_11, 0x88, 10.0f);
                            detail::writeField<f32>(obj_11, 0x84, 1.0f);
                            detail::writeField<f32>(obj_11, 0x78, 10.0f);
                            detail::writeField<u32>(obj_11, 0x7c, static_cast<u32>(0u));
                            detail::writeField<f32>(obj_11, 0x80, 0.0f);
                            if (detail::fieldPtr(obj_11, 0x90) != nullptr) {
                                detail::writeField<f32>(detail::fieldPtr(obj_11, 0x90), 0x4,
                                                        3.40282347e+38f);
                                detail::writeField<f32>(detail::fieldPtr(obj_11, 0x90), 0xc,
                                                        -3.40282347e+38f);
                                detail::writeField<f32>(detail::fieldPtr(obj_11, 0x90), 0x0,
                                                        3.40282347e+38f);
                                detail::writeField<f32>(detail::fieldPtr(obj_11, 0x90), 0x10,
                                                        -3.40282347e+38f);
                                detail::writeField<f32>(detail::fieldPtr(obj_11, 0x90), 0x8,
                                                        3.40282347e+38f);
                                detail::writeField<f32>(detail::fieldPtr(obj_11, 0x90), 0x14,
                                                        -3.40282347e+38f);
                                detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x38,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                void* obj_12 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                if (obj_12 == nullptr) {
                                    detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_9, 0x0,
                                                            static_cast<u32>(0x10073f8cu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x38,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    detail::writeField<f32>(obj_12, 0x4, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_12, 0xc, -3.40282347e+38f);
                                    detail::writeField<f32>(obj_12, 0x0, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_12, 0x10, -3.40282347e+38f);
                                    detail::writeField<f32>(obj_12, 0x8, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_12, 0x14, -3.40282347e+38f);
                                    detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_9, 0x0,
                                                            static_cast<u32>(0x10073f8cu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x38,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                }
                            }
                        }
                    }
                } else {
                    void* obj_13 = botw::abi::call<void*>(0x0308e578u, 0xacu);
                    if (obj_13 == nullptr) {
                        detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                        detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_9);
                        detail::writePtr(this, 0x38, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        detail::writeField<u32>(obj_13, 0x0, static_cast<u32>(0x10073f5cu));
                        if (detail::fieldPtr(obj_13, 0x4) != nullptr) {
                            botw::abi::call<void>(0x0420cbd8u, detail::fieldPtr(obj_13, 0x4), 10u,
                                                  12u, 0x22bd9e8u);
                            detail::writeField<u8>(detail::fieldPtr(obj_13, 0x4), 0x8c,
                                                   static_cast<u8>(0u));
                            detail::writeField<f32>(detail::fieldPtr(obj_13, 0x4), 0x88, 10.0f);
                            detail::writeField<f32>(detail::fieldPtr(obj_13, 0x4), 0x84, 1.0f);
                            detail::writeField<f32>(detail::fieldPtr(obj_13, 0x4), 0x78, 10.0f);
                            detail::writeField<u32>(detail::fieldPtr(obj_13, 0x4), 0x7c,
                                                    static_cast<u32>(0u));
                            detail::writeField<f32>(detail::fieldPtr(obj_13, 0x4), 0x80, 0.0f);
                            if (detail::fieldPtr(detail::fieldPtr(obj_13, 0x4), 0x90) != nullptr) {
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_13, 0x4), 0x90), 0x4,
                                    3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_13, 0x4), 0x90), 0xc,
                                    -3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_13, 0x4), 0x90), 0x0,
                                    3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_13, 0x4), 0x90), 0x10,
                                    -3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_13, 0x4), 0x90), 0x8,
                                    3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_13, 0x4), 0x90), 0x14,
                                    -3.40282347e+38f);
                                detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x38,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                void* obj_14 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                if (obj_14 == nullptr) {
                                    detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_9, 0x0,
                                                            static_cast<u32>(0x10073f8cu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x38,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    detail::writeField<f32>(obj_14, 0x4, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_14, 0xc, -3.40282347e+38f);
                                    detail::writeField<f32>(obj_14, 0x0, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_14, 0x10, -3.40282347e+38f);
                                    detail::writeField<f32>(obj_14, 0x8, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_14, 0x14, -3.40282347e+38f);
                                    detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_9, 0x0,
                                                            static_cast<u32>(0x10073f8cu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x38,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                }
                            }
                        } else {
                            void* obj_15 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                            if (obj_15 == nullptr) {
                                detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x10073f8cu));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x38,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                botw::abi::call<void>(0x0420cbd8u, obj_15, 10u, 12u, 0x22bd9e8u);
                                detail::writeField<u8>(obj_15, 0x8c, static_cast<u8>(0u));
                                detail::writeField<f32>(obj_15, 0x88, 10.0f);
                                detail::writeField<f32>(obj_15, 0x84, 1.0f);
                                detail::writeField<f32>(obj_15, 0x78, 10.0f);
                                detail::writeField<u32>(obj_15, 0x7c, static_cast<u32>(0u));
                                detail::writeField<f32>(obj_15, 0x80, 0.0f);
                                if (detail::fieldPtr(obj_15, 0x90) != nullptr) {
                                    detail::writeField<f32>(detail::fieldPtr(obj_15, 0x90), 0x4,
                                                            3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_15, 0x90), 0xc,
                                                            -3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_15, 0x90), 0x0,
                                                            3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_15, 0x90), 0x10,
                                                            -3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_15, 0x90), 0x8,
                                                            3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_15, 0x90), 0x14,
                                                            -3.40282347e+38f);
                                    detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_9, 0x0,
                                                            static_cast<u32>(0x10073f8cu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x38,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    void* obj_16 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                    if (obj_16 == nullptr) {
                                        detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_9, 0x0,
                                                                static_cast<u32>(0x10073f8cu));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_9);
                                        detail::writePtr(this, 0x38,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    } else {
                                        detail::writeField<f32>(obj_16, 0x4, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_16, 0xc, -3.40282347e+38f);
                                        detail::writeField<f32>(obj_16, 0x0, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_16, 0x10, -3.40282347e+38f);
                                        detail::writeField<f32>(obj_16, 0x8, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_16, 0x14, -3.40282347e+38f);
                                        detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_9, 0x0,
                                                                static_cast<u32>(0x10073f8cu));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_9);
                                        detail::writePtr(this, 0x38,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void JumpMainRigidBody::leave_() {
    u8 val_1 = detail::readField<u8>(this, 0x3f);
    if (val_1 != 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_2 == 0) {
            return;
        }
        u8 val_3 = detail::readField<u8>(this, 0x3e);
        botw::abi::call<void>(0x0348e0e0u, val_2, val_3);
        return;
    } else {
        u32 res_4 = detail::vcallAt<u32>(this, 0xc, 0x2c);
        if (res_4 == 0) {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_5 == 0) {
                return;
            }
            u8 val_6 = detail::readField<u8>(this, 0x3e);
            botw::abi::call<void>(0x0348e0e0u, val_5, val_6);
            return;
        } else {
            botw::abi::call<void>(0x022bcec4u, this);
            u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_7 == 0) {
                return;
            }
            u8 val_8 = detail::readField<u8>(this, 0x3e);
            botw::abi::call<void>(0x0348e0e0u, val_7, val_8);
            return;
        }
    }
}

bool JumpMainRigidBody::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0xb);
    if ((val_1 & 1u) != 0u) {
        return true;
    }
    u8 val_2 = detail::readField<u8>(this, 0x3c);
    if (val_2 != 0) {
        return false;
    }
    u8 val_3 = detail::readField<u8>(this, 0x3d);
    if (val_3 == 0) {
        return false;
    }
    u32 res_4 = botw::abi::call<u32>(0x02c1b6c0u, detail::ptrOf(mActor), 0u);
    if (res_4 != 0) {
        return true;
    }
    u8 val_5 = detail::readField<u8>(this, 0x40);
    if (val_5 == 0) {
        return false;
    }
    u8 val_6 = detail::readField<u8>(detail::ptrOf(mActor), 0x437);
    if (val_6 == 0) {
        return false;
    }
    return true;
}

BOTW_EXPORT(0x022bc570, &JumpMainRigidBody::destroy);
BOTW_EXPORT(0x022bc68c, &JumpMainRigidBody::init_);
BOTW_EXPORT(0x022bd640, &JumpMainRigidBody::leave_);
BOTW_EXPORT(0x022bd8fc, &JumpMainRigidBody::isFinished);
BOTW_EXPORT(0x022bdf94, &JumpMainRigidBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022bd6b0, &JumpMainRigidBody::loadParams_);

} // namespace uking::action
