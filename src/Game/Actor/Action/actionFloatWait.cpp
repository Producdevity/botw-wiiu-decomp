// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFloatWait.h"

namespace uking::action {

bool FloatWait::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048865cu, 0x10488660u, 0x10046ec8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x10046eb8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10046ea8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046e98u>>(type);
}

bool FloatWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245ca08u, this, heap);
}
void FloatWait::leave_() { botw::abi::tail_call<void>(0x0245cc48u, this); }

void FloatWait::loadParams_() {
    botw::abi::call<void>(0x0245cc9cu, this);
    getStaticParam(&mWaterEffectSpeedRate_s, "WaterEffectSpeedRate");
    getStaticParam(&mASKeyName_s, "ASKeyName");
}

BOTW_EXPORT(0x021d4dfc, &FloatWait::loadParams_);
BOTW_EXPORT(0x021d4900, &FloatWait::init_);
BOTW_EXPORT(0x021d4df8, &FloatWait::leave_);
BOTW_EXPORT(0x021d4f6c, &FloatWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
