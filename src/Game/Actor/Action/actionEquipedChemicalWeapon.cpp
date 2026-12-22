// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedChemicalWeapon.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

void* castChemicalWeapon(void* actor) {
    if (detail::readGlobal<u32>(0x10486440u) == 0u) {
        detail::writeGlobal<u32>(0x104864a4u, 0x1003aa18u);
        detail::writeGlobal<u32>(0x10486440u, 1u);
    }
    if (actor && detail::vcallAt<u32>(actor, 0xe8, 0xc, detail::globalPtr(0x104864a4u)) != 0u)
        return actor;
    return nullptr;
}

} // namespace

void EquipedChemicalWeapon::calc_() {
    botw::abi::call<void>(0x032679b8u, this);
    if (botw::abi::call<u32>(0x0218e710u, this) != 0u) {
        botw::abi::call<void>(0x0218e800u, this);
        return;
    }

    const u32 is_active = botw::abi::call<u32>(0x0218e998u, this);
    void* actor = castChemicalWeapon(detail::ptrOf(mActor));
    if (!actor)
        return;

    if (is_active != 0u) {
        if (void* sub = detail::readPtr(actor, 0x970))
            botw::abi::call<void>(0x024b3048u, sub);
        return;
    }

    if (detail::vcallAt<u32>(actor, 0xe8, 0x4ec) == 0u)
        return;

    void* sub = detail::readPtr(actor, 0x970);
    if (!sub)
        return;

    if ((detail::readField<u8>(sub, 0x10) & 1u) == 0u)
        return;
    if (detail::readField<u8>(actor, 0x8a0) == 0u)
        return;

    const u32 state = detail::readField<u32>(actor, 0x874);
    if (state == 0u || state == 2u) {
        detail::writeField<u8>(sub, 0x10, static_cast<u8>(detail::readField<u8>(sub, 0x10) | 4u));
    }
}

bool EquipedChemicalWeapon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488224u, 0x10488228u, 0x1003a9f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003a9e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a9c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a9b8u>>(type);
}

void EquipedChemicalWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x03267784u, this, params);
}

BOTW_EXPORT(0x0218e70c, &EquipedChemicalWeapon::enter_);
BOTW_EXPORT(0x0218ea64, &EquipedChemicalWeapon::calc_);
BOTW_EXPORT(0x0218eec4, &EquipedChemicalWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0218e64c,
            &constructActionWithPad<EquipedChemicalWeapon, 0x1003aa3cu, 0x032676b0u, 0x10u>);

} // namespace uking::action
