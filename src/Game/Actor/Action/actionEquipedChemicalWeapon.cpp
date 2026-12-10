// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedChemicalWeapon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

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
BOTW_EXPORT(0x0218eec4, &EquipedChemicalWeapon::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0218e64c,
            &constructActionWithPad<EquipedChemicalWeapon, 0x1003aa3cu, 0x032676b0u, 0x10u>);

} // namespace uking::action
