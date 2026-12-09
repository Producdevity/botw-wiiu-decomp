// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiMimicryResetCheck.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void MimicryResetCheck::loadParams_() {
    getStaticParam(&mResetRate_s, "ResetRate");
    getAITreeVariable(&mMimicryMaterial_a, "MimicryMaterial");
    getAITreeVariable(&mIsStartResetMimicry_a, "IsStartResetMimicry");
}

void MimicryResetCheck::leave_() { botw::abi::call<void>(0x02767c34u, this); }

bool MimicryResetCheck::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cc78u, 0x1048cc7cu, 0x1012848cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012847cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012846cu>>(type);
}

bool MimicryResetCheck::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool MimicryResetCheck::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x02767c58, &MimicryResetCheck::loadParams_);

BOTW_EXPORT(0x02767888, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02767c54, &MimicryResetCheck::leave_);
BOTW_EXPORT(0x02767dc4, &MimicryResetCheck::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02767e80, &MimicryResetCheck::isFinished);
BOTW_EXPORT(0x02767ebc, &MimicryResetCheck::isFailed);

} // namespace uking::ai
