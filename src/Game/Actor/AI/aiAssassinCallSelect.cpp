// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinCallSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void AssassinCallSelect::loadParams_() {
    botw::abi::call<void>(0x025989a4u, this); // base::loadParams_
    getStaticParam(&mChangeDemoName_s, "ChangeDemoName");
    getStaticParam(&mChangeDemoEPName_s, "ChangeDemoEPName");
}

bool AssassinCallSelect::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x025987acu, this, heap);
}

void AssassinCallSelect::leave_() { botw::abi::call<void>(0x02598958u, this); }

bool AssassinCallSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b468u, 0x1048b46cu, 0x100cf550u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b460u, 0x1048b464u, 0x100cf540u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cf530u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cf520u>>(type);
}

BOTW_EXPORT(0x024f8028, &AssassinCallSelect::loadParams_);

BOTW_EXPORT(0x024f7fc4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02598758u>);
BOTW_EXPORT(0x024f8018, &AssassinCallSelect::init_);
BOTW_EXPORT(0x024f8024, &AssassinCallSelect::leave_);
BOTW_EXPORT(0x024f896c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x024f89b4, &AssassinCallSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
