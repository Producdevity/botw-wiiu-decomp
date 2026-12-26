// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossBowBlowOff.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SiteBossBowBlowOff::loadParams_() {
    botw::abi::call<void>(0x022ce468u, this); // base::loadParams_
    getStaticParam(&mAddForceRecoverTime_s, "AddForceRecoverTime");
    getStaticParam(&mIsRemoveCharacterController_s, "IsRemoveCharacterController");
    getStaticParam(&mForceRecoverDist_s, "ForceRecoverDist");
    getStaticParam(&mForceRecoverOffset_s, "ForceRecoverOffset");
}

bool SiteBossBowBlowOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6b4u, 0x1048a6b8u, 0x100a0298u>,
        sead::RuntimeTypeInfo::TypeNode<0x104898bcu, 0x104898c0u, 0x100a0288u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048710cu, 0x10487110u, 0x100a0278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487104u, 0x10487108u, 0x100a0268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a0248u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a0238u>>(type);
}

bool SiteBossBowBlowOff::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022ce3c0u, this, heap);
}

void SiteBossBowBlowOff::calc_() {
    auto* gval_1 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x124, detail::globalPtr(0x10487aa0u));
            if (res_2 == 0) {
                botw::abi::call<void>(0x022ce430u, this);
                return;
            } else {
                u32 val_3 = detail::readField<u32>(this, 0x8c);
                detail::writeField<f32>(this, 0xd8, 0.0f);
                detail::writeField<f32>(this, 0xdc, -1.0f);
                detail::writeField<f32>(this, 0xd4, 0.0f);
                if (static_cast<s32>(val_3) != 1) {
                    botw::abi::call<void>(0x022ce430u, this);
                    return;
                } else {
                    detail::setFinished(this);
                    botw::abi::call<void>(0x022ce430u, this);
                    return;
                }
            }
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10487aa0u));
            if (res_4 == 0) {
                u32 res_5 = detail::vcallAt<u32>(this, 0xc, 0x124);
                if (res_5 == 0) {
                    botw::abi::call<void>(0x022ce430u, this);
                    return;
                } else {
                    u32 val_6 = detail::readField<u32>(this, 0x8c);
                    detail::writeField<f32>(this, 0xd8, 0.0f);
                    detail::writeField<f32>(this, 0xdc, -1.0f);
                    detail::writeField<f32>(this, 0xd4, 0.0f);
                    if (static_cast<s32>(val_6) != 1) {
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    } else {
                        detail::setFinished(this);
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    }
                }
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 res_7 = detail::vcallAt<u32>(this, 0xc, 0x124);
                    if (res_7 == 0) {
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    } else {
                        u32 val_8 = detail::readField<u32>(this, 0x8c);
                        detail::writeField<f32>(this, 0xd8, 0.0f);
                        detail::writeField<f32>(this, 0xdc, -1.0f);
                        detail::writeField<f32>(this, 0xd4, 0.0f);
                        if (static_cast<s32>(val_8) != 1) {
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        } else {
                            detail::setFinished(this);
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        }
                    }
                } else {
                    u32 val_9 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
                    if ((val_9 & 0x80u) != 0u) {
                        return;
                    }
                    u32 res_10 = detail::vcallAt<u32>(this, 0xc, 0x124);
                    if (res_10 == 0) {
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    } else {
                        u32 val_11 = detail::readField<u32>(this, 0x8c);
                        detail::writeField<f32>(this, 0xd8, 0.0f);
                        detail::writeField<f32>(this, 0xdc, -1.0f);
                        detail::writeField<f32>(this, 0xd4, 0.0f);
                        if (static_cast<s32>(val_11) != 1) {
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        } else {
                            detail::setFinished(this);
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        }
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a02d8u));
        if (detail::ptrOf(mActor) == nullptr) {
            u32 res_12 = detail::vcallAt<u32>(this, 0xc, 0x124, detail::globalPtr(0x10487aa0u));
            if (res_12 == 0) {
                botw::abi::call<void>(0x022ce430u, this);
                return;
            } else {
                u32 val_13 = detail::readField<u32>(this, 0x8c);
                detail::writeField<f32>(this, 0xd8, 0.0f);
                detail::writeField<f32>(this, 0xdc, -1.0f);
                detail::writeField<f32>(this, 0xd4, 0.0f);
                if (static_cast<s32>(val_13) != 1) {
                    botw::abi::call<void>(0x022ce430u, this);
                    return;
                } else {
                    detail::setFinished(this);
                    botw::abi::call<void>(0x022ce430u, this);
                    return;
                }
            }
        } else {
            u32 res_14 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                              detail::globalPtr(0x10487aa0u));
            if (res_14 == 0) {
                u32 res_15 = detail::vcallAt<u32>(this, 0xc, 0x124);
                if (res_15 == 0) {
                    botw::abi::call<void>(0x022ce430u, this);
                    return;
                } else {
                    u32 val_16 = detail::readField<u32>(this, 0x8c);
                    detail::writeField<f32>(this, 0xd8, 0.0f);
                    detail::writeField<f32>(this, 0xdc, -1.0f);
                    detail::writeField<f32>(this, 0xd4, 0.0f);
                    if (static_cast<s32>(val_16) != 1) {
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    } else {
                        detail::setFinished(this);
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    }
                }
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 res_17 = detail::vcallAt<u32>(this, 0xc, 0x124);
                    if (res_17 == 0) {
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    } else {
                        u32 val_18 = detail::readField<u32>(this, 0x8c);
                        detail::writeField<f32>(this, 0xd8, 0.0f);
                        detail::writeField<f32>(this, 0xdc, -1.0f);
                        detail::writeField<f32>(this, 0xd4, 0.0f);
                        if (static_cast<s32>(val_18) != 1) {
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        } else {
                            detail::setFinished(this);
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        }
                    }
                } else {
                    u32 val_19 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
                    if ((val_19 & 0x80u) != 0u) {
                        return;
                    }
                    u32 res_20 = detail::vcallAt<u32>(this, 0xc, 0x124);
                    if (res_20 == 0) {
                        botw::abi::call<void>(0x022ce430u, this);
                        return;
                    } else {
                        u32 val_21 = detail::readField<u32>(this, 0x8c);
                        detail::writeField<f32>(this, 0xd8, 0.0f);
                        detail::writeField<f32>(this, 0xdc, -1.0f);
                        detail::writeField<f32>(this, 0xd4, 0.0f);
                        if (static_cast<s32>(val_21) != 1) {
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        } else {
                            detail::setFinished(this);
                            botw::abi::call<void>(0x022ce430u, this);
                            return;
                        }
                    }
                }
            }
        }
    }
}

void SiteBossBowBlowOff::leave_() {
    botw::abi::call<void>(0x022ce464u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_2 == 0) {
                return;
            }
            botw::abi::call<void>(0x0348799cu, val_2);
            return;
        } else {
            u32 res_3 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10487aa0u));
            if (res_3 == 0) {
                u32 val_4 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
                if (val_4 == 0) {
                    return;
                }
                botw::abi::call<void>(0x0348799cu, val_4);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
                    if (val_5 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0348799cu, val_5);
                    return;
                } else {
                    u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
                    detail::writeField<u32>(detail::ptrOf(mActor), 0xf00,
                                            static_cast<u32>((val_6 | 8u)));
                    botw::abi::call<void>(0x024858f4u, detail::ptrOf(mActor), 0x0u);
                    u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
                    if (val_7 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0348799cu, val_7);
                    return;
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a02d8u));
        if (detail::ptrOf(mActor) == nullptr) {
            u32 val_8 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
            if (val_8 == 0) {
                return;
            }
            botw::abi::call<void>(0x0348799cu, val_8);
            return;
        } else {
            u32 res_9 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10487aa0u));
            if (res_9 == 0) {
                u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
                if (val_10 == 0) {
                    return;
                }
                botw::abi::call<void>(0x0348799cu, val_10);
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
                    if (val_11 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0348799cu, val_11);
                    return;
                } else {
                    u32 val_12 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
                    detail::writeField<u32>(detail::ptrOf(mActor), 0xf00,
                                            static_cast<u32>((val_12 | 8u)));
                    botw::abi::call<void>(0x024858f4u, detail::ptrOf(mActor), 0x0u);
                    u32 val_13 = detail::readField<u32>(detail::ptrOf(mActor), 0xf4);
                    if (val_13 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0348799cu, val_13);
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x023bdb54, &SiteBossBowBlowOff::calc_);
BOTW_EXPORT(0x023bdc40, &SiteBossBowBlowOff::leave_);
BOTW_EXPORT(0x023bda54, &SiteBossBowBlowOff::init_);
BOTW_EXPORT(0x023bdcf8, &SiteBossBowBlowOff::loadParams_);

BOTW_EXPORT(0x023bda00, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022ce36cu>);
BOTW_EXPORT(0x023be378, &SiteBossBowBlowOff::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
