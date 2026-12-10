// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class SwimMoveOneTimeAS : public ksys::act::ai::Action {
  public:
    void enter_(ksys::act::ai::InlineParamPack* params);
    void calc_();
    bool init_(sead::Heap* heap);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    void loadParams_();

  protected:
    BOTW_PAD(0x10, 0x8c);
    gptr<const be<bool>> mIsIgnoreSameKey_s{};
    sead::SafeString mASName_s{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SwimMoveOneTimeAS, mIsIgnoreSameKey_s, 0x9c);
        BOTW_CHECK_OFFSET(SwimMoveOneTimeAS, mASName_s, 0xa0);
    }
};
BOTW_CHECK_SIZE(SwimMoveOneTimeAS, 0xa8);

} // namespace uking::action
