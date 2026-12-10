// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkBeastGanonMessageDialogCtrl.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkBeastGanonMessageDialogCtrl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889a0u, 0x104889a4u, 0x1004f4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488990u, 0x10488994u, 0x1004f4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004f490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004f480u>>(type);
}

bool ForkBeastGanonMessageDialogCtrl::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021f6398u, this, heap);
}
void ForkBeastGanonMessageDialogCtrl::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x021f64ecu, this, params);
}

void ForkBeastGanonMessageDialogCtrl::loadParams_() {
    botw::abi::call<void>(0x021f6598u, this);
    getAITreeVariable(&mGanonBeastVoiceSequenceCount_a, "GanonBeastVoiceSequenceCount");
    getAITreeVariable(&mInBeastGanonVoiceSequence_a, "InBeastGanonVoiceSequence");
}

void ForkBeastGanonMessageDialogCtrl::calc_() {
    botw::abi::call<void>(0x021f64fcu, this);
    void* ptr_1 = detail::readPtr(this, 0x14);
    auto* gval_2 = detail::readGlobalPtr(0x10488980u);
    u32 val_3 = detail::readField<u32>(ptr_1, 0x0);
    if (gval_2 != nullptr) {
        if (val_3 == 0) {
            if (0u == 0) {
                u32 res_4 =
                    botw::abi::call<u32>(0x02b572acu, nullptr, detail::globalPtr(0x10488984u));
                if (res_4 != 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                u32 val_5 =
                    detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                if (static_cast<s32>(val_5) > 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                       static_cast<u8>(0u));
                return;
            } else {
                u32 res_6 = botw::abi::call<u32>(0x02b572acu, 4u, detail::globalPtr(0x10488984u));
                if (res_6 != 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                u32 val_7 =
                    detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                if (static_cast<s32>(val_7) > 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                       static_cast<u8>(0u));
                return;
            }
        } else {
            u32 res_8 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                             detail::globalPtr(0x10488984u));
            if (res_8 != 0) {
                if (val_3 == 0) {
                    u32 res_9 = botw::abi::call<u32>(0x02b572acu, val_3);
                    if (res_9 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_10 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_10) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                } else {
                    u32 res_11 = botw::abi::call<u32>(0x02b572acu, (val_3 + 4u));
                    if (res_11 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_12 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_12) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                }
            } else {
                if (0u == 0) {
                    u32 res_13 = botw::abi::call<u32>(0x02b572acu, nullptr);
                    if (res_13 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_14 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_14) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                } else {
                    u32 res_15 = botw::abi::call<u32>(0x02b572acu, 4u);
                    if (res_15 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_16 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_16) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10488980u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488984u, static_cast<u32>(0x1004f4c0u));
        if (val_3 == 0) {
            if (0u == 0) {
                u32 res_17 =
                    botw::abi::call<u32>(0x02b572acu, nullptr, detail::globalPtr(0x10488984u));
                if (res_17 != 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                u32 val_18 =
                    detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                if (static_cast<s32>(val_18) > 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                       static_cast<u8>(0u));
                return;
            } else {
                u32 res_19 = botw::abi::call<u32>(0x02b572acu, 4u, detail::globalPtr(0x10488984u));
                if (res_19 != 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                u32 val_20 =
                    detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                if (static_cast<s32>(val_20) > 0) {
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(1u));
                    return;
                }
                detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                       static_cast<u8>(0u));
                return;
            }
        } else {
            u32 res_21 = detail::vcallAt<u32>(detail::globalPtr(val_3), 0x0, 0xc,
                                              detail::globalPtr(0x10488984u));
            if (res_21 != 0) {
                if (val_3 == 0) {
                    u32 res_22 = botw::abi::call<u32>(0x02b572acu, val_3);
                    if (res_22 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_23 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_23) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                } else {
                    u32 res_24 = botw::abi::call<u32>(0x02b572acu, (val_3 + 4u));
                    if (res_24 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_25 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_25) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                }
            } else {
                if (0u == 0) {
                    u32 res_26 = botw::abi::call<u32>(0x02b572acu, nullptr);
                    if (res_26 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_27 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_27) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                } else {
                    u32 res_28 = botw::abi::call<u32>(0x02b572acu, 4u);
                    if (res_28 != 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    u32 val_29 =
                        detail::readField<u32>(detail::ptrOf(mGanonBeastVoiceSequenceCount_a), 0x0);
                    if (static_cast<s32>(val_29) > 0) {
                        detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                               static_cast<u8>(1u));
                        return;
                    }
                    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0,
                                           static_cast<u8>(0u));
                    return;
                }
            }
        }
    }
}

void ForkBeastGanonMessageDialogCtrl::leave_() {
    botw::abi::call<void>(0x021f6594u, this);
    detail::writeField<u8>(detail::ptrOf(mInBeastGanonVoiceSequence_a), 0x0, static_cast<u8>(0u));
}

BOTW_EXPORT(0x021f7168, &ForkBeastGanonMessageDialogCtrl::calc_);
BOTW_EXPORT(0x021f7238, &ForkBeastGanonMessageDialogCtrl::leave_);
BOTW_EXPORT(0x021f7270, &ForkBeastGanonMessageDialogCtrl::loadParams_);
BOTW_EXPORT(0x021f7160, &ForkBeastGanonMessageDialogCtrl::init_);
BOTW_EXPORT(0x021f7164, &ForkBeastGanonMessageDialogCtrl::enter_);
BOTW_EXPORT(0x021f710c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021f6280u>);
BOTW_EXPORT(0x021f73cc, &ForkBeastGanonMessageDialogCtrl::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x021f709c,
    &constructActionWithPad<ForkBeastGanonMessageDialogCtrl, 0x1004f524u, 0x021f61f8u, 0x8u>);

} // namespace uking::action
