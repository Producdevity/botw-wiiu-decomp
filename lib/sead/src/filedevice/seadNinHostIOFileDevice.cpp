// Adapted from open-ead/sead (see CREDITS.md) and verified against Wii U v208.
#include "filedevice/seadNinHostIOFileDevice.h"

#include "botw/abi.h"
#include "botw/globals.h"

namespace sead {

namespace {

constexpr u32 kOperatorNew = 0x0308e578u;
constexpr u32 kFileDeviceBaseCtor = 0x03092adcu;
constexpr u32 kVtable = 0x1025f3fcu;
constexpr u32 kDisposerVtable = 0x1025f4fcu;

} // namespace

NinHostIOFileDevice* NinHostIOFileDevice::construct(NinHostIOFileDevice* self) {
    if (!self) {
        self = botw::abi::call<NinHostIOFileDevice*>(kOperatorNew,
                                                     static_cast<u32>(sizeof(NinHostIOFileDevice)));
        if (!self)
            return nullptr;
    }

    const botw::GuestLocal<SafeString> drive_name(botw::guest_rodata_cstr("hostio"));
    const botw::GuestLocal<SafeString> mount_point(FileDeviceMgr::getHostIOMountPoint());
    botw::abi::call<void>(kFileDeviceBaseCtor, self, drive_name.ptr(), mount_point.ptr());
    self->mVtable = kVtable;
    self->mDisposerVtable = kDisposerVtable;
    return self;
}

BOTW_EXPORT(0x03093d64, &NinHostIOFileDevice::construct);

} // namespace sead
