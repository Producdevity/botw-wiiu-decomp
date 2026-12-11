// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSoundTrigger.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void SoundTrigger::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    getDynamicParam(&mSoundDelay_d, "SoundDelay");
    getDynamicParam(&mSound_d, "Sound");
    getDynamicParam(&mSLinkInst_d, "SLinkInst");

    mRemainDelay = static_cast<s32>(*detail::ptrOf(mSoundDelay_d));
    if (static_cast<s32>(mRemainDelay) <= 0) {
        if (botw::abi::call<u32>(0x0326b068u, this) == 0)
            botw::abi::call<void>(0x030ea2e0u, this);
        mRemainDelay = -1;
    }
    mFlag30 = 0;
}

bool SoundTrigger::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490124u, 0x10492930u, 0x1029b3acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029b39cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029b38cu>>(type);
}

BOTW_EXPORT(0x0326af64, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326b1c4, &SoundTrigger::enter_);
BOTW_EXPORT(0x0326c23c, &SoundTrigger::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
