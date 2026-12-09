// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiInDemoSelect.h"

namespace uking::ai {

bool InDemoSelect::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c6b4u, 0x1048c6b8u, 0x10113320u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10113310u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10113300u>>(type);
}

bool InDemoSelect::init_(sead::Heap* heap) { return true; }

void InDemoSelect::leave_() {}

void InDemoSelect::loadParams_() {
    getStaticParam(&mDemoRetDelayMax_s, "DemoRetDelayMax");
    getStaticParam(&mOtherDemoNoRun_s, "OtherDemoNoRun");
    getStaticParam(&mForceChangeDemo_s, "ForceChangeDemo");
    getStaticParam(&mDemoFile_s, "DemoFile");
    getStaticParam(&mDemoEntryPoint_s, "DemoEntryPoint");
}

BOTW_EXPORT(0x026d15b0, &InDemoSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026d0d84, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d0dd8, &InDemoSelect::init_);
BOTW_EXPORT(0x026d1404, &InDemoSelect::leave_);
BOTW_EXPORT(0x026d1408, &InDemoSelect::loadParams_);

} // namespace uking::ai
