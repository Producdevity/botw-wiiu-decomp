// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrabAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GrabAttack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891fcu, 0x10489200u, 0x100668fcu>,
        sead::RuntimeTypeInfo::TypeNode<0x104891ecu, 0x104891f0u, 0x100668ecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100668dcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100668ccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100668bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100668acu>>(type);
}

void GrabAttack::loadParams_() {
    botw::abi::call<void>(0x02266eb0u, this);
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAtRigidBodyName_s, "AtRigidBodyName");
}

void GrabAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02268638u, this);
    detail::writeField<u8>(this, 0x38, static_cast<u8>(0u));
    botw::abi::call<void>(0x02266cc4u, this, params);
}

void GrabAttack::calc_() {
    botw::GuestCString key_1_cs("");
    botw::GuestLocal<sead::SafeString> key_1(key_1_cs.cstr());
    u32 res_2 = botw::abi::call<u32>(0x02953430u, detail::ptrOf(mActor), key_1.ptr(), 0u, 0u);
    if (res_2 == 0) {
        u32 res_3 = botw::abi::call<u32>(0x02953484u, detail::ptrOf(mActor), 0u, 0u, 0u);
        if (res_3 == 0) {
            botw::abi::call<void>(0x02266d04u, this);
            u32 res_5 = detail::vcallAt<u32>(this, 0xc, 0x10c);
            if (res_5 == 0) {
                u32 res_6 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                if (res_6 == 0) {
                    return;
                }
                u8 val_7 = detail::readField<u8>(this, 0x38);
                if (val_7 == 0) {
                    return;
                }
                u32 res_8 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                auto* gval_9 = detail::readGlobalPtr(0x10485cd8u);
                if (gval_9 != nullptr) {
                    if (res_8 == 0) {
                        return;
                    }
                    u32 res_10 = detail::vcallAt<u32>(detail::globalPtr(res_8), 0xe8, 0xc,
                                                      detail::globalPtr(0x10485cdcu));
                    if (res_10 == 0) {
                        return;
                    }
                    if (res_8 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0378a374u, res_8, 0u);
                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                    return;
                } else {
                    detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                    if (res_8 == 0) {
                        return;
                    }
                    u32 res_11 = detail::vcallAt<u32>(detail::globalPtr(res_8), 0xe8, 0xc,
                                                      detail::globalPtr(0x10485cdcu));
                    if (res_11 == 0) {
                        return;
                    }
                    if (res_8 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0378a374u, res_8, 0u);
                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                    return;
                }
            } else {
                u32 res_12 = detail::vcallAt<u32>(this, 0xc, 0x114);
                if (res_12 == 0) {
                    u32 res_13 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                    if (res_13 == 0) {
                        return;
                    }
                    u8 val_14 = detail::readField<u8>(this, 0x38);
                    if (val_14 == 0) {
                        return;
                    }
                    u32 res_15 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                    auto* gval_16 = detail::readGlobalPtr(0x10485cd8u);
                    if (gval_16 != nullptr) {
                        if (res_15 == 0) {
                            return;
                        }
                        u32 res_17 = detail::vcallAt<u32>(detail::globalPtr(res_15), 0xe8, 0xc,
                                                          detail::globalPtr(0x10485cdcu));
                        if (res_17 == 0) {
                            return;
                        }
                        if (res_15 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x0378a374u, res_15, 0u);
                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                        return;
                    } else {
                        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                        if (res_15 == 0) {
                            return;
                        }
                        u32 res_18 = detail::vcallAt<u32>(detail::globalPtr(res_15), 0xe8, 0xc,
                                                          detail::globalPtr(0x10485cdcu));
                        if (res_18 == 0) {
                            return;
                        }
                        if (res_15 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x0378a374u, res_15, 0u);
                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                        return;
                    }
                } else {
                    u32 res_19 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                    auto* gval_20 = detail::readGlobalPtr(0x10485cd8u);
                    if (gval_20 != nullptr) {
                        if (res_19 == 0) {
                            u32 res_21 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_21 == 0) {
                                return;
                            }
                            u8 val_22 = detail::readField<u8>(this, 0x38);
                            if (val_22 == 0) {
                                return;
                            }
                            u32 res_23 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                            auto* gval_24 = detail::readGlobalPtr(0x10485cd8u);
                            if (gval_24 != nullptr) {
                                if (res_23 == 0) {
                                    return;
                                }
                                u32 res_25 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_23), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_25 == 0) {
                                    return;
                                }
                                if (res_23 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_23, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            } else {
                                detail::writeGlobal<u32>(0x10485cdcu,
                                                         static_cast<u32>(0x10066974u));
                                detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                if (res_23 == 0) {
                                    return;
                                }
                                u32 res_26 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_23), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_26 == 0) {
                                    return;
                                }
                                if (res_23 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_23, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            }
                        } else {
                            u32 res_27 = detail::vcallAt<u32>(detail::globalPtr(res_19), 0xe8, 0xc,
                                                              detail::globalPtr(0x10485cdcu));
                            if (res_27 == 0) {
                                u32 res_28 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_28 == 0) {
                                    return;
                                }
                                u8 val_29 = detail::readField<u8>(this, 0x38);
                                if (val_29 == 0) {
                                    return;
                                }
                                u32 res_30 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_31 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_31 != nullptr) {
                                    if (res_30 == 0) {
                                        return;
                                    }
                                    u32 res_32 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_30), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_32 == 0) {
                                        return;
                                    }
                                    if (res_30 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_30, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_30 == 0) {
                                        return;
                                    }
                                    u32 res_33 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_30), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_33 == 0) {
                                        return;
                                    }
                                    if (res_30 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_30, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                }
                            } else {
                                if (res_19 == 0) {
                                    u32 res_34 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_34 == 0) {
                                        return;
                                    }
                                    u8 val_35 = detail::readField<u8>(this, 0x38);
                                    if (val_35 == 0) {
                                        return;
                                    }
                                    u32 res_36 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_37 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_37 != nullptr) {
                                        if (res_36 == 0) {
                                            return;
                                        }
                                        u32 res_38 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_36), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_38 == 0) {
                                            return;
                                        }
                                        if (res_36 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_36, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_36 == 0) {
                                            return;
                                        }
                                        u32 res_39 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_36), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_39 == 0) {
                                            return;
                                        }
                                        if (res_36 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_36, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    botw::abi::call<void>(0x02951a88u, res_19);
                                    detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                    u32 res_40 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_40 == 0) {
                                        return;
                                    }
                                    u8 val_41 = detail::readField<u8>(this, 0x38);
                                    if (val_41 == 0) {
                                        return;
                                    }
                                    u32 res_42 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_43 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_43 != nullptr) {
                                        if (res_42 == 0) {
                                            return;
                                        }
                                        u32 res_44 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_42), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_44 == 0) {
                                            return;
                                        }
                                        if (res_42 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_42, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_42 == 0) {
                                            return;
                                        }
                                        u32 res_45 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_42), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_45 == 0) {
                                            return;
                                        }
                                        if (res_42 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_42, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                        if (res_19 == 0) {
                            u32 res_46 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_46 == 0) {
                                return;
                            }
                            u8 val_47 = detail::readField<u8>(this, 0x38);
                            if (val_47 == 0) {
                                return;
                            }
                            u32 res_48 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                            auto* gval_49 = detail::readGlobalPtr(0x10485cd8u);
                            if (gval_49 != nullptr) {
                                if (res_48 == 0) {
                                    return;
                                }
                                u32 res_50 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_48), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_50 == 0) {
                                    return;
                                }
                                if (res_48 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_48, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            } else {
                                detail::writeGlobal<u32>(0x10485cdcu,
                                                         static_cast<u32>(0x10066974u));
                                detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                if (res_48 == 0) {
                                    return;
                                }
                                u32 res_51 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_48), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_51 == 0) {
                                    return;
                                }
                                if (res_48 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_48, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            }
                        } else {
                            u32 res_52 = detail::vcallAt<u32>(detail::globalPtr(res_19), 0xe8, 0xc,
                                                              detail::globalPtr(0x10485cdcu));
                            if (res_52 == 0) {
                                u32 res_53 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_53 == 0) {
                                    return;
                                }
                                u8 val_54 = detail::readField<u8>(this, 0x38);
                                if (val_54 == 0) {
                                    return;
                                }
                                u32 res_55 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_56 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_56 != nullptr) {
                                    if (res_55 == 0) {
                                        return;
                                    }
                                    u32 res_57 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_55), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_57 == 0) {
                                        return;
                                    }
                                    if (res_55 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_55, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_55 == 0) {
                                        return;
                                    }
                                    u32 res_58 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_55), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_58 == 0) {
                                        return;
                                    }
                                    if (res_55 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_55, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                }
                            } else {
                                if (res_19 == 0) {
                                    u32 res_59 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_59 == 0) {
                                        return;
                                    }
                                    u8 val_60 = detail::readField<u8>(this, 0x38);
                                    if (val_60 == 0) {
                                        return;
                                    }
                                    u32 res_61 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_62 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_62 != nullptr) {
                                        if (res_61 == 0) {
                                            return;
                                        }
                                        u32 res_63 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_61), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_63 == 0) {
                                            return;
                                        }
                                        if (res_61 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_61, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_61 == 0) {
                                            return;
                                        }
                                        u32 res_64 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_61), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_64 == 0) {
                                            return;
                                        }
                                        if (res_61 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_61, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    botw::abi::call<void>(0x02951a88u, res_19);
                                    detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                    u32 res_65 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_65 == 0) {
                                        return;
                                    }
                                    u8 val_66 = detail::readField<u8>(this, 0x38);
                                    if (val_66 == 0) {
                                        return;
                                    }
                                    u32 res_67 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_68 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_68 != nullptr) {
                                        if (res_67 == 0) {
                                            return;
                                        }
                                        u32 res_69 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_67), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_69 == 0) {
                                            return;
                                        }
                                        if (res_67 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_67, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_67 == 0) {
                                            return;
                                        }
                                        u32 res_70 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_67), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_70 == 0) {
                                            return;
                                        }
                                        if (res_67 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_67, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else {
            botw::abi::call<void>(0x02268858u, this);
            botw::abi::call<void>(0x02266d04u, this);
            u32 res_72 = detail::vcallAt<u32>(this, 0xc, 0x10c);
            if (res_72 == 0) {
                u32 res_73 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                if (res_73 == 0) {
                    return;
                }
                u8 val_74 = detail::readField<u8>(this, 0x38);
                if (val_74 == 0) {
                    return;
                }
                u32 res_75 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                auto* gval_76 = detail::readGlobalPtr(0x10485cd8u);
                if (gval_76 != nullptr) {
                    if (res_75 == 0) {
                        return;
                    }
                    u32 res_77 = detail::vcallAt<u32>(detail::globalPtr(res_75), 0xe8, 0xc,
                                                      detail::globalPtr(0x10485cdcu));
                    if (res_77 == 0) {
                        return;
                    }
                    if (res_75 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0378a374u, res_75, 0u);
                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                    return;
                } else {
                    detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                    if (res_75 == 0) {
                        return;
                    }
                    u32 res_78 = detail::vcallAt<u32>(detail::globalPtr(res_75), 0xe8, 0xc,
                                                      detail::globalPtr(0x10485cdcu));
                    if (res_78 == 0) {
                        return;
                    }
                    if (res_75 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0378a374u, res_75, 0u);
                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                    return;
                }
            } else {
                u32 res_79 = detail::vcallAt<u32>(this, 0xc, 0x114);
                if (res_79 == 0) {
                    u32 res_80 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                    if (res_80 == 0) {
                        return;
                    }
                    u8 val_81 = detail::readField<u8>(this, 0x38);
                    if (val_81 == 0) {
                        return;
                    }
                    u32 res_82 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                    auto* gval_83 = detail::readGlobalPtr(0x10485cd8u);
                    if (gval_83 != nullptr) {
                        if (res_82 == 0) {
                            return;
                        }
                        u32 res_84 = detail::vcallAt<u32>(detail::globalPtr(res_82), 0xe8, 0xc,
                                                          detail::globalPtr(0x10485cdcu));
                        if (res_84 == 0) {
                            return;
                        }
                        if (res_82 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x0378a374u, res_82, 0u);
                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                        return;
                    } else {
                        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                        if (res_82 == 0) {
                            return;
                        }
                        u32 res_85 = detail::vcallAt<u32>(detail::globalPtr(res_82), 0xe8, 0xc,
                                                          detail::globalPtr(0x10485cdcu));
                        if (res_85 == 0) {
                            return;
                        }
                        if (res_82 == 0) {
                            return;
                        }
                        botw::abi::call<void>(0x0378a374u, res_82, 0u);
                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                        return;
                    }
                } else {
                    u32 res_86 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                    auto* gval_87 = detail::readGlobalPtr(0x10485cd8u);
                    if (gval_87 != nullptr) {
                        if (res_86 == 0) {
                            u32 res_88 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_88 == 0) {
                                return;
                            }
                            u8 val_89 = detail::readField<u8>(this, 0x38);
                            if (val_89 == 0) {
                                return;
                            }
                            u32 res_90 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                            auto* gval_91 = detail::readGlobalPtr(0x10485cd8u);
                            if (gval_91 != nullptr) {
                                if (res_90 == 0) {
                                    return;
                                }
                                u32 res_92 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_90), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_92 == 0) {
                                    return;
                                }
                                if (res_90 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_90, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            } else {
                                detail::writeGlobal<u32>(0x10485cdcu,
                                                         static_cast<u32>(0x10066974u));
                                detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                if (res_90 == 0) {
                                    return;
                                }
                                u32 res_93 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_90), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_93 == 0) {
                                    return;
                                }
                                if (res_90 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_90, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            }
                        } else {
                            u32 res_94 = detail::vcallAt<u32>(detail::globalPtr(res_86), 0xe8, 0xc,
                                                              detail::globalPtr(0x10485cdcu));
                            if (res_94 == 0) {
                                u32 res_95 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_95 == 0) {
                                    return;
                                }
                                u8 val_96 = detail::readField<u8>(this, 0x38);
                                if (val_96 == 0) {
                                    return;
                                }
                                u32 res_97 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_98 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_98 != nullptr) {
                                    if (res_97 == 0) {
                                        return;
                                    }
                                    u32 res_99 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_97), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_99 == 0) {
                                        return;
                                    }
                                    if (res_97 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_97, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_97 == 0) {
                                        return;
                                    }
                                    u32 res_100 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_97), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_100 == 0) {
                                        return;
                                    }
                                    if (res_97 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_97, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                }
                            } else {
                                if (res_86 == 0) {
                                    u32 res_101 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_101 == 0) {
                                        return;
                                    }
                                    u8 val_102 = detail::readField<u8>(this, 0x38);
                                    if (val_102 == 0) {
                                        return;
                                    }
                                    u32 res_103 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_104 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_104 != nullptr) {
                                        if (res_103 == 0) {
                                            return;
                                        }
                                        u32 res_105 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_103), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_105 == 0) {
                                            return;
                                        }
                                        if (res_103 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_103, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_103 == 0) {
                                            return;
                                        }
                                        u32 res_106 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_103), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_106 == 0) {
                                            return;
                                        }
                                        if (res_103 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_103, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    botw::abi::call<void>(0x02951a88u, res_86);
                                    detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                    u32 res_107 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_107 == 0) {
                                        return;
                                    }
                                    u8 val_108 = detail::readField<u8>(this, 0x38);
                                    if (val_108 == 0) {
                                        return;
                                    }
                                    u32 res_109 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_110 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_110 != nullptr) {
                                        if (res_109 == 0) {
                                            return;
                                        }
                                        u32 res_111 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_109), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_111 == 0) {
                                            return;
                                        }
                                        if (res_109 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_109, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_109 == 0) {
                                            return;
                                        }
                                        u32 res_112 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_109), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_112 == 0) {
                                            return;
                                        }
                                        if (res_109 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_109, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    }
                                }
                            }
                        }
                    } else {
                        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                        if (res_86 == 0) {
                            u32 res_113 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_113 == 0) {
                                return;
                            }
                            u8 val_114 = detail::readField<u8>(this, 0x38);
                            if (val_114 == 0) {
                                return;
                            }
                            u32 res_115 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                            auto* gval_116 = detail::readGlobalPtr(0x10485cd8u);
                            if (gval_116 != nullptr) {
                                if (res_115 == 0) {
                                    return;
                                }
                                u32 res_117 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_115), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_117 == 0) {
                                    return;
                                }
                                if (res_115 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_115, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            } else {
                                detail::writeGlobal<u32>(0x10485cdcu,
                                                         static_cast<u32>(0x10066974u));
                                detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                if (res_115 == 0) {
                                    return;
                                }
                                u32 res_118 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_115), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_118 == 0) {
                                    return;
                                }
                                if (res_115 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_115, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            }
                        } else {
                            u32 res_119 = detail::vcallAt<u32>(detail::globalPtr(res_86), 0xe8, 0xc,
                                                               detail::globalPtr(0x10485cdcu));
                            if (res_119 == 0) {
                                u32 res_120 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_120 == 0) {
                                    return;
                                }
                                u8 val_121 = detail::readField<u8>(this, 0x38);
                                if (val_121 == 0) {
                                    return;
                                }
                                u32 res_122 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_123 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_123 != nullptr) {
                                    if (res_122 == 0) {
                                        return;
                                    }
                                    u32 res_124 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_122), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_124 == 0) {
                                        return;
                                    }
                                    if (res_122 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_122, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_122 == 0) {
                                        return;
                                    }
                                    u32 res_125 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_122), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_125 == 0) {
                                        return;
                                    }
                                    if (res_122 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_122, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                }
                            } else {
                                if (res_86 == 0) {
                                    u32 res_126 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_126 == 0) {
                                        return;
                                    }
                                    u8 val_127 = detail::readField<u8>(this, 0x38);
                                    if (val_127 == 0) {
                                        return;
                                    }
                                    u32 res_128 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_129 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_129 != nullptr) {
                                        if (res_128 == 0) {
                                            return;
                                        }
                                        u32 res_130 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_128), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_130 == 0) {
                                            return;
                                        }
                                        if (res_128 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_128, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_128 == 0) {
                                            return;
                                        }
                                        u32 res_131 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_128), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_131 == 0) {
                                            return;
                                        }
                                        if (res_128 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_128, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    }
                                } else {
                                    botw::abi::call<void>(0x02951a88u, res_86);
                                    detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                    u32 res_132 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                    if (res_132 == 0) {
                                        return;
                                    }
                                    u8 val_133 = detail::readField<u8>(this, 0x38);
                                    if (val_133 == 0) {
                                        return;
                                    }
                                    u32 res_134 =
                                        botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                    auto* gval_135 = detail::readGlobalPtr(0x10485cd8u);
                                    if (gval_135 != nullptr) {
                                        if (res_134 == 0) {
                                            return;
                                        }
                                        u32 res_136 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_134), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_136 == 0) {
                                            return;
                                        }
                                        if (res_134 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_134, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
                                        return;
                                    } else {
                                        detail::writeGlobal<u32>(0x10485cdcu,
                                                                 static_cast<u32>(0x10066974u));
                                        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                        if (res_134 == 0) {
                                            return;
                                        }
                                        u32 res_137 = detail::vcallAt<u32>(
                                            detail::globalPtr(res_134), 0xe8, 0xc,
                                            detail::globalPtr(0x10485cdcu));
                                        if (res_137 == 0) {
                                            return;
                                        }
                                        if (res_134 == 0) {
                                            return;
                                        }
                                        botw::abi::call<void>(0x0378a374u, res_134, 0u);
                                        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor),
                                                              0x0u);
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
        botw::GuestCString key_138_cs("");
        botw::GuestLocal<sead::SafeString> key_138(key_138_cs.cstr());
        botw::abi::call<void>(0x02268720u, this, key_138.ptr());
        botw::abi::call<void>(0x02266d04u, this);
        u32 res_140 = detail::vcallAt<u32>(this, 0xc, 0x10c);
        if (res_140 == 0) {
            u32 res_141 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
            if (res_141 == 0) {
                return;
            }
            u8 val_142 = detail::readField<u8>(this, 0x38);
            if (val_142 == 0) {
                return;
            }
            u32 res_143 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
            auto* gval_144 = detail::readGlobalPtr(0x10485cd8u);
            if (gval_144 != nullptr) {
                if (res_143 == 0) {
                    return;
                }
                u32 res_145 = detail::vcallAt<u32>(detail::globalPtr(res_143), 0xe8, 0xc,
                                                   detail::globalPtr(0x10485cdcu));
                if (res_145 == 0) {
                    return;
                }
                if (res_143 == 0) {
                    return;
                }
                botw::abi::call<void>(0x0378a374u, res_143, 0u);
                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                return;
            } else {
                detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                if (res_143 == 0) {
                    return;
                }
                u32 res_146 = detail::vcallAt<u32>(detail::globalPtr(res_143), 0xe8, 0xc,
                                                   detail::globalPtr(0x10485cdcu));
                if (res_146 == 0) {
                    return;
                }
                if (res_143 == 0) {
                    return;
                }
                botw::abi::call<void>(0x0378a374u, res_143, 0u);
                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                return;
            }
        } else {
            u32 res_147 = detail::vcallAt<u32>(this, 0xc, 0x114);
            if (res_147 == 0) {
                u32 res_148 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                if (res_148 == 0) {
                    return;
                }
                u8 val_149 = detail::readField<u8>(this, 0x38);
                if (val_149 == 0) {
                    return;
                }
                u32 res_150 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                auto* gval_151 = detail::readGlobalPtr(0x10485cd8u);
                if (gval_151 != nullptr) {
                    if (res_150 == 0) {
                        return;
                    }
                    u32 res_152 = detail::vcallAt<u32>(detail::globalPtr(res_150), 0xe8, 0xc,
                                                       detail::globalPtr(0x10485cdcu));
                    if (res_152 == 0) {
                        return;
                    }
                    if (res_150 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0378a374u, res_150, 0u);
                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                    return;
                } else {
                    detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                    if (res_150 == 0) {
                        return;
                    }
                    u32 res_153 = detail::vcallAt<u32>(detail::globalPtr(res_150), 0xe8, 0xc,
                                                       detail::globalPtr(0x10485cdcu));
                    if (res_153 == 0) {
                        return;
                    }
                    if (res_150 == 0) {
                        return;
                    }
                    botw::abi::call<void>(0x0378a374u, res_150, 0u);
                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                    return;
                }
            } else {
                u32 res_154 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                auto* gval_155 = detail::readGlobalPtr(0x10485cd8u);
                if (gval_155 != nullptr) {
                    if (res_154 == 0) {
                        u32 res_156 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_156 == 0) {
                            return;
                        }
                        u8 val_157 = detail::readField<u8>(this, 0x38);
                        if (val_157 == 0) {
                            return;
                        }
                        u32 res_158 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                        auto* gval_159 = detail::readGlobalPtr(0x10485cd8u);
                        if (gval_159 != nullptr) {
                            if (res_158 == 0) {
                                return;
                            }
                            u32 res_160 = detail::vcallAt<u32>(detail::globalPtr(res_158), 0xe8,
                                                               0xc, detail::globalPtr(0x10485cdcu));
                            if (res_160 == 0) {
                                return;
                            }
                            if (res_158 == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x0378a374u, res_158, 0u);
                            botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                            return;
                        } else {
                            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                            if (res_158 == 0) {
                                return;
                            }
                            u32 res_161 = detail::vcallAt<u32>(detail::globalPtr(res_158), 0xe8,
                                                               0xc, detail::globalPtr(0x10485cdcu));
                            if (res_161 == 0) {
                                return;
                            }
                            if (res_158 == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x0378a374u, res_158, 0u);
                            botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                            return;
                        }
                    } else {
                        u32 res_162 = detail::vcallAt<u32>(detail::globalPtr(res_154), 0xe8, 0xc,
                                                           detail::globalPtr(0x10485cdcu));
                        if (res_162 == 0) {
                            u32 res_163 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_163 == 0) {
                                return;
                            }
                            u8 val_164 = detail::readField<u8>(this, 0x38);
                            if (val_164 == 0) {
                                return;
                            }
                            u32 res_165 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                            auto* gval_166 = detail::readGlobalPtr(0x10485cd8u);
                            if (gval_166 != nullptr) {
                                if (res_165 == 0) {
                                    return;
                                }
                                u32 res_167 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_165), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_167 == 0) {
                                    return;
                                }
                                if (res_165 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_165, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            } else {
                                detail::writeGlobal<u32>(0x10485cdcu,
                                                         static_cast<u32>(0x10066974u));
                                detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                if (res_165 == 0) {
                                    return;
                                }
                                u32 res_168 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_165), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_168 == 0) {
                                    return;
                                }
                                if (res_165 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_165, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            }
                        } else {
                            if (res_154 == 0) {
                                u32 res_169 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_169 == 0) {
                                    return;
                                }
                                u8 val_170 = detail::readField<u8>(this, 0x38);
                                if (val_170 == 0) {
                                    return;
                                }
                                u32 res_171 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_172 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_172 != nullptr) {
                                    if (res_171 == 0) {
                                        return;
                                    }
                                    u32 res_173 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_171), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_173 == 0) {
                                        return;
                                    }
                                    if (res_171 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_171, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_171 == 0) {
                                        return;
                                    }
                                    u32 res_174 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_171), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_174 == 0) {
                                        return;
                                    }
                                    if (res_171 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_171, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                }
                            } else {
                                botw::abi::call<void>(0x02951a88u, res_154);
                                detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                u32 res_175 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_175 == 0) {
                                    return;
                                }
                                u8 val_176 = detail::readField<u8>(this, 0x38);
                                if (val_176 == 0) {
                                    return;
                                }
                                u32 res_177 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_178 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_178 != nullptr) {
                                    if (res_177 == 0) {
                                        return;
                                    }
                                    u32 res_179 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_177), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_179 == 0) {
                                        return;
                                    }
                                    if (res_177 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_177, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_177 == 0) {
                                        return;
                                    }
                                    u32 res_180 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_177), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_180 == 0) {
                                        return;
                                    }
                                    if (res_177 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_177, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                }
                            }
                        }
                    }
                } else {
                    detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                    if (res_154 == 0) {
                        u32 res_181 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                        if (res_181 == 0) {
                            return;
                        }
                        u8 val_182 = detail::readField<u8>(this, 0x38);
                        if (val_182 == 0) {
                            return;
                        }
                        u32 res_183 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                        auto* gval_184 = detail::readGlobalPtr(0x10485cd8u);
                        if (gval_184 != nullptr) {
                            if (res_183 == 0) {
                                return;
                            }
                            u32 res_185 = detail::vcallAt<u32>(detail::globalPtr(res_183), 0xe8,
                                                               0xc, detail::globalPtr(0x10485cdcu));
                            if (res_185 == 0) {
                                return;
                            }
                            if (res_183 == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x0378a374u, res_183, 0u);
                            botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                            return;
                        } else {
                            detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
                            detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                            if (res_183 == 0) {
                                return;
                            }
                            u32 res_186 = detail::vcallAt<u32>(detail::globalPtr(res_183), 0xe8,
                                                               0xc, detail::globalPtr(0x10485cdcu));
                            if (res_186 == 0) {
                                return;
                            }
                            if (res_183 == 0) {
                                return;
                            }
                            botw::abi::call<void>(0x0378a374u, res_183, 0u);
                            botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                            return;
                        }
                    } else {
                        u32 res_187 = detail::vcallAt<u32>(detail::globalPtr(res_154), 0xe8, 0xc,
                                                           detail::globalPtr(0x10485cdcu));
                        if (res_187 == 0) {
                            u32 res_188 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                            if (res_188 == 0) {
                                return;
                            }
                            u8 val_189 = detail::readField<u8>(this, 0x38);
                            if (val_189 == 0) {
                                return;
                            }
                            u32 res_190 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                            auto* gval_191 = detail::readGlobalPtr(0x10485cd8u);
                            if (gval_191 != nullptr) {
                                if (res_190 == 0) {
                                    return;
                                }
                                u32 res_192 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_190), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_192 == 0) {
                                    return;
                                }
                                if (res_190 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_190, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            } else {
                                detail::writeGlobal<u32>(0x10485cdcu,
                                                         static_cast<u32>(0x10066974u));
                                detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                if (res_190 == 0) {
                                    return;
                                }
                                u32 res_193 =
                                    detail::vcallAt<u32>(detail::globalPtr(res_190), 0xe8, 0xc,
                                                         detail::globalPtr(0x10485cdcu));
                                if (res_193 == 0) {
                                    return;
                                }
                                if (res_190 == 0) {
                                    return;
                                }
                                botw::abi::call<void>(0x0378a374u, res_190, 0u);
                                botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                return;
                            }
                        } else {
                            if (res_154 == 0) {
                                u32 res_194 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_194 == 0) {
                                    return;
                                }
                                u8 val_195 = detail::readField<u8>(this, 0x38);
                                if (val_195 == 0) {
                                    return;
                                }
                                u32 res_196 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_197 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_197 != nullptr) {
                                    if (res_196 == 0) {
                                        return;
                                    }
                                    u32 res_198 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_196), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_198 == 0) {
                                        return;
                                    }
                                    if (res_196 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_196, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_196 == 0) {
                                        return;
                                    }
                                    u32 res_199 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_196), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_199 == 0) {
                                        return;
                                    }
                                    if (res_196 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_196, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                }
                            } else {
                                botw::abi::call<void>(0x02951a88u, res_154);
                                detail::writeField<u8>(this, 0x38, static_cast<u8>(1u));
                                u32 res_200 = botw::abi::call<u32>(0x03794838u, this, 0u, 0u);
                                if (res_200 == 0) {
                                    return;
                                }
                                u8 val_201 = detail::readField<u8>(this, 0x38);
                                if (val_201 == 0) {
                                    return;
                                }
                                u32 res_202 =
                                    botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
                                auto* gval_203 = detail::readGlobalPtr(0x10485cd8u);
                                if (gval_203 != nullptr) {
                                    if (res_202 == 0) {
                                        return;
                                    }
                                    u32 res_204 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_202), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_204 == 0) {
                                        return;
                                    }
                                    if (res_202 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_202, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
                                    return;
                                } else {
                                    detail::writeGlobal<u32>(0x10485cdcu,
                                                             static_cast<u32>(0x10066974u));
                                    detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
                                    if (res_202 == 0) {
                                        return;
                                    }
                                    u32 res_205 =
                                        detail::vcallAt<u32>(detail::globalPtr(res_202), 0xe8, 0xc,
                                                             detail::globalPtr(0x10485cdcu));
                                    if (res_205 == 0) {
                                        return;
                                    }
                                    if (res_202 == 0) {
                                        return;
                                    }
                                    botw::abi::call<void>(0x0378a374u, res_202, 0u);
                                    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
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

void GrabAttack::leave_() {
    botw::abi::call<void>(0x02268af4u, this);
    u32 res_1 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
    auto* gval_2 = detail::readGlobalPtr(0x10485cd8u);
    if (gval_2 != nullptr) {
        if (res_1 == 0) {
            botw::abi::call<void>(0x02266eacu, this, detail::globalPtr(0x10485cdcu));
            return;
        }
        u32 res_3 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                         detail::globalPtr(0x10485cdcu));
        if (res_3 == 0) {
            botw::abi::call<void>(0x02266eacu, this);
            return;
        }
        if (res_1 == 0) {
            botw::abi::call<void>(0x02266eacu, this);
            return;
        }
        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
        botw::abi::call<void>(0x02266eacu, this);
        return;
    } else {
        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x10066974u));
        if (res_1 == 0) {
            botw::abi::call<void>(0x02266eacu, this, detail::globalPtr(0x10485cdcu));
            return;
        }
        u32 res_4 = detail::vcallAt<u32>(detail::globalPtr(res_1), 0xe8, 0xc,
                                         detail::globalPtr(0x10485cdcu));
        if (res_4 == 0) {
            botw::abi::call<void>(0x02266eacu, this);
            return;
        }
        if (res_1 == 0) {
            botw::abi::call<void>(0x02266eacu, this);
            return;
        }
        botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
        botw::abi::call<void>(0x02266eacu, this);
        return;
    }
}

BOTW_EXPORT(0x022686d4, &GrabAttack::enter_);
BOTW_EXPORT(0x022688e4, &GrabAttack::calc_);
BOTW_EXPORT(0x02268b7c, &GrabAttack::leave_);
BOTW_EXPORT(0x02268c28, &GrabAttack::loadParams_);
BOTW_EXPORT(0x022685e4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022690fc, &GrabAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
