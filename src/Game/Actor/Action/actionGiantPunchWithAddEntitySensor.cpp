// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGiantPunchWithAddEntitySensor.h"
#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

namespace {

constexpr u32 kSetSensorEnabled = 0x03485e4cu;
constexpr u32 kSetSensorDisabled = 0x03485f68u;
constexpr u32 kIsSensorEnabled = 0x03485c18u;

/// Body of the entity sensor that the action turns on for the punch.
void* findSensor(void* actor, const sead::SafeString& body_name) {
    constexpr u32 kGetEntitySensorName = 0x033a4330u;
    constexpr u32 kFindBody = 0x037a7f44u;
    const auto* set_name = botw::abi::call<const sead::SafeString*>(kGetEntitySensorName);
    set_name->callAssureTermination();
    const char* set_name_text = set_name->cstr();
    body_name.callAssureTermination();
    return botw::abi::call<void*>(kFindBody, actor, set_name_text, body_name.cstr());
}

} // namespace

bool GiantPunchWithAddEntitySensor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489160u, 0x10489164u, 0x100652bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489158u, 0x1048915cu, 0x100652acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10489118u, 0x1048911cu, 0x1006529cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048739cu, 0x104873a0u, 0x1006528cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x1006527cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1006526cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006525cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006524cu>>(type);
}

bool GiantPunchWithAddEntitySensor::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0225efbcu, this, heap);
}
void GiantPunchWithAddEntitySensor::calc_() { botw::abi::tail_call<void>(0x0225eff4u, this); }
void GiantPunchWithAddEntitySensor::loadParams_() { botw::abi::tail_call<void>(0x0225f038u, this); }

void GiantPunchWithAddEntitySensor::enter_(ksys::act::ai::InlineParamPack* params) {
    constexpr u32 kGiantPunchAttackEnter = 0x0225efc0u;
    botw::abi::call<void>(kGiantPunchAttackEnter, this, params);
    auto* sensor = findSensor(detail::ptrOf(mActor), mSensorName);
    if (sensor != nullptr && botw::abi::call<u32>(kIsSensorEnabled, sensor) == 0u)
        botw::abi::call<void>(kSetSensorEnabled, sensor);
}

void GiantPunchWithAddEntitySensor::leave_() {
    constexpr u32 kGiantPunchAttackLeave = 0x0225f034u;
    if (auto* sensor = findSensor(detail::ptrOf(mActor), mSensorName))
        botw::abi::call<void>(kSetSensorDisabled, sensor);
    botw::abi::call<void>(kGiantPunchAttackLeave, this);
}

BOTW_EXPORT(0x0225f4c4, &GiantPunchWithAddEntitySensor::init_);
BOTW_EXPORT(0x0225f568, &GiantPunchWithAddEntitySensor::calc_);
BOTW_EXPORT(0x0225f5fc, &GiantPunchWithAddEntitySensor::loadParams_);
BOTW_EXPORT(0x0225f470, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0225ef68u>);
BOTW_EXPORT(0x0225f738, &GiantPunchWithAddEntitySensor::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(
    0x0225f40c,
    &constructActionWithPad<GiantPunchWithAddEntitySensor, 0x100652d4u, 0x0225eeccu, 0x68u>);
BOTW_EXPORT(0x0225f4c8, &GiantPunchWithAddEntitySensor::enter_);
BOTW_EXPORT(0x0225f56c, &GiantPunchWithAddEntitySensor::leave_);

} // namespace uking::action
