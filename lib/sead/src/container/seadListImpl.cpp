// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "container/seadListImpl.h"

#include "botw/abi.h"

namespace sead {

void ListNode::insertBack(ListNode* node) {
    ListNode* next = mNext;
    mNext = node;
    node->mNext = next;
    node->mPrev = this;
    if (next != nullptr)
        next->mPrev = node;
}

void ListNode::insertFront(ListNode* node) {
    ListNode* prev = mPrev;
    mPrev = node;
    node->mNext = this;
    node->mPrev = prev;
    if (prev != nullptr)
        prev->mNext = node;
}

void ListNode::erase() {
    ListNode* prev = mPrev;
    if (prev != nullptr)
        prev->mNext = mNext;
    ListNode* next = mNext;
    if (next != nullptr)
        next->mPrev = mPrev;
    mNext = nullptr;
    mPrev = nullptr;
}

void ListImpl::swap(ListNode* n1, ListNode* n2) {
    if (n1 == n2)
        return;

    ListNode* n2_prev = n2->mPrev;
    ListNode* n1_prev = n1->mPrev;
    if (n2_prev != n1) {
        n1->erase();
        n2_prev->insertBack(n1);
    }
    if (n1_prev != n2) {
        n2->erase();
        n1_prev->insertBack(n2);
    }
}

ListNode* ListImpl::nth(s32 n) const {
    if (static_cast<u32>(n) >= static_cast<u32>(static_cast<s32>(mCount)))
        return nullptr;

    ListNode* node = mStartEnd.mNext;
    for (s32 i = 0; i < n; ++i)
        node = node->mNext;
    return node;
}

ListNode* ListImpl::popBack() {
    if (static_cast<s32>(mCount) <= 0)
        return nullptr;

    ListNode* back = mStartEnd.mPrev;
    back->erase();
    mCount = static_cast<s32>(mCount) - 1;
    return back;
}

ListNode* ListImpl::popFront() {
    if (static_cast<s32>(mCount) <= 0)
        return nullptr;

    ListNode* front = mStartEnd.mNext;
    front->erase();
    mCount = static_cast<s32>(mCount) - 1;
    return front;
}

s32 ListImpl::indexOf(const ListNode* node) const {
    const ListNode* cur = mStartEnd.mNext;
    s32 idx = 0;
    while (cur != &mStartEnd) {
        if (cur == node)
            return idx;
        cur = cur->mNext;
        ++idx;
    }
    return -1;
}

void ListImpl::clear() {
    ListNode* node = mStartEnd.mNext;
    while (node != &mStartEnd) {
        ListNode* next = node->mNext;
        node->mPrev = nullptr;
        node->mNext = nullptr;
        node = next;
    }
    mStartEnd.mPrev = &mStartEnd;
    mStartEnd.mNext = &mStartEnd;
    mCount = 0;
}

BOTW_EXPORT(0x0308e7c8, &ListNode::insertBack);
BOTW_EXPORT(0x0308e7e8, &ListNode::insertFront);
BOTW_EXPORT(0x0308e808, &ListNode::erase);
BOTW_EXPORT(0x0308e840, &ListImpl::swap);
BOTW_EXPORT(0x0308e8d0, &ListImpl::popBack);
BOTW_EXPORT(0x0308e924, &ListImpl::popFront);
BOTW_EXPORT(0x0308e9e8, &ListImpl::clear);

} // namespace sead
