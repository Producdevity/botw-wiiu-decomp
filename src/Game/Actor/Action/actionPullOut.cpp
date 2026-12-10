// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPullOut.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PullOut::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a168u, 0x1048a16cu, 0x100904e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x100904c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100904b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100904a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10090490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10090480u>>(type);
}

bool PullOut::init_(sead::Heap* heap) { return true; }

void PullOut::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mAnimGrabPos_s, "AnimGrabPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void PullOut::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02345624u, this);
    botw::abi::call<void>(0x037946f0u, this, detail::globalPtr(0x10090554u), 0u, 0u, 0u, -1.0f);
}

BOTW_EXPORT(0x02366bc0, &PullOut::enter_);
BOTW_EXPORT(0x02367868, &PullOut::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02366bb8, &PullOut::init_);
BOTW_EXPORT(0x023670b4, &PullOut::loadParams_);

} // namespace uking::action
