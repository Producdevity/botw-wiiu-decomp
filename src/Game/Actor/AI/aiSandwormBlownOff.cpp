// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSandwormBlownOff.h"

namespace uking::ai {

bool SandwormBlownOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d830u, 0x1048d834u, 0x1014ca04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014c9f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014c9e4u>>(type);
}

bool SandwormBlownOff::init_(sead::Heap* heap) { return true; }

void SandwormBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0287ed20u, this, params);
}

void SandwormBlownOff::loadParams_() { getStaticParam(&mBlownOffTimer_s, "BlownOffTimer"); }

BOTW_EXPORT(0x0287f45c, &SandwormBlownOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0287ecc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0287ed18, &SandwormBlownOff::init_);
BOTW_EXPORT(0x0287ed30, &SandwormBlownOff::enter_);
BOTW_EXPORT(0x0287f16c, &SandwormBlownOff::loadParams_);

} // namespace uking::ai
