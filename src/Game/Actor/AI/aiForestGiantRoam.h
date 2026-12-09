// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class ForestGiantRoam : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x68]{};
    gptr<const be<f32>> mReturnHomeDist_s{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(ForestGiantRoam, mReturnHomeDist_s, 0x88); }
};
BOTW_CHECK_SIZE(ForestGiantRoam, 0x8c);

} // namespace uking::ai
