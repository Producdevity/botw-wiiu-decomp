// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class JumpToTarget : public ksys::act::ai::Action {
  public:
    static JumpToTarget* construct(JumpToTarget* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    u8 mStatePad[0x60]{};
    sead::SafeString mPreJumpAS_s{};
    sead::SafeString mJumpAS_s{};
    sead::SafeString mLandAS_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(JumpToTarget, mPreJumpAS_s, 0x70);
        BOTW_CHECK_OFFSET(JumpToTarget, mJumpAS_s, 0x78);
        BOTW_CHECK_OFFSET(JumpToTarget, mLandAS_s, 0x80);
    }
};
BOTW_CHECK_SIZE(JumpToTarget, 0x88);

} // namespace uking::action
