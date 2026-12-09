// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerPlayASAdapt.h"

namespace uking::action {

void PlayerPlayASAdapt::loadParams_() {
    botw::abi::call<void>(0x02358bdcu, this); // uking::action::PlayASForDemo::loadParams_
    getDynamicParam(&mIsOneTimeEndKeep_d, "IsOneTimeEndKeep");
    getDynamicParam(&mNoErrorCheck_d, "NoErrorCheck");
}

bool PlayerPlayASAdapt::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ffccu, 0x1049106cu, 0x101d5548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487fccu, 0x10487fd0u, 0x101d54a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d5490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d5480u>>(type);
}

bool PlayerPlayASAdapt::isChangeable() const { return false; }

BOTW_EXPORT(0x02cbd158, &PlayerPlayASAdapt::loadParams_);

BOTW_EXPORT(0x02cbe1d8, &PlayerPlayASAdapt::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cbe2d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357a28u>);
BOTW_EXPORT(0x02cbe328, &PlayerPlayASAdapt::isChangeable);

} // namespace uking::action
