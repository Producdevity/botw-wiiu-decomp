// Adapted from open-ead/sead (see CREDITS.md) for dual-mode Wii U / native layout.
#pragma once

#include "basis/seadTypes.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"

namespace sead {

class Heap;

class FileDevice {
  public:
    static constexpr u32 kTryLoad = 0x03096c94u;

    struct LoadArg {
        LoadArg() : path(botw::guest_rodata_cstr("")) {}

        SafeString path;
        gptr<u8> buffer = nullptr;
        be<u32> buffer_size = 0;
        gptr<Heap> heap = nullptr;
        be<s32> alignment = 0;
        be<u32> div_size = 0;
        be<u32> _1c = 0;
        be<bool> _20 = true;
        be<bool> _21 = true;
        // Set by the file device.
        be<u32> read_size = 0;
        be<u32> roundup_size = 0;
        be<bool> need_unload = false;
    };
    BOTW_CHECK_SIZE(LoadArg, 0x30);
    BOTW_CHECK_OFFSET(LoadArg, read_size, 0x24);

    enum class SeekOrigin : u32 {
        Begin = 0,
        Current = 1,
        End = 2,
    };

    // The buffer keeps the state of the device that opened the handle.
    struct HandleBase {
        gptr<FileDevice> mDevice;
        gptr<FileDevice> mOriginalDevice;
        u8 mHandleBuffer[32];
    };
    BOTW_CHECK_SIZE(HandleBase, 0x28);
    BOTW_CHECK_OFFSET(HandleBase, mHandleBuffer, 0x08);

    // Returns null if the file cannot be loaded.
    u8* tryLoad(LoadArg& arg) { return botw::abi::call<u8*>(kTryLoad, this, &arg); }

    u8* getHandleBaseHandleBuffer_(HandleBase* handle) const { return handle->mHandleBuffer; }
};

class FileDeviceMgr {
  public:
    static constexpr u32 kInstancePtr = 0x1046c86cu;
    static constexpr u32 kTryLoad = 0x03098e20u;
    static constexpr u32 kHostIOMountPointOffset = 0x1724u;

    static FileDeviceMgr* instance() {
        return botw::global_at<gptr<FileDeviceMgr>, kInstancePtr>();
    }

    // Path under which the files of the host PC are mounted.
    static const char* getHostIOMountPoint() {
#if BOTW_GUEST_LAYOUT
        const u32 mgr = botw::global_at<gptr<FileDeviceMgr>, kInstancePtr>().raw();
        return botw::guest_to_host<const char>(mgr + kHostIOMountPointOffset);
#else
        return "";
#endif
    }

    // Looks for the file device in the path.
    u8* tryLoad(FileDevice::LoadArg& arg) { return botw::abi::call<u8*>(kTryLoad, this, &arg); }
};

} // namespace sead
