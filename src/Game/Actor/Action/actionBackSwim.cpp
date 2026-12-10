// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackSwim.h"

namespace uking::action {

bool BackSwim::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487838u, 0x10487834u, 0x100209d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x104875b8u, 0x104875bcu, 0x100209c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100209b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100209a8u>>(type);
}

bool BackSwim::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0245ca08u, this, heap);
}
void BackSwim::leave_() { botw::abi::tail_call<void>(0x0245cc48u, this); }

void BackSwim::loadParams_() {
    botw::abi::call<void>(0x0245cc9cu, this);
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mRotAddRatio_s, "RotAddRatio");
    getStaticParam(&mFinishDist_s, "FinishDist");
    getStaticParam(&mDecelRatio_s, "DecelRatio");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mIsCheckCliff_s, "IsCheckCliff");
}

BOTW_EXPORT(0x020fe9a4, &BackSwim::loadParams_);
BOTW_EXPORT(0x020fdaac, &BackSwim::init_);
BOTW_EXPORT(0x020fe9a0, &BackSwim::leave_);
BOTW_EXPORT(0x020feec0, &BackSwim::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
