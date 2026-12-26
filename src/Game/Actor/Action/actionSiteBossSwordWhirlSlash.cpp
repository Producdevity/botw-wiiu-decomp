// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSiteBossSwordWhirlSlash.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SiteBossSwordWhirlSlash::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a820u, 0x1048a824u, 0x100a6198u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a7ccu, 0x1048a7c8u, 0x100a6188u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a6178u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a6168u>>(type);
}

bool SiteBossSwordWhirlSlash::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023dab44u, this, heap);
}
void SiteBossSwordWhirlSlash::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::tail_call<void>(0x023dab4cu, this, params);
}
void SiteBossSwordWhirlSlash::calc_() { botw::abi::tail_call<void>(0x023daf04u, this); }
void SiteBossSwordWhirlSlash::leave_() { botw::abi::tail_call<void>(0x023db514u, this); }
void SiteBossSwordWhirlSlash::loadParams_() { botw::abi::tail_call<void>(0x023db518u, this); }

bool SiteBossSwordWhirlSlash::isFinished() const {
    return botw::abi::tail_call<bool>(0x03794838u, this, 0u, 0u);
}

BOTW_EXPORT(0x023e59cc, &SiteBossSwordWhirlSlash::isFinished);
BOTW_EXPORT(0x023e58e8, &SiteBossSwordWhirlSlash::init_);
BOTW_EXPORT(0x023e58ec, &SiteBossSwordWhirlSlash::enter_);
BOTW_EXPORT(0x023e58f0, &SiteBossSwordWhirlSlash::calc_);
BOTW_EXPORT(0x023e58f4, &SiteBossSwordWhirlSlash::leave_);
BOTW_EXPORT(0x023e58f8, &SiteBossSwordWhirlSlash::loadParams_);
BOTW_EXPORT(0x023e5894, &ksys::act::ai::ActionBase::destroyBaseDefault<0x023daaf0u>);
BOTW_EXPORT(0x023e59e4, &SiteBossSwordWhirlSlash::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x023e5830,
            &constructActionWithPad<SiteBossSwordWhirlSlash, 0x100a61b0u, 0x023da9d8u, 0x7cu>);

} // namespace uking::action
