// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwormMove.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::action {

void SandwormMove::destroy(SandwormMove* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x0c, 0x10097e90u);
    void* holder = detail::readPtr(self, 0xb4);
    if (holder != nullptr) {
        void* obj = detail::readPtr(holder, 0x00);
        using TargetTypeNode =
            sead::RuntimeTypeInfo::TypeNode<0x104877e8u, 0x104877e4u, 0x10097dd4u>;
        const auto* target_type = TargetTypeNode::get();
        if (obj != nullptr && detail::vcallAt<u32>(obj, 0x00, 0x0c, target_type) != 0u) {
            s32 ref_count = detail::readField<s32>(obj, 0xac);
            if (ref_count > 0) {
                --ref_count;
                detail::writeField<s32>(obj, 0xac, ref_count);
                if (ref_count <= 0) {
                    detail::writeField<u32>(holder, 0x00, 0u);
                    detail::vcallAt<void>(obj, 0x00, 0x1c, 3u);
                }
            }
        }
        detail::writeField<u32>(self, 0xb4, 0u);
    }

    botw::abi::call<void>(0x0230078cu, self, 0u);
    if ((flags & 1u) != 0u)
        detail::freeObject(self);
}

bool SandwormMove::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a3d4u, 0x1048a3d8u, 0x10097d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489b48u, 0x10489b4cu, 0x10097d14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487160u, 0x1048715cu, 0x10097d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10097cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10097ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10097cd4u>>(type);
}

void SandwormMove::leave_() { botw::abi::tail_call<void>(0x022fa2f8u, this); }

void SandwormMove::loadParams_() {
    botw::abi::call<void>(0x02300868u, this);
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mIsCheckAnmSeqCancel_s, "IsCheckAnmSeqCancel");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

bool SandwormMove::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x023007e8u, this, heap);
    if (res_1 == 0) {
        return false;
    } else {
        detail::writeField<u32>(this, 0xb4, static_cast<u32>(0u));
        if (detail::ptrOf(mRefPosVibrateChecker_a) == nullptr) {
            return false;
        } else {
            u32 val_2 = detail::readField<u32>(detail::ptrOf(mRefPosVibrateChecker_a), 0x0);
            if (val_2 != 0) {
                auto* gval_3 = detail::readGlobalPtr(0x104877e8u);
                if (gval_3 != nullptr) {
                    u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x0, 0xc,
                                                     detail::globalPtr(0x104877e4u));
                    if (res_4 != 0) {
                        if (val_2 == 0) {
                            return false;
                        } else {
                            u32 val_5 = detail::readField<u32>(detail::globalPtr(val_2), 0xac);
                            detail::writeField<u32>(detail::globalPtr(val_2), 0xac,
                                                    static_cast<u32>((val_5 + 1u)));
                            detail::writePtr(this, 0xb4, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        }
                    } else {
                        if (0u == 0) {
                            return false;
                        } else {
                            auto* gval_6 = detail::readGlobalPtr(0x000000acu);
                            detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                             detail::fieldPtr(gval_6, 0x1));
                            detail::writePtr(this, 0xb4, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x104877e8u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x104877e4u, static_cast<u32>(0x10097dd4u));
                    u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x0, 0xc,
                                                     detail::globalPtr(0x104877e4u));
                    if (res_7 != 0) {
                        if (val_2 == 0) {
                            return false;
                        } else {
                            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_2), 0xac);
                            detail::writeField<u32>(detail::globalPtr(val_2), 0xac,
                                                    static_cast<u32>((val_8 + 1u)));
                            detail::writePtr(this, 0xb4, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        }
                    } else {
                        if (0u == 0) {
                            return false;
                        } else {
                            auto* gval_9 = detail::readGlobalPtr(0x000000acu);
                            detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                             detail::fieldPtr(gval_9, 0x1));
                            detail::writePtr(this, 0xb4, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        }
                    }
                }
            } else {
                void* obj_10 = botw::abi::call<void*>(0x0308e5a0u, 0xb0u, heap, 4u);
                if (obj_10 == nullptr) {
                    return false;
                } else {
                    if (obj_10 != nullptr) {
                        detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x10097d84u));
                        if (detail::fieldPtr(obj_10, 0x4) != nullptr) {
                            botw::abi::call<void>(0x0420cbd8u, detail::fieldPtr(obj_10, 0x4), 10u,
                                                  12u, 0x23966e4u);
                            detail::writeField<u8>(detail::fieldPtr(obj_10, 0x4), 0x8c,
                                                   static_cast<u8>(0u));
                            detail::writeField<f32>(detail::fieldPtr(obj_10, 0x4), 0x88, 10.0f);
                            detail::writeField<f32>(detail::fieldPtr(obj_10, 0x4), 0x84, 1.0f);
                            detail::writeField<f32>(detail::fieldPtr(obj_10, 0x4), 0x78, 10.0f);
                            detail::writeField<u32>(detail::fieldPtr(obj_10, 0x4), 0x7c,
                                                    static_cast<u32>(0u));
                            detail::writeField<f32>(detail::fieldPtr(obj_10, 0x4), 0x80, 0.0f);
                            if (detail::fieldPtr(detail::fieldPtr(obj_10, 0x4), 0x90) != nullptr) {
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_10, 0x4), 0x90), 0x4,
                                    3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_10, 0x4), 0x90), 0xc,
                                    -3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_10, 0x4), 0x90), 0x0,
                                    3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_10, 0x4), 0x90), 0x10,
                                    -3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_10, 0x4), 0x90), 0x8,
                                    3.40282347e+38f);
                                detail::writeField<f32>(
                                    detail::fieldPtr(detail::fieldPtr(obj_10, 0x4), 0x90), 0x14,
                                    -3.40282347e+38f);
                                detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x10097db4u));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_10);
                                detail::writePtr(this, 0xb4,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                void* obj_11 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                if (obj_11 == nullptr) {
                                    detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_10, 0x0,
                                                            static_cast<u32>(0x10097db4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0xb4,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    detail::writeField<f32>(obj_11, 0x4, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_11, 0xc, -3.40282347e+38f);
                                    detail::writeField<f32>(obj_11, 0x0, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_11, 0x10, -3.40282347e+38f);
                                    detail::writeField<f32>(obj_11, 0x8, 3.40282347e+38f);
                                    detail::writeField<f32>(obj_11, 0x14, -3.40282347e+38f);
                                    detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_10, 0x0,
                                                            static_cast<u32>(0x10097db4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0xb4,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                }
                            }
                        } else {
                            void* obj_12 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                            if (obj_12 == nullptr) {
                                detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x10097db4u));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_10);
                                detail::writePtr(this, 0xb4,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                botw::abi::call<void>(0x0420cbd8u, obj_12, 10u, 12u, 0x23966e4u);
                                detail::writeField<u8>(obj_12, 0x8c, static_cast<u8>(0u));
                                detail::writeField<f32>(obj_12, 0x88, 10.0f);
                                detail::writeField<f32>(obj_12, 0x84, 1.0f);
                                detail::writeField<f32>(obj_12, 0x78, 10.0f);
                                detail::writeField<u32>(obj_12, 0x7c, static_cast<u32>(0u));
                                detail::writeField<f32>(obj_12, 0x80, 0.0f);
                                if (detail::fieldPtr(obj_12, 0x90) != nullptr) {
                                    detail::writeField<f32>(detail::fieldPtr(obj_12, 0x90), 0x4,
                                                            3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_12, 0x90), 0xc,
                                                            -3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_12, 0x90), 0x0,
                                                            3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_12, 0x90), 0x10,
                                                            -3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_12, 0x90), 0x8,
                                                            3.40282347e+38f);
                                    detail::writeField<f32>(detail::fieldPtr(obj_12, 0x90), 0x14,
                                                            -3.40282347e+38f);
                                    detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_10, 0x0,
                                                            static_cast<u32>(0x10097db4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0xb4,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    void* obj_13 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                    if (obj_13 == nullptr) {
                                        detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_10, 0x0,
                                                                static_cast<u32>(0x10097db4u));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0xb4,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    } else {
                                        detail::writeField<f32>(obj_13, 0x4, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_13, 0xc, -3.40282347e+38f);
                                        detail::writeField<f32>(obj_13, 0x0, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_13, 0x10, -3.40282347e+38f);
                                        detail::writeField<f32>(obj_13, 0x8, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_13, 0x14, -3.40282347e+38f);
                                        detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_10, 0x0,
                                                                static_cast<u32>(0x10097db4u));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0xb4,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    }
                                }
                            }
                        }
                    } else {
                        void* obj_14 = botw::abi::call<void*>(0x0308e578u, 0xacu);
                        if (obj_14 == nullptr) {
                            detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                            detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x10097db4u));
                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_10);
                            detail::writePtr(this, 0xb4, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        } else {
                            detail::writeField<u32>(obj_14, 0x0, static_cast<u32>(0x10097d84u));
                            if (detail::fieldPtr(obj_14, 0x4) != nullptr) {
                                botw::abi::call<void>(0x0420cbd8u, detail::fieldPtr(obj_14, 0x4),
                                                      10u, 12u, 0x23966e4u);
                                detail::writeField<u8>(detail::fieldPtr(obj_14, 0x4), 0x8c,
                                                       static_cast<u8>(0u));
                                detail::writeField<f32>(detail::fieldPtr(obj_14, 0x4), 0x88, 10.0f);
                                detail::writeField<f32>(detail::fieldPtr(obj_14, 0x4), 0x84, 1.0f);
                                detail::writeField<f32>(detail::fieldPtr(obj_14, 0x4), 0x78, 10.0f);
                                detail::writeField<u32>(detail::fieldPtr(obj_14, 0x4), 0x7c,
                                                        static_cast<u32>(0u));
                                detail::writeField<f32>(detail::fieldPtr(obj_14, 0x4), 0x80, 0.0f);
                                if (detail::fieldPtr(detail::fieldPtr(obj_14, 0x4), 0x90) !=
                                    nullptr) {
                                    detail::writeField<f32>(
                                        detail::fieldPtr(detail::fieldPtr(obj_14, 0x4), 0x90), 0x4,
                                        3.40282347e+38f);
                                    detail::writeField<f32>(
                                        detail::fieldPtr(detail::fieldPtr(obj_14, 0x4), 0x90), 0xc,
                                        -3.40282347e+38f);
                                    detail::writeField<f32>(
                                        detail::fieldPtr(detail::fieldPtr(obj_14, 0x4), 0x90), 0x0,
                                        3.40282347e+38f);
                                    detail::writeField<f32>(
                                        detail::fieldPtr(detail::fieldPtr(obj_14, 0x4), 0x90), 0x10,
                                        -3.40282347e+38f);
                                    detail::writeField<f32>(
                                        detail::fieldPtr(detail::fieldPtr(obj_14, 0x4), 0x90), 0x8,
                                        3.40282347e+38f);
                                    detail::writeField<f32>(
                                        detail::fieldPtr(detail::fieldPtr(obj_14, 0x4), 0x90), 0x14,
                                        -3.40282347e+38f);
                                    detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_10, 0x0,
                                                            static_cast<u32>(0x10097db4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0xb4,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    void* obj_15 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                    if (obj_15 == nullptr) {
                                        detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_10, 0x0,
                                                                static_cast<u32>(0x10097db4u));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0xb4,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    } else {
                                        detail::writeField<f32>(obj_15, 0x4, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_15, 0xc, -3.40282347e+38f);
                                        detail::writeField<f32>(obj_15, 0x0, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_15, 0x10, -3.40282347e+38f);
                                        detail::writeField<f32>(obj_15, 0x8, 3.40282347e+38f);
                                        detail::writeField<f32>(obj_15, 0x14, -3.40282347e+38f);
                                        detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_10, 0x0,
                                                                static_cast<u32>(0x10097db4u));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0xb4,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    }
                                }
                            } else {
                                void* obj_16 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                                if (obj_16 == nullptr) {
                                    detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_10, 0x0,
                                                            static_cast<u32>(0x10097db4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0xb4,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    botw::abi::call<void>(0x0420cbd8u, obj_16, 10u, 12u,
                                                          0x23966e4u);
                                    detail::writeField<u8>(obj_16, 0x8c, static_cast<u8>(0u));
                                    detail::writeField<f32>(obj_16, 0x88, 10.0f);
                                    detail::writeField<f32>(obj_16, 0x84, 1.0f);
                                    detail::writeField<f32>(obj_16, 0x78, 10.0f);
                                    detail::writeField<u32>(obj_16, 0x7c, static_cast<u32>(0u));
                                    detail::writeField<f32>(obj_16, 0x80, 0.0f);
                                    if (detail::fieldPtr(obj_16, 0x90) != nullptr) {
                                        detail::writeField<f32>(detail::fieldPtr(obj_16, 0x90), 0x4,
                                                                3.40282347e+38f);
                                        detail::writeField<f32>(detail::fieldPtr(obj_16, 0x90), 0xc,
                                                                -3.40282347e+38f);
                                        detail::writeField<f32>(detail::fieldPtr(obj_16, 0x90), 0x0,
                                                                3.40282347e+38f);
                                        detail::writeField<f32>(detail::fieldPtr(obj_16, 0x90),
                                                                0x10, -3.40282347e+38f);
                                        detail::writeField<f32>(detail::fieldPtr(obj_16, 0x90), 0x8,
                                                                3.40282347e+38f);
                                        detail::writeField<f32>(detail::fieldPtr(obj_16, 0x90),
                                                                0x14, -3.40282347e+38f);
                                        detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_10, 0x0,
                                                                static_cast<u32>(0x10097db4u));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0xb4,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    } else {
                                        void* obj_17 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                        if (obj_17 == nullptr) {
                                            detail::writeField<u32>(obj_10, 0xac,
                                                                    static_cast<u32>(1u));
                                            detail::writeField<u32>(obj_10, 0x0,
                                                                    static_cast<u32>(0x10097db4u));
                                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                             0x0, obj_10);
                                            detail::writePtr(
                                                this, 0xb4, detail::ptrOf(mRefPosVibrateChecker_a));
                                            return true;
                                        } else {
                                            detail::writeField<f32>(obj_17, 0x4, 3.40282347e+38f);
                                            detail::writeField<f32>(obj_17, 0xc, -3.40282347e+38f);
                                            detail::writeField<f32>(obj_17, 0x0, 3.40282347e+38f);
                                            detail::writeField<f32>(obj_17, 0x10, -3.40282347e+38f);
                                            detail::writeField<f32>(obj_17, 0x8, 3.40282347e+38f);
                                            detail::writeField<f32>(obj_17, 0x14, -3.40282347e+38f);
                                            detail::writeField<u32>(obj_10, 0xac,
                                                                    static_cast<u32>(1u));
                                            detail::writeField<u32>(obj_10, 0x0,
                                                                    static_cast<u32>(0x10097db4u));
                                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                             0x0, obj_10);
                                            detail::writePtr(
                                                this, 0xb4, detail::ptrOf(mRefPosVibrateChecker_a));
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
}

bool SandwormMove::isChangeable() const {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsCheckAnmSeqCancel_s), 0x0);
    if (val_1 != 0) {
        return botw::abi::tail_call<bool>(0x029534d8u, detail::ptrOf(mActor), 2u, 0u, 0u, 0u);
    }
    u8 val_2 = detail::readField<u8>(this, 0xb);
    return (((val_2 >> 2u) & 1u)) != 0;
}

BOTW_EXPORT(0x02395bc0, &SandwormMove::destroy);
BOTW_EXPORT(0x02395cdc, &SandwormMove::init_);
BOTW_EXPORT(0x02396488, &SandwormMove::isChangeable);
BOTW_EXPORT(0x0239636c, &SandwormMove::loadParams_);
BOTW_EXPORT(0x02396368, &SandwormMove::leave_);
BOTW_EXPORT(0x023968f8, &SandwormMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
