// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForbidComeback.h"

namespace uking::action {

bool ForbidComeback::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048871cu, 0x10488720u, 0x10049428u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x10049418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10049408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100493f8u>>(type);
}

void ForbidComeback::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void ForbidComeback::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

BOTW_EXPORT(0x021dcd90, &ForbidComeback::enter_);
BOTW_EXPORT(0x021dcd94, &ForbidComeback::calc_);
BOTW_EXPORT(0x021dd070, &ForbidComeback::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
