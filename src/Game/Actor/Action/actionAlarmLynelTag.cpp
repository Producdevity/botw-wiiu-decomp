// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAlarmLynelTag.h"

namespace uking::action {

bool AlarmLynelTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487354u, 0x10487358u, 0x100165c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10016598u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10016588u>>(type);
}

bool AlarmLynelTag::init_(sead::Heap* heap) { return true; }

void AlarmLynelTag::enter_(ksys::act::ai::InlineParamPack* params) {}

void AlarmLynelTag::leave_() {}

void AlarmLynelTag::loadParams_() { getMapUnitParam(&mAlarmPoint_m, "AlarmPoint"); }

BOTW_EXPORT(0x020bec80, &AlarmLynelTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x020be984, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x020be9d8, &AlarmLynelTag::init_);
BOTW_EXPORT(0x020be9e0, &AlarmLynelTag::enter_);
BOTW_EXPORT(0x020beb5c, &AlarmLynelTag::leave_);
BOTW_EXPORT(0x020beb60, &AlarmLynelTag::loadParams_);

} // namespace uking::action
