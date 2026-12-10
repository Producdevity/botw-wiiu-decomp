// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SetRequestAttention : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool init_(sead::Heap* heap);
    void leave_();
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsOn_s{};
    gptr<const be<bool>> mIsAll_s{};
    sead::SafeString mAttName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SetRequestAttention, mIsOn_s, 0x10);
        BOTW_CHECK_OFFSET(SetRequestAttention, mIsAll_s, 0x14);
        BOTW_CHECK_OFFSET(SetRequestAttention, mAttName_s, 0x18);
    }
};
BOTW_CHECK_SIZE(SetRequestAttention, 0x20);

} // namespace uking::action
