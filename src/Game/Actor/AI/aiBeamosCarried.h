// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class BeamosCarried : public ksys::act::ai::Ai {
  public:
    struct SharedCarryData {
        be<u32> vptr{};
        u8 mSubData[0xc]{};
        be<s32> mRefCount{};
    };
    BOTW_CHECK_SIZE(SharedCarryData, 0x14);
    BOTW_CHECK_OFFSET(SharedCarryData, mSubData, 0x4);
    BOTW_CHECK_OFFSET(SharedCarryData, mRefCount, 0x10);

    static void destroy(BeamosCarried* self, u32 flags);
    bool init_(void* heap);
    bool updateForPreDelete();
    void leave_();

  protected:
    u8 mStatePad[0xd4]{};
    gptr<gptr<SharedCarryData>> mCarryDataSlot{};
    gptr<gptr<SharedCarryData>> mActiveCarryDataSlot{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(BeamosCarried, mCarryDataSlot, 0xf4);
        BOTW_CHECK_OFFSET(BeamosCarried, mActiveCarryDataSlot, 0xf8);
    }
};
BOTW_CHECK_SIZE(BeamosCarried, 0xfc);

} // namespace uking::ai
