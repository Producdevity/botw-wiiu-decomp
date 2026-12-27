// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class AssassinBossIronBallAttack : public ksys::act::ai::Action {
  public:
    struct IronBallSlot {
        u8 raw[0x5c]{};
    };
    BOTW_CHECK_SIZE(IronBallSlot, 0x5c);

    static AssassinBossIronBallAttack* construct(AssassinBossIronBallAttack* self,
                                                 const InitArg* arg);
    static void destroy(AssassinBossIronBallAttack* self, u32 flags);

    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void enterImpl_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mIronBallNum_s{};
    gptr<const be<s32>> mAttackType_s{};
    sead::SafeString mIronBallPartsName_s{};
    sead::Buffer<IronBallSlot> mIronBalls{};
    sead::Buffer<be<u8>> mSpawnedFlags{};
    be<u32> mField30{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mIronBallNum_s, 0x10);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mAttackType_s, 0x14);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mIronBallPartsName_s, 0x18);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mIronBalls, 0x20);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mSpawnedFlags, 0x28);
        BOTW_CHECK_OFFSET(AssassinBossIronBallAttack, mField30, 0x30);
    }
};
BOTW_CHECK_SIZE(AssassinBossIronBallAttack, 0x34);

} // namespace uking::action
