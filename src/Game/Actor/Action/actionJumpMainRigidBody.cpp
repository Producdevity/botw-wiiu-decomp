// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionJumpMainRigidBody.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

void* resolveVibrateCheckerHolder(const void* self) {
    void* checker_slot = detail::readPtr(self, 0x38);
    void* holder = checker_slot != nullptr ? detail::readPtr(checker_slot, 0x0) : nullptr;
    if (detail::readGlobal<u32>(0x104877e8u) == 0u) {
        detail::writeGlobal<u32>(0x104877e8u, 1u);
        detail::writeGlobal<u32>(0x104877e4u, 0x10073facu);
    }
    if (holder != nullptr &&
        detail::vcallAt<u32>(holder, 0x0, 0x0c, detail::globalPtr(0x104877e4u)) == 0u) {
        return nullptr;
    }
    return holder;
}

void resetVibrateCheckerState(void* checker, f32 check_frame, bool update_frame) {
    if (update_frame) {
        detail::writeField<f32>(checker, 0x78, check_frame);
        detail::writeField<f32>(checker, 0x88, check_frame);
    } else {
        detail::writeField<u32>(checker, 0x78, detail::readField<u32>(checker, 0x88));
    }
    detail::writeField<u32>(checker, 0x7c, 0u);
    detail::writeField<u32>(checker, 0x80, detail::readGlobal<u32>(0x10073fc0u));
    detail::writeField<u8>(checker, 0x8c, 0u);
    const u32 flt_max = detail::readGlobal<u32>(0x10073fc8u);
    const u32 flt_neg_max = detail::readGlobal<u32>(0x10073fccu);
    detail::writeField<u32>(checker, 0x90, flt_max);
    detail::writeField<u32>(checker, 0x94, flt_max);
    detail::writeField<u32>(checker, 0x98, flt_max);
    detail::writeField<u32>(checker, 0x9c, flt_neg_max);
    detail::writeField<u32>(checker, 0xa0, flt_neg_max);
    detail::writeField<u32>(checker, 0xa4, flt_neg_max);
}

void applyJumpImpulse(JumpMainRigidBody* self, void* actor, void* rigid_body,
                      const be<f32>* power_ptr) {
    botw::GuestLocal<sead::Vector3f> dir;
    botw::abi::call<void>(0x022bc840u, dir.ptr(), self);
    if (rigid_body == nullptr)
        return;

    botw::abi::call<void>(0x02b73b54u, rigid_body, detail::readGlobal<f32>(0x10073fd8u));
    const f32 power = detail::readField<f32>(power_ptr, 0x0);
    const f32 vx = static_cast<f32>(dir->x) * power;
    const f32 vy = static_cast<f32>(dir->y) * power;
    const f32 vz = static_cast<f32>(dir->z) * power;
    const f32 mass = detail::vcallAt<f32>(actor, 0xe8, 0x134);
    botw::GuestLocal<sead::Vector3f> impulse;
    impulse->x = vx * mass;
    impulse->y = vy * mass;
    impulse->z = vz * mass;
    botw::abi::call<void>(0x0348ca28u, rigid_body, impulse.ptr());
}

} // namespace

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

void JumpMainRigidBody::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const f32 zero = detail::readGlobal<f32>(0x10073fc0u);
    if (detail::readField<f32>(detail::ptrOf(mVibrateMemoryStep_s), 0x0) > zero &&
        detail::readField<f32>(detail::ptrOf(mVibrateCheckFrame_s), 0x0) > zero) {
        if (void* holder = resolveVibrateCheckerHolder(this)) {
            if (void* checker = detail::fieldPtr(holder, 4)) {
                const f32 mem_step =
                    detail::readField<f32>(detail::ptrOf(mVibrateMemoryStep_s), 0x0);
                if (mem_step > zero)
                    detail::writeField<f32>(checker, 0x84, mem_step);
                const f32 check_frame =
                    detail::readField<f32>(detail::ptrOf(mVibrateCheckFrame_s), 0x0);
                resetVibrateCheckerState(checker, check_frame, check_frame > zero);
            }
        }
    }

    detail::writeField<u8>(this, 0x40, 0u);
    const u8 nul = detail::readGlobal<u8>(0x10263a00u);
    const u8 first_ch = static_cast<u8>(detail::ptrOf(mPostBoundReactionKeys_s.mStringTop)[0]);
    detail::writeField<u8>(this, 0x3f, first_ch == nul ? 1u : 0u);
    mFlags.set(Flag_Changeable);

    void* actor = detail::ptrOf(mActor);
    void* rigid_body = detail::readPtr(actor, 0xf4);
    if (rigid_body == nullptr) {
        setFailed();
        return;
    }

    if (botw::abi::call<f32>(0x0348db58u, rigid_body) > zero)
        detail::writeField<u8>(this, 0x40, 1u);

    const u32 rb_flags = detail::readField<u32>(rigid_body, 0x50);
    detail::writeField<u8>(this, 0x3e, (rb_flags & 0x02000000u) == 0u ? 1u : 0u);
    botw::abi::call<void>(0x0348e0e0u, rigid_body, 0u);

    if (botw::abi::call<u32>(0x02c1b6c0u, actor, 0u) != 0u ||
        (detail::readField<u8>(this, 0x40) != 0u && detail::readField<u8>(actor, 0x437) != 0u)) {
        applyJumpImpulse(this, actor, rigid_body, detail::ptrOf(mPower_s));
        detail::writeField<u8>(this, 0x3c, 1u);
        detail::writeField<u8>(this, 0x3d, 1u);
    } else {
        detail::writeField<u8>(this, 0x3d, 0u);
        detail::writeField<u8>(this, 0x3c, 0u);
    }
}

void JumpMainRigidBody::calc_() {
    void* actor = detail::ptrOf(mActor);
    if (detail::readField<u8>(this, 0x3c) != 0u) {
        detail::writeField<u8>(this, 0x3c, 0u);
        return;
    }

    const f32 zero = detail::readGlobal<f32>(0x10073fc0u);
    void* checker = nullptr;
    if (detail::readField<f32>(detail::ptrOf(mVibrateMemoryStep_s), 0x0) > zero &&
        detail::readField<f32>(detail::ptrOf(mVibrateCheckFrame_s), 0x0) > zero) {
        if (void* holder = resolveVibrateCheckerHolder(this)) {
            checker = detail::fieldPtr(holder, 4);
            if (checker != nullptr) {
                botw::GuestLocal<sead::Vector3f> pos;
                detail::writeField<u32>(pos.ptr(), 0x0, detail::readField<u32>(actor, 0x204));
                detail::writeField<u32>(pos.ptr(), 0x4, detail::readField<u32>(actor, 0x214));
                detail::writeField<u32>(pos.ptr(), 0x8, detail::readField<u32>(actor, 0x224));
                botw::abi::call<void>(0x02b460c8u, checker, pos.ptr());
            }
        }
    }

    if (detail::vcallAt<u32>(this, 0xc, 0x2c) != 0u && detail::readField<u8>(this, 0x3f) == 0u)
        botw::abi::call<void>(0x022bcec4u, this);

    if (detail::vcallAt<u32>(this, 0xc, 0x2c) != 0u ||
        detail::vcallAt<u32>(this, 0xc, 0x24) != 0u) {
        return;
    }

    bool vibrated = false;
    if (detail::readField<f32>(detail::ptrOf(mVibrateMemoryStep_s), 0x0) > zero &&
        detail::readField<f32>(detail::ptrOf(mVibrateCheckFrame_s), 0x0) > zero &&
        botw::abi::call<u32>(0x022bd13cu, this) != 0u) {
        if (detail::readField<u8>(this, 0x3d) != 0u) {
            setFailed();
            return;
        }
        vibrated = true;
        if (checker != nullptr)
            resetVibrateCheckerState(checker, 0.0f, false);
    }

    if (actor == nullptr)
        return;

    const u32 res = botw::abi::call<u32>(0x02c1b6c0u, actor, 0u);
    const bool trigger = vibrated || (res != 0u && detail::readField<u8>(this, 0x40) != 0u &&
                                      detail::readField<u8>(actor, 0x437) != 0u);
    if (!trigger)
        return;

    if (detail::readField<u8>(this, 0x3d) != 0u) {
        if (detail::readField<u8>(this, 0x3f) == 0u)
            botw::abi::call<void>(0x022bcec4u, this);
        setFinished();
        return;
    }

    void* rigid_body = detail::readPtr(actor, 0xf4);
    applyJumpImpulse(this, actor, rigid_body, detail::ptrOf(mPower_s));
    detail::writeField<u8>(this, 0x3c, 1u);
    detail::writeField<u8>(this, 0x3d, 1u);
}

BOTW_EXPORT(0x022bc570, &JumpMainRigidBody::destroy);
BOTW_EXPORT(0x022bc68c, &JumpMainRigidBody::init_);
BOTW_EXPORT(0x022bcb74, &JumpMainRigidBody::enter_);
BOTW_EXPORT(0x022bd26c, &JumpMainRigidBody::calc_);
BOTW_EXPORT(0x022bd640, &JumpMainRigidBody::leave_);
BOTW_EXPORT(0x022bd8fc, &JumpMainRigidBody::isFinished);
BOTW_EXPORT(0x022bdf94, &JumpMainRigidBody::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022bd6b0, &JumpMainRigidBody::loadParams_);

} // namespace uking::action
