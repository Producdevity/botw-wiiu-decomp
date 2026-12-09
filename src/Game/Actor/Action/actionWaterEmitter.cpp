// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterEmitter.h"

namespace uking::action {

void WaterEmitter::loadParams_() {
    getStaticParam(&mEffectType_s, "EffectType");
    getStaticParam(&mRadius_s, "Radius");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mInterval_s, "Interval");
    getStaticParam(&mBindNodeName_s, "BindNodeName");
    getStaticParam(&mOffset_s, "Offset");
    getStaticParam(&mVelocityDir_s, "VelocityDir");
}

bool WaterEmitter::init_(sead::Heap* heap) { return true; }

void WaterEmitter::leave_() {}

bool WaterEmitter::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048af38u, 0x1048af34u, 0x100bab1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bab0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100baafcu>>(type);
}

BOTW_EXPORT(0x0245c0ec, &WaterEmitter::loadParams_);

BOTW_EXPORT(0x0245bccc, &WaterEmitter::init_);
BOTW_EXPORT(0x0245c0e8, &WaterEmitter::leave_);
BOTW_EXPORT(0x0245c2e0, &WaterEmitter::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
