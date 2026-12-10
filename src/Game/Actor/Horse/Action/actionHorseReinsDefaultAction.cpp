// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseReinsDefaultAction.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool HorseReinsDefaultAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fde0u, 0x10492cf4u, 0x102a89a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8970u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8960u>>(type);
}

void HorseReinsDefaultAction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    auto* gval_1 = detail::readGlobalPtr(0x10486894u);
    if (gval_1 != nullptr) {
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_2 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486890u));
        if (res_2 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_3 = botw::abi::call<u32>(0x033047ccu, detail::ptrOf(mActor));
        if (res_3 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        botw::abi::call<void>(0x032cd754u, detail::fieldPtr(this, 0x10), detail::ptrOf(mActor),
                              res_3);
        botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
        detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
        return;
    } else {
        detail::writeGlobal<u32>(0x10486894u, static_cast<u32>(1u));
        detail::writeGlobal<u32>(0x10486890u, static_cast<u32>(0x102a89b0u));
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_4 =
            detail::vcallAt<u32>(detail::ptrOf(mActor), 0xe8, 0xc, detail::globalPtr(0x10486890u));
        if (res_4 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        if (detail::ptrOf(mActor) == nullptr) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        u32 res_5 = botw::abi::call<u32>(0x033047ccu, detail::ptrOf(mActor));
        if (res_5 == 0) {
            botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
            detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
            return;
        }
        botw::abi::call<void>(0x032cd754u, detail::fieldPtr(this, 0x10), detail::ptrOf(mActor),
                              res_5);
        botw::abi::call<void>(0x03798804u, detail::ptrOf(mActor), detail::fieldPtr(this, 0x10));
        detail::writeField<u8>(this, 0xa70, static_cast<u8>(0x10u));
        return;
    }
}

BOTW_EXPORT(0x032cd7e8, &HorseReinsDefaultAction::enter_);
BOTW_EXPORT(0x032ce548, &HorseReinsDefaultAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
