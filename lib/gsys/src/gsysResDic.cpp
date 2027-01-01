#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace nw::g3d::res {

/// Names are preceded by their length.
struct ResName {
    be<u32> mLength;
    char mString[1];
};

/// Dictionary of a model resource: a Patricia trie with string keys.
class ResDic {
  public:
    struct Node {
        be<u32> mRefBit;
        be<u16> mLeftIndex;
        be<u16> mRightIndex;
        be<u32> mNameOffset; // Relative to this field. Points to the characters of a ResName.
        be<u32> mDataOffset;
    };
    BOTW_CHECK_SIZE(Node, 0x10);

    const Node* findNode(const char* name, u32 length) const;

    be<u32> mSize;
    be<u32> mNumData;
    Node mNodes[1]; // The first one is the root.
};
BOTW_CHECK_OFFSET(ResDic, mNodes, 0x08);

namespace {

u32 getNameBit(const char* name, u32 length, u32 bit) {
    const u32 index = bit >> 3;
    if (index >= length)
        return 0;
    return (static_cast<u8>(name[index]) >> (bit & 7u)) & 1u;
}

} // namespace

const ResDic::Node* ResDic::findNode(const char* name, u32 length) const {
    const Node* parent = &mNodes[0];
    const Node* node = &mNodes[parent->mLeftIndex];
    // The search ends when a link leads back up the tree.
    while (parent->mRefBit > node->mRefBit) {
        parent = node;
        node = getNameBit(name, length, parent->mRefBit) != 0 ? &mNodes[parent->mRightIndex]
                                                              : &mNodes[parent->mLeftIndex];
    }
    if (node->mNameOffset == 0)
        return nullptr;

#if BOTW_GUEST_LAYOUT
    const auto* found =
        botw::guest_to_host<const u8>(botw::host_to_guest(&node->mNameOffset) + node->mNameOffset);
#else
    const auto* found = reinterpret_cast<const u8*>(&node->mNameOffset) + node->mNameOffset;
#endif
    if (*reinterpret_cast<const be<u32>*>(found - sizeof(u32)) != length)
        return nullptr;
    const auto* wanted = reinterpret_cast<const u8*>(name);
    while (*found == *wanted) {
        if (*found == 0)
            return node;
        ++found;
        ++wanted;
    }
    return nullptr;
}

BOTW_EXPORT(0x03c06ecc, &getNameBit);
BOTW_EXPORT(0x03c06ef4, &ResDic::findNode);

} // namespace nw::g3d::res
