// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class EventMiniGameTimerWrite : public ksys::act::ai::Action {
  public:
    static EventMiniGameTimerWrite* construct(EventMiniGameTimerWrite* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    bool oneShot_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    sead::SafeString mGameDataIntNameMintues_d{};
    sead::SafeString mGameDataIntNameSeconds_d{};
    sead::SafeString mGameDataIntNameMiliseconds_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EventMiniGameTimerWrite, mGameDataIntNameMintues_d, 0x10);
        BOTW_CHECK_OFFSET(EventMiniGameTimerWrite, mGameDataIntNameSeconds_d, 0x18);
        BOTW_CHECK_OFFSET(EventMiniGameTimerWrite, mGameDataIntNameMiliseconds_d, 0x20);
    }
};
BOTW_CHECK_SIZE(EventMiniGameTimerWrite, 0x28);

} // namespace uking::action
