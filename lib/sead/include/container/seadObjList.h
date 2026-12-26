// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "container/seadListImpl.h"

namespace sead {

class FreeList {
  public:
    void* work() const { return mWork; }
    void free(void* ptr) {
        auto* node = static_cast<Node*>(ptr);
        node->mNextFree = static_cast<Node*>(mFree);
        mFree = node;
    }

  private:
    struct Node {
        gptr<Node> mNextFree;
    };

    gptr<Node> mFree;
    gptr<void> mWork;
};
BOTW_CHECK_SIZE(FreeList, 8);

/// List that stores its items in a buffer of its own.
template <typename T> class ObjList : public ListImpl {
  public:
    void clear() {
        for (ListNode* node = mStartEnd.mNext; node != &mStartEnd;) {
            ListNode* const next = node->mNext;
            node->erase();
            mCount = mCount - 1;
            mFreeList.free(reinterpret_cast<Item*>(reinterpret_cast<u8*>(node) - sizeof(T)));
            node = next;
        }
    }

  private:
    struct Item {
        T mValue;
        ListNode mNode;
    };

    FreeList mFreeList;
};

} // namespace sead
