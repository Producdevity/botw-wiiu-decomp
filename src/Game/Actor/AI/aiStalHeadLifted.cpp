// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiStalHeadLifted.h"

namespace uking::ai {

bool StalHeadLifted::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dc70u, 0x1048dc6cu, 0x1015e668u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048ca3cu, 0x1048ca38u, 0x1015e658u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015e648u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015e638u>>(type);
}

bool StalHeadLifted::init_(sead::Heap* heap) { return true; }

void StalHeadLifted::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x0272d724u, this, params);
}

void StalHeadLifted::leave_() { botw::abi::tail_call<void>(0x0272de6cu, this); }

void StalHeadLifted::loadParams_() {
    botw::abi::call<void>(0x0272e224u, this); // uking::ai::Lifted::loadParams_
    getStaticParam(&mEscapeSpeed_s, "EscapeSpeed");
    getStaticParam(&mEscapeDir_s, "EscapeDir");
}

BOTW_EXPORT(0x028fb8b0, &StalHeadLifted::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028fb134, &StalHeadLifted::init_);
BOTW_EXPORT(0x028fb13c, &StalHeadLifted::enter_);
BOTW_EXPORT(0x028fb644, &StalHeadLifted::leave_);
BOTW_EXPORT(0x028fb648, &StalHeadLifted::loadParams_);

} // namespace uking::ai
