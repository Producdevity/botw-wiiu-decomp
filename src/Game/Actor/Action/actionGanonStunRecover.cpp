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
BOTW_EXPORT(0x02246b40, &GanonStunRecover::leave_);
BOTW_EXPORT(0x022467f4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02246ea0, &GanonStunRecover::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
