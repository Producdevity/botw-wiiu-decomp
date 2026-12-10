// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossClonesSpawnForDemo.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PriestBossClonesSpawnForDemo::loadParams_() {
    getDynamicParam(&mDurationFrame_d, "DurationFrame");
    getDynamicParam(&mDecelerationFrame_d, "DecelerationFrame");
    getDynamicParam(&mASName_d, "ASName");
    getDynamicParam(&mOffset_d, "Offset");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

bool PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487128u, 0x10487124u, 0x10011138u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10011128u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10011118u>>(type);
}

void PriestBossClonesSpawnForDemo::leave_() {
    void* ptr_1 = detail::readPtr(detail::ptrOf(mActor), 0x3a0);
    u32 val_2 = detail::readField<u32>(ptr_1, 0xd0);
    botw::abi::call<void>(0x034c44a4u, ptr_1, val_2);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_3 & 0xffffffdfu)));
    botw::abi::call<void>(0x02c1a75cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x0208d024, &PriestBossClonesSpawnForDemo::leave_);
BOTW_EXPORT(0x0208c118, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0208d074, &PriestBossClonesSpawnForDemo::loadParams_);
BOTW_EXPORT(0x0208dbf0, &PriestBossClonesSpawnForDemo::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
