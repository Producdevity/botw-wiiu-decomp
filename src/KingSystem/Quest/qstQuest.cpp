// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Quest/qstQuest.h"

#include "botw/abi.h"

namespace ksys::qst {

void Quest::initFlags(gdt::Manager* gdm) {
#if BOTW_GUEST_LAYOUT
    if (!gdm)
        return;

    constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
    constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;
    constexpr u32 kCalcStringHash = 0x030c5d30u;
    constexpr u32 kFindFlagIdx = 0x03208cd4u;
    constexpr u32 kBoolArrayOffset = 4u;
    constexpr u32 kS32ArrayOffset = 16u;
    constexpr u32 kF32ArrayOffset = 28u;

    const u8 nul = *botw::guest_to_host<const u8>(0x10263a00u);

    const auto lookup_formatted_bool = [&](u32 fmt_addr) -> u32 {
        botw::GuestLocal<sead::FixedSafeString<64>> buf(sead::SafeString::NoInitTag{});
        buf->mStringTop = buf->mBuffer;
        buf->mVtable = gptr<const void>::from_raw(0x10263950u);
        buf->mBufferSize = 64;
        botw::abi::call<void>(kBufferedSafeStringInit, buf.ptr());
        buf->mBuffer[0] = static_cast<char>(nul);
        buf->mVtable = gptr<const void>::from_raw(0x102cec08u);

        const u32 name_assure_fn =
            static_cast<u32>(*botw::guest_to_host<const be<u32>>(mName.mVtable.raw() + 0x1cu));
        botw::abi::call<void>(name_assure_fn, &mName);
        botw::abi::call<s32>(kBufferedSafeStringFormat, buf.ptr(),
                             botw::guest_to_host<const char>(fmt_addr), mName.mStringTop.get());

        const u32 buf_assure_fn =
            static_cast<u32>(*botw::guest_to_host<const be<u32>>(buf->mVtable.raw() + 0x1cu));
        botw::abi::call<void>(buf_assure_fn, buf.ptr());

        const u32 hash = botw::abi::call<u32>(kCalcStringHash, buf->mStringTop.get());
        auto* param = static_cast<u8*>(gdm->mParam.get()->get());
        const u32 idx = botw::abi::call<u32>(kFindFlagIdx, param + kBoolArrayOffset, hash);
        return (static_cast<u32>(gdm->mGeneration) << 24) | idx;
    };

    mReady = lookup_formatted_bool(0x102ceea4u);
    mCancelled = lookup_formatted_bool(0x102ceeb0u);

    const auto lookup_dep = [&](u32 array_offset) -> u32 {
        botw::GuestLocal<sead::SafeString> dep(mQuestDependencyFlag.get());
        const u32 assure_fn = static_cast<u32>(
            *botw::guest_to_host<const be<u32>>(sead::SafeString::kWiiUVtable + 0x1cu));
        botw::abi::call<void>(assure_fn, dep.ptr());
        const u32 hash = botw::abi::call<u32>(kCalcStringHash, dep->mStringTop.get());
        auto* param = static_cast<u8*>(gdm->mParam.get()->get());
        const u32 idx = botw::abi::call<u32>(kFindFlagIdx, param + array_offset, hash);
        return (static_cast<u32>(gdm->mGeneration) << 24) | idx;
    };

    const u32 dep_type = static_cast<u32>(mQuestDependencyFlagType);
    if (dep_type == 0u) {
        mDependencyFlag = lookup_dep(kBoolArrayOffset);
    } else if (dep_type == 2u) {
        mDependencyFlag = lookup_dep(kS32ArrayOffset);
    } else if (dep_type == 1u) {
        mDependencyFlag = lookup_dep(kF32ArrayOffset);
    } else {
        mDependencyFlag = 0xffffffffu;
    }
#else
    (void)gdm;
#endif
}

BOTW_EXPORT(0x034e47d0, &Quest::initFlags);

} // namespace ksys::qst
