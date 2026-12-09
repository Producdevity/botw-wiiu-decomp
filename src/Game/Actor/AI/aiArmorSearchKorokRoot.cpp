// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiArmorSearchKorokRoot.h"

namespace uking::ai {

bool ArmorSearchKorokRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b398u, 0x1048b39cu, 0x100cc24cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cc23cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cc22cu>>(type);
}

bool ArmorSearchKorokRoot::init_(sead::Heap* heap) { return true; }

void ArmorSearchKorokRoot::leave_() {}

void ArmorSearchKorokRoot::loadParams_() {
    getStaticParam(&mSearchKorokDis_s, "SearchKorokDis");
    getStaticParam(&mSearchRefreshFrame_s, "SearchRefreshFrame");
}

BOTW_EXPORT(0x024e4c88, &ArmorSearchKorokRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024e3374, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024e33c8, &ArmorSearchKorokRoot::init_);
BOTW_EXPORT(0x024e3e6c, &ArmorSearchKorokRoot::leave_);
BOTW_EXPORT(0x024e3e70, &ArmorSearchKorokRoot::loadParams_);

} // namespace uking::ai
