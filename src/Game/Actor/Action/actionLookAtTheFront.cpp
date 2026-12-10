// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLookAtTheFront.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void LookAtTheFront::loadParams_() { getDynamicParam(&mIsValid_d, "IsValid"); }

bool LookAtTheFront::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899c4u, 0x104899c8u, 0x1007a770u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a760u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a750u>>(type);
}

bool LookAtTheFront::oneShot_() {
    auto* gval_1 = detail::readGlobalPtr(0x104868f4u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            detail::setFailed(this);
            return true;
        } else {
            u32 res_2 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_2 == 0) {
                detail::setFailed(this);
                return true;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::setFailed(this);
                    return true;
                } else {
                    u8 val_3 = detail::readField<u8>(detail::ptrOf(mIsValid_d), 0x0);
                    botw::abi::call<void>(0x0202c208u, detail::ptrOf(mActor), val_3, 0u,
                                          detail::globalPtr(0x10549dd0u), 0u,
                                          detail::globalPtr(0x10549dd0u));
                    return true;
                }
            }
        }
    } else {
        detail::writeGlobal<u32>(0x104868f4u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104868f8u, static_cast<u32>(0x1007a7a0u));
        if (detail::ptrOf(mActor) == nullptr) {
            detail::setFailed(this);
            return true;
        } else {
            u32 res_4 = detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc,
                                             detail::globalPtr(0x104868f8u));
            if (res_4 == 0) {
                detail::setFailed(this);
                return true;
            } else {
                if (detail::ptrOf(mActor) == nullptr) {
                    detail::setFailed(this);
                    return true;
                } else {
                    u8 val_5 = detail::readField<u8>(detail::ptrOf(mIsValid_d), 0x0);
                    botw::abi::call<void>(0x0202c208u, detail::ptrOf(mActor), val_5, 0u,
                                          detail::globalPtr(0x10549dd0u), 0u,
                                          detail::globalPtr(0x10549dd0u));
                    return true;
                }
            }
        }
    }
}

BOTW_EXPORT(0x022e938c, &LookAtTheFront::oneShot_);
BOTW_EXPORT(0x022e92cc, &constructAction<LookAtTheFront, 0x1007a7c0u>);
BOTW_EXPORT(0x022e9338, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x022e9454, &LookAtTheFront::loadParams_);
BOTW_EXPORT(0x022e9874, &LookAtTheFront::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
