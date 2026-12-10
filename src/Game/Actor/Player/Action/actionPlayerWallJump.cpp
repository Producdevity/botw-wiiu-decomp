// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWallJump.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerWallJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900bcu, 0x10491160u, 0x101dd018u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd008u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dcff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dcfe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dcfd8u>>(type);
}

void PlayerWallJump::loadParams_() {
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
}

bool PlayerWallJump::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x02d82148u, detail::ptrOf(mActor));
    if (res_1 != 0) {
        return true;
    }
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x1b80);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mActor), 0x123c);
    if (!(fval_3 < (fval_2 - 0.5f))) {
        return false;
    }
    return true;
}

void PlayerWallJump::calc_() {
    botw::abi::call<void>(0x02da383cu, detail::ptrOf(mActor));
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x840);
    if ((val_1 & 0x100u) == 0u) {
        u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c);
        if (res_2 == 0) {
            botw::abi::call<void>(0x02cf6c68u, this);
            u8 val_3 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
            if (val_3 == 0) {
                detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                      detail::fieldPtr(detail::ptrOf(mActor), 0x1694), 0x20000000u,
                                      0x200000u, 0.5f);
                botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                return;
            } else {
                u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                u32 res_5 = botw::abi::call<u32>(0x02de42bcu, val_4, 0x13u);
                if (res_5 == 0) {
                    botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                          0x20000000u, 0x200000u, 0.5f);
                    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                    return;
                } else {
                    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                    detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                            static_cast<u32>((val_6 | 0x400000u)));
                    botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                          0x20000000u, 0x200000u, 0.5f);
                    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                    return;
                }
            }
        } else {
            botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
            u32 res_7 = botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor));
            if (res_7 == 0) {
                botw::abi::call<void>(0x02cf6c68u, this);
                u8 val_8 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                if (val_8 == 0) {
                    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                    botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                          0x20000000u, 0x200000u, 0.5f);
                    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                    return;
                } else {
                    u32 val_9 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                    u32 res_10 = botw::abi::call<u32>(0x02de42bcu, val_9, 0x13u);
                    if (res_10 == 0) {
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                        detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                static_cast<u32>((val_11 | 0x400000u)));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    }
                }
            } else {
                botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
                botw::abi::call<void>(0x02cf6c68u, this);
                u8 val_12 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                if (val_12 == 0) {
                    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                    botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                          0x20000000u, 0x200000u, 0.5f);
                    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                    return;
                } else {
                    u32 val_13 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                    u32 res_14 = botw::abi::call<u32>(0x02de42bcu, val_13, 0x13u);
                    if (res_14 == 0) {
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_15 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                        detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                static_cast<u32>((val_15 | 0x400000u)));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    }
                }
            }
        }
    } else {
        u8 val_16 = detail::readField<u8>(detail::ptrOf(mActor), 0x901);
        if (val_16 != 0) {
            u32 res_17 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c);
            if (res_17 == 0) {
                botw::abi::call<void>(0x02cf6c68u, this);
                u8 val_18 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                if (val_18 == 0) {
                    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                    botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                          0x20000000u, 0x200000u, 0.5f);
                    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                    return;
                } else {
                    u32 val_19 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                    u32 res_20 = botw::abi::call<u32>(0x02de42bcu, val_19, 0x13u);
                    if (res_20 == 0) {
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_21 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                        detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                static_cast<u32>((val_21 | 0x400000u)));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    }
                }
            } else {
                botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
                u32 res_22 = botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor));
                if (res_22 == 0) {
                    botw::abi::call<void>(0x02cf6c68u, this);
                    u8 val_23 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                    if (val_23 == 0) {
                        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_24 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                        u32 res_25 = botw::abi::call<u32>(0x02de42bcu, val_24, 0x13u);
                        if (res_25 == 0) {
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        } else {
                            u32 val_26 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                            detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                    static_cast<u32>((val_26 | 0x400000u)));
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
                    botw::abi::call<void>(0x02cf6c68u, this);
                    u8 val_27 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                    if (val_27 == 0) {
                        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_28 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                        u32 res_29 = botw::abi::call<u32>(0x02de42bcu, val_28, 0x13u);
                        if (res_29 == 0) {
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        } else {
                            u32 val_30 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                            detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                    static_cast<u32>((val_30 | 0x400000u)));
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        }
                    }
                }
            }
        } else {
            botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
            u32 res_31 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x59c);
            if (res_31 == 0) {
                botw::abi::call<void>(0x02cf6c68u, this);
                u8 val_32 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                if (val_32 == 0) {
                    detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                    botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                          detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                          0x20000000u, 0x200000u, 0.5f);
                    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                    return;
                } else {
                    u32 val_33 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                    u32 res_34 = botw::abi::call<u32>(0x02de42bcu, val_33, 0x13u);
                    if (res_34 == 0) {
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_35 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                        detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                static_cast<u32>((val_35 | 0x400000u)));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    }
                }
            } else {
                botw::abi::call<void>(0x02d8ba7cu, detail::ptrOf(mActor), 0u);
                u32 res_36 = botw::abi::call<u32>(0x02d8a680u, detail::ptrOf(mActor));
                if (res_36 == 0) {
                    botw::abi::call<void>(0x02cf6c68u, this);
                    u8 val_37 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                    if (val_37 == 0) {
                        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_38 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                        u32 res_39 = botw::abi::call<u32>(0x02de42bcu, val_38, 0x13u);
                        if (res_39 == 0) {
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        } else {
                            u32 val_40 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                            detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                    static_cast<u32>((val_40 | 0x400000u)));
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        }
                    }
                } else {
                    botw::abi::call<void>(0x02d9cfecu, detail::ptrOf(mActor));
                    botw::abi::call<void>(0x02cf6c68u, this);
                    u8 val_41 = detail::readField<u8>(detail::ptrOf(mActor), 0x12a8);
                    if (val_41 == 0) {
                        detail::writeField<u8>(detail::ptrOf(mActor), 0x12a8, static_cast<u8>(1u));
                        botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                              detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                              0x20000000u, 0x200000u, 0.5f);
                        botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                        return;
                    } else {
                        u32 val_42 = detail::readField<u32>(detail::ptrOf(mActor), 0x1298);
                        u32 res_43 = botw::abi::call<u32>(0x02de42bcu, val_42, 0x13u);
                        if (res_43 == 0) {
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        } else {
                            u32 val_44 = detail::readField<u32>(detail::ptrOf(mActor), 0x83c);
                            detail::writeField<u32>(detail::ptrOf(mActor), 0x83c,
                                                    static_cast<u32>((val_44 | 0x400000u)));
                            botw::abi::call<void>(0x02d686d8u, detail::ptrOf(mActor),
                                                  detail::fieldPtr(detail::ptrOf(mActor), 0x1694),
                                                  0x20000000u, 0x200000u, 0.5f);
                            botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
                            return;
                        }
                    }
                }
            }
        }
    }
}

BOTW_EXPORT(0x02cf6bf4, &PlayerWallJump::isFinished);
BOTW_EXPORT(0x02cf6f78, &PlayerWallJump::calc_);
BOTW_EXPORT(0x02cf70a8, &PlayerWallJump::loadParams_);
BOTW_EXPORT(0x02cf73d4, &PlayerWallJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf7514, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02cf6b84, &constructActionWithPad<PlayerWallJump, 0x101dd078u, 0x02c6430cu, 0x4u>);

} // namespace uking::action
