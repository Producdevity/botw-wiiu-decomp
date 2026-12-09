// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class StalHeadLifted : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    void loadParams_();

  protected:
    u8 mStatePad[0x40]{};
    gptr<const be<f32>> mEscapeSpeed_s{};
    gptr<const sead::Vector3f> mEscapeDir_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(StalHeadLifted, mEscapeSpeed_s, 0x60);
        BOTW_CHECK_OFFSET(StalHeadLifted, mEscapeDir_s, 0x64);
    }
};
BOTW_CHECK_SIZE(StalHeadLifted, 0x68);

} // namespace uking::ai
