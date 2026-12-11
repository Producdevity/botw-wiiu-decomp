// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgRemainsHowl.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkASTrgRemainsHowl::calc_() {
    if (detail::vcallAt<u32>(this, 0x0c, 0x2c) != 0) {
        return;
    }
    if (detail::vcallAt<u32>(this, 0x0c, 0x24) != 0) {
        return;
    }
    if (botw::abi::call<u32>(0x029534d8u, detail::ptrOf(mActor), 47u, 0u,
                             static_cast<s32>(*detail::ptrOf(mTargetBone_s)),
                             static_cast<s32>(*detail::ptrOf(mSeqBank_s))) != 0) {
        botw::abi::call<void>(0x021ef9e0u, this);
    }
    if (botw::abi::call<u32>(0x02953498u, detail::ptrOf(mActor), 59u, 0u,
                             static_cast<s32>(*detail::ptrOf(mTargetBone_s)),
                             static_cast<s32>(*detail::ptrOf(mSeqBank_s))) != 0) {
        if (*reinterpret_cast<const u8*>(detail::ptrOf(mIsTargetLost_d)) == 0) {
            botw::abi::call<void>(0x0383e968u, detail::ptrOf(mActor),
                                  detail::globalPtr(0x1004e1ecu), 0u, mSoundHandle);
            botw::abi::call<void>(0x021efa54u, this);
            botw::abi::call<void>(0x021efa98u, this);
        } else {
            botw::abi::call<void>(0x030ea2e0u, this);
        }
    }
}

void ForkASTrgRemainsHowl::loadParams_() {
    getStaticParam(&mSeqBank_s, "SeqBank");
    getStaticParam(&mTargetBone_s, "TargetBone");
    getDynamicParam(&mIsTargetLost_d, "IsTargetLost");
}

bool ForkASTrgRemainsHowl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488934u, 0x10488930u, 0x1004e188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004e178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004e168u>>(type);
}

BOTW_EXPORT(0x021eeec4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f0054, &ForkASTrgRemainsHowl::calc_);
BOTW_EXPORT(0x021f0164, &ForkASTrgRemainsHowl::loadParams_);
BOTW_EXPORT(0x021f07e0, &ForkASTrgRemainsHowl::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
