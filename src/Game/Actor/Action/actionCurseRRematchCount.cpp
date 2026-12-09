// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCurseRRematchCount.h"

namespace uking::action {

void CurseRRematchCount::loadParams_() {
    getDynamicParam(&mRematchCount_d, "RematchCount");
    getDynamicParam(&mCurseRType_d, "CurseRType");
    getDynamicParam(&mGameDataStringCounterName_d, "GameDataStringCounterName");
}

bool CurseRRematchCount::init_(sead::Heap* heap) { return true; }

bool CurseRRematchCount::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e68u, 0x10486e6cu, 0x1000c0b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c0a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c094u>>(type);
}

BOTW_EXPORT(0x020716a4, &CurseRRematchCount::loadParams_);

BOTW_EXPORT(0x020714f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0207169c, &CurseRRematchCount::init_);
BOTW_EXPORT(0x02071eac, &CurseRRematchCount::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
