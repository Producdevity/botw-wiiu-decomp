// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KakarikoKokkoTimeline : public ksys::act::ai::Ai {
  public:
    static KakarikoKokkoTimeline* construct(KakarikoKokkoTimeline* self, const InitArg* arg);

    void loadParams_();

    void leave_();

  protected:
    u8 mStatePad[0x34]{};
    sead::SafeString mForceChangeChildKeyName_s{};
    sead::SafeString mStartForceChangeFlagName_s{};
    sead::SafeString mEndForceChangeFlagName_s{};
    sead::SafeString mCheckGatheredFlagName_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KakarikoKokkoTimeline, mForceChangeChildKeyName_s, 0x54);
        BOTW_CHECK_OFFSET(KakarikoKokkoTimeline, mStartForceChangeFlagName_s, 0x5c);
        BOTW_CHECK_OFFSET(KakarikoKokkoTimeline, mEndForceChangeFlagName_s, 0x64);
        BOTW_CHECK_OFFSET(KakarikoKokkoTimeline, mCheckGatheredFlagName_m, 0x6c);
    }
};
BOTW_CHECK_SIZE(KakarikoKokkoTimeline, 0x74);

} // namespace uking::ai
