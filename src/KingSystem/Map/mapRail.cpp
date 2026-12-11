// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Map/mapRail.h"

namespace ksys::map {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kHeapMgrInstance = 0x1046c8b0u;
constexpr u32 kHeapMgrGetCurrentHeap = 0x030aa1acu;
constexpr u32 kMubinIterCtor = 0x03420860u;
constexpr u32 kMubinIterTryGetByKey = 0x03421020u;
constexpr u32 kByamlIterTryGetByIdx = 0x0396c904u;
constexpr u32 kByamlIterGetSize = 0x0396ce3cu;
constexpr u32 kRailPointInit = 0x0314d628u;
constexpr u32 kRailPointsKeyAddr = 0x10286974u;

struct MubinIterBuf {
    u8 data[0x08];
};
BOTW_CHECK_SIZE(MubinIterBuf, 0x08);

bool parseFlagKey(MubinIter* iter, be<u32>& flags, u32 mask, u32 key_addr, bool& out_ok) {
    botw::GuestLocal<u8> val(0);
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(key_addr));
    if (botw::abi::call<bool>(MubinIter::kTryGetParamBoolByKey, iter, val.ptr(), key.ptr())) {
        if (*val != 0)
            flags = static_cast<u32>(flags) | mask;
        else
            flags = static_cast<u32>(flags) & ~mask;
        return true;
    }
    out_ok = false;
    return false;
}
#endif

} // namespace

void Rail::init(const void* mubin_iter, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    {
        const u32 vtbl = mVtable.raw();
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 52u);
        botw::abi::call<void>(fn, this, mubin_iter, heap);
    }

    botw::GuestLocal<MubinIterBuf> points_iter;
    botw::abi::call<void>(kMubinIterCtor, points_iter.ptr());
    botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(kRailPointsKeyAddr));
    if (botw::abi::call<bool>(kMubinIterTryGetByKey, mubin_iter, points_iter.ptr(), key.ptr())) {
        const s32 count = botw::abi::call<s32>(kByamlIterGetSize, points_iter.ptr());
        if (count > 0) {
            void* target_heap = heap;
            if (!target_heap) {
                void* heap_mgr = botw::guest_to_host<gptr<void>>(kHeapMgrInstance)->get();
                target_heap = botw::abi::call<void*>(kHeapMgrGetCurrentHeap, heap_mgr);
            }
            const u32 heap_addr = botw::host_to_guest(target_heap);
            const u32 hvtbl = *botw::guest_to_host<be<u32>>(heap_addr + 12u);
            const u32 alloc_fn = *botw::guest_to_host<be<u32>>(hvtbl + 52u);
            auto* buf = static_cast<gptr<void>*>(
                botw::abi::call<void*>(alloc_fn, target_heap, static_cast<u32>(count) * 4u, 4u));
            if (buf) {
                mPoints = buf;
                mPointCount = count;
            }
        }

        for (s32 i = 0; i < count; ++i) {
            botw::GuestLocal<MubinIterBuf> elem_iter;
            botw::abi::call<void>(kMubinIterCtor, elem_iter.ptr());
            if (!botw::abi::call<bool>(kByamlIterTryGetByIdx, points_iter.ptr(), elem_iter.ptr(),
                                       i))
                continue;

            const u32 cur_count = static_cast<u32>(mPointCount.get());
            gptr<void>* slot =
                (static_cast<u32>(i) < cur_count) ? &mPoints.get()[i] : mPoints.get();
            const u32 vtbl = mVtable.raw();
            const u32 alloc_point_fn = *botw::guest_to_host<be<u32>>(vtbl + 44u);
            *slot = botw::abi::call<void*>(alloc_point_fn, this, heap);

            const u32 cur_count2 = static_cast<u32>(mPointCount.get());
            gptr<void>* slot2 =
                (static_cast<u32>(i) < cur_count2) ? &mPoints.get()[i] : mPoints.get();
            botw::abi::call<void>(kRailPointInit, slot2->get(), elem_iter.ptr(), heap);
        }
    }

    const u32 vtbl = mVtable.raw();
    const u32 finish_fn = *botw::guest_to_host<be<u32>>(vtbl + 60u);
    botw::abi::call<void>(finish_fn, this);
#else
    (void)mubin_iter;
    (void)heap;
#endif
}

bool Rail::parse(MubinIter* iter) {
#if BOTW_GUEST_LAYOUT
    bool ok = true;
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102869a8u));
        ok = botw::abi::call<bool>(MubinIter::kTryGetParamUIntByKey, iter, &mHashId, key.ptr());
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102869b8u));
        ok = botw::abi::call<bool>(MubinIter::kTryGetParamStringByKey, iter, &mUniqueName,
                                   key.ptr()) &&
             ok;
    }
    parseFlagKey(iter, mFlags, 1u, 0x102869c4u, ok);

    botw::GuestLocal<gptr<const char>> rail_type(nullptr);
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x102869d0u));
        if (!botw::abi::call<bool>(MubinIter::kTryGetParamStringByKey, iter, rail_type.ptr(),
                                   key.ptr())) {
            return false;
        }
    }

    botw::GuestLocal<sead::SafeString> ss_type(rail_type->get());
    botw::GuestLocal<sead::SafeString> ss_bezier(sead::SafeString::fromGuestAddr(0x102869b0u));
    ss_type->callAssureTermination();
    ss_type->callAssureTermination();
    ss_bezier->callAssureTermination();
    const char* lhs = ss_type->cstr();
    const char* rhs = ss_bezier->cstr();
    bool is_bezier = (lhs == rhs);
    if (!is_bezier) {
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        for (u32 i = 0; i <= 0x80000u; ++i) {
            const u8 a = static_cast<u8>(lhs[i]);
            const u8 b = static_cast<u8>(rhs[i]);
            if (a != b)
                break;
            if (a == nul) {
                is_bezier = true;
                break;
            }
        }
    }
    if (is_bezier)
        mFlags = static_cast<u32>(mFlags) | 2u;
    else
        mFlags = static_cast<u32>(mFlags) & ~2u;
    return ok;
#else
    (void)iter;
    return false;
#endif
}

Rail* Rail::construct(Rail* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<Rail*>(kOperatorNew, static_cast<u32>(sizeof(Rail)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kRailInitBase, self);
    self->mVtable = botw::guest_to_host<const void>(kVtableAddr);
    return self;
#else
    return self;
#endif
}

RailBasePoint* Rail::allocBasePoint(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    auto* pt = botw::abi::call<RailBasePoint*>(kOperatorNewHeap,
                                               static_cast<u32>(sizeof(RailBasePoint)), heap, 4u);
    if (pt)
        pt = botw::abi::call<RailBasePoint*>(kRailBasePointCtor, pt, this);
    return pt;
#else
    (void)heap;
    return nullptr;
#endif
}

RailPoint* Rail::allocPoint(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    auto* pt = botw::abi::call<RailPoint*>(kOperatorNewHeap, static_cast<u32>(sizeof(RailPoint)),
                                           heap, 4u);
    if (pt)
        pt = botw::abi::call<RailPoint*>(kRailPointCtor, pt, this);
    return pt;
#else
    (void)heap;
    return nullptr;
#endif
}

RailRoute* RailRoute::construct(RailRoute* self) {
#if BOTW_GUEST_LAYOUT
    if (!self) {
        self = botw::abi::call<RailRoute*>(kOperatorNew, static_cast<u32>(sizeof(RailRoute)));
        if (!self)
            return nullptr;
    }
    botw::abi::call<void>(kRailCtor, self);
    self->mRouteId = nullptr;
    self->mVtable = botw::guest_to_host<const void>(kVtableAddr);
    self->mFlags = (static_cast<u32>(self->mFlags) & ~4u) | 0x38u;
    return self;
#else
    return self;
#endif
}

bool RailRoute::parse(MubinIter* iter) {
#if BOTW_GUEST_LAYOUT
    bool ok = Rail::parse(iter);
    botw::GuestLocal<u8> val(0);
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10286a18u));
        if (botw::abi::call<bool>(MubinIter::kTryGetParamBoolByKey, iter, val.ptr(), key.ptr())) {
            if (*val != 0)
                mFlags = static_cast<u32>(mFlags) | 4u;
            else
                mFlags = static_cast<u32>(mFlags) & ~4u;
        }
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10286a28u));
        if (botw::abi::call<bool>(MubinIter::kTryGetParamBoolByKey, iter, val.ptr(), key.ptr())) {
            if (*val != 0)
                mFlags = static_cast<u32>(mFlags) | 8u;
            else
                mFlags = static_cast<u32>(mFlags) & ~8u;
        } else {
            ok = false;
        }
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10286a40u));
        if (botw::abi::call<bool>(MubinIter::kTryGetParamBoolByKey, iter, val.ptr(), key.ptr())) {
            if (*val != 0)
                mFlags = static_cast<u32>(mFlags) | 16u;
            else
                mFlags = static_cast<u32>(mFlags) & ~16u;
        } else {
            ok = false;
        }
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10286a4cu));
        if (botw::abi::call<bool>(MubinIter::kTryGetParamBoolByKey, iter, val.ptr(), key.ptr())) {
            if (*val != 0)
                mFlags = static_cast<u32>(mFlags) | 32u;
            else
                mFlags = static_cast<u32>(mFlags) & ~32u;
        }
    }
    {
        botw::GuestLocal<sead::SafeString> key(sead::SafeString::fromGuestAddr(0x10286a10u));
        ok =
            botw::abi::call<bool>(MubinIter::kTryGetParamStringByKey, iter, &mRouteId, key.ptr()) &&
            ok;
    }
    return ok;
#else
    (void)iter;
    return false;
#endif
}

BOTW_EXPORT(0x0314d960, &Rail::init);
BOTW_EXPORT(0x0314e38c, &Rail::parse);
BOTW_EXPORT(0x0314eb84, &Rail::construct);
BOTW_EXPORT(0x0314ec2c, &Rail::allocBasePoint);
BOTW_EXPORT(0x0314edd4, &RailRoute::construct);
BOTW_EXPORT(0x0314eee0, &Rail::allocPoint);
BOTW_EXPORT(0x0314ef24, &RailRoute::parse);

} // namespace ksys::map
