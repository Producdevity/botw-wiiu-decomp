// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class MagneGearEmbeded : public ksys::act::ai::Action {
  public:
    static void destroy(MagneGearEmbeded* self, u32 flags);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<void> mHingeConstraint{};
    gptr<void> mSliderConstraints[4]{};
    gptr<void> mExtraData{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(MagneGearEmbeded, mHingeConstraint, 0x10);
        BOTW_CHECK_OFFSET(MagneGearEmbeded, mSliderConstraints, 0x14);
        BOTW_CHECK_OFFSET(MagneGearEmbeded, mExtraData, 0x24);
    }
};
BOTW_CHECK_SIZE(MagneGearEmbeded, 0x28);

} // namespace uking::action
