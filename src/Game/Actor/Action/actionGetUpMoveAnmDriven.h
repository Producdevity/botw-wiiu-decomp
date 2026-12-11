// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GetUpMoveAnmDriven : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0xf0);
    sead::SafeString mTargetBoneName_s{};
    be<u8> mBoneActive{};
    BOTW_PAD(0x109, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GetUpMoveAnmDriven, mTargetBoneName_s, 0x100);
        BOTW_CHECK_OFFSET(GetUpMoveAnmDriven, mBoneActive, 0x108);
    }
};
BOTW_CHECK_SIZE(GetUpMoveAnmDriven, 0x10c);

} // namespace uking::action
