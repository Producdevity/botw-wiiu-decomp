// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class GolemPartsSelect : public ksys::act::ai::Ai {
  public:
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

    bool isFinished() const;
    bool isFailed() const;

  protected:
    sead::SafeString mArmRModelMatrialName_s{};
    sead::SafeString mArmLModelMatrialName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GolemPartsSelect, mArmRModelMatrialName_s, 0x20);
        BOTW_CHECK_OFFSET(GolemPartsSelect, mArmLModelMatrialName_s, 0x28);
    }
};
BOTW_CHECK_SIZE(GolemPartsSelect, 0x30);

} // namespace uking::ai
