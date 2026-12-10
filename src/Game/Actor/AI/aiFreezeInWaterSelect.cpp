// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiFreezeInWaterSelect.h"

namespace uking::ai {

bool FreezeInWaterSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c07cu, 0x1048c080u, 0x100fa8f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c074u, 0x1048c078u, 0x100fa8e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fa8d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fa8c8u>>(type);
}

void FreezeInWaterSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    InWaterSelect::enter_(params);
    *mIsKeepFreeze_a = false;
}

void FreezeInWaterSelect::loadParams_() {
    InWaterSelect::loadParams_();
    getStaticParam(&mIceBreakTime_s, "IceBreakTime");
    getAITreeVariable(&mIsKeepFreeze_a, "IsKeepFreeze");
}

BOTW_EXPORT(0x026296a8, &FreezeInWaterSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02629028, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026d8360u>);
BOTW_EXPORT(0x026292dc, &FreezeInWaterSelect::enter_);
BOTW_EXPORT(0x0262934c, &FreezeInWaterSelect::loadParams_);

} // namespace uking::ai
