// Verified against Wii U v208.
#include "hkMemory.h"

#include <algorithm>

namespace hkp::sweep {

struct Endpoint {
    be<u16> value;
    be<u16> node;
};
BOTW_CHECK_SIZE(Endpoint, 4);
BOTW_CHECK_OFFSET(Endpoint, node, 2);

struct Node {
    gptr<void> handle;
    be<u16> indices[6];
};
BOTW_CHECK_SIZE(Node, 0x10);
BOTW_CHECK_OFFSET(Node, indices, 4);

template <u32 Axis> void updateIndex(Node* nodes, const Endpoint& point, u32 index) {
    const u32 node = point.node;
    const u32 side = point.value & 1u;
#if BOTW_GUEST_LAYOUT
    const auto* offsets = botw::guest_to_host<const be<u32>>(0x105d3b08u);
    const auto slot = botw::host_to_guest(nodes) + node * 16u + offsets[Axis * 2 + side];
    *botw::guest_to_host<be<u16>>(slot) = static_cast<u16>(index);
#else
    nodes[node].indices[Axis * 2 + side] = static_cast<u16>(index);
#endif
}

void resize(hk::HkArrayBase& array, s32 count) {
    const auto capacity = static_cast<s32>(array.mCapacityAndFlags & 0x3fffffffu);
    if (count > capacity) {
        const s32 target = std::max(count, capacity * 2);
        hk::reserve(hk::arrayAllocator(), &array, target, sizeof(Endpoint));
    }
    array.mSize = count;
}

template <typename T> T& endpoint(T* data, u32 index) {
#if BOTW_GUEST_LAYOUT
    return *botw::guest_to_host<T>(botw::host_to_guest(data) + index * 4u);
#else
    return data[index];
#endif
}

template <u32 Axis>
s32 shiftTail(hk::HkArrayBase* points, Node* nodes, const Endpoint* extra, u32 count) {
    const u32 size = points->mSize;
#if !BOTW_GUEST_LAYOUT
    if (size < 2 || count == 0)
        return 0;
#endif
    resize(*points, static_cast<s32>(size + count));
    auto* data = static_cast<Endpoint*>(static_cast<void*>(points->mData));
#if !BOTW_GUEST_LAYOUT
    if (!data)
        return 0;
#endif
    u32 cursor = size;
    do {
        --cursor;
        auto& dst = endpoint(data, cursor + count);
        dst.value = endpoint(data, cursor).value;
        dst.node = endpoint(data, cursor).node;
        updateIndex<Axis>(nodes, dst, cursor + count);
    } while (
#if !BOTW_GUEST_LAYOUT
        cursor > 0 &&
#endif
        endpoint(data, cursor - 1).value > endpoint(extra, count - 1).value);
    return static_cast<s32>(cursor + count);
}

BOTW_EXPORT(0x042d7fb8, &shiftTail<0>);
BOTW_EXPORT(0x042d8114, &shiftTail<1>);
BOTW_EXPORT(0x042d8278, &shiftTail<2>);

} // namespace hkp::sweep
