// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonStunRecover.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GanonStunRecover::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488fb8u, 0x10488fbcu, 0x10060414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10060404u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100603f4u>>(type);
}

void GanonStunRecover::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10060478u), 0u, 0u, 0u, -1.0f);
    auto* gval_1 = detail::readGlobalPtr(0x10488f34u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
            return;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_2 == 0) {
                detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                    return;
                } else {
                    botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
                    u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x2bc);
                    if (res_4 == 0) {
                        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
                        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                                static_cast<u32>((val_5 | 8u)));
                        detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                        return;
                    } else {
                        u32 val_6 = detail::readField<u32>(detail::globalPtr(res_4), 0x0);
                        if (val_6 != 0) {
                            u32 val_7 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
                            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                                    static_cast<u32>((val_7 | 8u)));
                            detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                            return;
                        } else {
                            detail::setFinished(this);
                            detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                            return;
                        }
                    }
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x10060464u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
            return;
        } else {
            u32 res_8 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x10488f38u));
            if (res_8 == 0) {
                detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                return;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                    return;
                } else {
                    botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
                    u32 res_10 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0x2bc);
                    if (res_10 == 0) {
                        u32 val_11 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
                        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                                static_cast<u32>((val_11 | 8u)));
                        detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                        return;
                    } else {
                        u32 val_12 = detail::readField<u32>(detail::globalPtr(res_10), 0x0);
                        if (val_12 != 0) {
                            u32 val_13 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
                            detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                                    static_cast<u32>((val_13 | 8u)));
                            detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                            return;
                        } else {
                            detail::setFinished(this);
                            detail::writeField<u8>(this, 0x10, static_cast<u8>(0u));
                            return;
                        }
                    }
                }
            }
        }
    }
}

void GanonStunRecover::calc_() {
    if (botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor)) == 0u) {
        detail::setFailed(this);
        return;
    }

    if (detail::readGlobal<u32>(0x10488f34u) == 0u) {
        detail::writeGlobal<u32>(0x10488f34u, 1u);
        detail::writeGlobal<u32>(0x10488f38u, 0x10060464u);
    }

    void* actor = detail::ptrOf(mActor);
    if (actor == nullptr ||
        detail::vcallAt<u32>(actor, 0xe8, 0xc, detail::globalPtr(0x10488f38u)) == 0u ||
        actor == nullptr) {
        detail::setFailed(this);
        return;
    }

    const be<s32>* state_ptr = detail::vcallAt<const be<s32>*>(detail::ptrOf(mActor), 0xe8, 0x2bc);
    if (state_ptr != nullptr && static_cast<s32>(*state_ptr) == 0) {
        detail::setFinished(this);
        return;
    }

    const f32 blend = detail::readGlobal<f32>(0x10060474u);
    if (((detail::readField<u32>(actor, 0xea4) >> 1) & 1u) != 0u) {
        if (detail::readField<u8>(this, 0x10) != 0u) {
            botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10060484u), 0u, 1u, 0u,
                                  blend);
        }
        const u8 res = botw::abi::call<u8>(0x03794838u, this, 1u, 0u);
        detail::writeField<u8>(this, 0x10, res);
    }

    if (botw::abi::call<u32>(0x03794838u, this, 0u, 0u) != 0u) {
        botw::abi::call<void>(0x030e9a40u, this, 0u);
        const u16 val_ec8 = detail::readField<u16>(actor, 0xec8);
        detail::writeField<u16>(actor, 0xec8, static_cast<u16>(val_ec8 & 0xffefu));
        const u32 val_ea4 = detail::readField<u32>(actor, 0xea4);
        detail::writeField<u32>(actor, 0xea4, val_ea4 & 0xfffffff7u);
        botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10060498u), 0u, 1u, 0u, blend);
        detail::setFinished(this);
    }
}

void GanonStunRecover::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x10488f34u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_2 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_3 & 0xfffffff7u)));
        return;
    } else {
        detail::writeGlobal<u32>(0x10488f34u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10488f38u, static_cast<u32>(0x10060464u));
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10488f38u));
        if (res_4 == 0) {
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            return;
        }
        botw::abi::call<void>(0x02475c98u, detail::ptrOf(mActor));
        u32 val_5 = detail::readField<u32>(detail::ptrOf(mActor), 0xea4);
        detail::writeField<u32>(detail::ptrOf(mActor), 0xea4,
                                static_cast<u32>((val_5 & 0xfffffff7u)));
        return;
    }
}

BOTW_EXPORT(0x02246850, &GanonStunRecover::enter_);
BOTW_EXPORT(0x02246954, &GanonStunRecover::calc_);
BOTW_EXPORT(0x02246b40, &GanonStunRecover::leave_);
BOTW_EXPORT(0x022467f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02246ea0, &GanonStunRecover::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
