// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiRestLifeSelect.h"

namespace uking::ai {

bool RestLifeSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7c0u, 0x1048d7c4u, 0x1014ac18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014ac08u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014abf8u>>(type);
}

bool RestLifeSelect::init_(sead::Heap* heap) { return true; }

void RestLifeSelect::leave_() {}

void RestLifeSelect::loadParams_() {
    getStaticParam(&mLifeRatio_s, "LifeRatio");
    getStaticParam(&mIsTrgOnly_s, "IsTrgOnly");
    getStaticParam(&mIsEnter_s, "IsEnter");
}

BOTW_EXPORT(0x02873684, &RestLifeSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02873034, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02873088, &RestLifeSelect::init_);
BOTW_EXPORT(0x02873518, &RestLifeSelect::leave_);
BOTW_EXPORT(0x0287351c, &RestLifeSelect::loadParams_);

} // namespace uking::ai
