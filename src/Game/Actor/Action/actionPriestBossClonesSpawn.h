// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class PriestBossClonesSpawn : public ksys::act::ai::Action {
  public:
    static PriestBossClonesSpawn* construct(PriestBossClonesSpawn* self, const InitArg* arg);
    void calc_();
    void leave_();
    bool init_(sead::Heap* heap);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x50]{};
    sead::SafeString mASNameForAITree_s{};
    gptr<be<s32>> mDelayFrame_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(PriestBossClonesSpawn, mASNameForAITree_s, 0x60);
        BOTW_CHECK_OFFSET(PriestBossClonesSpawn, mDelayFrame_d, 0x68);
    }
};
BOTW_CHECK_SIZE(PriestBossClonesSpawn, 0x6c);

} // namespace uking::action
