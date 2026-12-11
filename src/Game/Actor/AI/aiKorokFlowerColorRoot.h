// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class KorokFlowerColorRoot : public ksys::act::ai::Ai {
  public:
    void loadParams_();

    bool init_(sead::Heap* heap);
    void calc_();
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    gptr<const be<s32>> mKorokFlowerColorNum_m{};
    be<u8> mIsChanged{};
    BOTW_PAD(0x25, 0x03);
    u8 mSubobject28[0x04]{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(KorokFlowerColorRoot, mKorokFlowerColorNum_m, 0x20);
        BOTW_CHECK_OFFSET(KorokFlowerColorRoot, mIsChanged, 0x24);
        BOTW_CHECK_OFFSET(KorokFlowerColorRoot, mSubobject28, 0x28);
    }
};
BOTW_CHECK_SIZE(KorokFlowerColorRoot, 0x2c);

} // namespace uking::ai
