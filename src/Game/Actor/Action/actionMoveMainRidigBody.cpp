// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveMainRidigBody.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void MoveMainRidigBody::loadParams_() {
    getStaticParam(&mFinLength_s, "FinLength");
    getStaticParam(&mMaxSpeed_s, "MaxSpeed");
    getStaticParam(&mVibrateStopCheck_s, "VibrateStopCheck");
    getStaticParam(&mVibrateCheckFrame_s, "VibrateCheckFrame");
    getStaticParam(&mVibrateMemoryStep_s, "VibrateMemoryStep");
    getStaticParam(&mTargetPosOffset_s, "TargetPosOffset");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

bool MoveMainRidigBody::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489b18u, 0x10489b14u, 0x1007d874u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007d864u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007d854u>>(type);
}

bool MoveMainRidigBody::init_(sead::Heap* heap) {
    detail::writeField<u32>(this, 0x34, static_cast<u32>(0u));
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
                        detail::writePtr(this, 0x34, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (0u != 0) {
                        auto* gval_5 = detail::readGlobalPtr(0x000000acu);
                        detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                         detail::fieldPtr(gval_5, 0x1));
                        detail::writePtr(this, 0x34, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        return false;
                    }
                }
            } else {
                detail::writeGlobal<u32>(0x104877e8u, static_cast<u32>(1u));
                detail::writeGlobal<u32>(0x104877e4u, static_cast<u32>(0x1007d8d4u));
                u32 res_6 = detail::vcallAt<u32>(detail::globalPtr(val_1), 0x0, 0xc,
                                                 detail::globalPtr(0x104877e4u));
                if (res_6 != 0) {
                    if (val_1 != 0) {
                        u32 val_7 = detail::readField<u32>(detail::globalPtr(val_1), 0xac);
                        detail::writeField<u32>(detail::globalPtr(val_1), 0xac,
                                                static_cast<u32>((val_7 + 1u)));
                        detail::writePtr(this, 0x34, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    if (0u != 0) {
                        auto* gval_8 = detail::readGlobalPtr(0x000000acu);
                        detail::writePtr(detail::globalPtr(0x000000acu), 0,
                                         detail::fieldPtr(gval_8, 0x1));
                        detail::writePtr(this, 0x34, detail::ptrOf(mRefPosVibrateChecker_a));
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
                    detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d884u));
                    if (detail::fieldPtr(obj_9, 0x4) != nullptr) {
                        botw::abi::call<void>(0x0420cbd8u, detail::fieldPtr(obj_9, 0x4), 10u, 12u,
                                              0x22fed58u);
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
                            detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_9);
                            detail::writePtr(this, 0x34, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        } else {
                            void* obj_10 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                            if (obj_10 == nullptr) {
                                detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x34,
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
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x34,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            }
                        }
                    } else {
                        void* obj_11 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                        if (obj_11 == nullptr) {
                            detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                            detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                            detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_9);
                            detail::writePtr(this, 0x34, detail::ptrOf(mRefPosVibrateChecker_a));
                            return true;
                        } else {
                            botw::abi::call<void>(0x0420cbd8u, obj_11, 10u, 12u, 0x22fed58u);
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
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x34,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                void* obj_12 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                if (obj_12 == nullptr) {
                                    detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_9, 0x0,
                                                            static_cast<u32>(0x1007d8b4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x34,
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
                                                            static_cast<u32>(0x1007d8b4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x34,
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
                        detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0, obj_9);
                        detail::writePtr(this, 0x34, detail::ptrOf(mRefPosVibrateChecker_a));
                        return true;
                    } else {
                        detail::writeField<u32>(obj_13, 0x0, static_cast<u32>(0x1007d884u));
                        if (detail::fieldPtr(obj_13, 0x4) != nullptr) {
                            botw::abi::call<void>(0x0420cbd8u, detail::fieldPtr(obj_13, 0x4), 10u,
                                                  12u, 0x22fed58u);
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
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x34,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                void* obj_14 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                if (obj_14 == nullptr) {
                                    detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                    detail::writeField<u32>(obj_9, 0x0,
                                                            static_cast<u32>(0x1007d8b4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x34,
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
                                                            static_cast<u32>(0x1007d8b4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x34,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                }
                            }
                        } else {
                            void* obj_15 = botw::abi::call<void*>(0x0308e578u, 0xa8u);
                            if (obj_15 == nullptr) {
                                detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                detail::writeField<u32>(obj_9, 0x0, static_cast<u32>(0x1007d8b4u));
                                detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                 obj_9);
                                detail::writePtr(this, 0x34,
                                                 detail::ptrOf(mRefPosVibrateChecker_a));
                                return true;
                            } else {
                                botw::abi::call<void>(0x0420cbd8u, obj_15, 10u, 12u, 0x22fed58u);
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
                                                            static_cast<u32>(0x1007d8b4u));
                                    detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a), 0x0,
                                                     obj_9);
                                    detail::writePtr(this, 0x34,
                                                     detail::ptrOf(mRefPosVibrateChecker_a));
                                    return true;
                                } else {
                                    void* obj_16 = botw::abi::call<void*>(0x0308e578u, 0x18u);
                                    if (obj_16 == nullptr) {
                                        detail::writeField<u32>(obj_9, 0xac, static_cast<u32>(1u));
                                        detail::writeField<u32>(obj_9, 0x0,
                                                                static_cast<u32>(0x1007d8b4u));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_9);
                                        detail::writePtr(this, 0x34,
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
                                                                static_cast<u32>(0x1007d8b4u));
                                        detail::writePtr(detail::ptrOf(mRefPosVibrateChecker_a),
                                                         0x0, obj_9);
                                        detail::writePtr(this, 0x34,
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

void MoveMainRidigBody::leave_() {
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(this, 0x30);
    botw::abi::tail_call<void>(0x0348e0e0u, val_1, val_2);
}

bool MoveMainRidigBody::isFinished() const {
    constexpr u32 kGetDistance = 0x03c6fd44u;
    if (mFlags.isOn(Flag_Finished))
        return true;
    const sead::Vector3f& target = *mTargetPos_d;
    const sead::Vector3f& offset = *mTargetPosOffset_s;
    botw::GuestLocal<sead::Vector3f> goal(
        sead::Vector3f{target.x + offset.x, target.y + offset.y, target.z + offset.z});
    botw::GuestLocal<sead::Vector3f> pos(actor::actorView(mActor)->getPosition());
    return botw::abi::call<f32>(kGetDistance, pos.ptr(), goal.ptr()) < *mFinLength_s;
}

BOTW_EXPORT(0x022fdd04, &MoveMainRidigBody::init_);
BOTW_EXPORT(0x022fe9dc, &MoveMainRidigBody::leave_);
BOTW_EXPORT(0x022fe9f8, &MoveMainRidigBody::loadParams_);

BOTW_EXPORT(0x022ff134, &MoveMainRidigBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022fec24, &MoveMainRidigBody::isFinished);

} // namespace uking::action
