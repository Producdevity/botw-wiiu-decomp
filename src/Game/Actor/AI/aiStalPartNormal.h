// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StalPartNormal : public ksys::act::ai::Ai {
  public:
    static StalPartNormal* construct(StalPartNormal* self, const InitArg* arg);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mTerritoryArea_s{};
    gptr<const be<f32>> mCatchArea_s{};
    gptr<const be<f32>> mWaitTimer_s{};
    gptr<const sead::Vector3f> mTgtOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalPartNormal, mTerritoryArea_s, 0x20);
        BOTW_CHECK_OFFSET(StalPartNormal, mCatchArea_s, 0x24);
        BOTW_CHECK_OFFSET(StalPartNormal, mWaitTimer_s, 0x28);
        BOTW_CHECK_OFFSET(StalPartNormal, mTgtOffset_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(StalPartNormal, 0x30);

} // namespace uking::ai
