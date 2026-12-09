// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class SiteBossBigFlameBall : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();

  protected:
    u8 mStatePad[0x118]{};
    gptr<const sead::Vector3f> mDestOffset_s{};
    gptr<const sead::Vector3f> mDestOffset1_s{};
    gptr<const be<f32>> mSpeed_m{};
    gptr<const sead::Vector3f> mRotOffset_m{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossBigFlameBall, mDestOffset_s, 0x138);
        BOTW_CHECK_OFFSET(SiteBossBigFlameBall, mDestOffset1_s, 0x13c);
        BOTW_CHECK_OFFSET(SiteBossBigFlameBall, mSpeed_m, 0x140);
        BOTW_CHECK_OFFSET(SiteBossBigFlameBall, mRotOffset_m, 0x144);
    }
};
BOTW_CHECK_SIZE(SiteBossBigFlameBall, 0x148);

} // namespace uking::ai
