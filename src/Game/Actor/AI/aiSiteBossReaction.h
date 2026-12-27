// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossReaction : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void loadParams_();

    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x1c]{};
    gptr<const be<bool>> mIsChangeEffectiveDamage_s{};
    u8 mField40{};
    u8 mField41{};
    u8 mField42{};
    u8 mField43{};
    be<u32> mField44{};
    BOTW_PAD(0x48, 0x24);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossReaction, mIsChangeEffectiveDamage_s, 0x3c);
        BOTW_CHECK_OFFSET(SiteBossReaction, mField40, 0x40);
        BOTW_CHECK_OFFSET(SiteBossReaction, mField41, 0x41);
        BOTW_CHECK_OFFSET(SiteBossReaction, mField42, 0x42);
        BOTW_CHECK_OFFSET(SiteBossReaction, mField43, 0x43);
        BOTW_CHECK_OFFSET(SiteBossReaction, mField44, 0x44);
    }
};
BOTW_CHECK_SIZE(SiteBossReaction, 0x6c);

} // namespace uking::ai
