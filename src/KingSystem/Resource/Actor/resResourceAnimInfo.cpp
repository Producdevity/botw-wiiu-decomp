// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/Actor/resResourceAnimInfo.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
static constexpr u32 kMemset = 0x04004fd8u;
static constexpr u32 kByamlIterCtor = 0x0396bd98u;
static constexpr u32 kByamlIterCtorData = 0x0396bdd8u;
static constexpr u32 kByamlIterSetData = 0x0396bf1cu;
static constexpr u32 kByamlIsTypeArray = 0x0396bf98u;
static constexpr u32 kByamlIsExistKey = 0x0396c038u;
static constexpr u32 kByamlGetDataByKey = 0x0396c1dcu;
static constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
static constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
static constexpr u32 kByamlTryGetFloatByKey = 0x0396c600u;
static constexpr u32 kByamlGetDataByIndex = 0x0396c824u;
static constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
static constexpr u32 kByamlTryGetFloatByIndex = 0x0396cd04u;
static constexpr u32 kByamlGetSize = 0x0396ce3cu;
static constexpr u32 kByamlGetKeyName = 0x0396ce88u;
static constexpr u32 kDefaultRowVecAddr = 0x10549e0cu;

struct ByamlIterBuf {
    u8 data[0x08];
};

inline bool guestStringsEqual(const char* a, const char* b) {
    while (true) {
        const u8 ca = static_cast<u8>(*a++);
        const u8 cb = static_cast<u8>(*b++);
        if (ca != cb || ca == 0)
            return ca == cb;
    }
}

// An entry without one of these values uses the value of the entry before it.
struct SwordBlurRange {
    be<s32> frame_num;
    be<s32> start;
    be<s32> end;
};

inline void parseSwordBlurEntry(ByamlIterBuf* entry_iter, const char* entry_name,
                                SwordBlurRange* range, AnimInfo::SwordBlur* out, void* heap) {
    struct EntryLocals {
        ByamlIterBuf mtx_iter;
        ByamlIterBuf frame_iter;
        ByamlIterBuf pair_iter;
        ByamlIterBuf row_iter;
        ByamlIterBuf data_tmp;
        ByamlIterBuf data_tmp2;
        sead::SafeString name_ss;
        be<f32> row[4];
    };
    botw::GuestLocal<EntryLocals> loc;
    botw::abi::call<void>(kByamlTryGetIntByKey, entry_iter, &range->frame_num,
                          detail::rodataStr<0x10339f48u>("frame_num"));
    botw::abi::call<void>(kByamlTryGetIntByKey, entry_iter, &range->start,
                          detail::rodataStr<0x10339f00u>("start"));
    botw::abi::call<void>(kByamlTryGetIntByKey, entry_iter, &range->end,
                          detail::rodataStr<0x10339ef8u>("end"));

    const s32 frame_num = static_cast<s32>(range->frame_num);
    out->frame_num = frame_num;
    const u32 frames_bytes =
        static_cast<u32>(frame_num) * static_cast<u32>(sizeof(AnimInfo::Matrix34f));
    auto* frames = static_cast<AnimInfo::Matrix34f*>(detail::heapAlloc(heap, frames_bytes));
    out->frames = frames;
    auto* frames2 = static_cast<AnimInfo::Matrix34f*>(detail::heapAlloc(heap, frames_bytes));
    out->frames2 = frames2;

    detail::initSafeString(&loc->name_ss, entry_name, sead::SafeString::kWiiUVtable);
    botw::abi::call<void>(kSafeStringAssign, &out->name, &loc->name_ss);

    out->start = range->start;
    out->end = range->end;

    botw::abi::call<void>(kByamlIterCtor, &loc->mtx_iter);
    if (botw::abi::call<u32>(kByamlTryGetIterByKey, entry_iter, &loc->mtx_iter,
                             detail::rodataStr<0x10339efcu>("mtx")) == 0u) {
        return;
    }

    const auto* def_row = botw::guest_to_host<be<f32>>(kDefaultRowVecAddr);
    for (s32 f = 0; f < frame_num; ++f) {
        botw::abi::call<void>(kByamlIterCtor, &loc->frame_iter);
        botw::abi::call<void>(kByamlGetDataByIndex, &loc->mtx_iter, &loc->data_tmp, f);
        botw::abi::call<void>(kByamlIterSetData, &loc->frame_iter, &loc->data_tmp);

        for (s32 r = 0; r < 3; ++r) {
            botw::abi::call<void>(kByamlIterCtor, &loc->row_iter);
            loc->row[0] = def_row[0];
            loc->row[1] = def_row[1];
            loc->row[2] = def_row[2];
            loc->row[3] = def_row[3];

            botw::abi::call<void>(kByamlGetDataByIndex, &loc->frame_iter, &loc->pair_iter, 0);
            botw::abi::call<void>(kByamlGetDataByIndex, &loc->pair_iter, &loc->data_tmp2, r);
            botw::abi::call<void>(kByamlIterSetData, &loc->row_iter, &loc->data_tmp2);
            for (s32 c = 0; c < 4; ++c) {
                botw::abi::call<void>(kByamlTryGetFloatByIndex, &loc->row_iter, &loc->row[c], c);
            }
            auto* dst1 = reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(&frames[f]) +
                                                    static_cast<u32>(r) * 16u);
            dst1[0] = loc->row[0];
            dst1[1] = loc->row[1];
            dst1[2] = loc->row[2];
            dst1[3] = loc->row[3];

            botw::abi::call<void>(kByamlGetDataByIndex, &loc->frame_iter, &loc->data_tmp2, 1);
            botw::abi::call<void>(kByamlGetDataByIndex, &loc->data_tmp2, &loc->pair_iter, r);
            botw::abi::call<void>(kByamlIterSetData, &loc->row_iter, &loc->pair_iter);
            for (s32 c = 0; c < 4; ++c) {
                botw::abi::call<void>(kByamlTryGetFloatByIndex, &loc->row_iter, &loc->row[c], c);
            }
            auto* dst2 = reinterpret_cast<be<f32>*>(reinterpret_cast<u8*>(&frames2[f]) +
                                                    static_cast<u32>(r) * 16u);
            dst2[0] = loc->row[0];
            dst2[1] = loc->row[1];
            dst2[2] = loc->row[2];
            dst2[3] = loc->row[3];
        }
    }
}
#endif
} // namespace

bool AnimInfo::parse_(u8* data, u32, void* heap) {
#if BOTW_GUEST_LAYOUT
    struct Locals {
        ByamlIterBuf root_iter;
        ByamlIterBuf blur_iter;
        ByamlIterBuf entry_iter;
        ByamlIterBuf sub_iter;
        ByamlIterBuf data_tmp;
        be<s32> double_attack_anm_num;
        SwordBlurRange blur_range;
        gptr<const char> key_name;
        sead::SafeString name_ss;
    };
    botw::GuestLocal<Locals> loc;
    botw::abi::call<void>(kByamlIterCtorData, &loc->root_iter, data);
    s32 num_anims = botw::abi::call<s32>(kByamlGetSize, &loc->root_iter);
    if (num_anims <= 0)
        return true;

    botw::abi::call<void>(kByamlIterCtor, &loc->blur_iter);
    loc->double_attack_anm_num = 0;
    s32 num_sword_blurs = 0;
    const char* sword_blur_key = detail::rodataStr<0x10339f24u>("_sword_blur");
    if (botw::abi::call<u32>(kByamlIsExistKey, &loc->root_iter, sword_blur_key) != 0u) {
        botw::abi::call<void>(kByamlGetDataByKey, &loc->root_iter, &loc->data_tmp, sword_blur_key);
        botw::abi::call<void>(kByamlIterSetData, &loc->blur_iter, &loc->data_tmp);
        num_sword_blurs = botw::abi::call<s32>(kByamlGetSize, &loc->blur_iter);
        botw::abi::call<void>(kByamlTryGetIntByKey, &loc->blur_iter, &loc->double_attack_anm_num,
                              detail::rodataStr<0x10339f30u>("double_attack_anm_num"));
        num_anims -= 1;
        num_sword_blurs -= 1;
    }

    if (num_anims > 0) {
        void* anim_heap = detail::resolveHeap(heap);
        auto* anims = static_cast<Anim*>(detail::heapAlloc(
            anim_heap, static_cast<u32>(num_anims) * static_cast<u32>(sizeof(Anim))));
        if (!anims)
            return false;
        for (s32 i = 0; i < num_anims; ++i) {
            detail::initSafeString(&anims[i].name, botw::guest_to_host<const char>(0x10263a00u),
                                   sead::SafeString::kWiiUVtable);
        }
        mAnims.mSize = num_anims;
        mAnims.mBuffer = anims;

        s32 out_idx = 0;
        for (s32 iter_idx = 0; iter_idx < num_anims; ++iter_idx) {
            Anim& anim = mAnims[static_cast<u32>(out_idx)];
            anim.scale.x = 0.0f;
            anim.scale.y = 0.0f;
            anim.scale.z = 0.0f;

            botw::abi::call<void>(kByamlIterCtor, &loc->entry_iter);
            if (botw::abi::call<u32>(kByamlTryGetIterByIndex, &loc->root_iter, &loc->entry_iter,
                                     iter_idx) == 0u) {
                detail::initSafeString(&loc->name_ss, detail::rodataStr<0x10339f08u>(""),
                                       sead::SafeString::kWiiUVtable);
                botw::abi::call<void>(kSafeStringAssign, &anim.name, &loc->name_ss);
                ++out_idx;
                continue;
            }

            const char* name_cstr = detail::rodataStr<0x10339f08u>("");
            if (botw::abi::call<u32>(kByamlGetKeyName, &loc->root_iter, &loc->key_name, iter_idx) !=
                0u) {
                const char* key_cstr = loc->key_name.get();
                if (guestStringsEqual(key_cstr, sword_blur_key))
                    continue;
                name_cstr = key_cstr;
            }
            detail::initSafeString(&loc->name_ss, name_cstr, sead::SafeString::kWiiUVtable);
            botw::abi::call<void>(kSafeStringAssign, &anim.name, &loc->name_ss);
            botw::abi::call<void>(kByamlTryGetFloatByKey, &loc->entry_iter, &anim.scale.x,
                                  detail::rodataStr<0x10339f0cu>("scaleX"));
            botw::abi::call<void>(kByamlTryGetFloatByKey, &loc->entry_iter, &anim.scale.y,
                                  detail::rodataStr<0x10339f14u>("scaleY"));
            botw::abi::call<void>(kByamlTryGetFloatByKey, &loc->entry_iter, &anim.scale.z,
                                  detail::rodataStr<0x10339f1cu>("scaleZ"));
            ++out_idx;
        }
    }

    if (num_sword_blurs > 0) {
        if (!mSwordBlurInfo) {
            auto* info = botw::abi::call<SwordBlurInfo*>(
                kOperatorNewHeap, static_cast<u32>(sizeof(SwordBlurInfo)), heap, 4u);
            if (info) {
                info->heap = nullptr;
                info->num_entries = -1;
                info->entries = nullptr;
            }
            mSwordBlurInfo = info;
            const s32 total_entries =
                num_sword_blurs + static_cast<s32>(loc->double_attack_anm_num);
            info->heap = heap;
            info->num_entries = total_entries;
            const u32 entries_bytes =
                static_cast<u32>(total_entries) * static_cast<u32>(sizeof(SwordBlur));
            auto* entries = static_cast<SwordBlur*>(detail::heapAlloc(heap, entries_bytes));
            info->entries = entries;
            botw::abi::call<void>(kMemset, entries, 0, entries_bytes);
        }

        s32 slot = 0;
        for (s32 idx = 0; idx < num_sword_blurs; ++idx) {
            botw::abi::call<void>(kByamlIterCtor, &loc->entry_iter);
            botw::abi::call<void>(kByamlGetKeyName, &loc->blur_iter, &loc->key_name, idx);
            if (botw::abi::call<u32>(kByamlTryGetIterByIndex, &loc->blur_iter, &loc->entry_iter,
                                     idx) == 0u) {
                continue;
            }

            if (botw::abi::call<u32>(kByamlIsTypeArray, &loc->entry_iter) != 0u) {
                botw::abi::call<void>(kByamlIterCtor, &loc->sub_iter);
                for (s32 j = 0; j < 2; ++j) {
                    if (botw::abi::call<u32>(kByamlTryGetIterByIndex, &loc->entry_iter,
                                             &loc->sub_iter, j) != 0u) {
                        parseSwordBlurEntry(&loc->sub_iter, loc->key_name.get(), &loc->blur_range,
                                            &mSwordBlurInfo->entries[static_cast<u32>(slot)], heap);
                    }
                    ++slot;
                }
            } else {
                parseSwordBlurEntry(&loc->entry_iter, loc->key_name.get(), &loc->blur_range,
                                    &mSwordBlurInfo->entries[static_cast<u32>(slot)], heap);
                ++slot;
            }
        }
    }

    return true;
#else
    (void)data;
    (void)heap;
    return true;
#endif
}

BOTW_EXPORT(0x0392ae78, &AnimInfo::parse_);

} // namespace ksys::res
