// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CreateAndReplaceAssassin : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void calc_();
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mOffset_d{};
    gptr<void> mCreatedActor{};
    be<u8> mReplaced{};
    BOTW_PAD(0x19, 0x03);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CreateAndReplaceAssassin, mOffset_d, 0x10);
        BOTW_CHECK_OFFSET(CreateAndReplaceAssassin, mCreatedActor, 0x14);
        BOTW_CHECK_OFFSET(CreateAndReplaceAssassin, mReplaced, 0x18);
    }
};
BOTW_CHECK_SIZE(CreateAndReplaceAssassin, 0x1c);

} // namespace uking::action
