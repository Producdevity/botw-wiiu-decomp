// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SystemHide : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    gptr<const be<bool>> mIsOnAttention_s{};
    sead::SafeString mASName_s{};
    be<u32> mSavedField1c{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SystemHide, mIsOnAttention_s, 0x10);
        BOTW_CHECK_OFFSET(SystemHide, mASName_s, 0x14);
        BOTW_CHECK_OFFSET(SystemHide, mSavedField1c, 0x1c);
    }
};
BOTW_CHECK_SIZE(SystemHide, 0x20);

} // namespace uking::action
