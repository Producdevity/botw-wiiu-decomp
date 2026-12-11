// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "prim/seadSafeString.h"

namespace uking::behavior {

class EyeBlink : public ksys::act::ai::Behavior {
  public:
    static EyeBlink* construct(EyeBlink* self, const InitArg* arg);
    static void destroy(EyeBlink* self, u32 flags);
    bool init_(void* heap);
    void enter();
    void calc();
    void leave();

  protected:
    gptr<void> mParam0;
    gptr<void> mParam1;
    gptr<void> mParam2;
    sead::SafeString mNameA;
    sead::SafeString mNameB;
    gptr<void> mParam3;
    be<f32> mTimer;

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(EyeBlink, mParam0, 0x14);
        BOTW_CHECK_OFFSET(EyeBlink, mNameA, 0x20);
        BOTW_CHECK_OFFSET(EyeBlink, mNameB, 0x28);
        BOTW_CHECK_OFFSET(EyeBlink, mParam3, 0x30);
        BOTW_CHECK_OFFSET(EyeBlink, mTimer, 0x34);
    }
};
BOTW_CHECK_SIZE(EyeBlink, 0x38);

} // namespace uking::behavior
