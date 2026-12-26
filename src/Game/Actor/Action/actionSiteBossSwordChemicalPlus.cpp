// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordChemicalPlus.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool SiteBossSwordChemicalPlus::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a7d8u, 0x1048a7dcu, 0x100a4d24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100a4d14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100a4d04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a4cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a4ce4u>>(type);
}

void SiteBossSwordChemicalPlus::leave_() { botw::abi::tail_call<void>(0x023fec98u, this); }
void SiteBossSwordChemicalPlus::loadParams_() { botw::abi::tail_call<void>(0x023fea2cu, this); }

void SiteBossSwordChemicalPlus::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x023fe95cu, this);
    detail::writeField<u8>(this, 0x18, static_cast<u8>(0u));
    detail::writeField<u8>(this, 0x19, static_cast<u8>(1u));
    detail::writeField<u8>(this, 0x1a, static_cast<u8>(0u));
    auto* gval_1 = detail::readGlobalPtr(0x10487aa4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
        if ((val_3 & 1u) != 0u) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        detail::writeField<u8>(this, 0x1a, static_cast<u8>(1u));
        botw::abi::call<void>(0x023dc4e8u, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a4d74u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10487aa0u));
        if (res_4 == 0) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xf00);
        if ((val_5 & 1u) != 0u) {
            botw::abi::call<void>(0x023dc4e8u, this);
            return;
        }
        detail::writeField<u8>(this, 0x1a, static_cast<u8>(1u));
        botw::abi::call<void>(0x023dc4e8u, this);
        return;
    }
}

void SiteBossSwordChemicalPlus::calc_() {
    botw::abi::call<void>(0x023fe96cu, this);
    botw::GuestCString key_1_cs("");
    botw::GuestLocal<sead::SafeString> key_1(key_1_cs.cstr());
    u32 res_2 =
        botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 0x51u, key_1.ptr(), 0u, 0u);
    if (res_2 == 0) {
        u8 val_3 = detail::readField<u8>(this, 0x18);
        if (val_3 == 0) {
            u32 res_4 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
            if (res_4 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xfc);
            if (val_5 != 0) {
                auto* gval_6 = detail::readGlobalPtr(0x10487aa4u);
                if (gval_6 != nullptr) {
                    if (detail::ptrOf(mActor) == nullptr) {
                        u32 res_7 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_7 == 0) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    } else {
                        u32 res_8 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                         detail::globalPtr(0x10487aa0u));
                        if (res_8 == 0) {
                            u32 res_9 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_9 == 0) {
                                return;
                            }
                            detail::setFinished(this);
                            return;
                        } else {
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_10 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_10 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                u32 res_11 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_11 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            }
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a4d74u));
                    if (detail::ptrOf(mActor) == nullptr) {
                        u32 res_12 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_12 == 0) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    } else {
                        u32 res_13 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                          detail::globalPtr(0x10487aa0u));
                        if (res_13 == 0) {
                            u32 res_14 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_14 == 0) {
                                return;
                            }
                            detail::setFinished(this);
                            return;
                        } else {
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_15 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_15 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                u32 res_16 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_16 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            }
                        }
                    }
                }
            } else {
                u32 val_17 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
                if (val_17 == 0) {
                    u32 res_18 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                    if (res_18 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                } else {
                    u32 val_19 = detail::readField<u32>(detail::globalPtr(val_17), 0x0);
                    if ((val_19 & 0x20000u) == 0u) {
                        u32 res_20 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_20 == 0) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    } else {
                        auto* gval_21 = detail::readGlobalPtr(0x10487aa4u);
                        if (gval_21 != nullptr) {
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_22 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_22 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                u32 res_23 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                                  detail::globalPtr(0x10487aa0u));
                                if (res_23 == 0) {
                                    u32 res_24 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_24 == 0) {
                                        return;
                                    }
                                    detail::setFinished(this);
                                    return;
                                } else {
                                    if (detail::ptrOf(mActor) == nullptr) {
                                        u32 res_25 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_25 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                        u32 res_26 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_26 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
                                    }
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a4d74u));
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_27 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_27 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                u32 res_28 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                                  detail::globalPtr(0x10487aa0u));
                                if (res_28 == 0) {
                                    u32 res_29 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_29 == 0) {
                                        return;
                                    }
                                    detail::setFinished(this);
                                    return;
                                } else {
                                    if (detail::ptrOf(mActor) == nullptr) {
                                        u32 res_30 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_30 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                        u32 res_31 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_31 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        detail::writeField<u8>(this, 0x18, static_cast<u8>(1u));
        botw::abi::call<void>(0x023dc5dcu, this);
        u8 val_32 = detail::readField<u8>(this, 0x18);
        if (val_32 == 0) {
            u32 res_33 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
            if (res_33 == 0) {
                return;
            }
            detail::setFinished(this);
            return;
        } else {
            u32 val_34 = detail::readField<u32>(detail::ptrOf(mActor), 0xfc);
            if (val_34 != 0) {
                auto* gval_35 = detail::readGlobalPtr(0x10487aa4u);
                if (gval_35 != nullptr) {
                    if (detail::ptrOf(mActor) == nullptr) {
                        u32 res_36 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_36 == 0) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    } else {
                        u32 res_37 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                          detail::globalPtr(0x10487aa0u));
                        if (res_37 == 0) {
                            u32 res_38 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_38 == 0) {
                                return;
                            }
                            detail::setFinished(this);
                            return;
                        } else {
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_39 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_39 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                u32 res_40 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_40 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            }
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
                    detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a4d74u));
                    if (detail::ptrOf(mActor) == nullptr) {
                        u32 res_41 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_41 == 0) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    } else {
                        u32 res_42 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                          detail::globalPtr(0x10487aa0u));
                        if (res_42 == 0) {
                            u32 res_43 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_43 == 0) {
                                return;
                            }
                            detail::setFinished(this);
                            return;
                        } else {
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_44 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_44 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                u32 res_45 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_45 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            }
                        }
                    }
                }
            } else {
                u32 val_46 = detail::readField<u32>(detail::ptrOf(mActor), 0x4fc);
                if (val_46 == 0) {
                    u32 res_47 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                    if (res_47 == 0) {
                        return;
                    }
                    detail::setFinished(this);
                    return;
                } else {
                    u32 val_48 = detail::readField<u32>(detail::globalPtr(val_46), 0x0);
                    if ((val_48 & 0x20000u) == 0u) {
                        u32 res_49 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_49 == 0) {
                            return;
                        }
                        detail::setFinished(this);
                        return;
                    } else {
                        auto* gval_50 = detail::readGlobalPtr(0x10487aa4u);
                        if (gval_50 != nullptr) {
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_51 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_51 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                u32 res_52 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                                  detail::globalPtr(0x10487aa0u));
                                if (res_52 == 0) {
                                    u32 res_53 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_53 == 0) {
                                        return;
                                    }
                                    detail::setFinished(this);
                                    return;
                                } else {
                                    if (detail::ptrOf(mActor) == nullptr) {
                                        u32 res_54 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_54 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                        u32 res_55 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_55 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
                                    }
                                }
                            }
                        } else {
                            detail::writeGlobal<u32>(0x10487aa4u, static_cast<u32>(1u));
                            detail::writeGlobal<u32>(0x10487aa0u, static_cast<u32>(0x100a4d74u));
                            if (detail::ptrOf(mActor) == nullptr) {
                                u32 res_56 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_56 == 0) {
                                    return;
                                }
                                detail::setFinished(this);
                                return;
                            } else {
                                u32 res_57 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                                                  detail::globalPtr(0x10487aa0u));
                                if (res_57 == 0) {
                                    u32 res_58 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_58 == 0) {
                                        return;
                                    }
                                    detail::setFinished(this);
                                    return;
                                } else {
                                    if (detail::ptrOf(mActor) == nullptr) {
                                        u32 res_59 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_59 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
                                    } else {
                                        botw::abi::call<void>(0x024877dcu, detail::ptrOf(mActor));
                                        u32 res_60 =
                                            botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                        if (res_60 == 0) {
                                            return;
                                        }
                                        detail::setFinished(this);
                                        return;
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

BOTW_EXPORT(0x023dc51c, &SiteBossSwordChemicalPlus::enter_);
BOTW_EXPORT(0x023dc6bc, &SiteBossSwordChemicalPlus::calc_);
BOTW_EXPORT(0x023dc7e8, &SiteBossSwordChemicalPlus::leave_);
BOTW_EXPORT(0x023dc7ec, &SiteBossSwordChemicalPlus::loadParams_);
BOTW_EXPORT(0x023dc48c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023dcab8, &SiteBossSwordChemicalPlus::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
