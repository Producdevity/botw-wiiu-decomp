// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Utils/Byaml/Byaml.h"
#include "KingSystem/Utils/Byaml/ByamlHashIter.h"
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "container/seadBuffer.h"
#include "prim/seadSafeString.h"

namespace sead {
class Heap;
}

namespace ksys {

class AIClassDef {
  public:
    struct Entry {
        be<u32> hash;
        u8 iter[0x08];
    };
    BOTW_CHECK_SIZE(Entry, 0x0c);

    struct Data {
        bool load(sead::Heap* heap);

        u8 mIters[4][0x08];
        sead::Buffer<Entry> mEntries[4];
        be<s32> mKeyIndices[4];
        be<s32> mField50;
        u8 mRootIter[0x08];
    };
    BOTW_CHECK_SIZE(Data, 0x5c);
    BOTW_CHECK_OFFSET(Data, mEntries, 0x20);
    BOTW_CHECK_OFFSET(Data, mKeyIndices, 0x40);
    BOTW_CHECK_OFFSET(Data, mField50, 0x50);
    BOTW_CHECK_OFFSET(Data, mRootIter, 0x54);

    struct Def {
        static constexpr u32 kNumParametersMax = 64;

        union Value {
            u8 raw[12];
            gptr<const char> str;
            be<s32> i;
            be<u32> bits;
            be<u32> vec_bits[3];
        };

        gptr<const char> param_names[kNumParametersMax];
        u8 param_types[kNumParametersMax];
        be<s32> num_params;
        be<s32> calc_timing;
        be<bool> no_stop;
        be<bool> trigger_action;
        be<bool> dynamic_param_child;
        u8 _14b;
        Value param_values[kNumParametersMax];
    };
    BOTW_CHECK_SIZE(Def, 0x44c);
    BOTW_CHECK_OFFSET(Def, num_params, 0x140);
    BOTW_CHECK_OFFSET(Def, calc_timing, 0x144);
    BOTW_CHECK_OFFSET(Def, no_stop, 0x148);
    BOTW_CHECK_OFFSET(Def, trigger_action, 0x149);
    BOTW_CHECK_OFFSET(Def, dynamic_param_child, 0x14a);
    BOTW_CHECK_OFFSET(Def, param_values, 0x14c);

    void init(const sead::SafeString& file_name, sead::Heap* heap);
    bool isSystemQuery(const sead::SafeString& name) const;
    void doGetDef(Def* def, const al::ByamlIter& iter, s32 type, s32 kind, s32 key_idx) const;

    BOTW_PAD(0x00, 0x10);
    gptr<Data> mData;
    u8 mResHandle[0x30];
};
BOTW_CHECK_OFFSET(AIClassDef, mData, 0x10);
BOTW_CHECK_OFFSET(AIClassDef, mResHandle, 0x14);

void AIClassDef::init(const sead::SafeString& file_name, sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kLoadRequestCtor = 0x037e5bfcu;
    constexpr u32 kLoadRequestDtor = 0x037e5be8u;
    constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    constexpr u32 kAssureTerm = 0x030b0fbcu;
    constexpr u32 kFormat = 0x030b0e10u;
    constexpr u32 kResHandleLoad = 0x037e6210u;
    constexpr u32 kDataDtor = 0x037b9e64u;
    constexpr u32 kOperatorDelete = 0x0308e6d0u;
    constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
    constexpr u32 kVecCtor = 0x0420cbd8u;
    constexpr u32 kByamlIterCtorData = 0x0396bdd8u;
    constexpr u32 kDataLoad = 0x037b9f70u;

    struct LoadRequest {
        BOTW_PAD(0x00, 0x08);
        sead::SafeString mRequester;
        BOTW_PAD(0x10, 0x06);
        be<u8> mFlag16;
        BOTW_PAD(0x17, 0x39);
    };
    BOTW_CHECK_SIZE(LoadRequest, 0x50);

    botw::GuestLocal<LoadRequest> req;
    botw::abi::call<void>(kLoadRequestCtor, req.ptr());
    {
        botw::GuestLocal<sead::SafeString> requester(sead::SafeString::fromGuestAddr(0x1031b874u));
        botw::abi::call<void>(kSafeStringAssign, &req->mRequester, requester.ptr());
    }
    req->mFlag16 = 1u;

    botw::GuestLocal<sead::FixedSafeString<128>> path(sead::SafeString::NoInitTag{});
    path->mStringTop = path->mBuffer;
    path->mBufferSize = 128;
    path->mVtable = botw::guest_to_host<const void>(0x10263950u);
    botw::abi::call<void>(kAssureTerm, path.ptr());
    const u8 null_char = *botw::guest_to_host<const u8>(0x10263a00u);
    *botw::guest_to_host<u8>(path->mStringTop.raw()) = null_char;
    path->mVtable = botw::guest_to_host<const void>(0x1031b7acu);

    file_name.callAssureTermination();
    botw::abi::call<void>(kFormat, path.ptr(), botw::guest_to_host<const char>(0x1031b880u),
                          file_name.mStringTop.get());

    void* res = botw::abi::call<void*>(kResHandleLoad, mResHandle, path.ptr(), req.ptr(), 0u);
    auto* guard = botw::guest_to_host<be<u32>>(0x10485eecu);
    auto* typeinfo = botw::guest_to_host<be<u32>>(0x104868ecu);
    if (static_cast<u32>(*guard) == 0u) {
        *guard = 1u;
        *typeinfo = 0x1031b7e4u;
    }
    if (res) {
        const u32 vtbl = *botw::guest_to_host<const be<u32>>(botw::host_to_guest(res));
        const u32 check_fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x0cu);
        if (!botw::abi::call<bool>(check_fn, res, typeinfo))
            res = nullptr;
    }

    if (mData) {
        botw::abi::call<void>(kDataDtor, mData.get());
        botw::abi::call<void>(kOperatorDelete, mData.get());
        mData = nullptr;
    }

    auto* data = botw::abi::call<Data*>(kOperatorNewHeap, static_cast<u32>(sizeof(Data)), heap, 4u);
    if (data) {
        const u32 raw_data =
            static_cast<u32>(*botw::guest_to_host<const be<u32>>(botw::host_to_guest(res) + 4u));
        botw::abi::call<void>(kVecCtor, data, 4u, 8u, 0x0396bd98u);
        botw::abi::call<void>(kVecCtor, reinterpret_cast<u8*>(data) + 0x20, 4u, 8u, 0x037bbbecu);
        data->mField50 = -1;
        botw::abi::call<void>(kByamlIterCtorData, data->mRootIter, raw_data);
        mData = data;
        botw::abi::call<void>(kDataLoad, data, heap);
    } else {
        mData = nullptr;
        botw::abi::call<void>(kDataLoad, nullptr, heap);
    }

    botw::abi::call<void>(kLoadRequestDtor, req.ptr(), 0u);
#else
    (void)file_name;
    (void)heap;
#endif
}

bool AIClassDef::isSystemQuery(const sead::SafeString& name) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kCalcStringHash = 0x030c5d30u;
    constexpr u32 kCompareEntry = 0x037ba4ecu;
    constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;

    botw::GuestLocal<u8> result(0u);
    name.callAssureTermination();
    botw::GuestLocal<be<u32>> hash(botw::abi::call<u32>(kCalcStringHash, name.mStringTop.get()));

    Data* data = mData.get();
    if (!data)
        return *result != 0u;

    const s32 count = static_cast<s32>(data->mEntries[3].mSize);
    if (count == 0)
        return *result != 0u;

    s32 lo = 0;
    s32 hi = count - 1;
    s32 found = -1;
    bool matched = false;
    while (lo < hi) {
        const s32 mid = static_cast<s32>(static_cast<u32>(lo) + static_cast<u32>(hi)) / 2;
        const u32 entry_addr = data->mEntries[3].mBuffer.raw() +
                               static_cast<u32>(mid) * static_cast<u32>(sizeof(Entry));
        const s32 cmp =
            botw::abi::call<s32>(kCompareEntry, botw::guest_to_host<void>(entry_addr), hash.ptr());
        if (cmp < 0) {
            lo = mid + 1;
        } else if (cmp > 0) {
            hi = mid;
        } else {
            found = mid;
            matched = true;
            break;
        }
    }

    if (!matched) {
        const u32 entry_addr = data->mEntries[3].mBuffer.raw() +
                               static_cast<u32>(lo) * static_cast<u32>(sizeof(Entry));
        if (botw::abi::call<s32>(kCompareEntry, botw::guest_to_host<void>(entry_addr),
                                 hash.ptr()) == 0) {
            found = lo;
        }
    }

    if (found >= 0) {
        const u32 base = data->mEntries[3].mBuffer.raw();
        const u32 addr = static_cast<u32>(found) < static_cast<u32>(data->mEntries[3].mSize)
                             ? base + static_cast<u32>(found) * static_cast<u32>(sizeof(Entry))
                             : base;
        auto* entry = botw::guest_to_host<Entry>(addr);
        botw::abi::call<u32>(kByamlTryGetBoolByKey, entry->iter, result.ptr(),
                             botw::guest_to_host<const char>(0x1031b890u));
    }

    return *result != 0u;
#else
    (void)name;
    return false;
#endif
}

bool AIClassDef::Data::load(sead::Heap* heap) {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlGetKeyIndex = 0x0396bff0u;
    constexpr u32 kByamlIsValid = 0x0396bf60u;
    constexpr u32 kByamlGetSize = 0x0396ce3cu;
    constexpr u32 kByamlIterCtor = 0x0396bd98u;
    constexpr u32 kByamlTryGetIterAndKeyName = 0x0396ca28u;
    constexpr u32 kCalcStringHash = 0x030c5d30u;
    constexpr u32 kSortEntries = 0x037bbc58u;
    constexpr u32 kSortCompareFn = 0x037bbc2cu;

    const auto* iter_names = botw::guest_to_host<const sead::Buffer<gptr<const char>>>(0x105802e4u);
    for (u32 i = 0; i < 4u; ++i) {
        const char* key = (*iter_names)[i];
        botw::abi::call<bool>(kByamlTryGetIterByKey, mRootIter, mIters[i], key);
    }

    const auto* key_names = botw::guest_to_host<const sead::Buffer<gptr<const char>>>(0x105802d4u);
    for (u32 i = 0; i < 4u; ++i) {
        const char* key = (*key_names)[i];
        mKeyIndices[i] = botw::abi::call<s32>(kByamlGetKeyIndex, mRootIter, key);
    }

    mField50 = botw::abi::call<s32>(kByamlGetKeyIndex, mRootIter,
                                    botw::guest_to_host<const char>(0x1031b86cu));

    {
        const u32 heap_vtbl =
            *botw::guest_to_host<const be<u32>>(botw::host_to_guest(heap) + 0x0cu);
        const u32 free_sz_fn = *botw::guest_to_host<const be<u32>>(heap_vtbl + 0x7cu);
        botw::abi::call<void>(free_sz_fn, heap);
    }

    for (u32 i = 0; i < 4u; ++i) {
        if (!botw::abi::call<bool>(kByamlIsValid, mIters[i]))
            continue;
        const s32 count = botw::abi::call<s32>(kByamlGetSize, mIters[i]);
        if (count <= 0)
            continue;

        const u32 heap_vtbl =
            *botw::guest_to_host<const be<u32>>(botw::host_to_guest(heap) + 0x0cu);
        const u32 alloc_fn = *botw::guest_to_host<const be<u32>>(heap_vtbl + 0x34u);
        auto* buf = botw::abi::call<Entry*>(
            alloc_fn, heap, static_cast<u32>(count) * static_cast<u32>(sizeof(Entry)), 4);
        if (buf) {
            for (s32 j = 0; j < count; ++j)
                botw::abi::call<void>(kByamlIterCtor, buf[j].iter);
            mEntries[i].mBuffer = buf;
            mEntries[i].mSize = count;
        }
        if (!mEntries[i].mBuffer)
            continue;

        for (s32 j = 0; j < count; ++j) {
            auto& entry = mEntries[i][static_cast<u32>(j)];
            entry.hash = 0u;
            botw::GuestLocal<gptr<const char>> key_name(nullptr);
            if (botw::abi::call<bool>(kByamlTryGetIterAndKeyName, mIters[i], entry.iter,
                                      key_name.ptr(), j)) {
                mEntries[i][static_cast<u32>(j)].hash =
                    botw::abi::call<u32>(kCalcStringHash, key_name->get());
            }
        }

        botw::abi::call<void>(kSortEntries, &mEntries[i], kSortCompareFn, 0, count - 1);
    }
    return true;
#else
    (void)heap;
    return true;
#endif
}

namespace {

#if BOTW_GUEST_LAYOUT
bool safeStringEqualsGuest(const sead::SafeString& lhs, u32 rhs_addr) {
    botw::GuestLocal<sead::SafeString> rhs(sead::SafeString::fromGuestAddr(rhs_addr));
    lhs.callAssureTermination();
    lhs.callAssureTermination();
    const char* const lhs_str = lhs.cstr();
    rhs->callAssureTermination();
    const char* const rhs_str = rhs->cstr();
    if (lhs_str == rhs_str)
        return true;
    const u8 nul = botw::global_at<u8, 0x10263a00u>();
    for (s32 i = 0; i <= sead::SafeString::kMaxLength; ++i) {
        const u8 c1 = static_cast<u8>(lhs_str[i]);
        const u8 c2 = static_cast<u8>(rhs_str[i]);
        if (c1 != c2)
            return false;
        if (c1 == nul)
            return true;
    }
    return false;
}
#endif

} // namespace

void AIClassDef::doGetDef(Def* def, const al::ByamlIter& iter, s32 type, s32 kind,
                          s32 key_idx) const {
#if BOTW_GUEST_LAYOUT
    constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;
    constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
    constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;
    constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
    constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
    constexpr u32 kByamlTryGetFloatByIndex = 0x0396cd04u;
    constexpr u32 kByamlIterCtor = 0x0396bd98u;
    constexpr u32 kByamlIterCtorData = 0x0396bec8u;
    constexpr u32 kByamlDataCtor = 0x0396cf14u;
    constexpr u32 kByamlHashIterCtor = 0x0396d1f8u;
    constexpr u32 kKeyTriggerAction = 0x1031b914u;
    constexpr u32 kKeyDynamicParamChild = 0x1031b924u;
    constexpr u32 kKeyCalcTiming = 0x1031b950u;
    constexpr u32 kKeyNoStop = 0x1031b8c8u;
    constexpr u32 kKeyName = 0x1031b8d0u;
    constexpr u32 kKeyType = 0x1031b8d8u;
    constexpr u32 kKeyValue = 0x1031b8a4u;
    constexpr u32 kEmptyStr = 0x1031b8c4u;
    constexpr u32 kDefaultFloatAddr = 0x1031b89cu;
    constexpr u32 kCalcTimingNamesAddr = 0x105802dcu;

    def->trigger_action = false;
    def->_14b = 0u;
    def->calc_timing = 0;
    def->no_stop = false;
    def->dynamic_param_child = false;
    def->num_params = 0;

    if (type == 0) {
        if (kind == 1) {
            botw::abi::call<bool>(kByamlTryGetBoolByKey, &iter, &def->trigger_action,
                                  botw::guest_to_host<const char>(kKeyTriggerAction));
        } else if (kind == 0) {
            botw::abi::call<bool>(kByamlTryGetBoolByKey, &iter, &def->trigger_action,
                                  botw::guest_to_host<const char>(kKeyTriggerAction));
            botw::abi::call<bool>(kByamlTryGetBoolByKey, &iter, &def->dynamic_param_child,
                                  botw::guest_to_host<const char>(kKeyDynamicParamChild));
        } else if (kind == 2) {
            botw::GuestLocal<gptr<const char>> timing_str(nullptr);
            if (iter.tryGetStringByKey(reinterpret_cast<const char**>(timing_str.ptr()),
                                       botw::guest_to_host<const char>(kKeyCalcTiming))) {
                botw::GuestLocal<sead::SafeString> timing(timing_str->get());
                for (u32 i = 0; i < 3u; ++i) {
                    const u32 count =
                        static_cast<u32>(*botw::guest_to_host<const be<u32>>(kCalcTimingNamesAddr));
                    const u32 buf = static_cast<u32>(
                        *botw::guest_to_host<const be<u32>>(kCalcTimingNamesAddr + 4u));
                    const u32 entry_addr = (i < count) ? (buf + i * 4u) : buf;
                    const u32 cand_addr =
                        static_cast<u32>(*botw::guest_to_host<const be<u32>>(entry_addr));
                    if (safeStringEqualsGuest(*timing, cand_addr)) {
                        def->calc_timing = static_cast<s32>(i);
                        break;
                    }
                }
            }
            botw::abi::call<bool>(kByamlTryGetBoolByKey, &iter, &def->no_stop,
                                  botw::guest_to_host<const char>(kKeyNoStop));
        }
    }

    const auto* iter_words = reinterpret_cast<const be<u32>*>(&iter);
    const u32 root_node = static_cast<u32>(iter_words[1]);
    if (root_node == 0u)
        return;

    botw::GuestLocal<al::ByamlHashIter> hash_iter;
    botw::abi::call<void>(kByamlHashIterCtor, hash_iter.ptr(), root_node);
    botw::GuestLocal<al::ByamlData> data;
    botw::abi::call<void>(kByamlDataCtor, data.ptr());
    if (!hash_iter->getDataByKey(data.ptr(), key_idx))
        return;

    const u32 iter_data = static_cast<u32>(iter_words[0]);
    botw::GuestLocal<al::ByamlIter> params_iter;
    botw::abi::call<void>(kByamlIterCtorData, params_iter.ptr(), iter_data,
                          iter_data + static_cast<u32>(data->mValue));
    if (!params_iter->isValid())
        return;

    const bool load_defaults = (type == 2 || type == 3);
    const s32 count = params_iter->getSize();
    const u32 default_float_bits = botw::global_at<be<u32>, kDefaultFloatAddr>();
    const char* const key_value = botw::guest_to_host<const char>(kKeyValue);

    for (s32 i = 0; i < count; ++i) {
        botw::GuestLocal<al::ByamlIter> param_iter;
        botw::abi::call<void>(kByamlIterCtor, param_iter.ptr());
        if (!botw::abi::call<bool>(kByamlTryGetIterByIndex, params_iter.ptr(), param_iter.ptr(), i))
            continue;

        const s32 name_idx = static_cast<s32>(def->num_params);
        if (!param_iter->tryGetStringByKey(
                reinterpret_cast<const char**>(&def->param_names[name_idx]),
                botw::guest_to_host<const char>(kKeyName))) {
            const s32 idx = static_cast<s32>(def->num_params);
            def->param_names[idx] = nullptr;
            def->param_types[idx] = 12u;
            def->num_params = idx + 1;
            continue;
        }

        botw::GuestLocal<gptr<const char>> type_str_ptr(nullptr);
        if (!param_iter->tryGetStringByKey(reinterpret_cast<const char**>(type_str_ptr.ptr()),
                                           botw::guest_to_host<const char>(kKeyType))) {
            const s32 idx = static_cast<s32>(def->num_params);
            def->param_types[idx] = 12u;
            def->num_params = idx + 1;
            continue;
        }

        botw::GuestLocal<sead::SafeString> type_str(type_str_ptr->get());
        type_str->callAssureTermination();

        const s32 idx = static_cast<s32>(def->num_params);
        if (safeStringEqualsGuest(*type_str, 0x1031b8a0u)) {
            def->param_types[idx] = 1u;
            def->param_values[idx].i = 0;
            if (load_defaults) {
                botw::abi::call<bool>(kByamlTryGetIntByKey, param_iter.ptr(),
                                      &def->param_values[idx], key_value);
            }
        } else if (safeStringEqualsGuest(*type_str, 0x1031b8acu) ||
                   safeStringEqualsGuest(*type_str, 0x1031b8b4u)) {
            def->param_types[idx] = 2u;
            def->param_values[idx].bits = default_float_bits;
            if (load_defaults) {
                botw::abi::call<bool>(kByamlTryGetFloatByKey, param_iter.ptr(),
                                      &def->param_values[idx], key_value);
            }
        } else if (safeStringEqualsGuest(*type_str, 0x1031b8e0u)) {
            def->param_types[idx] = 4u;
            def->param_values[idx].raw[0] = 0u;
            if (load_defaults) {
                botw::abi::call<bool>(kByamlTryGetBoolByKey, param_iter.ptr(),
                                      &def->param_values[idx], key_value);
            }
        } else if (safeStringEqualsGuest(*type_str, 0x1031b8e8u) ||
                   safeStringEqualsGuest(*type_str, 0x1031b8f0u)) {
            def->param_types[idx] = 3u;
            botw::GuestLocal<al::ByamlIter> vec_iter;
            botw::abi::call<void>(kByamlIterCtor, vec_iter.ptr());
            def->param_values[idx].vec_bits[0] = default_float_bits;
            def->param_values[idx].vec_bits[1] = default_float_bits;
            def->param_values[idx].vec_bits[2] = default_float_bits;
            if (load_defaults && botw::abi::call<bool>(kByamlTryGetIterByKey, param_iter.ptr(),
                                                       vec_iter.ptr(), key_value)) {
                botw::abi::call<bool>(kByamlTryGetFloatByIndex, vec_iter.ptr(),
                                      &def->param_values[idx].vec_bits[0], 0);
                botw::abi::call<bool>(kByamlTryGetFloatByIndex, vec_iter.ptr(),
                                      &def->param_values[idx].vec_bits[1], 1);
                botw::abi::call<bool>(kByamlTryGetFloatByIndex, vec_iter.ptr(),
                                      &def->param_values[idx].vec_bits[2], 2);
            }
        } else if (safeStringEqualsGuest(*type_str, 0x1031b8f8u) ||
                   safeStringEqualsGuest(*type_str, 0x1031b900u)) {
            def->param_types[idx] = 0u;
            def->param_values[idx].str = gptr<const char>::from_raw(kEmptyStr);
            if (load_defaults) {
                param_iter->tryGetStringByKey(
                    reinterpret_cast<const char**>(&def->param_values[idx].str), key_value);
            }
        } else if (safeStringEqualsGuest(*type_str, 0x1031b904u)) {
            def->param_types[idx] = 5u;
        } else if (safeStringEqualsGuest(*type_str, 0x1031b8bcu)) {
            def->param_types[idx] = 8u;
        } else if (safeStringEqualsGuest(*type_str, 0x1031b95cu)) {
            def->param_types[idx] = 9u;
        } else if (safeStringEqualsGuest(*type_str, 0x1031b970u)) {
            def->param_types[idx] = 10u;
        } else if (safeStringEqualsGuest(*type_str, 0x1031b938u)) {
            def->param_types[idx] = 6u;
        } else if (safeStringEqualsGuest(*type_str, 0x1031b90cu)) {
            def->param_types[idx] = 11u;
        } else {
            def->param_types[idx] = 12u;
        }
        def->num_params = static_cast<s32>(def->num_params) + 1;
    }
#else
    (void)def;
    (void)iter;
    (void)type;
    (void)kind;
    (void)key_idx;
#endif
}

BOTW_EXPORT(0x037b9f70, &AIClassDef::Data::load);
BOTW_EXPORT(0x037ba2e8, &AIClassDef::init);
BOTW_EXPORT(0x037ba510, &AIClassDef::isSystemQuery);
BOTW_EXPORT(0x037ba63c, &AIClassDef::doGetDef);

} // namespace ksys
