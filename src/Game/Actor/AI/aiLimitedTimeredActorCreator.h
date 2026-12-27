// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LimitedTimeredActorCreator : public ksys::act::ai::Ai {
  public:
    static void destroy(LimitedTimeredActorCreator* self, u32 flags);

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<f32>> mCreateTimer_s{};
    gptr<const be<f32>> mCreateTimerRand_s{};
    sead::SafeString mCreateActorName_s{};
    gptr<const be<s32>> mCreateLimit_m{};
    sead::SafeString mActorName_m{};
    gptr<void> mGeneratedActorLink_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LimitedTimeredActorCreator, mCreateTimer_s, 0x20);
        BOTW_CHECK_OFFSET(LimitedTimeredActorCreator, mCreateTimerRand_s, 0x24);
        BOTW_CHECK_OFFSET(LimitedTimeredActorCreator, mCreateActorName_s, 0x28);
        BOTW_CHECK_OFFSET(LimitedTimeredActorCreator, mCreateLimit_m, 0x30);
        BOTW_CHECK_OFFSET(LimitedTimeredActorCreator, mActorName_m, 0x34);
        BOTW_CHECK_OFFSET(LimitedTimeredActorCreator, mGeneratedActorLink_a, 0x3c);
    }
};
BOTW_CHECK_SIZE(LimitedTimeredActorCreator, 0x40);

} // namespace uking::ai
