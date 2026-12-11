// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAutoSaveAtGameClear.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void EventAutoSaveAtGameClear::calc_() {
    if (void* mgr = detail::readGlobalPtr(0x10467c80u); mgr != nullptr) {
        if (botw::abi::call<u32>(0x02e402c0u, mgr) != 0)
            detail::setFinished(this);
    }
}

void EventAutoSaveAtGameClear::loadParams_() {
    getDynamicParam(&mRestartYDegree_d, "RestartYDegree");
    getDynamicParam(&mGameClearFlag_d, "GameClearFlag");
    getDynamicParam(&mRestartPoint_d, "RestartPoint");
}

bool EventAutoSaveAtGameClear::init_(sead::Heap* heap) { return true; }

void EventAutoSaveAtGameClear::leave_() {}

bool EventAutoSaveAtGameClear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882e4u, 0x104882e8u, 0x1003c1bcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003c1acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003c19cu>>(type);
}

BOTW_EXPORT(0x02199f40, &EventAutoSaveAtGameClear::loadParams_);

BOTW_EXPORT(0x02199df0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02199e44, &EventAutoSaveAtGameClear::init_);
BOTW_EXPORT(0x02199ef0, &EventAutoSaveAtGameClear::calc_);
BOTW_EXPORT(0x02199f3c, &EventAutoSaveAtGameClear::leave_);
BOTW_EXPORT(0x0219a934, &EventAutoSaveAtGameClear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
