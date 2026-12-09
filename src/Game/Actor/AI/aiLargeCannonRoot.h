// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class LargeCannonRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<f32>> mSearchMaxDist_s{};
    gptr<const be<f32>> mSearchMinDist_s{};
    gptr<const be<f32>> mSearchDistMargin_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(LargeCannonRoot, mSearchMaxDist_s, 0x20);
        BOTW_CHECK_OFFSET(LargeCannonRoot, mSearchMinDist_s, 0x24);
        BOTW_CHECK_OFFSET(LargeCannonRoot, mSearchDistMargin_s, 0x28);
    }
};
BOTW_CHECK_SIZE(LargeCannonRoot, 0x2c);

} // namespace uking::ai
