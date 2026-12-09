// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/GameData/gdtTriggerParamCopy.h"

namespace ksys::gdt {

namespace {

[[maybe_unused]] void copySingleBoolFlag(FlagBase* dst, FlagBase* src, FlagCopyObjArray* copied,
                                         be<s32>* cat_counts, s32 sub_idx, bool skip_record,
                                         bool find_existing) {
#if BOTW_GUEST_LAYOUT
    u32 get_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x8cu);
    u32 set_fn = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0xacu);
    u32 val = botw::abi::call<u32>(get_fn, src);
    botw::abi::call<void>(set_fn, dst, val);
#endif
    const s32 cat_idx = dst->getCategoryVirtual() - 1;
    if (!skip_record) {
        botw::abi::call<void>(0x032376c4u, copied, dst, sub_idx, find_existing);
        if (cat_idx < 0)
            return;
#if BOTW_GUEST_LAYOUT
        u32 get_fn2 = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0x8cu);
        u32 cur = botw::abi::call<u32>(get_fn2, dst);
#else
        u32 cur = 0;
#endif
        if (cur != 0) {
            be<s32>* slot = (static_cast<u32>(cat_idx) < 15u) ? &cat_counts[cat_idx] : cat_counts;
            *slot = static_cast<s32>(*slot) + 1;
        } else {
            be<s32>* slot = (static_cast<u32>(cat_idx) < 15u) ? &cat_counts[cat_idx] : cat_counts;
            if (static_cast<s32>(*slot) > 0)
                *slot = static_cast<s32>(*slot) - 1;
        }
    } else {
        if (cat_idx < 0)
            return;
#if BOTW_GUEST_LAYOUT
        u32 get_fn2 = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0x8cu);
        u32 cur = botw::abi::call<u32>(get_fn2, dst);
#else
        u32 cur = 0;
#endif
        if (cur != 0) {
            be<s32>* slot = (static_cast<u32>(cat_idx) < 15u) ? &cat_counts[cat_idx] : cat_counts;
            *slot = static_cast<s32>(*slot) + 1;
        }
    }
}

[[maybe_unused]] void copySingleS32Flag(FlagBase* dst, FlagBase* src, FlagCopyObjArray* copied,
                                        be<s32>*, s32 sub_idx, bool skip_record,
                                        bool find_existing) {
#if BOTW_GUEST_LAYOUT
    u32 get_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x8cu);
    u32 set_fn = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0xacu);
    s32 val = botw::abi::call<s32>(get_fn, src);
    botw::abi::call<void>(set_fn, dst, val);
#else
    (void)src;
#endif
    if (!skip_record)
        botw::abi::call<void>(0x03237e88u, copied, dst, sub_idx, find_existing);
}

[[maybe_unused]] void copySingleF32Flag(FlagBase* dst, FlagBase* src, FlagCopyObjArray* copied,
                                        be<s32>*, s32 sub_idx, bool skip_record,
                                        bool find_existing) {
#if BOTW_GUEST_LAYOUT
    u32 get_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x8cu);
    u32 set_fn = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0xacu);
    f32 val = botw::abi::call<f32>(get_fn, src);
    botw::abi::call<void>(set_fn, dst, val);
#else
    (void)src;
#endif
    if (!skip_record)
        botw::abi::call<void>(0x03238544u, copied, dst, sub_idx, find_existing);
}

template <u32 BufSize, u32 AddRecordAddr>
void copySingleStrFlag(FlagBase* dst, FlagBase* src, FlagCopyObjArray* copied, be<s32>*,
                       s32 sub_idx, bool skip_record, bool find_existing) {
#if BOTW_GUEST_LAYOUT
    struct RawBuf {
        u8 data[BufSize];
    };
    u32 get_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x8cu);
    u32 set_fn = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0xacu);
    botw::GuestLocal<RawBuf> tmp;
    botw::abi::call<void>(get_fn, src, tmp.ptr());
    botw::abi::call<void>(set_fn, dst, tmp.ptr());
#else
    (void)src;
#endif
    if (!skip_record)
        botw::abi::call<void>(AddRecordAddr, copied, dst, sub_idx, find_existing);
}

[[maybe_unused]] void copySingleVec2Flag(FlagBase* dst, FlagBase* src, FlagCopyObjArray* copied,
                                         be<s32>*, s32 sub_idx, bool skip_record,
                                         bool find_existing) {
#if BOTW_GUEST_LAYOUT
    struct Vec2Words {
        be<u32> x;
        be<u32> y;
    };
    u32 get_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x8cu);
    u32 set_fn = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0xacu);
    u64 packed = botw::abi::call<u64>(get_fn, src);
    botw::GuestLocal<Vec2Words> tmp;
    tmp->x = static_cast<u32>(packed >> 32);
    tmp->y = static_cast<u32>(packed);
    botw::abi::call<void>(set_fn, dst, tmp.ptr());
#else
    (void)src;
#endif
    if (!skip_record)
        botw::abi::call<void>(0x0323a03cu, copied, dst, sub_idx, find_existing);
}

template <u32 NumWords, u32 AddRecordAddr>
void copySingleVecFlag(FlagBase* dst, FlagBase* src, FlagCopyObjArray* copied, be<s32>*,
                       s32 sub_idx, bool skip_record, bool find_existing) {
#if BOTW_GUEST_LAYOUT
    struct VecWords {
        be<u32> w[NumWords];
    };
    u32 get_fn = *botw::guest_to_host<be<u32>>(src->mVtable.raw() + 0x8cu);
    u32 set_fn = *botw::guest_to_host<be<u32>>(dst->mVtable.raw() + 0xacu);
    botw::GuestLocal<VecWords> ret_buf;
    botw::abi::call<void>(get_fn, ret_buf.ptr(), src);
    botw::GuestLocal<VecWords> arg_buf;
    for (u32 i = 0; i < NumWords; ++i)
        arg_buf->w[i] = ret_buf->w[i];
    botw::abi::call<void>(set_fn, dst, arg_buf.ptr());
#else
    (void)src;
#endif
    if (!skip_record)
        botw::abi::call<void>(AddRecordAddr, copied, dst, sub_idx, find_existing);
}

} // namespace

BOTW_EXPORT(0x03237874, &copySingleBoolFlag);
BOTW_EXPORT(0x03238038, &copySingleS32Flag);
BOTW_EXPORT(0x032386f4, &copySingleF32Flag);
BOTW_EXPORT(0x03238dac, &copySingleStrFlag<0x2c, 0x03238bfcu>);
BOTW_EXPORT(0x0323946c, &copySingleStrFlag<0x4c, 0x032392bcu>);
BOTW_EXPORT(0x03239b2c, &copySingleStrFlag<0x10c, 0x0323997cu>);
BOTW_EXPORT(0x0323a1ec, &copySingleVec2Flag);
BOTW_EXPORT(0x0323a8c0, &copySingleVecFlag<3, 0x0323a710u>);
BOTW_EXPORT(0x0323af94, &copySingleVecFlag<4, 0x0323ade4u>);

} // namespace ksys::gdt
