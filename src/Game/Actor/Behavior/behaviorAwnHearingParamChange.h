// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class AwnHearingParamChange : public ksys::act::ai::Behavior {
  public:
    struct HearingParam {
        be<u32> mVtable;
        be<f32> mValues[6];
    };
    BOTW_CHECK_SIZE(HearingParam, 0x1c);

    static AwnHearingParamChange* construct(AwnHearingParamChange* self, const InitArg* arg);
    void enter();
    void leave();

  protected:
    gptr<const be<f32>> mParam0;
    gptr<const be<f32>> mParam1;
    union {
        be<u32> mHearingParam;
        HearingParam mHearing;
    };

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(AwnHearingParamChange, mParam0, 0x14);
        BOTW_CHECK_OFFSET(AwnHearingParamChange, mParam1, 0x18);
        BOTW_CHECK_OFFSET(AwnHearingParamChange, mHearingParam, 0x1c);
        BOTW_CHECK_OFFSET(AwnHearingParamChange, mHearing, 0x1c);
    }
};
BOTW_CHECK_SIZE(AwnHearingParamChange, 0x38);

} // namespace uking::behavior
