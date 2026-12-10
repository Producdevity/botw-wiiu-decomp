// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class OnetimeHoverASPlay : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool isFinished() const;
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x18);
    gptr<const be<bool>> mIsIgnoreSameAS_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(OnetimeHoverASPlay, mIsIgnoreSameAS_s, 0x28);
        BOTW_CHECK_OFFSET(OnetimeHoverASPlay, mASName_s, 0x2c);
    }
};
BOTW_CHECK_SIZE(OnetimeHoverASPlay, 0x34);

} // namespace uking::action
