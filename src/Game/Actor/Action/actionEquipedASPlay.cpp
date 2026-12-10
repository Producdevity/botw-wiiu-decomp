// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEquipedASPlay.h"

namespace uking::action {

bool EquipedASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488214u, 0x10488218u, 0x1003a830u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486efcu, 0x10486f00u, 0x1003a820u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003a810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003a800u>>(type);
}

void EquipedASPlay::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x03267784u, this, params);
}
void EquipedASPlay::calc_() { botw::abi::tail_call<void>(0x032679b8u, this); }
void EquipedASPlay::leave_() { botw::abi::tail_call<void>(0x03267a58u, this); }

void EquipedASPlay::loadParams_() {
    botw::abi::call<void>(0x03267a68u, this);
    getStaticParam(&mAS_s, "AS");
}

BOTW_EXPORT(0x0218e380, &EquipedASPlay::loadParams_);
BOTW_EXPORT(0x0218e374, &EquipedASPlay::enter_);
BOTW_EXPORT(0x0218e378, &EquipedASPlay::calc_);
BOTW_EXPORT(0x0218e37c, &EquipedASPlay::leave_);
BOTW_EXPORT(0x0218e510, &EquipedASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
