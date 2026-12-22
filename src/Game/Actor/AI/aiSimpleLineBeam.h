// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SimpleLineBeam : public ksys::act::ai::Ai {
  public:
    struct BeamActorLink {
        u8 mPad00[0x0c]{};
        be<u32> mSenderId[4]{};
        u8 mFlag1C{};
        u8 mPad1D[3]{};
        be<u32> mVtable{};
    };
    BOTW_CHECK_SIZE(BeamActorLink, 0x24);

    static SimpleLineBeam* construct(SimpleLineBeam* self, const InitArg* arg);
    bool handleMessage_(const ksys::Message& message);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BeamActorLink mLinkA{};
    BeamActorLink mLinkB{};
    be<u16> mFlags68{};
    u8 mPad6A[2]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SimpleLineBeam, mLinkA, 0x20);
        BOTW_CHECK_OFFSET(SimpleLineBeam, mLinkB, 0x44);
        BOTW_CHECK_OFFSET(SimpleLineBeam, mFlags68, 0x68);
    }
};
BOTW_CHECK_SIZE(SimpleLineBeam, 0x6c);

} // namespace uking::ai
