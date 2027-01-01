// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "container/seadTreeNode.h"

#include "botw/abi.h"

namespace sead {

namespace {
constexpr u32 kOperatorNew = 0x0308e578u;
} // namespace

void TreeNode::clearLinks() {
    mPrev = nullptr;
    mNext = nullptr;
    mChild = nullptr;
    mParent = nullptr;
}

TreeNode* TreeNode::construct(TreeNode* self) {
    if (!self) {
        self = botw::abi::call<TreeNode*>(kOperatorNew, static_cast<u32>(sizeof(TreeNode)));
        if (!self)
            return nullptr;
    }
    self->clearLinks();
    return self;
}

void TreeNode::detachSubTree() {
    TreeNode* parent = mParent;
    if (parent != nullptr && static_cast<TreeNode*>(parent->mChild) == this) {
        parent->mChild = mNext;
        TreeNode* next = mNext;
        if (next != nullptr) {
            next->mPrev = mPrev;
            mNext = nullptr;
        }
    } else {
        TreeNode* prev = mPrev;
        if (prev != nullptr)
            prev->mNext = mNext;

        TreeNode* next = mNext;
        if (next != nullptr) {
            next->mPrev = mPrev;
            mNext = nullptr;
        } else if (parent != nullptr) {
            parent->mChild->mPrev = mPrev;
        }
    }
    mParent = nullptr;
    mPrev = nullptr;
}

void TreeNode::clearChildLinksRecursively_() {
    TreeNode* node = mChild;
    while (node != nullptr) {
        TreeNode* cur = node;
        node = node->mNext;
#if BOTW_GUEST_LAYOUT
        botw::abi::call<void>(0x0308edccu, cur);
#else
        cur->clearChildLinksRecursively_();
#endif
        cur->clearLinks();
    }
}

void TreeNode::detachAll() {
    detachSubTree();
    clearChildLinksRecursively_();
    clearLinks();
}

void TreeNode::pushBackSibling(TreeNode* node) {
    node->detachSubTree();

    TreeNode* target = this;
    TreeNode* parent = mParent;
    if (parent != nullptr && parent->mChild != nullptr) {
        TreeNode* first = parent->mChild;
        target = first->mPrev;
        first->mPrev = node;
    } else {
        while (target->mNext != nullptr)
            target = target->mNext;
    }
    target->mNext = node;
    node->mPrev = target;
    node->mParent = target->mParent;
}

void TreeNode::pushBackChild(TreeNode* node) {
    node->detachSubTree();

    TreeNode* first = mChild;
    if (first != nullptr) {
        TreeNode* tail = first->mPrev;
        tail->mNext = node;
        node->mPrev = tail;
        node->mParent = tail->mParent;
        mChild->mPrev = node;
    } else {
        mChild = node;
        node->mParent = this;
        node->mPrev = node;
    }
}

void TreeNode::pushFrontChild(TreeNode* node) {
    node->detachSubTree();

    TreeNode* first = mChild;
    if (first != nullptr) {
        node->mNext = first;
        node->mPrev = first->mPrev;
        first->mPrev = node;
        mChild = node;
        node->mParent = this;
    } else {
        mChild = node;
        node->mParent = this;
        node->mPrev = node;
    }
}

BOTW_EXPORT(0x0308ecec, &TreeNode::clearLinks);
BOTW_EXPORT(0x0308ed04, &TreeNode::construct);
BOTW_EXPORT(0x0308ed3c, &TreeNode::detachSubTree);
BOTW_EXPORT(0x0308edcc, &TreeNode::clearChildLinksRecursively_);
BOTW_EXPORT(0x0308eee4, &TreeNode::pushBackChild);
BOTW_EXPORT(0x0308ef50, &TreeNode::pushFrontChild);

} // namespace sead
