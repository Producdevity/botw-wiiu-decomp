// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class GetUpBase : public ksys::act::ai::Action {
  public:
    static void destroy(GetUpBase* self, u32 flags);

    void leave_();
    bool isFinished() const;
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;
    bool isChangeable() const;
    void loadParams_();

  protected:
    u8 mStatePad[0x8]{};
    sead::SafeString mASName_s{};
    gptr<const sead::Vector3f> mRootOffset_s{};
    u8 mPad_1[0xc8]{};
    gptr<void> mCRBOffsetUnit_a{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(GetUpBase, mASName_s, 0x18);
        BOTW_CHECK_OFFSET(GetUpBase, mRootOffset_s, 0x20);
        BOTW_CHECK_OFFSET(GetUpBase, mCRBOffsetUnit_a, 0xec);
    }
};
BOTW_CHECK_SIZE(GetUpBase, 0xf0);

} // namespace uking::action
