// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGuardianMiniBeamAttack.h"
#include "Game/Actor/AI/aiSkeleton.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

GuardianMiniBeamAttack* GuardianMiniBeamAttack::construct(GuardianMiniBeamAttack* self,
                                                          const InitArg* arg) {
    if (!self) {
        self = static_cast<GuardianMiniBeamAttack*>(action::detail::allocObject(0x1b0u));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(0x026a487cu, self, arg);
    action::detail::setVtable(self, 0xc, 0x10108d48u);

    auto init_str = [&](s32 off) {
        action::detail::writeGuestPtr(self, off, 0x10263a00u);
        action::detail::writeGuestPtr(self, off + 4, 0x10263910u);
    };
    init_str(0x160);
    action::detail::writeField<u32>(self, 0x168, 0u);
    action::detail::writeField<u32>(self, 0x16c, 0u);
    init_str(0x170);
    init_str(0x178);
    init_str(0x180);
    action::detail::writeField<u32>(self, 0x188, 0u);
    action::detail::writeField<u32>(self, 0x18c, 0u);
    action::detail::writeField<u32>(self, 0x190, 0u);

    const u32 f_zero = action::detail::readGlobal<u32>(0x10108c00u);
    for (s32 off = 0x194; off <= 0x1a4; off += 4)
        action::detail::writeField<u32>(self, off, f_zero);
    action::detail::writeField<u32>(self, 0x1a8, action::detail::readGlobal<u32>(0x10108c04u));
    action::detail::writeField<u32>(self, 0x1ac, f_zero);
    return self;
}

void GuardianMiniBeamAttack::loadParams_() {
    botw::abi::call<void>(0x026a52ecu, this); // uking::ai::GuideBeamAttackEnemyBattle::loadParams_
    getStaticParam(&mHeadNodeName_s, "HeadNodeName");
    getStaticParam(&mAttackInterval_s, "AttackInterval");
    getStaticParam(&mEndShaderASFrame_s, "EndShaderASFrame");
    getStaticParam(&mLoopShaderASName_s, "LoopShaderASName");
    getStaticParam(&mEndShaderASName_s, "EndShaderASName");
    getStaticParam(&mPreLaunchEffectName_s, "PreLaunchEffectName");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsFinalBattle_s, "IsFinalBattle");
    getStaticParam(&mInDirAngle_s, "InDirAngle");
}

BOTW_EXPORT(0x02682d48, &GuardianMiniBeamAttack::construct);
BOTW_EXPORT(0x02684580, &GuardianMiniBeamAttack::loadParams_);

BOTW_EXPORT(0x02682ef0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026a4a38u>);
BOTW_EXPORT(0x02684da8, &aiHandlePendingChildChange);

} // namespace uking::ai
