// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBindActionForManyActor.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool BindActionForManyActor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a00u, 0x10487a04u, 0x100259c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104879f8u, 0x104879fcu, 0x100259b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10025998u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10025988u>>(type);
}

void BindActionForManyActor::leave_() { botw::abi::tail_call<void>(0x0326182cu, this); }

void BindActionForManyActor::loadParams_() {
    botw::abi::call<void>(0x032613e4u, this);
    getDynamicParam(&mIsKeepParentActor_d, "IsKeepParentActor");
    getDynamicParam(&mParentActor_d, "ParentActor");
}

void BindActionForManyActor::calc_() {
    botw::abi::call<void>(0x03261828u, this);
    u8 val_1 = detail::readField<u8>(this, 0xa0);
    if (val_1 != 0) {
        detail::writeField<u8>(this, 0xa0, static_cast<u8>(0u));
        return;
    }
    u32 res_2 = botw::abi::call<u32>(0x0378af6cu, detail::ptrOf(mActor));
    auto* gval_3 = detail::readGlobalPtr(0x10485cd8u);
    if (gval_3 != nullptr) {
        if (res_2 == 0) {
            u32 res_4 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
            if (res_4 != 0) {
                return;
            }
            detail::setFailed(this);
            return;
        } else {
            u32 res_5 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                             detail::globalPtr(0x10485cdcu));
            if (res_5 == 0) {
                u32 res_6 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
                if (res_6 != 0) {
                    return;
                }
                detail::setFailed(this);
                return;
            } else {
                if (res_2 == 0) {
                    u32 res_7 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
                    if (res_7 != 0) {
                        return;
                    }
                    detail::setFailed(this);
                    return;
                } else {
                    botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
                    u32 res_8 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
                    if (res_8 != 0) {
                        return;
                    }
                    detail::setFailed(this);
                    return;
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x10485cd8u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10485cdcu, static_cast<u32>(0x100259a8u));
        if (res_2 == 0) {
            u32 res_9 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
            if (res_9 != 0) {
                return;
            }
            detail::setFailed(this);
            return;
        } else {
            u32 res_10 = detail::vcallAt<u32>(detail::globalPtr(res_2), 0xe8, 0xc,
                                              detail::globalPtr(0x10485cdcu));
            if (res_10 == 0) {
                u32 res_11 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
                if (res_11 != 0) {
                    return;
                }
                detail::setFailed(this);
                return;
            } else {
                if (res_2 == 0) {
                    u32 res_12 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
                    if (res_12 != 0) {
                        return;
                    }
                    detail::setFailed(this);
                    return;
                } else {
                    botw::abi::call<void>(0x0378b1f0u, detail::ptrOf(mActor), 0x0u);
                    u32 res_13 = botw::abi::call<u32>(0x0378da88u, detail::fieldPtr(this, 0x94));
                    if (res_13 != 0) {
                        return;
                    }
                    detail::setFailed(this);
                    return;
                }
            }
        }
    }
}

BOTW_EXPORT(0x02117718, &BindActionForManyActor::calc_);
BOTW_EXPORT(0x02117804, &BindActionForManyActor::loadParams_);
BOTW_EXPORT(0x02117800, &BindActionForManyActor::leave_);
BOTW_EXPORT(0x0211809c, &BindActionForManyActor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
