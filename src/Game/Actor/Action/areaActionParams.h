// Parameters that the area actions keep in a buffer. Verified against Wii U v208.
#pragma once

#include <array>
#include <cstddef>

#include "Game/Actor/Action/actionCommon.h"
#include "container/seadBuffer.h"

namespace uking::action {

struct AreaActionParam {
    static constexpr u32 kNoId = 0x38;

    be<u32> mId{kNoId};
    u8 mIsSet{};
    BOTW_PAD(0x05, 0x03);
};
BOTW_CHECK_SIZE(AreaActionParam, 0x08);

/// Allocates a buffer for the parameters and sets which ones they are.
template <size_t N>
bool initAreaActionParams(sead::Buffer<AreaActionParam>& params, sead::Heap* heap,
                          const std::array<u32, N>& ids) {
    constexpr u32 kHeapMgr = 0x1046c8b0u;
    constexpr u32 kGetCurrentHeap = 0x030aa1acu;
    if (heap == nullptr)
        heap = botw::abi::call<sead::Heap*>(kGetCurrentHeap, detail::readGlobalPtr(kHeapMgr));
    auto* buffer = detail::vcallAt<AreaActionParam*>(
        heap, 0x0c, 0x34, static_cast<u32>(N * sizeof(AreaActionParam)), 4);
    if (buffer != nullptr) {
        for (u32 i = 0; i < N; ++i) {
            buffer[i].mIsSet = 0;
            buffer[i].mId = AreaActionParam::kNoId;
        }
        params.mBuffer = buffer;
        params.mSize = static_cast<s32>(N);
    }
    if (detail::ptrOf(params.mBuffer) == nullptr)
        return false;
    for (u32 i = 0; i < N; ++i)
        params[i].mId = ids[i];
    return true;
}

} // namespace uking::action
