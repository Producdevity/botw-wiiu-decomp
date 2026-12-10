// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class RagdollFreeze : public ksys::act::ai::Action {
  public:
    void calc_();
    void loadParams_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    BOTW_PAD(0x10, 0x30);
    gptr<const sead::Vector3f> mDownFrontCtrlOffset_s{};
    gptr<const sead::Vector3f> mDownBackCtrlOffset_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(RagdollFreeze, mDownFrontCtrlOffset_s, 0x40);
        BOTW_CHECK_OFFSET(RagdollFreeze, mDownBackCtrlOffset_s, 0x44);
    }
};
BOTW_CHECK_SIZE(RagdollFreeze, 0x48);

} // namespace uking::action
