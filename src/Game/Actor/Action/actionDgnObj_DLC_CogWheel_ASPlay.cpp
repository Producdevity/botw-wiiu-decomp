// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDgnObj_DLC_CogWheel_ASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void DgnObj_DLC_CogWheel_ASPlay::calc_() {
    if (void* mgr = detail::readGlobalPtr(0x10463748u); mgr != nullptr) {
        if (botw::abi::call<u32>(0x02a19f40u, mgr) != 0) {
            detail::vcallAt<void>(this, 0x0c, 0x104);
            mIsPlaying = 0;
        }
    }
}

bool DgnObj_DLC_CogWheel_ASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486eacu, 0x10486eb0u, 0x1000cc3cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000cc2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000cc1cu>>(type);
}

BOTW_EXPORT(0x02076184, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020761ec, &DgnObj_DLC_CogWheel_ASPlay::calc_);
BOTW_EXPORT(0x020763a0, &DgnObj_DLC_CogWheel_ASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
