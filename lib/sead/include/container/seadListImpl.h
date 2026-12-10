// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"

namespace sead {

class ListNode {
  public:
    void insertBack(ListNode* node);
    void insertFront(ListNode* node);
    void erase();

    gptr<ListNode> mPrev;
    gptr<ListNode> mNext;
};
BOTW_CHECK_SIZE(ListNode, 8);

class ListImpl {
  public:
    void swap(ListNode* n1, ListNode* n2);
    ListNode* nth(s32 n) const;
    ListNode* popBack();
    ListNode* popFront();
    s32 indexOf(const ListNode* node) const;
    void clear();

    ListNode mStartEnd;
    be<s32> mCount;
};
BOTW_CHECK_SIZE(ListImpl, 12);

} // namespace sead
