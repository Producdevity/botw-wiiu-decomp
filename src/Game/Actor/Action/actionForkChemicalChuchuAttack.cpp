// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkChemicalChuchuAttack.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

namespace {

void* castToAttackSensor(void* sensor) {
    constexpr u32 kTypeGuard = 0x1048659cu;
    constexpr u32 kTypeInfo = 0x10487208u;
    constexpr u32 kTypeVtable = 0x1004fc88u;
    if (detail::readGlobal<u32>(kTypeGuard) == 0u) {
        detail::writeGlobal<u32>(kTypeGuard, 1u);
        detail::writeGlobal<u32>(kTypeInfo, kTypeVtable);
    }
    if (sensor == nullptr ||
        detail::vcallAt<u32>(sensor, 0x0c, 0x14, detail::globalPtr(kTypeInfo)) == 0u) {
        return nullptr;
    }
    return sensor;
}

} // namespace

void ForkChemicalChuchuAttack::leave_() {
    if (void* obj = detail::ptrOf(mAttackObj); obj != nullptr)
        botw::abi::call<void>(0x034aa718u, obj, static_cast<f32>(mOrigRadius));
    botw::abi::call<void>(0x02216fbcu, this);
}

void ForkChemicalChuchuAttack::loadParams_() {
    botw::abi::call<void>(0x02216ff0u,
                          this); // uking::action::ForkNoWeaponAttackAllTime::loadParams_
    getStaticParam(&mLandAtkTime_s, "LandAtkTime");
    getStaticParam(&mLandAtkRadius_s, "LandAtkRadius");
}

bool ForkChemicalChuchuAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104889d8u, 0x104889dcu, 0x1004fc68u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889d0u, 0x104889d4u, 0x1004fc58u>,
        sead::RuntimeTypeInfo::TypeNode<0x104889c8u, 0x104889ccu, 0x1004fc48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488978u, 0x1048897cu, 0x1004fc38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004fc28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004fc18u>>(type);
}

bool ForkChemicalChuchuAttack::init_(sead::Heap* heap) {
    constexpr u32 kFindAttackSensor = 0x037a7f44u;
    if (!botw::abi::call<bool>(0x02216f7cu, this, heap))
        return false;
    auto* actor = detail::ptrOf(mActor);
    const auto* group_name = botw::abi::call<const sead::SafeString*>(0x033a4300u);
    group_name->callAssureTermination();
    const auto* group = group_name->cstr();
    const auto* sensor_name = detail::fieldPtr<const sead::SafeString>(this, 0x38);
    sensor_name->callAssureTermination();
    auto* sensor = castToAttackSensor(
        botw::abi::call<void*>(kFindAttackSensor, actor, group, sensor_name->cstr()));
    mAttackObj = sensor;
    if (sensor != nullptr)
        mOrigRadius = botw::abi::call<f32>(0x034aa798u, sensor);
    return true;
}

BOTW_EXPORT(0x021f9b18, &ForkChemicalChuchuAttack::leave_);
BOTW_EXPORT(0x021f9b5c, &ForkChemicalChuchuAttack::loadParams_);

BOTW_EXPORT(0x021f96b8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02216f28u>);
BOTW_EXPORT(0x021f9cc0, &ForkChemicalChuchuAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021f970c, &ForkChemicalChuchuAttack::init_);

} // namespace uking::action
