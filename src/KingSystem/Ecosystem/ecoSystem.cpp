// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "prim/seadSafeString.h"

namespace ksys::eco {

struct EcoTrait {
    be<s32> type;
    be<s32> param;
    be<s32> min;
    be<s32> max;
};
BOTW_CHECK_SIZE(EcoTrait, 0x10);

struct EcoTraitsResult {
    EcoTrait traits[3];
    be<u32> count;
};
BOTW_CHECK_OFFSET(EcoTraitsResult, count, 0x30);

class Ecosystem {
  public:
    void init(void* heap);
    void getEcoTraitsByNum(s32 area_num, EcoTraitsResult* out) const;

    BOTW_PAD(0x000, 0x014);
    u8 mHandle0[0x30];
    u8 mHandle1[0x30];
    u8 mHandle2[0x30];
    u8 mHandle3[0x30];
    u8 mHandle4[0x30];
    gptr<void> mFieldMapAreaIter;
    be<s32> mFieldMapAreaCount;
    gptr<void> mStatusEffectIter;
    gptr<void> mLevelSensor;
    u8 mAreaMap0[0x0c];
    u8 mAreaMap1[0x0c];
    u8 mAreaMap2[0x0c];
};
BOTW_CHECK_OFFSET(Ecosystem, mHandle0, 0x014);
BOTW_CHECK_OFFSET(Ecosystem, mHandle1, 0x044);
BOTW_CHECK_OFFSET(Ecosystem, mHandle2, 0x074);
BOTW_CHECK_OFFSET(Ecosystem, mHandle3, 0x0a4);
BOTW_CHECK_OFFSET(Ecosystem, mHandle4, 0x0d4);
BOTW_CHECK_OFFSET(Ecosystem, mFieldMapAreaIter, 0x104);
BOTW_CHECK_OFFSET(Ecosystem, mFieldMapAreaCount, 0x108);
BOTW_CHECK_OFFSET(Ecosystem, mStatusEffectIter, 0x10c);
BOTW_CHECK_OFFSET(Ecosystem, mLevelSensor, 0x110);
BOTW_CHECK_OFFSET(Ecosystem, mAreaMap0, 0x114);
BOTW_CHECK_OFFSET(Ecosystem, mAreaMap1, 0x120);
BOTW_CHECK_OFFSET(Ecosystem, mAreaMap2, 0x12c);

void Ecosystem::init(void* heap) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    constexpr u32 kHandleLoad = 0x037e6210u;
    constexpr u32 kHandleGetResource = 0x037e61a8u;
    constexpr u32 kInitAreaMap = 0x032aeb44u;
    constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    constexpr u32 kByamlIterDataCtor = 0x0396bdd8u;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kLevelSensorCtor = 0x032afbccu;
    constexpr u32 kLevelSensorInit = 0x032afc6cu;
    constexpr u32 kDirectResGuard = 0x10485eecu;
    constexpr u32 kDirectResInfo = 0x104868ecu;
    constexpr u32 kDirectResVtable = 0x102a41ccu;

    struct LoadRequestStorage {
        u8 data[0x50];
    };
    struct DirectResource {
        gptr<const void> mVtable;
        gptr<const void> mRawData;
    };

    auto dynamic_cast_direct = [](void* res) -> DirectResource* {
        auto* guard = botw::guest_to_host<be<u32>>(kDirectResGuard);
        auto* info = botw::guest_to_host<be<u32>>(kDirectResInfo);
        if (static_cast<u32>(*guard) == 0u) {
            *info = kDirectResVtable;
            *guard = 1u;
        }
        if (!res)
            return nullptr;
        auto* dr = static_cast<DirectResource*>(res);
        const u32 check_fn = *botw::guest_to_host<const be<u32>>(dr->mVtable.raw() + 0x0cu);
        if (botw::abi::call<u32>(check_fn, res, info) == 0u)
            return nullptr;
        return dr;
    };

    botw::GuestLocal<LoadRequestStorage> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x102a44b0u));
        botw::abi::call<void>(kSafeStringAssign, req->data + 0x08, requester.ptr());
    }

    auto load_one = [&req](void* handle, u32 path_addr, u8 flag) {
        req->data[0x16] = flag;
        botw::GuestLocal<sead::SafeString> path(sead::SafeString::fromGuestAddr(path_addr));
        botw::abi::call<void>(kHandleLoad, handle, path.ptr(), req.ptr(), 0u);
    };

    load_one(mHandle0, 0x102a4478u, 0);
    load_one(mHandle1, 0x102a4428u, 1);
    load_one(mHandle2, 0x102a4440u, 0);
    load_one(mHandle3, 0x102a4458u, 0);
    load_one(mHandle4, 0x102a4494u, 0);

    DirectResource* r0 = dynamic_cast_direct(botw::abi::call<void*>(kHandleGetResource, mHandle0));
    botw::abi::call<void>(kInitAreaMap, this, r0, mAreaMap0);

    DirectResource* r2 = dynamic_cast_direct(botw::abi::call<void*>(kHandleGetResource, mHandle2));
    botw::abi::call<void>(kInitAreaMap, this, r2, mAreaMap1);

    DirectResource* r4 = dynamic_cast_direct(botw::abi::call<void*>(kHandleGetResource, mHandle4));
    botw::abi::call<void>(kInitAreaMap, this, r4, mAreaMap2);

    DirectResource* r1 = dynamic_cast_direct(botw::abi::call<void*>(kHandleGetResource, mHandle1));
    void* iter1 = botw::abi::call<void*>(kOperatorNewHeap, 8u, heap, 4u);
    if (iter1)
        iter1 = botw::abi::call<void*>(kByamlIterDataCtor, iter1, r1->mRawData.get());
    mFieldMapAreaIter = iter1;
    mFieldMapAreaCount = botw::abi::call<s32>(kByamlGetSize, iter1);

    DirectResource* r3 = dynamic_cast_direct(botw::abi::call<void*>(kHandleGetResource, mHandle3));
    void* iter3 = botw::abi::call<void*>(kOperatorNewHeap, 8u, heap, 4u);
    if (iter3)
        iter3 = botw::abi::call<void*>(kByamlIterDataCtor, iter3, r3->mRawData.get());
    mStatusEffectIter = iter3;

    void* sensor = botw::abi::call<void*>(kOperatorNewHeap, 0x4cu, heap, 4u);
    if (sensor)
        sensor = botw::abi::call<void*>(kLevelSensorCtor, sensor);
    mLevelSensor = sensor;
    botw::abi::call<void>(kLevelSensorInit, sensor, heap);

    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
#else
    (void)heap;
#endif
}

void Ecosystem::getEcoTraitsByNum(s32 area_num, EcoTraitsResult* out) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlIterCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;

    out->count = 0;
    if (area_num < 0 || area_num >= static_cast<s32>(mFieldMapAreaCount))
        return;

    struct ByamlIterStorage {
        u8 data[0x08];
    };
    botw::GuestLocal<ByamlIterStorage> area_iter;
    botw::abi::call<void>(kByamlIterCtor, area_iter.ptr());
    if (botw::abi::call<u32>(kByamlTryGetIterByIndex, mFieldMapAreaIter.get(), area_iter.ptr(),
                             area_num) == 0) {
        return;
    }

    botw::GuestLocal<ByamlIterStorage> traits_iter;
    botw::abi::call<void>(kByamlIterCtor, traits_iter.ptr());
    if (botw::abi::call<u32>(kByamlTryGetIterByKey, area_iter.ptr(), traits_iter.ptr(),
                             botw::guest_to_host<const char>(0x102a4528u)) == 0) {
        return;
    }

    const s32 num_traits = botw::abi::call<s32>(kByamlGetSize, traits_iter.ptr());
    for (s32 i = 0; i < num_traits; ++i) {
        botw::GuestLocal<ByamlIterStorage> entry_iter;
        botw::abi::call<void>(kByamlIterCtor, entry_iter.ptr());
        if (botw::abi::call<u32>(kByamlTryGetIterByIndex, traits_iter.ptr(), entry_iter.ptr(), i) ==
            0) {
            continue;
        }

        const u32 idx = static_cast<u32>(out->count);
        out->count = idx + 1u;
        EcoTrait* dst = idx < 3u ? &out->traits[idx] : &out->traits[0];
        dst->type = -1;
        dst->param = -1;
        dst->min = -1;
        dst->max = -1;

        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->type,
                             botw::guest_to_host<const char>(0x102a4534u));
        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->param,
                             botw::guest_to_host<const char>(0x102a4548u));
        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->min,
                             botw::guest_to_host<const char>(0x102a4514u));
        botw::abi::call<u32>(kByamlTryGetIntByKey, entry_iter.ptr(), &dst->max,
                             botw::guest_to_host<const char>(0x102a451cu));
    }
#else
    (void)area_num;
    (void)out;
#endif
}

BOTW_EXPORT(0x032aeb68, &Ecosystem::init);
BOTW_EXPORT(0x032af454, &Ecosystem::getEcoTraitsByNum);

} // namespace ksys::eco
