#include "KingSystem/GameData/gdtManager.h"
#include "botw/abi.h"
#include "botw/globals.h"

namespace uking::ui {
namespace {

template <typename T, u32 Getter> T readFlag(u32 handle, bool secondary) {
    const ksys::gdt::Manager* data = botw::global_at<gptr<ksys::gdt::Manager>, 0x1046d5b0u>();
    if (!data)
        return 0;
    constexpr u32 versionedHandles = 1u << 15;
    if ((data->mBitFlags & versionedHandles) != 0 || handle == 0xffffffffu) {
        if ((handle >> 24) != data->mFlagHandleVersion)
            return 0;
        handle &= 0xffffffu;
    }
    const auto buffer = secondary ? data->mFlagBufferPtr2 : data->mFlagBufferPtr1;
    const u8 checkPermissions = secondary ? data->mParam2Flag : data->mParam1Flag;
    botw::GuestLocal<be<T>> result(0);
    botw::abi::call<bool>(Getter, static_cast<ksys::gdt::TriggerParam*>(*buffer), result.ptr(),
                          handle, checkPermissions);
    return *result;
}

} // namespace

BOTW_EXPORT(0x02e141cc, &readFlag<u8, 0x0320f994u>);
BOTW_EXPORT(0x02e146a4, &readFlag<s32, 0x0320f9b4u>);

} // namespace uking::ui
