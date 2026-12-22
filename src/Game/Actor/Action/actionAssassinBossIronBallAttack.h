// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AssassinBossIronBallAttack : public ksys::act::ai::Action {
  public:
    static AssassinBossIronBallAttack* construct(AssassinBossIronBallAttack* self,
                                                 const InitArg* arg);
    static void destroy(AssassinBossIronBallAttack* self, u32 flags);

    void enter_(ksys::act::ai::InlineParamPack* params);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<s32>> mAttackType_s{};
    sead::SafeString mIronBallPartsName_s{};
    BOTW_PAD(0x20, 0x14);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mIronBallNum_s, 0x10);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mAttackType_s, 0x14);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mIronBallPartsName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(AssassinBossIronBallAttack, 0x34);

} // namespace uking::action
