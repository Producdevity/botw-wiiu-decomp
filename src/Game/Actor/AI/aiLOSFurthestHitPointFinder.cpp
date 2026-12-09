// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiLOSFurthestHitPointFinder.h"

namespace uking::ai {

bool LOSFurthestHitPointFinder::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ca70u, 0x1048ca74u, 0x101200f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101200e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101200d4u>>(type);
}

bool LOSFurthestHitPointFinder::init_(sead::Heap* heap) { return true; }

void LOSFurthestHitPointFinder::leave_() {}

void LOSFurthestHitPointFinder::loadParams_() {
    getStaticParam(&mMaxNumCheck_s, "MaxNumCheck");
    getStaticParam(&mCheckDistance_s, "CheckDistance");
    getStaticParam(&mOnlyCheckBehind_s, "OnlyCheckBehind");
    getStaticParam(&mUseActionB_s, "UseActionB");
}

BOTW_EXPORT(0x02732218, &LOSFurthestHitPointFinder::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02731734, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02731788, &LOSFurthestHitPointFinder::init_);
BOTW_EXPORT(0x02731f6c, &LOSFurthestHitPointFinder::leave_);
BOTW_EXPORT(0x02731f70, &LOSFurthestHitPointFinder::loadParams_);

} // namespace uking::ai
