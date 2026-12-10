// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossDie.h"

namespace uking::action {

void SiteBossDie::loadParams_() {
    getStaticParam(&mWarpWaitTime_s, "WarpWaitTime");
    getStaticParam(&mIsUseYAxisSignal_s, "IsUseYAxisSignal");
}

bool SiteBossDie::init_(sead::Heap* heap) { return true; }

bool SiteBossDie::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a6ecu, 0x1048a6f0u, 0x100a108cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a106cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a105cu>>(type);
}

bool SiteBossDie::isFinished() const {
    u32 res_1 = botw::abi::call<u32>(0x03794838u, this);
    if (res_1 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    u32 res_2 = botw::abi::call<u32>(0x03794838u, this);
    if (res_2 != 0) {
        return ((1u & 0xffu)) != 0;
    }
    return ((0u & 0xffu)) != 0;
}

BOTW_EXPORT(0x023c3344, &SiteBossDie::isFinished);
BOTW_EXPORT(0x023c2ef4, &SiteBossDie::loadParams_);

BOTW_EXPORT(0x023c2868, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x023c28bc, &SiteBossDie::init_);
BOTW_EXPORT(0x023c3288, &SiteBossDie::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
