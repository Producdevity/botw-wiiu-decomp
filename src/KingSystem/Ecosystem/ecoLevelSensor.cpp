// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Ecosystem/ecoLevelSensor.h"

#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::eco {

namespace {

constexpr u32 kLoadRequestCtorAddr = 0x037e5bfcu;
constexpr u32 kLoadRequestDtorAddr = 0x037e5be8u;
constexpr u32 kHandleLoadAddr = 0x037e6210u;
constexpr u32 kHandleGetResourceAddr = 0x037e61a8u;
constexpr u32 kSafeStringCopyAddr = 0x030b0cb8u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kByamlIterCtorAddr = 0x0396bdd8u;

#if BOTW_GUEST_LAYOUT
constexpr u32 kSafeStringVtable = 0x10263910u;
constexpr u32 kRequesterStrAddr = 0x102a4658u;
constexpr u32 kLevelSensorPathAddr = 0x102a4664u;
constexpr u32 kDirectResTypeInfoGuardAddr = 0x10485eecu;
constexpr u32 kDirectResTypeInfoSlotAddr = 0x104868ecu;
constexpr u32 kDirectResTypeInfoValAddr = 0x102a4640u;
#endif

struct LoadRequestStorage {
    u8 mData[0x50];
};

struct DirectResource {
    gptr<const void> mVtable;
    gptr<const void> mRawData;
};

} // namespace

void LevelSensor::init(void* heap) {
    botw::GuestLocal<LoadRequestStorage> req;
    botw::abi::call<void>(kLoadRequestCtorAddr, req.ptr());

    botw::GuestLocal<sead::SafeString> requester;
    botw::GuestLocal<sead::SafeString> path;
#if BOTW_GUEST_LAYOUT
    requester->mStringTop = botw::guest_to_host<const char>(kRequesterStrAddr);
    requester->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
    botw::abi::call<void>(kSafeStringCopyAddr, reinterpret_cast<u8*>(req.ptr()) + 0x08,
                          requester.ptr());

    path->mStringTop = botw::guest_to_host<const char>(kLevelSensorPathAddr);
    path->mVtable = gptr<const void>::from_raw(kSafeStringVtable);
#else
    botw::abi::call<void>(kSafeStringCopyAddr, reinterpret_cast<u8*>(req.ptr()) + 0x08,
                          requester.ptr());
#endif
    botw::abi::call<void>(kHandleLoadAddr, mResHandle, path.ptr(), req.ptr(), 0);
    auto* res = botw::abi::call<DirectResource*>(kHandleGetResourceAddr, mResHandle);

#if BOTW_GUEST_LAYOUT
    auto* guard = botw::guest_to_host<be<u32>>(kDirectResTypeInfoGuardAddr);
    auto* type_slot = botw::guest_to_host<be<u32>>(kDirectResTypeInfoSlotAddr);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *type_slot = kDirectResTypeInfoValAddr;
    }
    if (res != nullptr) {
        const u32 check_fn = *botw::guest_to_host<const be<u32>>(res->mVtable.raw() + 0x0cu);
        if (botw::abi::call<s32>(check_fn, res, type_slot) == 0)
            res = nullptr;
    }
#endif

    void* iter = botw::abi::call<void*>(kOperatorNewHeapAddr, 8u, heap, 4);
    if (iter != nullptr)
        iter = botw::abi::call<void*>(kByamlIterCtorAddr, iter,
                                      static_cast<const void*>(res->mRawData));
    mRootIter = iter;
    botw::abi::call<void>(kLoadRequestDtorAddr, req.ptr(), 0);
}

BOTW_EXPORT(0x032afc6c, &LevelSensor::init);

} // namespace ksys::eco
