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
    static constexpr u32 kIsAocDungeonPack = 0x03165c2cu;
    static constexpr u32 kIsAocMovie = 0x03167358u;
    static constexpr u32 kMemMove = 0x04004fd0u;

    void loadVersionFile();
    sead::FileDevice* getFileDeviceForStaticCompound(const sead::SafeString& path) const;
    sead::FileDevice* getFileDeviceForTeraMesh(const sead::SafeString& path) const;
    sead::FileDevice* getFileDeviceForNavMesh(const sead::SafeString& path) const;
    sead::FileDevice* getFileDeviceForTerrain(const sead::SafeString& path) const;
    sead::FileDevice* getFileDeviceForGame(const sead::SafeString& path) const;
    sead::FileDevice* getFileDeviceForUI(const sead::SafeString& path) const;
    sead::FileDevice* getFileDeviceForDungeonPack(const sead::SafeString& path) const;
    bool changeMoviePath(sead::BufferedSafeString* path) const;

  private:
    static s32 calcStringLength(const char* str) {
        constexpr s32 kMaxLength = 0x80000;
        s32 len = 0;
        while (str[len] != '\0') {
            ++len;
            if (len > kMaxLength)
                return 0;
        }
        return len;
    }

    static bool startsWith(const char* str, const char* prefix) {
        for (s32 i = 0; prefix[i] != '\0'; ++i) {
            if (str[i] != prefix[i])
                return false;
        }
        return true;
    }

    sead::FileDevice* getFileDeviceWithPrefix(const sead::SafeString& path, u32 min_version,
                                              u32 prefix_addr) const {
        if ((static_cast<u32>(mVersion) >> 8) < min_version)
            return nullptr;
#if BOTW_GUEST_LAYOUT
        const char* prefix = botw::guest_to_host<const char>(prefix_addr);
        if (startsWith(path.cstr(), prefix))
            return mFileDevice;
#else
        (void)path;
        (void)prefix_addr;
#endif
        return nullptr;
    }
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

sead::FileDevice* Manager::getFileDeviceForTeraMesh(const sead::SafeString& path) const {
    return getFileDeviceWithPrefix(path, 2u, 0x102895c0u);
}

sead::FileDevice* Manager::getFileDeviceForNavMesh(const sead::SafeString& path) const {
    return getFileDeviceWithPrefixes(path, 0x10289628u, 0x102895e4u, 0x102895f8u, 0x10289614u);
}

sead::FileDevice* Manager::getFileDeviceForTerrain(const sead::SafeString& path) const {
    return getFileDeviceWithPrefix(path, 2u, 0x10289634u);
}

sead::FileDevice* Manager::getFileDeviceForGame(const sead::SafeString& path) const {
    return getFileDeviceWithPrefix(path, 2u, 0x10289648u);
}

sead::FileDevice* Manager::getFileDeviceForUI(const sead::SafeString& path) const {
    return getFileDeviceWithPrefix(path, 3u, 0x10289658u);
}

sead::FileDevice* Manager::getFileDeviceForDungeonPack(const sead::SafeString& path) const {
    if ((static_cast<u32>(mVersion) >> 8) < 3u)
        return nullptr;
    sead::FileDevice* dev = mFileDevice;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> prefix(sead::SafeString::fromGuestAddr(0x102896e4u));
    prefix->callAssureTermination();
    const s32 prefix_len = calcStringLength(prefix->cstr());
    if (!startsWith(path.cstr(), prefix->cstr()))
        return nullptr;

    path.callAssureTermination();
    const s32 path_len = calcStringLength(path.cstr());
    botw::GuestLocal<sead::SafeString> sub;
    if (prefix_len < 0 || prefix_len > path_len) {
        sub->mStringTop = botw::global_at<gptr<const char>, 0x10549fecu>();
    } else {
        sub->mStringTop =
            gptr<const char>::from_raw(path.mStringTop.raw() + static_cast<u32>(prefix_len));
    }

    const char* dungeon_prefix = botw::guest_to_host<const char>(0x102896dcu);
    if (!startsWith(sub->cstr(), dungeon_prefix))
        return dev;

    return botw::abi::call<s32>(kIsAocDungeonPack, sub.ptr()) != 0 ? dev : nullptr;
#else
    (void)path;
    (void)dev;
    return nullptr;
#endif
}

bool Manager::changeMoviePath(sead::BufferedSafeString* path) const {
    if ((static_cast<u32>(mVersion) >> 8) < 3u)
        return false;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<sead::SafeString> prefix(sead::SafeString::fromGuestAddr(0x10289700u));
    prefix->callAssureTermination();
    const s32 prefix_len = calcStringLength(prefix->cstr());
    if (!startsWith(path->cstr(), prefix->cstr()))
        return false;

    path->callAssureTermination();
    const s32 path_len = calcStringLength(path->cstr());
    botw::GuestLocal<sead::SafeString> sub;
    if (prefix_len < 0 || prefix_len > path_len) {
        sub->mStringTop = botw::global_at<gptr<const char>, 0x10549fecu>();
    } else {
        sub->mStringTop =
            gptr<const char>::from_raw(path->mStringTop.raw() + static_cast<u32>(prefix_len));
    }

    if (botw::abi::call<s32>(kIsAocMovie, sub.ptr()) == 0)
        return false;

    botw::GuestLocal<sead::SafeString> aoc_prefix(sead::SafeString::fromGuestAddr(0x10289708u));
    aoc_prefix->callAssureTermination();
    s32 aoc_len = calcStringLength(aoc_prefix->cstr());

    path->callAssureTermination();
    s32 cur_len = calcStringLength(path->cstr());
    const s32 buf_size = path->mBufferSize;
    if (aoc_len >= buf_size - cur_len) {
        if (aoc_len >= buf_size)
            aoc_len = buf_size - 1;
        cur_len = buf_size - aoc_len - 1;
    }

    const u32 buf_addr = path->mStringTop.raw();
    botw::abi::call<void>(kMemMove, buf_addr + static_cast<u32>(aoc_len), buf_addr, cur_len, 0);
    aoc_prefix->callAssureTermination();
    botw::abi::call<void>(kMemMove, buf_addr, aoc_prefix->mStringTop.raw(), aoc_len, 0);
    *botw::guest_to_host<char>(buf_addr + static_cast<u32>(aoc_len + cur_len)) = '\0';
    return true;
#else
    (void)path;
    return false;
#endif
}

BOTW_EXPORT(0x031641f8, &Manager::loadVersionFile);
BOTW_EXPORT(0x031666e8, &Manager::getFileDeviceForStaticCompound);
BOTW_EXPORT(0x031667e4, &Manager::getFileDeviceForTeraMesh);
BOTW_EXPORT(0x03166880, &Manager::getFileDeviceForNavMesh);
BOTW_EXPORT(0x0316697c, &Manager::getFileDeviceForTerrain);
BOTW_EXPORT(0x03166a18, &Manager::getFileDeviceForGame);
BOTW_EXPORT(0x03166ab4, &Manager::getFileDeviceForUI);
BOTW_EXPORT(0x0316709c, &Manager::getFileDeviceForDungeonPack);
BOTW_EXPORT(0x031673a8, &Manager::changeMoviePath);

} // namespace ksys::aoc
