// Adapted from zeldaret/botw (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "KingSystem/ActorSystem/actAiActionBase.h"

namespace uking::ai {

class CommonPickedItem : public ksys::act::ai::Ai {
  public:
    static CommonPickedItem* construct(CommonPickedItem* self, const InitArg* arg);
    static void destroy(CommonPickedItem* self, u32 flags);
    bool init_(sead::Heap* heap);
    void loadParams_();

    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

    struct FixedSafeString64 {
        gptr<char> mStringTop{};
        be<u32> mVtable{};
        be<s32> mBufferSize{};
        char mBuffer[64]{};
    };
    BOTW_CHECK_SIZE(FixedSafeString64, 0x4c);

  protected:
    gptr<const be<bool>> mCanGetOnBurning_s{};
    gptr<const be<bool>> mIsControlNoticeDo_s{};
    sead::SafeString mGetAttKeyName_s{};
    gptr<const be<bool>> mIsPlayerPut_m{};
    sead::SafeString mDropTable_m{};
    sead::SafeString mDropActor_m{};
    gptr<be<s32>> mGetNumLeft_a{};
    u8 mSub48[0x30]{};
    be<s32> mDropCount78{};
    sead::Buffer<FixedSafeString64> mDropNames{};
    be<s32> mDropCount84{};

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(CommonPickedItem, mCanGetOnBurning_s, 0x20);
        BOTW_CHECK_OFFSET(CommonPickedItem, mIsControlNoticeDo_s, 0x24);
        BOTW_CHECK_OFFSET(CommonPickedItem, mGetAttKeyName_s, 0x28);
        BOTW_CHECK_OFFSET(CommonPickedItem, mIsPlayerPut_m, 0x30);
        BOTW_CHECK_OFFSET(CommonPickedItem, mDropTable_m, 0x34);
        BOTW_CHECK_OFFSET(CommonPickedItem, mDropActor_m, 0x3c);
        BOTW_CHECK_OFFSET(CommonPickedItem, mGetNumLeft_a, 0x44);
        BOTW_CHECK_OFFSET(CommonPickedItem, mSub48, 0x48);
        BOTW_CHECK_OFFSET(CommonPickedItem, mDropCount78, 0x78);
        BOTW_CHECK_OFFSET(CommonPickedItem, mDropNames, 0x7c);
        BOTW_CHECK_OFFSET(CommonPickedItem, mDropCount84, 0x84);
    }
};
BOTW_CHECK_SIZE(CommonPickedItem, 0x88);

} // namespace uking::ai
