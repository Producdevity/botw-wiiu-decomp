// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Ecosystem/ecoLevelSensor.h"

#include "botw/abi.h"
#include "prim/seadSafeString.h"
#include <cmath>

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

void LevelSensor::calculatePoints() {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlIterDefaultCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlTryGetStringByKey = 0x0396c384u;
    constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kGdtGetS32 = 0x0320fadcu;
    constexpr u32 kGdtGetBool = 0x0320fa14u;
    constexpr u32 kGdtMgrInstance = 0x1046d5b0u;

    struct ByamlIterStorage {
        u8 data[0x08];
    };

    f32 total = static_cast<f32>(*botw::guest_to_host<const be<f32>>(0x102a4650u));
    const f32 override_pts = static_cast<f32>(mOverridePoints);
    if (override_pts < total) {
        botw::GuestLocal<ByamlIterStorage> flags_iter;
        botw::abi::call<void>(kByamlIterDefaultCtor, flags_iter.ptr());
        if (botw::abi::call<u32>(kByamlTryGetIterByKey, mRootIter.get(), flags_iter.ptr(),
                                 botw::guest_to_host<const char>(0x102a4740u)) == 0u) {
            return;
        }

        for (s32 i = 0; i < botw::abi::call<s32>(kByamlGetSize, flags_iter.ptr()); ++i) {
            botw::GuestLocal<ByamlIterStorage> entry_iter;
            botw::abi::call<void>(kByamlIterDefaultCtor, entry_iter.ptr());
            if (botw::abi::call<u32>(kByamlTryGetIterByIndex, flags_iter.ptr(), entry_iter.ptr(),
                                     i) == 0u) {
                return;
            }

            botw::GuestLocal<gptr<const char>> name_ptr;
            if (botw::abi::call<u32>(kByamlTryGetStringByKey, entry_iter.ptr(), name_ptr.ptr(),
                                     botw::guest_to_host<const char>(0x102a4748u)) == 0u) {
                return;
            }

            botw::GuestLocal<be<s32>> count(0);
            botw::GuestLocal<sead::SafeString> ss_name(name_ptr->get());
            auto* gdt_mgr = botw::guest_to_host<gptr<u8>>(kGdtMgrInstance)->get();
            auto* flag_buf = reinterpret_cast<gptr<gptr<void>>*>(gdt_mgr + 0x710)->get();
            const u32 got_s32 =
                botw::abi::call<u32>(kGdtGetS32, flag_buf->get(), count.ptr(), ss_name.ptr(),
                                     static_cast<u32>(gdt_mgr[0x714]), 1u);
            if ((got_s32 ^ 1u) != 0u) {
                botw::GuestLocal<be<u8>> bval(0);
                botw::GuestLocal<sead::SafeString> ss_name2(name_ptr->get());
                auto* gdt_mgr2 = botw::guest_to_host<gptr<u8>>(kGdtMgrInstance)->get();
                auto* flag_buf2 = reinterpret_cast<gptr<gptr<void>>*>(gdt_mgr2 + 0x710)->get();
                if (botw::abi::call<u32>(kGdtGetBool, flag_buf2->get(), bval.ptr(), ss_name2.ptr(),
                                         static_cast<u32>(gdt_mgr2[0x714]), 1u) != 0u &&
                    static_cast<u8>(*bval) != 0u) {
                    *count = 1;
                    botw::GuestLocal<be<f32>> pt;
                    if (botw::abi::call<u32>(kByamlTryGetFloatByKey, entry_iter.ptr(), pt.ptr(),
                                             botw::guest_to_host<const char>(0x102a4738u)) == 0u) {
                        return;
                    }
                    total = std::fma(static_cast<f32>(*pt),
                                     static_cast<f32>(static_cast<s32>(*count)), total);
                }
            } else if (static_cast<s32>(*count) > 0) {
                botw::GuestLocal<be<f32>> pt;
                if (botw::abi::call<u32>(kByamlTryGetFloatByKey, entry_iter.ptr(), pt.ptr(),
                                         botw::guest_to_host<const char>(0x102a4738u)) == 0u) {
                    return;
                }
                total = std::fma(static_cast<f32>(*pt), static_cast<f32>(static_cast<s32>(*count)),
                                 total);
            }
        }
        mPoints = total;
    } else {
        mPoints = override_pts;
    }

    botw::GuestLocal<ByamlIterStorage> setting_iter;
    botw::abi::call<void>(kByamlIterDefaultCtor, setting_iter.ptr());
    if (botw::abi::call<u32>(kByamlTryGetIterByKey, mRootIter.get(), setting_iter.ptr(),
                             botw::guest_to_host<const char>(0x102a4730u)) != 0u) {
        botw::GuestLocal<be<f32>> mul1;
        botw::GuestLocal<be<f32>> mul2;
        if (botw::abi::call<u32>(kByamlTryGetFloatByKey, setting_iter.ptr(), mul1.ptr(),
                                 botw::guest_to_host<const char>(0x102a4750u)) != 0u &&
            botw::abi::call<u32>(kByamlTryGetFloatByKey, setting_iter.ptr(), mul2.ptr(),
                                 botw::guest_to_host<const char>(0x102a4764u)) != 0u) {
            const f32 pts = static_cast<f32>(mPoints);
            mEnemyPoints = pts * static_cast<f32>(*mul1);
            mWeaponPoints = pts * static_cast<f32>(*mul2);
        }
    }
#endif
}

BOTW_EXPORT(0x032afc6c, &LevelSensor::init);
BOTW_EXPORT(0x032b0854, &LevelSensor::calculatePoints);

} // namespace ksys::eco
