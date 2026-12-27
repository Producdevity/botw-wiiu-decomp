// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LastBossRoot : public ksys::act::ai::Ai {
  public:
    static LastBossRoot* construct(LastBossRoot* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    void loadParams_();

    bool hasPreDeleteCb();

  protected:
    gptr<const be<s32>> mForceRecoverHitMax_s{};
    gptr<const be<s32>> mForceRecoverDamageMax_s{};
    gptr<const be<s32>> mAddForceRecoverHitNum_s{};
    gptr<const be<s32>> mAddForceRecoverDamage_s{};
    gptr<const be<f32>> mAuraHPRate_s{};
    sead::SafeString mAuraDemoName_s{};
    sead::SafeString mAuraEntryName_s{};
    sead::SafeString mAuraWallEntry_s{};
    sead::SafeString mAuraDemoDownEntry_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LastBossRoot, mForceRecoverHitMax_s, 0x20);
        BOTW_CHECK_OFFSET(LastBossRoot, mForceRecoverDamageMax_s, 0x24);
        BOTW_CHECK_OFFSET(LastBossRoot, mAddForceRecoverHitNum_s, 0x28);
        BOTW_CHECK_OFFSET(LastBossRoot, mAddForceRecoverDamage_s, 0x2c);
        BOTW_CHECK_OFFSET(LastBossRoot, mAuraHPRate_s, 0x30);
        BOTW_CHECK_OFFSET(LastBossRoot, mAuraDemoName_s, 0x34);
        BOTW_CHECK_OFFSET(LastBossRoot, mAuraEntryName_s, 0x3c);
        BOTW_CHECK_OFFSET(LastBossRoot, mAuraWallEntry_s, 0x44);
        BOTW_CHECK_OFFSET(LastBossRoot, mAuraDemoDownEntry_s, 0x4c);
    }
};
BOTW_CHECK_SIZE(LastBossRoot, 0x54);

} // namespace uking::ai
