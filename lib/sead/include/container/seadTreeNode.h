// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"

namespace sead {

class TreeNode {
  public:
    static TreeNode* construct(TreeNode* self);

    void clearLinks();
    void detachSubTree();
    void clearChildLinksRecursively_();
    void detachAll();
    void pushBackSibling(TreeNode* node);
    void pushBackChild(TreeNode* node);
    void pushFrontChild(TreeNode* node);

    gptr<TreeNode> mParent;
    gptr<TreeNode> mChild;
    gptr<TreeNode> mNext;
    gptr<TreeNode> mPrev;
};
BOTW_CHECK_SIZE(TreeNode, 0x10);
BOTW_CHECK_OFFSET(TreeNode, mParent, 0x00);
BOTW_CHECK_OFFSET(TreeNode, mChild, 0x04);
BOTW_CHECK_OFFSET(TreeNode, mNext, 0x08);
BOTW_CHECK_OFFSET(TreeNode, mPrev, 0x0c);

} // namespace sead
