// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::action {

class CreateAndReplaceAssassin : public ksys::act::ai::Action {
  public:
    bool init_(sead::Heap* heap);
    void loadParams_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<sead::Vector3f> mOffset_d{};

    static void checkOffsets_() { BOTW_CHECK_OFFSET(CreateAndReplaceAssassin, mOffset_d, 0x10); }
};
BOTW_CHECK_SIZE(CreateAndReplaceAssassin, 0x14);

} // namespace uking::action
