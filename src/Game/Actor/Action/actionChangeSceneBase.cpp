// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeSceneBase.h"

namespace uking::action {

void ChangeSceneBase::loadParams_() {
    getDynamicParam(&mStartType_d, "StartType");
    getDynamicParam(&mEvflName_d, "EvflName");
    getDynamicParam(&mEntryPointName_d, "EntryPointName");
}

bool ChangeSceneBase::init_(sead::Heap* heap) { return true; }

void ChangeSceneBase::calc_() {}

void ChangeSceneBase::leave_() {}

bool ChangeSceneBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487bbcu, 0x10487bc0u, 0x1002a7c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002a748u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002a6d0u>>(type);
}

BOTW_EXPORT(0x021399f4, &ChangeSceneBase::loadParams_);

BOTW_EXPORT(0x02139970, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021399c4, &ChangeSceneBase::init_);
BOTW_EXPORT(0x021399ec, &ChangeSceneBase::calc_);
BOTW_EXPORT(0x021399f0, &ChangeSceneBase::leave_);
BOTW_EXPORT(0x0213bfd8, &ChangeSceneBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
