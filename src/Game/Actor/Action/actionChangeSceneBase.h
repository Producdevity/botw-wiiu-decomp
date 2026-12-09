// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class ChangeSceneBase : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<be<s32>> mStartType_d{};
    sead::SafeString mEvflName_d{};
    sead::SafeString mEntryPointName_d{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(ChangeSceneBase, mStartType_d, 0x10);
        BOTW_CHECK_OFFSET(ChangeSceneBase, mEvflName_d, 0x14);
        BOTW_CHECK_OFFSET(ChangeSceneBase, mEntryPointName_d, 0x1c);
    }
};
BOTW_CHECK_SIZE(ChangeSceneBase, 0x24);

} // namespace uking::action
