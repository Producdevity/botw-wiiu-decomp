// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "container/seadPtrArray.h"

#include "botw/abi.h"
#include "random/seadRandom.h"

namespace sead {

namespace {
constexpr u32 kOSBlockMove = 0x04004fd0u;
constexpr u32 kPtrArrayCheckInsert = 0x0308ec2cu;
} // namespace

void PtrArrayImpl::setBuffer(s32 ptrNumMax, void* buf) {
    if (ptrNumMax <= 0 || buf == nullptr)
        return;

    mPtrNumMax = ptrNumMax;
    mPtrs = static_cast<gptr<void>*>(buf);
    mPtrNum = 0;
}

void PtrArrayImpl::erase(s32 pos, s32 num) {
    if (pos < 0 || num < 0)
        return;

    const s32 count = static_cast<s32>(mPtrNum);
    const s32 end_pos = pos + num;
    if (end_pos > count)
        return;

    if (end_pos < count) {
        const u32 move_bytes =
            static_cast<u32>(count - end_pos) * static_cast<u32>(sizeof(gptr<void>));
#if BOTW_GUEST_LAYOUT
        const u32 base = mPtrs.raw();
        const u32 dst = base + (static_cast<u32>(pos) << 2);
        const u32 src = base + (static_cast<u32>(end_pos) << 2);
        botw::abi::call<void>(kOSBlockMove, dst, src, move_bytes, 0u);
#else
        gptr<void>* ptrs = mPtrs;
        botw::abi::call<void>(kOSBlockMove, ptrs + pos, ptrs + end_pos, move_bytes, 0u);
#endif
    }

    mPtrNum = static_cast<s32>(mPtrNum) - num;
}

void PtrArrayImpl::shuffle(Random* random) {
    s32 i = static_cast<s32>(mPtrNum);
    while (i > 1) {
        const u32 r = random->getU32();
        const u32 idx =
            static_cast<u32>((static_cast<u64>(r) * static_cast<u64>(static_cast<u32>(i))) >> 32);
        const s32 last = i - 1;
        gptr<void>* ptrs = mPtrs;
        const gptr<void> tmp = ptrs[last];
        ptrs[last] = ptrs[idx];
        mPtrs[idx] = tmp;
        --i;
    }
}

void PtrArrayImpl::insert(s32 pos, void* ptr) {
    if (!botw::abi::call<bool>(kPtrArrayCheckInsert, this, pos, 1))
        return;

    const s32 count = static_cast<s32>(mPtrNum);
    if (pos < count) {
        const u32 move_bytes = static_cast<u32>(count - pos) * static_cast<u32>(sizeof(gptr<void>));
#if BOTW_GUEST_LAYOUT
        const u32 src = mPtrs.raw() + (static_cast<u32>(pos) << 2);
        const u32 dst = src + 4u;
        botw::abi::call<void>(kOSBlockMove, dst, src, move_bytes, 0u);
#else
        gptr<void>* ptrs = mPtrs;
        botw::abi::call<void>(kOSBlockMove, ptrs + pos + 1, ptrs + pos, move_bytes, 0u);
#endif
    }
    mPtrs[pos] = ptr;
    mPtrNum = static_cast<s32>(mPtrNum) + 1;
}

BOTW_EXPORT(0x0308ea24, &PtrArrayImpl::setBuffer);
BOTW_EXPORT(0x0308eb18, &PtrArrayImpl::erase);
BOTW_EXPORT(0x0308eba0, &PtrArrayImpl::shuffle);
BOTW_EXPORT(0x0308ec60, &PtrArrayImpl::insert);

} // namespace sead
