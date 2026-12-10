// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDamage.h"

namespace uking::action {

bool AnmDamage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487530u, 0x10487534u, 0x100190d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487528u, 0x1048752cu, 0x100190c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487520u, 0x10487524u, 0x100190b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100190a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10019090u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10019080u>>(type);
}

void AnmDamage::calc_() { botw::abi::tail_call<void>(0x022c53a0u, this); }

void AnmDamage::loadParams_() {
    botw::abi::call<void>(0x022c4d7cu, this);
    getStaticParam(&mAS_s, "AS");
}

BOTW_EXPORT(0x020ce4cc, &AnmDamage::loadParams_);
BOTW_EXPORT(0x020ce4c4, &AnmDamage::calc_);
BOTW_EXPORT(0x020ce620, &AnmDamage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
