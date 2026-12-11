// Dual-mode Wii U / native layout.
#pragma once

#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

class SignalFlowchartRootAI : public ksys::act::ai::Ai {
  public:
    void leave_();
    bool checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const;

  protected:
    struct ListNode {
        gptr<ListNode> mPrev{};
        gptr<ListNode> mNext{};
    };
    BOTW_CHECK_SIZE(ListNode, 0x08);

    BOTW_PAD(0x20, 0x18);
    u8 mSubobject38[0x19c]{};
    ListNode mListHead{};
    be<u32> mListCount{};
    be<s32> mField1E0{};
    be<s32> mField1E4{};
    be<u32> mField1E8{};
    be<u8> mFlag1EC{};
    be<u8> mFlag1ED{};
    BOTW_PAD(0x1ee, 0x02);

    static void checkOffsets_() {
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mSubobject38, 0x38);
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mListHead, 0x1d4);
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mListCount, 0x1dc);
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mField1E0, 0x1e0);
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mField1E4, 0x1e4);
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mField1E8, 0x1e8);
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mFlag1EC, 0x1ec);
        BOTW_CHECK_OFFSET(SignalFlowchartRootAI, mFlag1ED, 0x1ed);
    }
};
BOTW_CHECK_SIZE(SignalFlowchartRootAI, 0x1f0);

} // namespace uking::ai
