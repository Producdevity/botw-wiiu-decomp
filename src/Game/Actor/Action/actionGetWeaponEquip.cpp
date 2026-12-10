// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGetWeaponEquip.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool GetWeaponEquip::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104890b0u, 0x104890b4u, 0x100632a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10489048u, 0x1048904cu, 0x10063298u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10063288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10063278u>>(type);
}

void GetWeaponEquip::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022532c0u, this);
    auto* gval_1 = detail::readGlobalPtr(0x10486348u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864bcu));
        if (res_2 == 0) {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            return;
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x5b4);
        botw::abi::call<void>(0x03796a50u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0379b91cu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x037a7eb4u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486348u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x104864bcu, static_cast<u32>(0x100632c8u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            return;
        }
        u32 res_3 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x104864bcu));
        if (res_3 == 0) {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
            return;
        }
        detail::vcallAt<void>(detail::ptrOf(mActor), 0xe8, 0x5b4);
        botw::abi::call<void>(0x03796a50u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0379b91cu, detail::ptrOf(mActor));
        botw::abi::call<void>(0x037a7eb4u, detail::ptrOf(mActor));
        botw::abi::call<void>(0x0339bd70u, detail::ptrOf(mActor));
        return;
    }
}

BOTW_EXPORT(0x022575e8, &GetWeaponEquip::enter_);
BOTW_EXPORT(0x0225778c, &GetWeaponEquip::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0225788c, &ksys::act::ai::ActionBase::destroyActionDefault);

BOTW_EXPORT(0x02257584, &constructActionWithPad<GetWeaponEquip, 0x100632e0u, 0x02253254u, 0x0u>);

} // namespace uking::action
