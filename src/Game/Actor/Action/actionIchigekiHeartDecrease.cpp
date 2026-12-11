// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionIchigekiHeartDecrease.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void IchigekiHeartDecrease::leave_() {
    if (void* mgr = detail::readGlobalPtr(0x10463f38u)) {
        botw::abi::call<void>(0x02d49a0cu, mgr, 1u);
    }
}

void IchigekiHeartDecrease::loadParams_() {
    getDynamicParam(&mUseFrame_d, "UseFrame");
    getDynamicParam(&mIsUseConstSpeed_d, "IsUseConstSpeed");
}

bool IchigekiHeartDecrease::init_(sead::Heap* heap) { return true; }

bool IchigekiHeartDecrease::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486ff0u, 0x10486ff4u, 0x1000e968u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000e958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000e948u>>(type);
}

BOTW_EXPORT(0x0207f2d8, &IchigekiHeartDecrease::leave_);
BOTW_EXPORT(0x0207f2f0, &IchigekiHeartDecrease::loadParams_);

BOTW_EXPORT(0x0207ec1c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207ec70, &IchigekiHeartDecrease::init_);
BOTW_EXPORT(0x0207fa14, &IchigekiHeartDecrease::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
