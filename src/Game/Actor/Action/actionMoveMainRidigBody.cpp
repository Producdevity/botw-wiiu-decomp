// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionMoveMainRidigBody.h"
#include "Game/Actor/actorHelpers.h"

#include "Game/Actor/Action/actionCommon.h"

#include <array>
#include <cmath>

namespace uking::action {

namespace {

f32 readCoreDeltaTime_022fe1cc() {
    void* vfr = detail::readGlobalPtr(0x1047c258u);
    const u32 core_id = botw::abi::call<u32>(0x020077c4u);
    const u32 slot = detail::readGlobal<u32>(0x1054aba0u + core_id * 4u);
    const s32 off = (slot < 3u) ? static_cast<s32>(0xc0u + slot * 4u) : 0xc0;
    void* time_ptr = detail::readPtr(vfr, off);
    return detail::readField<f32>(time_ptr, 0x0);
}

} // namespace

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

void MoveMainRidigBody::calc_() {
    const sead::Vector3f* target = detail::ptrOf(mTargetPos_d);
    const sead::Vector3f* offset = detail::ptrOf(mTargetPosOffset_s);
    const f32 goal_x = static_cast<f32>(target->x) + static_cast<f32>(offset->x);
    const f32 goal_y = static_cast<f32>(target->y) + static_cast<f32>(offset->y);
    const f32 goal_z = static_cast<f32>(target->z) + static_cast<f32>(offset->z);

    const f32 zero = detail::readGlobal<f32>(0x1007d8e8u);
    void* actor = detail::ptrOf(mActor);

    if (static_cast<f32>(*detail::ptrOf(mVibrateMemoryStep_s)) > zero &&
        static_cast<f32>(*detail::ptrOf(mVibrateCheckFrame_s)) > zero) {
        void* checker_holder = detail::readPtr(this, 0x34);
        void* checker = detail::readPtr(checker_holder, 0x0);
        if (detail::readGlobal<u32>(0x104877e8u) == 0u) {
            detail::writeGlobal<u32>(0x104877e8u, 1u);
            detail::writeGlobal<u32>(0x104877e4u, 0x1007d8d4u);
        }
        if (checker != nullptr &&
            detail::vcallAt<u32>(checker, 0x0, 0x0c, detail::globalPtr(0x104877e4u)) != 0u) {
            void* checker_sub = detail::fieldPtr(checker, 0x04);
            if (checker_sub != nullptr) {
                void* cur_actor = detail::ptrOf(mActor);
                botw::GuestLocal<std::array<be<u32>, 3>> pos_buf{};
                (*pos_buf)[0] = detail::readField<u32>(cur_actor, 0x204);
                (*pos_buf)[1] = detail::readField<u32>(cur_actor, 0x214);
                (*pos_buf)[2] = detail::readField<u32>(cur_actor, 0x224);
                botw::abi::call<void>(0x02b460c8u, checker_sub, pos_buf.ptr());
            }
        }
    }

    if (actor != nullptr) {
        const f32 actor_x = detail::readField<f32>(actor, 0x204);
        const f32 actor_y = detail::readField<f32>(actor, 0x214);
        const f32 actor_z = detail::readField<f32>(actor, 0x224);
        botw::GuestLocal<sead::Vector3f> diff{};
        diff->x = goal_x - actor_x;
        diff->y = goal_y - actor_y;
        diff->z = goal_z - actor_z;

        const f32 dist = botw::abi::call<f32>(0x03c6fcf0u, diff.ptr());
        if (dist < static_cast<f32>(*detail::ptrOf(mFinLength_s))) {
            detail::setFinished(this);
            return;
        }

        void* body = detail::readPtr(actor, 0xf4);
        if (body != nullptr) {
            bool has_speed_val = false;
            bool skip_ground_check = false;
            if (botw::abi::call<f32>(0x0348db58u, body) > zero) {
                has_speed_val = true;
                if (detail::readField<u8>(actor, 0x437) != 0u) {
                    skip_ground_check = true;
                }
            }

            const bool should_move =
                skip_ground_check || (botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) != 0u);
            if (should_move) {
                const bool use_alt_mode =
                    has_speed_val && (detail::readField<u8>(actor, 0x437) != 0u);
                const f32 half = detail::readGlobal<f32>(0x1007d8fcu);
                const f32 three = detail::readGlobal<f32>(0x1007d900u);

                f32 dx = static_cast<f32>(diff->x);
                f32 dy = static_cast<f32>(diff->y);
                f32 dz = static_cast<f32>(diff->z);
                if (use_alt_mode && !(dy > zero)) {
                    dy *= detail::readGlobal<f32>(0x1007d8f8u);
                    diff->y = dy;
                }

                const f32 len_sq = std::fmaf(dz, dz, std::fmaf(dx, dx, dy * dy));
                if (len_sq > zero) {
                    const f32 est = static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(len_sq)));
                    const f32 inv = -std::fmaf(est * est, len_sq, -three) * (est * half);
                    dx *= inv;
                    dy *= inv;
                    dz *= inv;
                    diff->x = dx;
                    diff->y = dy;
                    diff->z = dz;
                }

                const f32 max_speed = static_cast<f32>(*detail::ptrOf(mMaxSpeed_s));
                const f32 force_scale = detail::readGlobal<f32>(0x1007d904u);
                const f32 target_vx = (dx * max_speed) * force_scale;
                const f32 target_vy = (dy * max_speed) * force_scale;
                const f32 target_vz = (dz * max_speed) * force_scale;

                botw::GuestLocal<sead::Vector3f> cur_vel{};
                botw::abi::call<void>(0x03488aecu, body, cur_vel.ptr());

                const f32 dt1 = readCoreDeltaTime_022fe1cc();
                const f32 decay1 = botw::abi::call<f32>(0x0421067cu, half, dt1);
                const f32 one = detail::readGlobal<f32>(0x1007d8ecu);
                const f32 blend1 = one - decay1;

                const f32 cur_vx = static_cast<f32>(cur_vel->x);
                const f32 cur_vy = static_cast<f32>(cur_vel->y);
                const f32 cur_vz = static_cast<f32>(cur_vel->z);
                const f32 next_vx = cur_vx + (target_vx - cur_vx) * blend1;
                const f32 next_vy = cur_vy + (target_vy - cur_vy) * blend1;
                const f32 next_vz = cur_vz + (target_vz - cur_vz) * blend1;

                const f32 dvx = next_vx - cur_vx;
                const f32 dvy = next_vy - cur_vy;
                const f32 dvz = next_vz - cur_vz;
                const f32 gain = detail::vcallAt<f32>(actor, 0xe8, 0x134);

                botw::GuestLocal<sead::Vector3f> impulse{};
                impulse->x = dvx * gain;
                impulse->y = dvy * gain;
                impulse->z = dvz * gain;
                botw::abi::call<void>(0x0348ca28u, body, impulse.ptr());

                if (has_speed_val && detail::readField<u8>(actor, 0x437) != 0u) {
                    f32 dir_x = next_vx;
                    f32 dir_y = next_vy;
                    f32 dir_z = next_vz;
                    const f32 speed_sq =
                        std::fmaf(dir_z, dir_z, std::fmaf(dir_x, dir_x, dir_y * dir_y));
                    if (speed_sq > zero) {
                        const f32 est =
                            static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(speed_sq)));
                        const f32 inv = -std::fmaf(est * est, speed_sq, -three) * (est * half);
                        dir_x *= inv;
                        dir_y *= inv;
                        dir_z *= inv;
                        const f32 speed_len = speed_sq * inv;
                        if (speed_len > zero) {
                            botw::GuestLocal<std::array<be<u32>, 3>> axis{};
                            (*axis)[0] = detail::readGlobal<u32>(0x1007d8e8u);
                            (*axis)[1] = detail::readGlobal<u32>(0x1007d908u);
                            (*axis)[2] = detail::readGlobal<u32>(0x1007d8e8u);
                            botw::GuestLocal<std::array<be<f32>, 9>> rot{};
                            botw::abi::call<void>(0x020344ecu, rot.ptr(), axis.ptr());

                            f32 rx = std::fmaf(static_cast<f32>((*rot)[2]), dir_z,
                                               std::fmaf(static_cast<f32>((*rot)[0]), dir_x,
                                                         static_cast<f32>((*rot)[1]) * dir_y));
                            f32 ry = std::fmaf(static_cast<f32>((*rot)[5]), dir_z,
                                               std::fmaf(static_cast<f32>((*rot)[3]), dir_x,
                                                         static_cast<f32>((*rot)[4]) * dir_y));
                            f32 rz = std::fmaf(static_cast<f32>((*rot)[8]), dir_z,
                                               std::fmaf(static_cast<f32>((*rot)[6]), dir_x,
                                                         static_cast<f32>((*rot)[7]) * dir_y));

                            const f32 r_sq = std::fmaf(rz, rz, std::fmaf(rx, rx, ry * ry));
                            const f32 extra_k = detail::readGlobal<f32>(0x1007d90cu);
                            if (r_sq > zero) {
                                const f32 est2 =
                                    static_cast<f32>(1.0 / std::sqrt(static_cast<f64>(r_sq)));
                                const f32 nr2 = -std::fmaf(est2 * est2, r_sq, -three);
                                const f32 inv2 = nr2 * ((est2 * extra_k) * half);
                                rx *= inv2;
                                ry *= inv2;
                                rz *= inv2;
                            }

                            botw::GuestLocal<sead::Vector3f> ang_vel{};
                            botw::abi::call<void>(0x03488be0u, ang_vel.ptr(), body);

                            const f32 dt2 = readCoreDeltaTime_022fe1cc();
                            const f32 decay2 = botw::abi::call<f32>(0x0421067cu, half, dt2);
                            const f32 blend2 = one - decay2;
                            ang_vel->x = static_cast<f32>(ang_vel->x) +
                                         (rx - static_cast<f32>(ang_vel->x)) * blend2;
                            ang_vel->y = static_cast<f32>(ang_vel->y) +
                                         (ry - static_cast<f32>(ang_vel->y)) * blend2;
                            ang_vel->z = static_cast<f32>(ang_vel->z) +
                                         (rz - static_cast<f32>(ang_vel->z)) * blend2;
                            botw::abi::call<void>(0x03489868u, body, ang_vel.ptr(),
                                                  detail::readGlobal<f32>(0x1007d910u));
                        }
                    }
                }
            }
        }
    }

    if (static_cast<f32>(*detail::ptrOf(mVibrateMemoryStep_s)) > zero &&
        static_cast<f32>(*detail::ptrOf(mVibrateCheckFrame_s)) > zero) {
        if (botw::abi::call<u32>(0x022fe09cu, this) != 0u) {
            detail::setFailed(this);
        }
    }
}

BOTW_EXPORT(0x022fe1cc, &MoveMainRidigBody::calc_);
BOTW_EXPORT(0x022fdd04, &MoveMainRidigBody::init_);
BOTW_EXPORT(0x022fe9dc, &MoveMainRidigBody::leave_);
BOTW_EXPORT(0x022fe9f8, &MoveMainRidigBody::loadParams_);

BOTW_EXPORT(0x022ff134, &MoveMainRidigBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022fec24, &MoveMainRidigBody::isFinished);

} // namespace uking::action
