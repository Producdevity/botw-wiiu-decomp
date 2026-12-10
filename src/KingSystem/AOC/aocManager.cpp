// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"

namespace sead {
class FileDevice;
} // namespace sead

namespace ksys::aoc {

struct LoadRequest {
    u8 data[0x50];
};
BOTW_CHECK_SIZE(LoadRequest, 0x50);

class Manager {
  public:
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kResMgrAddFileDevice = 0x037efe0cu;
    static constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    static constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    static constexpr u32 kResHandleLoad = 0x037e63a4u;
    static constexpr u32 kHasFile = 0x031659e8u;
    static constexpr u32 kCheckPathPrefixes = 0x03165e0cu;

    void loadVersionFile();
    sead::FileDevice* getFileDeviceForStaticCompound(const sead::SafeString& path) const;
    sead::FileDevice* getFileDeviceForNavMesh(const sead::SafeString& path) const;

  private:
    sead::FileDevice* getFileDeviceWithPrefixes(const sead::SafeString& path, u32 p0, u32 p1,
                                                u32 p2, u32 p3) const {
        if ((static_cast<u32>(mVersion) >> 8) < 2u)
            return nullptr;
        sead::FileDevice* dev = mFileDevice;
#if BOTW_GUEST_LAYOUT
        if (botw::abi::call<bool>(kHasFile, this, &path))
            return nullptr;
        botw::GuestLocal<sead::SafeString> s0(sead::SafeString::fromGuestAddr(p0));
        botw::GuestLocal<sead::SafeString> s1(sead::SafeString::fromGuestAddr(p1));
        botw::GuestLocal<sead::SafeString> s2(sead::SafeString::fromGuestAddr(p2));
        botw::GuestLocal<sead::SafeString> s3(sead::SafeString::fromGuestAddr(p3));
        if (botw::abi::call<bool>(kCheckPathPrefixes, this, &path, s0.ptr(), s1.ptr(), s2.ptr(),
                                  s3.ptr()))
            return dev;
#else
        (void)path;
        (void)p0;
        (void)p1;
        (void)p2;
        (void)p3;
        (void)dev;
#endif
        return nullptr;
    }

  public:
    BOTW_PAD(0x00, 0x10);
    gptr<sead::FileDevice> mFileDevice;
    BOTW_PAD(0x14, 0x08);
    gptr<sead::FileDevice> mAocDeviceSlot;
    sead::SafeString mMountName;
    BOTW_PAD(0x28, 0x04);
    u8 mVersionResHandle[0x4c];
    be<u32> mVersion;
};
BOTW_CHECK_OFFSET(Manager, mFileDevice, 0x10);
BOTW_CHECK_OFFSET(Manager, mAocDeviceSlot, 0x1c);
BOTW_CHECK_OFFSET(Manager, mMountName, 0x20);
BOTW_CHECK_OFFSET(Manager, mVersionResHandle, 0x2c);
BOTW_CHECK_OFFSET(Manager, mVersion, 0x78);

void Manager::loadVersionFile() {
    sead::FileDevice* dev = mFileDevice;
    if (!dev)
        return;
#if BOTW_GUEST_LAYOUT
    mAocDeviceSlot = dev;
    botw::GuestLocal<sead::SafeString> mount_name(sead::SafeString::fromGuestAddr(0x102893acu));
    botw::abi::call<void>(kSafeStringAssign, &mMountName, mount_name.ptr());

    void* res_mgr = botw::global_at<gptr<void>, 0x1047c3c8u>();
    botw::abi::call<void>(kResMgrAddFileDevice, res_mgr, reinterpret_cast<u8*>(this) + 0x14);

    botw::GuestLocal<LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    botw::GuestLocal<sead::SafeString> req_name(sead::SafeString::fromGuestAddr(0x102893d0u));
    botw::abi::call<void>(kSafeStringAssign, reinterpret_cast<u8*>(req.ptr()) + 0x08,
                          req_name.ptr());

    *(reinterpret_cast<u8*>(req.ptr()) + 0x1a) = 0;
    *reinterpret_cast<gptr<sead::FileDevice>*>(reinterpret_cast<u8*>(req.ptr()) + 0x34) =
        mFileDevice;

    botw::GuestLocal<sead::SafeString> file_path(sead::SafeString::fromGuestAddr(0x102893b8u));
    botw::abi::call<void>(kResHandleLoad, mVersionResHandle, file_path.ptr(), req.ptr(), 0u);
    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
#endif
}

sead::FileDevice* Manager::getFileDeviceForStaticCompound(const sead::SafeString& path) const {
    return getFileDeviceWithPrefixes(path, 0x10289534u, 0x1028954cu, 0x10289570u, 0x1028959cu);
}

sead::FileDevice* Manager::getFileDeviceForNavMesh(const sead::SafeString& path) const {
    return getFileDeviceWithPrefixes(path, 0x10289628u, 0x102895e4u, 0x102895f8u, 0x10289614u);
}

BOTW_EXPORT(0x031641f8, &Manager::loadVersionFile);
BOTW_EXPORT(0x031666e8, &Manager::getFileDeviceForStaticCompound);
BOTW_EXPORT(0x03166880, &Manager::getFileDeviceForNavMesh);

} // namespace ksys::aoc
