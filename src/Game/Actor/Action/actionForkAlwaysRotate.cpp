// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAlwaysRotate.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkAlwaysRotate::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mOnEndForceStop_s, "OnEndForceStop");
    getStaticParam(&mRotAxis_s, "RotAxis");
}

bool ForkAlwaysRotate::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048881cu, 0x10488820u, 0x1004ba00u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004b9f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004b9e0u>>(type);
}

void ForkAlwaysRotate::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mOnEndForceStop_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x0339e1a4u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x021e5b70, &ForkAlwaysRotate::leave_);
BOTW_EXPORT(0x021e5a1c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021e5b90, &ForkAlwaysRotate::loadParams_);
BOTW_EXPORT(0x021e5d04, &ForkAlwaysRotate::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
