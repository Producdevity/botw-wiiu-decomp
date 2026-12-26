// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include <type_traits>

#include "container/seadListImpl.h"

namespace sead {

template <typename T> class TList;

// A list node that knows its list. T is usually a pointer to the object that contains the node.
template <typename T> class TListNode : public ListNode {
  public:
    explicit TListNode(T data) : mData(data) {
        mPrev = nullptr;
        mNext = nullptr;
    }

    // Removes the node from its list, if it is in one.
    void erase() {
        if (TList<T>* const list = mList)
            list->erase(this);
    }

    using Storage = std::conditional_t<std::is_pointer_v<T>, gptr<std::remove_pointer_t<T>>, T>;

    Storage mData;
    gptr<TList<T>> mList;
};

template <typename T> class TList : public ListImpl {
  public:
    TList() {
        mStartEnd.mPrev = &mStartEnd;
        mStartEnd.mNext = &mStartEnd;
        mCount = 0;
    }

    // Moves the node to the end of this list.
    void pushBack(TListNode<T>* node) {
        node->erase();
        node->mList = this;
        mStartEnd.insertFront(node);
        mCount = mCount + 1;
    }

    // The node must be in this list.
    void erase(TListNode<T>* node) {
        node->mList = nullptr;
        node->ListNode::erase();
        mCount = mCount - 1;
    }

    class iterator {
      public:
        explicit iterator(ListNode* node) : mNode(node) {}
        T operator*() const { return static_cast<TListNode<T>*>(mNode)->mData; }
        iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        bool operator==(const iterator& other) const { return mNode == other.mNode; }

      private:
        ListNode* mNode;
    };

    iterator begin() { return iterator(mStartEnd.mNext); }
    iterator end() { return iterator(&mStartEnd); }
};

} // namespace sead
