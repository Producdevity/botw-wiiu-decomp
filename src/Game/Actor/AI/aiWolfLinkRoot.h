// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class WolfLinkRoot : public ksys::act::ai::Ai {
  public:
    static WolfLinkRoot* construct(WolfLinkRoot* self, const InitArg* arg);
    bool init_(sead::Heap* heap);
    void enter_(ksys::act::ai::InlineParamPack* params);
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    sead::Vector3f mSavedForward{};
    be<f32> mField2C{};
    be<f32> mField30{};
    BOTW_PAD(0x34, 0x10);
    u8 mCb44[0x18]{};
    u8 mCb5C[0x14]{};
    u8 mCb70[0x20]{};
    gptr<ksys::act::Actor> mWolfActor{};
    gptr<void> mWolfParamObj{};
    u8 mField98{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(WolfLinkRoot, mSavedForward, 0x20);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mField2C, 0x2c);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mField30, 0x30);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mCb44, 0x44);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mCb5C, 0x5c);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mCb70, 0x70);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mWolfActor, 0x90);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mWolfParamObj, 0x94);
        BOTW_CHECK_OFFSET(WolfLinkRoot, mField98, 0x98);
    }
};

} // namespace uking::ai
