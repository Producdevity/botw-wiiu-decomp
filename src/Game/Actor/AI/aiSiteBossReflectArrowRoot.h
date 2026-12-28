// Dual-mode Wii U / native layout.
#pragma once

#include <array>

#include "Game/Actor/AI/aiObjectPropsCommon.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SiteBossReflectArrowRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x20, 0x1f4);
    gptr<be<bool>> mIsReflectAmongChild_d{};
    gptr<ksys::act::BaseProcLink> mTargetActor_d{};
    std::array<props::ActorHandle, 20> mArrowLinks{};
    std::array<u8, 20> mArrowInactiveFlags{};
    std::array<u8, 20> mArrowField320{};
    std::array<be<u32>, 20> mArrowTimers{};
    be<u32> mArrowCount{};
    be<s32> mField388{};
    be<s32> mField38c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mIsReflectAmongChild_d, 0x214);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mTargetActor_d, 0x218);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mArrowLinks, 0x21c);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mArrowInactiveFlags, 0x30c);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mArrowField320, 0x320);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mArrowTimers, 0x334);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mArrowCount, 0x384);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mField388, 0x388);
        BOTW_CHECK_OFFSET(SiteBossReflectArrowRoot, mField38c, 0x38c);
    }
};
BOTW_CHECK_SIZE(SiteBossReflectArrowRoot, 0x390);

} // namespace uking::ai
