// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFixedMagneStick.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void FixedMagneStick::loadParams_() {
    getMapUnitParam(&mGrabbedMagneReleaseTime_m, "GrabbedMagneReleaseTime");
    getAITreeVariable(&mMagneStickLength_a, "MagneStickLength");
    getAITreeVariable(&mIsTargetFixedAcceptor_a, "IsTargetFixedAcceptor");
}

bool FixedMagneStick::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486f38u, 0x10486f3cu, 0x10046830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046820u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046810u>>(type);
}

bool FixedMagneStick::init_(sead::Heap* heap) {
    detail::vcallAt<void>(this, 0xc, 0x104, heap);
    return true;
}

void FixedMagneStick::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(this, 0xb);
    detail::writeField<u8>(this, 0x39, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0xb, static_cast<u8>((val_1 & 0xfffffffbu)));
}

void FixedMagneStick::calc_() {
    if (detail::ptrOf(mActor) == nullptr) {
        return;
    }
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
    if (val_1 == 0) {
        return;
    }
    u8 val_2 = detail::readField<u8>(this, 0x39);
    if (val_2 != 0) {
        f32 fval_3 = detail::readField<f32>(this, 0x20);
        if (!(fval_3 > 1.1920929e-07f)) {
            u8 val_4 = detail::readField<u8>(this, 0x38);
            if (val_4 != 0) {
                u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                if (val_5 == 0) {
                    return;
                }
                detail::writeField<u8>(detail::globalPtr(val_5), 0x63, static_cast<u8>(2u));
                return;
            } else {
                auto* gval_6 = detail::readGlobalPtr(0x10467be0u);
                if (gval_6 == nullptr) {
                    botw::abi::call<void>(0x03489294u, val_1, 0u);
                    f32 fval_7 = detail::readField<f32>(this, 0x30);
                    botw::abi::call<void>(0x0348ce64u, val_1, fval_7);
                    f32 fval_8 = detail::readField<f32>(this, 0x34);
                    botw::abi::call<void>(0x0348cf04u, val_1, fval_8);
                    detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                    mFlags.set(Flag_Changeable);
                    u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                    if (val_10 == 0) {
                        return;
                    }
                    detail::writeField<u8>(detail::globalPtr(val_10), 0x63, static_cast<u8>(2u));
                    return;
                } else {
                    botw::abi::call<void>(0x02e2a178u, gval_6);
                    botw::abi::call<void>(0x0348e2a4u, val_1, 1u);
                    botw::abi::call<void>(0x0348f038u, val_1, 30.0f);
                    botw::abi::call<void>(0x03489294u, val_1, 0u);
                    f32 fval_11 = detail::readField<f32>(this, 0x30);
                    botw::abi::call<void>(0x0348ce64u, val_1, fval_11);
                    f32 fval_12 = detail::readField<f32>(this, 0x34);
                    botw::abi::call<void>(0x0348cf04u, val_1, fval_12);
                    detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                    mFlags.set(Flag_Changeable);
                    u32 val_14 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                    if (val_14 == 0) {
                        return;
                    }
                    detail::writeField<u8>(detail::globalPtr(val_14), 0x63, static_cast<u8>(2u));
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x20));
            u32 val_15 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
            if (val_15 == 0) {
                return;
            }
            detail::writeField<u8>(detail::globalPtr(val_15), 0x63, static_cast<u8>(2u));
            return;
        }
    } else {
        u32 res_16 = detail::vcallAt<u32>(this, 0xc, 0x10c);
        detail::writeField<u8>(this, 0x39, static_cast<u8>(res_16));
        if (res_16 == 0) {
            u32 val_17 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
            if (val_17 == 0) {
                return;
            }
            detail::writeField<u8>(detail::globalPtr(val_17), 0x63, static_cast<u8>(2u));
            return;
        } else {
            f32 fval_18 = detail::readField<f32>(detail::ptrOf(mGrabbedMagneReleaseTime_m), 0x0);
            if (!(fval_18 < 1.0f)) {
                detail::writeField<f32>(this, 0x20, fval_18);
                detail::writeField<f32>(this, 0x24, fval_18);
                detail::writeField<f32>(this, 0x2c, fval_18);
                detail::writeField<f32>(this, 0x28, -1.0f);
                botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
                u8 val_19 = detail::readField<u8>(this, 0x39);
                if (val_19 == 0) {
                    u32 val_20 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                    if (val_20 == 0) {
                        return;
                    }
                    detail::writeField<u8>(detail::globalPtr(val_20), 0x63, static_cast<u8>(2u));
                    return;
                } else {
                    f32 fval_21 = detail::readField<f32>(this, 0x20);
                    if (!(fval_21 > 1.1920929e-07f)) {
                        u8 val_22 = detail::readField<u8>(this, 0x38);
                        if (val_22 != 0) {
                            u32 val_23 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                            if (val_23 == 0) {
                                return;
                            }
                            detail::writeField<u8>(detail::globalPtr(val_23), 0x63,
                                                   static_cast<u8>(2u));
                            return;
                        } else {
                            auto* gval_24 = detail::readGlobalPtr(0x10467be0u);
                            if (gval_24 == nullptr) {
                                botw::abi::call<void>(0x03489294u, val_1, 0u);
                                f32 fval_25 = detail::readField<f32>(this, 0x30);
                                botw::abi::call<void>(0x0348ce64u, val_1, fval_25);
                                f32 fval_26 = detail::readField<f32>(this, 0x34);
                                botw::abi::call<void>(0x0348cf04u, val_1, fval_26);
                                detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                mFlags.set(Flag_Changeable);
                                u32 val_28 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                                if (val_28 == 0) {
                                    return;
                                }
                                detail::writeField<u8>(detail::globalPtr(val_28), 0x63,
                                                       static_cast<u8>(2u));
                                return;
                            } else {
                                botw::abi::call<void>(0x02e2a178u, gval_24);
                                botw::abi::call<void>(0x0348e2a4u, val_1, 1u);
                                botw::abi::call<void>(0x0348f038u, val_1, 30.0f);
                                botw::abi::call<void>(0x03489294u, val_1, 0u);
                                f32 fval_29 = detail::readField<f32>(this, 0x30);
                                botw::abi::call<void>(0x0348ce64u, val_1, fval_29);
                                f32 fval_30 = detail::readField<f32>(this, 0x34);
                                botw::abi::call<void>(0x0348cf04u, val_1, fval_30);
                                detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                mFlags.set(Flag_Changeable);
                                u32 val_32 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                                if (val_32 == 0) {
                                    return;
                                }
                                detail::writeField<u8>(detail::globalPtr(val_32), 0x63,
                                                       static_cast<u8>(2u));
                                return;
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x20));
                        u32 val_33 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                        if (val_33 == 0) {
                            return;
                        }
                        detail::writeField<u8>(detail::globalPtr(val_33), 0x63,
                                               static_cast<u8>(2u));
                        return;
                    }
                }
            } else {
                detail::writeField<f32>(this, 0x20, 1.0f);
                detail::writeField<f32>(this, 0x24, 1.0f);
                detail::writeField<f32>(this, 0x2c, 1.0f);
                detail::writeField<f32>(this, 0x28, -1.0f);
                botw::abi::call<void>(0x0339a080u, detail::ptrOf(mActor));
                u8 val_34 = detail::readField<u8>(this, 0x39);
                if (val_34 == 0) {
                    u32 val_35 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                    if (val_35 == 0) {
                        return;
                    }
                    detail::writeField<u8>(detail::globalPtr(val_35), 0x63, static_cast<u8>(2u));
                    return;
                } else {
                    f32 fval_36 = detail::readField<f32>(this, 0x20);
                    if (!(fval_36 > 1.1920929e-07f)) {
                        u8 val_37 = detail::readField<u8>(this, 0x38);
                        if (val_37 != 0) {
                            u32 val_38 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                            if (val_38 == 0) {
                                return;
                            }
                            detail::writeField<u8>(detail::globalPtr(val_38), 0x63,
                                                   static_cast<u8>(2u));
                            return;
                        } else {
                            auto* gval_39 = detail::readGlobalPtr(0x10467be0u);
                            if (gval_39 == nullptr) {
                                botw::abi::call<void>(0x03489294u, val_1, 0u);
                                f32 fval_40 = detail::readField<f32>(this, 0x30);
                                botw::abi::call<void>(0x0348ce64u, val_1, fval_40);
                                f32 fval_41 = detail::readField<f32>(this, 0x34);
                                botw::abi::call<void>(0x0348cf04u, val_1, fval_41);
                                detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                mFlags.set(Flag_Changeable);
                                u32 val_43 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                                if (val_43 == 0) {
                                    return;
                                }
                                detail::writeField<u8>(detail::globalPtr(val_43), 0x63,
                                                       static_cast<u8>(2u));
                                return;
                            } else {
                                botw::abi::call<void>(0x02e2a178u, gval_39);
                                botw::abi::call<void>(0x0348e2a4u, val_1, 1u);
                                botw::abi::call<void>(0x0348f038u, val_1, 30.0f);
                                botw::abi::call<void>(0x03489294u, val_1, 0u);
                                f32 fval_44 = detail::readField<f32>(this, 0x30);
                                botw::abi::call<void>(0x0348ce64u, val_1, fval_44);
                                f32 fval_45 = detail::readField<f32>(this, 0x34);
                                botw::abi::call<void>(0x0348cf04u, val_1, fval_45);
                                detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                mFlags.set(Flag_Changeable);
                                u32 val_47 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                                if (val_47 == 0) {
                                    return;
                                }
                                detail::writeField<u8>(detail::globalPtr(val_47), 0x63,
                                                       static_cast<u8>(2u));
                                return;
                            }
                        }
                    } else {
                        botw::abi::call<void>(0x037924b4u, detail::fieldPtr(this, 0x20));
                        u32 val_48 = detail::readField<u32>(detail::ptrOf(mActor), 0x450);
                        if (val_48 == 0) {
                            return;
                        }
                        detail::writeField<u8>(detail::globalPtr(val_48), 0x63,
                                               static_cast<u8>(2u));
                        return;
                    }
                }
            }
        }
    }
}

void FixedMagneStick::leave_() {
    botw::abi::call<void>(0x0339a0c4u, detail::ptrOf(mActor));
    u32 val_1 = detail::readField<u32>(this, 0x1c);
    if (val_1 == 0) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_2 == 0) {
            return;
        }
        botw::abi::call<void>(0x03489294u, val_2, 0u);
        return;
    } else {
        botw::abi::call<void>(0x03458474u, val_1);
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
        if (val_3 == 0) {
            return;
        }
        botw::abi::call<void>(0x03489294u, val_3, 0u);
        return;
    }
}

BOTW_EXPORT(0x021d24a8, &FixedMagneStick::init_);
BOTW_EXPORT(0x021d24d8, &FixedMagneStick::enter_);
BOTW_EXPORT(0x021d24f4, &FixedMagneStick::calc_);
BOTW_EXPORT(0x021d2674, &FixedMagneStick::leave_);
BOTW_EXPORT(0x021d26d4, &FixedMagneStick::loadParams_);

BOTW_EXPORT(0x021d371c, &FixedMagneStick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
