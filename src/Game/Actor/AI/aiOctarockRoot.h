// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class OctarockRoot : public ksys::act::ai::Ai {
  public:
    static OctarockRoot* construct(OctarockRoot* self, const InitArg* arg);
    static void destroy(OctarockRoot* self, u32 flags);
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool handleMessage_(const ksys::Message& message);

  protected:
    struct OctarockEntry18C {
        be<u32> mVal0{};
        u8 mFlag4{};
        u8 mPad5[3]{};
    };
    BOTW_CHECK_SIZE(OctarockEntry18C, 0x8);

    BOTW_PAD(0x20, 0x110);
    gptr<const be<u8>> mFlag130{};
    sead::SafeString mDefaultWigName134{};
    BOTW_PAD(0x13c, 0x18);
    sead::SafeString mItemKeys154[3]{};
    sead::SafeString mExtraActor16C{};
    sead::SafeString mExtraKey174{};
    sead::SafeString mWigName17C{};
    gptr<gptr<void>> mVarPtr184{};
    gptr<gptr<void>> mVarPtr188{};
    OctarockEntry18C mEntries18C[3]{};
    BOTW_PAD(0x1a4, 0x48);
    be<u32> mSub1ec{};
    BOTW_PAD(0x1f0, 0x30);
    u8 mSub220[0x10]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OctarockRoot, mFlag130, 0x130);
        BOTW_CHECK_OFFSET(OctarockRoot, mDefaultWigName134, 0x134);
        BOTW_CHECK_OFFSET(OctarockRoot, mItemKeys154, 0x154);
        BOTW_CHECK_OFFSET(OctarockRoot, mExtraActor16C, 0x16c);
        BOTW_CHECK_OFFSET(OctarockRoot, mExtraKey174, 0x174);
        BOTW_CHECK_OFFSET(OctarockRoot, mWigName17C, 0x17c);
        BOTW_CHECK_OFFSET(OctarockRoot, mVarPtr184, 0x184);
        BOTW_CHECK_OFFSET(OctarockRoot, mVarPtr188, 0x188);
        BOTW_CHECK_OFFSET(OctarockRoot, mEntries18C, 0x18c);
        BOTW_CHECK_OFFSET(OctarockRoot, mSub1ec, 0x1ec);
        BOTW_CHECK_OFFSET(OctarockRoot, mSub220, 0x220);
    }
};
BOTW_CHECK_SIZE(OctarockRoot, 0x230);

} // namespace uking::ai
