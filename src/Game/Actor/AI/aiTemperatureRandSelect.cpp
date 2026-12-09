// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiTemperatureRandSelect.h"

namespace uking::ai {

bool TemperatureRandSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048dfc0u, 0x1048dfc4u, 0x10169b40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10169b30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10169b20u>>(type);
}

bool TemperatureRandSelect::init_(sead::Heap* heap) { return true; }

void TemperatureRandSelect::leave_() {}

void TemperatureRandSelect::loadParams_() {
    getStaticParam(&mBaseChangeRatio_s, "BaseChangeRatio");
    getStaticParam(&museBaseRatioTiming_s, "useBaseRatioTiming");
    getStaticParam(&mTemperatureChangeRatio_s, "TemperatureChangeRatio");
    getStaticParam(&mBaseTemperature_s, "BaseTemperature");
}

BOTW_EXPORT(0x029336b0, &TemperatureRandSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029332a4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x029332f8, &TemperatureRandSelect::init_);
BOTW_EXPORT(0x0293353c, &TemperatureRandSelect::leave_);
BOTW_EXPORT(0x02933540, &TemperatureRandSelect::loadParams_);

} // namespace uking::ai
