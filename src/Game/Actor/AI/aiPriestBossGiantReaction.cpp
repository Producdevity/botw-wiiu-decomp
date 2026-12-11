#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/AI/aiPriestBossGiantReaction.h"

namespace uking::ai {

void PriestBossGiantReaction::calc_() {
    botw::abi::call<void>(0x025a0444u, this);
    if (mField50 == 0u) {
        auto* dmg_mgr = virtualCall<void*>(rawPtr(mActor), 0xe8u, 126u);
        using DmgMgrType = sead::RuntimeTypeInfo::TypeNode<0x10486254u, 0x10486510u, 0x1013ec60u>;
        if (auto* dmg = dynamicCast<DmgMgrType>(dmg_mgr, 0x1cu)) {
            if (virtualCall<s32>(dmg, 0x1cu, 3u) > 0 && virtualCall<bool>(dmg, 0x1cu, 8u, 22u))
                mField50 = 1u;
        }
    }
    botw::abi::call<void>(0x02820ce4u, this);
}

bool PriestBossGiantReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d378u, 0x1048d37cu, 0x1013ec40u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x1013ec30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013ec20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013ec10u>>(type);
}

BOTW_EXPORT(0x02820c80, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02820e58, &PriestBossGiantReaction::calc_);
BOTW_EXPORT(0x02821078, &aiHandlePendingChildChange);
BOTW_EXPORT(0x028210b4, &aiPostLeave);
BOTW_EXPORT(0x028210c8, &PriestBossGiantReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
