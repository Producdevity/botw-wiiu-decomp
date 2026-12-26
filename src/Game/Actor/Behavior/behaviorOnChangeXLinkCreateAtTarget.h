// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"

namespace uking::behavior {

class OnChangeXLinkCreateAtTarget : public ksys::act::ai::Behavior {
  public:
    static OnChangeXLinkCreateAtTarget* construct(OnChangeXLinkCreateAtTarget* self,
                                                  const InitArg* arg);
    static void destroy(OnChangeXLinkCreateAtTarget* self, u32 flags);
    bool init_(sead::Heap* heap);
    void loadParams();

  protected:
    BOTW_PAD(0x14, 0x0c);
    sead::SafeString mTargetUniqueName;
    be<f32> mTargetPos[3];

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateAtTarget, mTargetUniqueName, 0x20);
        BOTW_CHECK_OFFSET(OnChangeXLinkCreateAtTarget, mTargetPos, 0x28);
    }
};
BOTW_CHECK_SIZE(OnChangeXLinkCreateAtTarget, 0x34);

} // namespace uking::behavior
