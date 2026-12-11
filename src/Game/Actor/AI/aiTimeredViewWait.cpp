#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiTimeredViewWait.h"

namespace uking::ai {

void TimeredViewWait::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x0295f628u, this, params);
    const u32 rand_max = static_cast<u32>(*rawPtr(mRandTime_s));
    const u32 r = randomU32(globalRandom(), rand_max);
    const s32 total =
        static_cast<s32>(static_cast<u32>(static_cast<s32>(*rawPtr(mBaseTime_s))) + r);
    mTimer = static_cast<f32>(total);
}

bool TimeredViewWait::isChangeable() const { return forwardChildBool<0x34u>(this); }

bool TimeredViewWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e050u, 0x1048e054u, 0x1016a838u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c4fcu, 0x1048c500u, 0x1016a828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016a818u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016a808u>>(type);
}

BOTW_EXPORT(0x02935a40, &TimeredViewWait::enter_);
BOTW_EXPORT(0x02935bf4, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02935c30, &aiPostLeave);
BOTW_EXPORT(0x02935c3c, &TimeredViewWait::isChangeable);
BOTW_EXPORT(0x02935d2c, &TimeredViewWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02935e28, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
