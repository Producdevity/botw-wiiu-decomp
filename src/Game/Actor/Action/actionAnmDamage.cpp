// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAnmDamage.h"

#include "Game/Actor/Action/actionCommon.h"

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

bool AnmDamage::isChangeable() const {
    botw::GuestCString key_1_cs("");
    botw::GuestLocal<sead::SafeString> key_1(key_1_cs.cstr());
    u32 res_2 = botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 2u, key_1.ptr(), 0u, 0u);
    return (res_2) != 0;
}

void AnmDamage::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x022c539cu, this);
    detail::vcallAt<void>(&mAS_s, 0x4, 0x1c);
    u32 val_1 = detail::readField<u32>(this, 0x5c);
    botw::abi::call<void>(0x037946f0u, this, val_1, 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x020ce410, &AnmDamage::isChangeable);
BOTW_EXPORT(0x020ce464, &AnmDamage::enter_);
BOTW_EXPORT(0x020ce4cc, &AnmDamage::loadParams_);
BOTW_EXPORT(0x020ce4c4, &AnmDamage::calc_);
BOTW_EXPORT(0x020ce620, &AnmDamage::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
