// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class NeckParamChange : public ksys::act::ai::Behavior {
  public:
    static NeckParamChange* construct(NeckParamChange* self, const InitArg* arg);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<const be<f32>> mParams[10];
    union {
        be<u32> mSavedParam;
        be<f32> mSavedValues[9];
    };

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(NeckParamChange, mParams, 0x14);
        BOTW_CHECK_OFFSET(NeckParamChange, mSavedParam, 0x3c);
    }
};
BOTW_CHECK_SIZE(NeckParamChange, 0x60);

} // namespace uking::behavior
