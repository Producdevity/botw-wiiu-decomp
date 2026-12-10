// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSoundTriggerFadeAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SoundTriggerFadeAction::loadParams_() { getDynamicParam(&mSound_d, "Sound"); }

bool SoundTriggerFadeAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490128u, 0x10492934u, 0x1029b738u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029b728u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029b718u>>(type);
}

bool SoundTriggerFadeAction::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x1046d3acu);
    u32 res_2 = botw::abi::call<u32>(0x031cb988u, gval_1);
    if (res_2 == 0) {
        if (detail::ptrOf(mActor) == nullptr) {
            auto* gval_3 = detail::readGlobalPtr(0x104722a8u);
            u32 val_4 = detail::readField<u32>(gval_3, 0x14);
            if (val_4 == 0) {
                return false;
            }
            u32 res_5 = botw::abi::call<u32>(0x0326c448u, this, val_4);
            return (res_5) != 0;
        } else {
            u32 val_6 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
            if (val_6 == 0) {
                auto* gval_7 = detail::readGlobalPtr(0x104722a8u);
                u32 val_8 = detail::readField<u32>(gval_7, 0x14);
                if (val_8 == 0) {
                    return false;
                }
                u32 res_9 = botw::abi::call<u32>(0x0326c448u, this, val_8);
                return (res_9) != 0;
            } else {
                u32 val_10 = detail::readField<u32>(detail::globalPtr(val_6), 0x44);
                if (val_10 == 0) {
                    auto* gval_11 = detail::readGlobalPtr(0x104722a8u);
                    u32 val_12 = detail::readField<u32>(gval_11, 0x14);
                    if (val_12 == 0) {
                        return false;
                    }
                    u32 res_13 = botw::abi::call<u32>(0x0326c448u, this, val_12);
                    return (res_13) != 0;
                } else {
                    u32 res_14 = botw::abi::call<u32>(0x0326c448u, this, val_10);
                    if (res_14 != 0) {
                        return (res_14) != 0;
                    }
                    auto* gval_15 = detail::readGlobalPtr(0x104722a8u);
                    u32 val_16 = detail::readField<u32>(gval_15, 0x14);
                    if (val_16 == 0) {
                        return (res_14) != 0;
                    }
                    u32 res_17 = botw::abi::call<u32>(0x0326c448u, this, val_16);
                    return (res_17) != 0;
                }
            }
        }
    } else {
        u32 res_18 = botw::abi::call<u32>(0x031f8258u, res_2);
        if (res_18 == 0) {
            if (detail::ptrOf(mActor) == nullptr) {
                auto* gval_19 = detail::readGlobalPtr(0x104722a8u);
                u32 val_20 = detail::readField<u32>(gval_19, 0x14);
                if (val_20 == 0) {
                    return false;
                }
                u32 res_21 = botw::abi::call<u32>(0x0326c448u, this, val_20);
                return (res_21) != 0;
            } else {
                u32 val_22 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
                if (val_22 == 0) {
                    auto* gval_23 = detail::readGlobalPtr(0x104722a8u);
                    u32 val_24 = detail::readField<u32>(gval_23, 0x14);
                    if (val_24 == 0) {
                        return false;
                    }
                    u32 res_25 = botw::abi::call<u32>(0x0326c448u, this, val_24);
                    return (res_25) != 0;
                } else {
                    u32 val_26 = detail::readField<u32>(detail::globalPtr(val_22), 0x44);
                    if (val_26 == 0) {
                        auto* gval_27 = detail::readGlobalPtr(0x104722a8u);
                        u32 val_28 = detail::readField<u32>(gval_27, 0x14);
                        if (val_28 == 0) {
                            return false;
                        }
                        u32 res_29 = botw::abi::call<u32>(0x0326c448u, this, val_28);
                        return (res_29) != 0;
                    } else {
                        u32 res_30 = botw::abi::call<u32>(0x0326c448u, this, val_26);
                        if (res_30 != 0) {
                            return (res_30) != 0;
                        }
                        auto* gval_31 = detail::readGlobalPtr(0x104722a8u);
                        u32 val_32 = detail::readField<u32>(gval_31, 0x14);
                        if (val_32 == 0) {
                            return (res_30) != 0;
                        }
                        u32 res_33 = botw::abi::call<u32>(0x0326c448u, this, val_32);
                        return (res_33) != 0;
                    }
                }
            }
        } else {
            u32 val_34 = detail::readField<u32>(detail::globalPtr(res_18), 0x44);
            if (val_34 == 0) {
                if (detail::ptrOf(mActor) == nullptr) {
                    auto* gval_35 = detail::readGlobalPtr(0x104722a8u);
                    u32 val_36 = detail::readField<u32>(gval_35, 0x14);
                    if (val_36 == 0) {
                        return false;
                    }
                    u32 res_37 = botw::abi::call<u32>(0x0326c448u, this, val_36);
                    return (res_37) != 0;
                } else {
                    u32 val_38 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
                    if (val_38 == 0) {
                        auto* gval_39 = detail::readGlobalPtr(0x104722a8u);
                        u32 val_40 = detail::readField<u32>(gval_39, 0x14);
                        if (val_40 == 0) {
                            return false;
                        }
                        u32 res_41 = botw::abi::call<u32>(0x0326c448u, this, val_40);
                        return (res_41) != 0;
                    } else {
                        u32 val_42 = detail::readField<u32>(detail::globalPtr(val_38), 0x44);
                        if (val_42 == 0) {
                            auto* gval_43 = detail::readGlobalPtr(0x104722a8u);
                            u32 val_44 = detail::readField<u32>(gval_43, 0x14);
                            if (val_44 == 0) {
                                return false;
                            }
                            u32 res_45 = botw::abi::call<u32>(0x0326c448u, this, val_44);
                            return (res_45) != 0;
                        } else {
                            u32 res_46 = botw::abi::call<u32>(0x0326c448u, this, val_42);
                            if (res_46 != 0) {
                                return (res_46) != 0;
                            }
                            auto* gval_47 = detail::readGlobalPtr(0x104722a8u);
                            u32 val_48 = detail::readField<u32>(gval_47, 0x14);
                            if (val_48 == 0) {
                                return (res_46) != 0;
                            }
                            u32 res_49 = botw::abi::call<u32>(0x0326c448u, this, val_48);
                            return (res_49) != 0;
                        }
                    }
                }
            } else {
                u32 res_50 = botw::abi::call<u32>(0x0326c448u, this, val_34);
                if (res_50 != 0) {
                    return (res_50) != 0;
                }
                if (detail::ptrOf(mActor) == nullptr) {
                    auto* gval_51 = detail::readGlobalPtr(0x104722a8u);
                    u32 val_52 = detail::readField<u32>(gval_51, 0x14);
                    if (val_52 == 0) {
                        return (res_50) != 0;
                    }
                    u32 res_53 = botw::abi::call<u32>(0x0326c448u, this, val_52);
                    return (res_53) != 0;
                } else {
                    u32 val_54 = detail::readField<u32>(detail::ptrOf(mActor), 0x398);
                    if (val_54 == 0) {
                        auto* gval_55 = detail::readGlobalPtr(0x104722a8u);
                        u32 val_56 = detail::readField<u32>(gval_55, 0x14);
                        if (val_56 == 0) {
                            return (res_50) != 0;
                        }
                        u32 res_57 = botw::abi::call<u32>(0x0326c448u, this, val_56);
                        return (res_57) != 0;
                    } else {
                        u32 val_58 = detail::readField<u32>(detail::globalPtr(val_54), 0x44);
                        if (val_58 == 0) {
                            auto* gval_59 = detail::readGlobalPtr(0x104722a8u);
                            u32 val_60 = detail::readField<u32>(gval_59, 0x14);
                            if (val_60 == 0) {
                                return (res_50) != 0;
                            }
                            u32 res_61 = botw::abi::call<u32>(0x0326c448u, this, val_60);
                            return (res_61) != 0;
                        } else {
                            u32 res_62 = botw::abi::call<u32>(0x0326c448u, this, val_58);
                            if (res_62 != 0) {
                                return (res_62) != 0;
                            }
                            auto* gval_63 = detail::readGlobalPtr(0x104722a8u);
                            u32 val_64 = detail::readField<u32>(gval_63, 0x14);
                            if (val_64 == 0) {
                                return (res_62) != 0;
                            }
                            u32 res_65 = botw::abi::call<u32>(0x0326c448u, this, val_64);
                            return (res_65) != 0;
                        }
                    }
                }
            }
        }
    }
}

BOTW_EXPORT(0x0326c538, &SoundTriggerFadeAction::oneShot_);
BOTW_EXPORT(0x0326c3f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326c608, &SoundTriggerFadeAction::loadParams_);
BOTW_EXPORT(0x0326d0e4, &SoundTriggerFadeAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
