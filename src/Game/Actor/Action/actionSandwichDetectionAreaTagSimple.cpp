// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSandwichDetectionAreaTagSimple.h"

namespace uking::action {

bool SandwichDetectionAreaTagSimple::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487184u, 0x10487188u, 0x10011d00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10486d78u, 0x10486e2cu, 0x10011cf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011ce0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011cd0u>>(type);
}

void SandwichDetectionAreaTagSimple::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0327eeccu, this, params);
}
void SandwichDetectionAreaTagSimple::calc_() { botw::abi::tail_call<void>(0x0327eed4u, this); }

bool SandwichDetectionAreaTagSimple::init_(sead::Heap* heap) {
    return initAreaActionParams<5>(mAreaParams, heap, {0x20, 0x21, 0x23, 0x29, 0x31});
}

BOTW_EXPORT(0x0209179c, &SandwichDetectionAreaTagSimple::enter_);
BOTW_EXPORT(0x020917a0, &SandwichDetectionAreaTagSimple::calc_);
BOTW_EXPORT(0x0209188c, &SandwichDetectionAreaTagSimple::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02091660, &SandwichDetectionAreaTagSimple::init_);

} // namespace uking::action
