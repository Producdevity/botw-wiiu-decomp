// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackFlip.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void BackFlip::loadParams_() {
    botw::abi::call<void>(0x020ec0a8u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mPosRestRatio_s, "PosRestRatio");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mNearGrHeight_s, "NearGrHeight");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

bool BackFlip::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877d8u, 0x104877d4u, 0x1001f86cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x1001f85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001f84cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001f83cu>>(type);
}

bool BackFlip::isFinished() const {
    u8 val_1 = detail::readField<u8>(this, 0x88);
    if (val_1 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x020f7874u, this);
    if (res_2 == 0) {
        return ((0u & 0xffu)) != 0;
    }
    return ((1u & 0xffu)) != 0;
}

bool BackFlip::init_(sead::Heap* heap) {
    u32 res_1 = botw::abi::call<u32>(0x020eba98u, this, heap);
    if (res_1 == 0) {
        return false;
    } else {
        detail::writeField<u32>(this, 0x60, static_cast<u32>(0u));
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
                            detail::writePtr(this, 0x60, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        }
                    } else {
                        if (0u == 0) {
                            return false;
                        } else {
                            auto* gval_6 = detail::readGlobalPtr(0x000000acu);
                            detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                             detail::fieldPtr(gval_6, 0x1));
                            detail::writePtr(this, 0x60, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x104877e8u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x104877e4u, static_cast<u32>(0x1001f87cu));
                    u32 res_7 = detail::vcallAt<u32>(detail::globalPtr(val_2), 0x0, 0xc,
                                                     detail::globalPtr(0x104877e4u));
                    if (res_7 != 0) {
                        if (val_2 == 0) {
                            return false;
                        } else {
                            u32 val_8 = detail::readField<u32>(detail::globalPtr(val_2), 0xac);
                            detail::writeField<u32>(detail::globalPtr(val_2), 0xac,
                                                    static_cast<u32>((val_8 + 1u)));
                            detail::writePtr(this, 0x60, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        }
                    } else {
                        if (0u == 0) {
                            return false;
                        } else {
                            auto* gval_9 = detail::readGlobalPtr(0x000000acu);
                            detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                             detail::fieldPtr(gval_9, 0x1));
                            detail::writePtr(this, 0x60, detail::ptrOf(mRefPosVibrateChecker_a));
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
                        detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x1001f89cu));
                        if (detail::fieldPtr(obj_10, 0x4) != nullptr) {
                            botw::abi::call<void>(0x0200c00cu, detail::fieldPtr(obj_10, 0x4), 10u,
                                                  12u, 0x20f86a0u);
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
                                detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x1001f8bcu));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_10);
                                detail::writePtr(this, 0x60,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                void* obj_11 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                if (obj_11 == nullptr) {
                                    detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_10, 0x0,
                                                            static_cast<u32>(0x1001f8bcu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0x60,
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
                                                            static_cast<u32>(0x1001f8bcu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0x60,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                }
                            }
                        } else {
                            void* obj_12 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                            if (obj_12 == nullptr) {
                                detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x1001f8bcu));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_10);
                                detail::writePtr(this, 0x60,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                botw::abi::call<void>(0x0200c00cu, obj_12, 10u, 12u, 0x20f86a0u);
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
                                                            static_cast<u32>(0x1001f8bcu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0x60,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    void* obj_13 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                    if (obj_13 == nullptr) {
                                        detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_10, 0x0,
                                                                static_cast<u32>(0x1001f8bcu));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0x60,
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
                                                                static_cast<u32>(0x1001f8bcu));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0x60,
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
                            detail::writeField<u32>(obj_10, 0x0, static_cast<u32>(0x1001f8bcu));
                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_10);
                            detail::writePtr(this, 0x60, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        } else {
                            detail::writeField<u32>(obj_14, 0x0, static_cast<u32>(0x1001f89cu));
                            if (detail::fieldPtr(obj_14, 0x4) != nullptr) {
                                botw::abi::call<void>(0x0200c00cu, detail::fieldPtr(obj_14, 0x4),
                                                      10u, 12u, 0x20f86a0u);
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
                                                            static_cast<u32>(0x1001f8bcu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0x60,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    void* obj_15 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                    if (obj_15 == nullptr) {
                                        detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_10, 0x0,
                                                                static_cast<u32>(0x1001f8bcu));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0x60,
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
                                                                static_cast<u32>(0x1001f8bcu));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0x60,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    }
                                }
                            } else {
                                void* obj_16 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                                if (obj_16 == nullptr) {
                                    detail::writeField<u32>(obj_10, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_10, 0x0,
                                                            static_cast<u32>(0x1001f8bcu));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_10);
                                    detail::writePtr(this, 0x60,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    botw::abi::call<void>(0x0200c00cu, obj_16, 10u, 12u,
                                                          0x20f86a0u);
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
                                                                static_cast<u32>(0x1001f8bcu));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_10);
                                        detail::writePtr(this, 0x60,
                                                         detail::ptrOf(mRefPosVibrateChecker_a));
                                        return true;
                                    } else {
                                        void* obj_17 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                        if (obj_17 == nullptr) {
                                            detail::writeField<u32>(obj_10, 0xac,
                                                                    static_cast<u32>(1u));
                                            detail::writeField<u32>(obj_10, 0x0,
                                                                    static_cast<u32>(0x1001f8bcu));
                                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                             0x0, obj_10);
                                            detail::writePtr(
                                                this, 0x60, detail::ptrOf(mRefPosVibrateChecker_a));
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
                                                                    static_cast<u32>(0x1001f8bcu));
                                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                             0x0, obj_10);
                                            detail::writePtr(
                                                this, 0x60, detail::ptrOf(mRefPosVibrateChecker_a));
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

void BackFlip::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x020ebafcu, this);
    void* ptr_1 = detail::readPtr(this, 0x60);
    detail::writeField<u8>(this, 0x88, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x89, static_cast<u8>(0u));
    auto* gval_2 = detail::readGlobalPtr(0x104877e8u);
    u32 val_3 = detail::readField<u32>(ptr_1, 0x0);
    if (gval_2 != nullptr) {
        if (val_3 == 0) {
            if (0u == 0) {
                return;
            }
            if (4u == 0) {
                return;
            }
            detail::writeGlobal<u8>(0x00000090u, static_cast<u8>(0u));
            detail::writeGlobal<f32>(0x00000098u, 3.40282347e+38f);
            detail::writeGlobal<f32>(0x0000009cu, 3.40282347e+38f);
            detail::writeGlobal<u32>(0x00000080u, static_cast<u32>(0u));
            detail::writeGlobal<f32>(0x00000094u, 3.40282347e+38f);
            detail::writeGlobal<f32>(0x000000a4u, -3.40282347e+38f);
            detail::writeGlobal<f32>(0x00000084u, 0.0f);
            detail::writeGlobal<f32>(0x000000a0u, -3.40282347e+38f);
            detail::writeGlobal<f32>(0x0000008cu, 15.0f);
            detail::writeGlobal<f32>(0x000000a8u, -3.40282347e+38f);
            detail::writeGlobal<f32>(0x0000007cu, 15.0f);
            return;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                             detail::globalPtr(0x104877e4u));
            if (res_4 != 0) {
                if (val_3 == 0) {
                    return;
                }
                if ((val_3 + 4u) == 0) {
                    return;
                }
                detail::writeField<u8>(detail::globalPtr((val_3 + 4u)), 0x8c, static_cast<u8>(0u));
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x94, 3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x98, 3.40282347e+38f);
                detail::writeField<u32>(detail::globalPtr((val_3 + 4u)), 0x7c,
                                        static_cast<u32>(0u));
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x90, 3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0xa0, -3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x80, 0.0f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x9c, -3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x88, 15.0f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0xa4, -3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x78, 15.0f);
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                if (4u == 0) {
                    return;
                }
                detail::writeGlobal<u8>(0x00000090u, static_cast<u8>(0u));
                detail::writeGlobal<f32>(0x00000098u, 3.40282347e+38f);
                detail::writeGlobal<f32>(0x0000009cu, 3.40282347e+38f);
                detail::writeGlobal<u32>(0x00000080u, static_cast<u32>(0u));
                detail::writeGlobal<f32>(0x00000094u, 3.40282347e+38f);
                detail::writeGlobal<f32>(0x000000a4u, -3.40282347e+38f);
                detail::writeGlobal<f32>(0x00000084u, 0.0f);
                detail::writeGlobal<f32>(0x000000a0u, -3.40282347e+38f);
                detail::writeGlobal<f32>(0x0000008cu, 15.0f);
                detail::writeGlobal<f32>(0x000000a8u, -3.40282347e+38f);
                detail::writeGlobal<f32>(0x0000007cu, 15.0f);
                return;
            }
        }
    } else {
        detail::writeGlobal<u32>(0x104877e8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104877e4u, static_cast<u32>(0x1001f87cu));
        if (val_3 == 0) {
            if (0u == 0) {
                return;
            }
            if (4u == 0) {
                return;
            }
            detail::writeGlobal<u8>(0x00000090u, static_cast<u8>(0u));
            detail::writeGlobal<f32>(0x00000098u, 3.40282347e+38f);
            detail::writeGlobal<f32>(0x0000009cu, 3.40282347e+38f);
            detail::writeGlobal<u32>(0x00000080u, static_cast<u32>(0u));
            detail::writeGlobal<f32>(0x00000094u, 3.40282347e+38f);
            detail::writeGlobal<f32>(0x000000a4u, -3.40282347e+38f);
            detail::writeGlobal<f32>(0x00000084u, 0.0f);
            detail::writeGlobal<f32>(0x000000a0u, -3.40282347e+38f);
            detail::writeGlobal<f32>(0x0000008cu, 15.0f);
            detail::writeGlobal<f32>(0x000000a8u, -3.40282347e+38f);
            detail::writeGlobal<f32>(0x0000007cu, 15.0f);
            return;
        } else {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                             detail::globalPtr(0x104877e4u));
            if (res_5 != 0) {
                if (val_3 == 0) {
                    return;
                }
                if ((val_3 + 4u) == 0) {
                    return;
                }
                detail::writeField<u8>(detail::globalPtr((val_3 + 4u)), 0x8c, static_cast<u8>(0u));
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x94, 3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x98, 3.40282347e+38f);
                detail::writeField<u32>(detail::globalPtr((val_3 + 4u)), 0x7c,
                                        static_cast<u32>(0u));
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x90, 3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0xa0, -3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x80, 0.0f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x9c, -3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x88, 15.0f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0xa4, -3.40282347e+38f);
                detail::writeField<f32>(detail::globalPtr((val_3 + 4u)), 0x78, 15.0f);
                return;
            } else {
                if (0u == 0) {
                    return;
                }
                if (4u == 0) {
                    return;
                }
                detail::writeGlobal<u8>(0x00000090u, static_cast<u8>(0u));
                detail::writeGlobal<f32>(0x00000098u, 3.40282347e+38f);
                detail::writeGlobal<f32>(0x0000009cu, 3.40282347e+38f);
                detail::writeGlobal<u32>(0x00000080u, static_cast<u32>(0u));
                detail::writeGlobal<f32>(0x00000094u, 3.40282347e+38f);
                detail::writeGlobal<f32>(0x000000a4u, -3.40282347e+38f);
                detail::writeGlobal<f32>(0x00000084u, 0.0f);
                detail::writeGlobal<f32>(0x000000a0u, -3.40282347e+38f);
                detail::writeGlobal<f32>(0x0000008cu, 15.0f);
                detail::writeGlobal<f32>(0x000000a8u, -3.40282347e+38f);
                detail::writeGlobal<f32>(0x0000007cu, 15.0f);
                return;
            }
        }
    }
}

void BackFlip::leave_() {
    botw::abi::call<void>(0x020ec0a4u, this);
    botw::abi::call<void>(0x02b746c0u, detail::ptrOf(mActor), 0.0f);
    botw::abi::call<void>(0x02b741a4u, detail::ptrOf(mActor), 0.100000001f);
}

BOTW_EXPORT(0x020f7948, &BackFlip::isFinished);
BOTW_EXPORT(0x020f7990, &BackFlip::init_);
BOTW_EXPORT(0x020f7b58, &BackFlip::enter_);
BOTW_EXPORT(0x020f7dac, &BackFlip::leave_);
BOTW_EXPORT(0x020f7dfc, &BackFlip::loadParams_);

BOTW_EXPORT(0x020f8760, &BackFlip::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
