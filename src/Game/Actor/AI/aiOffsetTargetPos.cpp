// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiOffsetTargetPos.h"

namespace uking::ai {

void OffsetTargetPos::loadParams_() {
    botw::abi::call<void>(0x02919b40u, this); // base::loadParams_
    getStaticParam(&mDir_s, "Dir");
    getStaticParam(&mOffset_s, "Offset");
    getStaticParam(&mMinDist_s, "MinDist");
    getStaticParam(&mSideDist_s, "SideDist");
    getStaticParam(&mIsRandSide_s, "IsRandSide");
}

bool OffsetTargetPos::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02919904u, this, heap);
}

void OffsetTargetPos::leave_() { botw::abi::call<void>(0x02919b3cu, this); }

bool OffsetTargetPos::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cf68u, 0x1048cf64u, 0x101351a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048cf60u, 0x1048cf5cu, 0x10135190u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10135180u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10135170u>>(type);
}

BOTW_EXPORT(0x027e0ac4, &OffsetTargetPos::loadParams_);

BOTW_EXPORT(0x027e0a60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x029198b0u>);
BOTW_EXPORT(0x027e0ab4, &OffsetTargetPos::init_);
BOTW_EXPORT(0x027e0ac0, &OffsetTargetPos::leave_);
BOTW_EXPORT(0x027e109c, &OffsetTargetPos::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
