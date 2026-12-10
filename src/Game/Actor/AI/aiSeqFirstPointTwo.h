// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SeqFirstPointTwo : public ksys::act::ai::Ai {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    u8 mStatePad[0x4]{};
    gptr<const sead::Vector3f> mTargetPos_d{};
    sead::Vector3f mSavedTargetPos{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SeqFirstPointTwo, mTargetPos_d, 0x24);
        BOTW_CHECK_OFFSET(SeqFirstPointTwo, mSavedTargetPos, 0x28);
    }
};
BOTW_CHECK_SIZE(SeqFirstPointTwo, 0x34);

} // namespace uking::ai
