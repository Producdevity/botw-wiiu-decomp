// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Resource/resResourceGameSaveData.h"

#include "KingSystem/Resource/Actor/resResourceParserHelpers.h"
#include "codec/seadHashCRC32.h"

namespace ksys::res {

namespace {
#if BOTW_GUEST_LAYOUT
static constexpr u32 kGdtManagerInstanceAddr = 0x1046d5b0u;
static constexpr u32 kOperatorNewHeap = 0x0308e5a0u;
static constexpr u32 kPtrArrayAllocBuffer = 0x0308eaccu;
static constexpr u32 kSaveInfoCtor = 0x03892720u;
static constexpr u32 kFileCtor = 0x038922bcu;
static constexpr u32 kFileInfoCtor = 0x03892118u;
static constexpr u32 kFlagCtor = 0x038920c8u;
static constexpr u32 kByamlIterCtor = 0x0396bd98u;
static constexpr u32 kByamlIterCtorData = 0x0396bdd8u;
static constexpr u32 kByamlTryGetIterByKey = 0x0396c2bcu;
static constexpr u32 kByamlTryGetIterByIndex = 0x0396c904u;
static constexpr u32 kByamlTryGetStringByKey = 0x0396c384u;
static constexpr u32 kByamlTryGetIntByKey = 0x0396c450u;
static constexpr u32 kByamlTryGetBoolByKey = 0x0396c6c8u;
static constexpr u32 kByamlGetSize = 0x0396ce3cu;
static constexpr u32 kStr64BufVtbl = 0x1032de98u;
static constexpr u32 kStr64FixedVtbl = 0x1032dec8u;

struct ByamlIterBuf {
    u8 data[0x08];
};

// Keep 32-bit guest-address indexing for the trailing NUL store: detail::bufferedStrCopy
// indexes a host pointer by signed len, which faults if a mocked ctor leaves mBufferSize <= 0.
inline void copyFixedSafeString(void* dst_str, const sead::SafeString* src_str) {
    const u32 dst_top_ea =
        static_cast<u32>(*botw::guest_to_host<be<u32>>(botw::host_to_guest(dst_str)));
    src_str->callAssureTermination();
    const u32 src_top_ea =
        static_cast<u32>(*botw::guest_to_host<be<u32>>(botw::host_to_guest(src_str)));
    if (dst_top_ea == src_top_ea)
        return;

    const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
    s32 len = detail::safeStrLen(src_str);
    const s32 cap =
        static_cast<s32>(*botw::guest_to_host<be<s32>>(botw::host_to_guest(dst_str) + 0x08u));
    if (len >= cap)
        len = cap - 1;
    botw::abi::call<void>(detail::kMemMove, botw::guest_to_host<void>(dst_top_ea),
                          botw::guest_to_host<const void>(src_top_ea), static_cast<u32>(len), 0u);
    *botw::guest_to_host<char>(dst_top_ea + static_cast<u32>(len)) = static_cast<char>(nul);
}
#endif
} // namespace

void GameSaveData::doCreate_(u8* buffer, u32 size, sead::Heap* heap) {
    (void)size;
    (void)heap;
#if BOTW_GUEST_LAYOUT
    const u32 gdt_mgr_ea = static_cast<u32>(*botw::guest_to_host<be<u32>>(kGdtManagerInstanceAddr));
    void* save_heap = botw::guest_to_host<void>(
        static_cast<u32>(*botw::guest_to_host<be<u32>>(gdt_mgr_ea + 0x24u)));

    struct Locals {
        ByamlIterBuf root_iter;
        ByamlIterBuf file_info_iter;
        ByamlIterBuf save_info_iter;
        ByamlIterBuf flags_iter;
        ByamlIterBuf list_iter;
        ByamlIterBuf save_list_iter;
        ByamlIterBuf flag_iter;
        gptr<const char> file_name;
        gptr<const char> data_name;
        sead::SafeString temp_str;
        sead::SafeString temp_str2;
        Flag flag_tmp;
    };
    botw::GuestLocal<Locals> loc;
    botw::abi::call<void>(kByamlIterCtorData, &loc->root_iter, buffer);
    botw::abi::call<void>(kByamlIterCtor, &loc->file_info_iter);
    botw::abi::call<void>(kByamlIterCtor, &loc->save_info_iter);
    botw::abi::call<void>(kByamlIterCtor, &loc->flags_iter);
    botw::abi::call<void>(kByamlIterCtor, &loc->list_iter);

    if (botw::abi::call<u32>(kByamlTryGetIterByKey, &loc->root_iter, &loc->list_iter,
                             detail::rodataStr<0x1032df04u>("file_list")) != 0u) {
        botw::abi::call<void>(kByamlTryGetIterByIndex, &loc->list_iter, &loc->file_info_iter, 0);
        botw::abi::call<void>(kByamlTryGetIterByIndex, &loc->list_iter, &loc->flags_iter, 1);
    }

    botw::abi::call<void>(kByamlIterCtor, &loc->save_list_iter);
    if (botw::abi::call<u32>(kByamlTryGetIterByKey, &loc->root_iter, &loc->save_list_iter,
                             detail::rodataStr<0x1032df10u>("save_info")) != 0u) {
        botw::abi::call<void>(kByamlTryGetIterByIndex, &loc->save_list_iter, &loc->save_info_iter,
                              0);
    }

    botw::abi::call<void>(kPtrArrayAllocBuffer, &mFileCount, 1, save_heap, 4u);

    auto* save_info = botw::abi::call<SaveInfo*>(kOperatorNewHeap,
                                                 static_cast<u32>(sizeof(SaveInfo)), save_heap, 4u);
    if (save_info) {
        save_info = botw::abi::call<SaveInfo*>(kSaveInfoCtor, save_info);
    }
    mSaveInfo = save_info;
    botw::abi::call<void>(kByamlTryGetIntByKey, &loc->save_info_iter, &save_info->revision,
                          detail::rodataStr<0x1032df5cu>("revision"));
    botw::abi::call<void>(kByamlTryGetIntByKey, &loc->save_info_iter, &mSaveInfo->directory_num,
                          detail::rodataStr<0x1032df1cu>("directory_num"));
    botw::abi::call<void>(kByamlTryGetBoolByKey, &loc->save_info_iter, &mSaveInfo->is_build_machine,
                          detail::rodataStr<0x1032df68u>("is_build_machine"));

    const s32 num_flags = botw::abi::call<s32>(kByamlGetSize, &loc->flags_iter);

    auto* file =
        botw::abi::call<File*>(kOperatorNewHeap, static_cast<u32>(sizeof(File)), save_heap, 4u);
    if (file) {
        file = botw::abi::call<File*>(kFileCtor, file);
    }
    file->name_hash = 0x80000000u;

    auto* file_info = botw::abi::call<FileInfo*>(kOperatorNewHeap,
                                                 static_cast<u32>(sizeof(FileInfo)), save_heap, 4u);
    if (file_info) {
        file_info = botw::abi::call<FileInfo*>(kFileInfoCtor, file_info);
    }
    file->info = file_info;

    loc->file_name = detail::rodataStr<0x1032df00u>("");
    botw::abi::call<void>(kByamlTryGetStringByKey, &loc->file_info_iter, &loc->file_name,
                          detail::rodataStr<0x1032df2cu>("file_name"));

    auto* file_name_str = botw::abi::call<sead::FixedSafeString<64>*>(
        kOperatorNewHeap, static_cast<u32>(sizeof(sead::FixedSafeString<64>)), save_heap, 4u);
    if (file_name_str) {
        file_name_str->mStringTop = file_name_str->mBuffer;
        file_name_str->mVtable = gptr<const void>::from_raw(0x10263950u);
        file_name_str->mBufferSize = 64;
        botw::abi::call<void>(detail::kSafeStrAssureTermination, file_name_str);
        file_name_str->mVtable = gptr<const void>::from_raw(kStr64BufVtbl);
        const u8 nul = *botw::guest_to_host<u8>(0x10263a00u);
        *const_cast<char*>(file_name_str->cstr()) = static_cast<char>(nul);
        file_name_str->mVtable = gptr<const void>::from_raw(kStr64FixedVtbl);
    } else {
        file_name_str = nullptr;
    }

    detail::initSafeString(&loc->temp_str, loc->file_name.get(), sead::SafeString::kWiiUVtable);
    copyFixedSafeString(file_name_str, &loc->temp_str);

    file_name_str->callAssureTermination();
    detail::initSafeString(&loc->temp_str2, file_name_str->cstr(), sead::SafeString::kWiiUVtable);
    copyFixedSafeString(&file->info->name, &loc->temp_str2);

    botw::abi::call<void>(kByamlTryGetBoolByKey, &loc->file_info_iter, &file->info->is_common,
                          detail::rodataStr<0x1032df7cu>("IsCommon"));
    botw::abi::call<void>(kByamlTryGetBoolByKey, &loc->file_info_iter,
                          &file->info->is_common_at_same_account,
                          detail::rodataStr<0x1032df38u>("IsCommonAtSameAccount"));
    botw::abi::call<void>(kByamlTryGetBoolByKey, &loc->file_info_iter,
                          &file->info->is_save_secure_code,
                          detail::rodataStr<0x1032df88u>("IsSaveSecureCode"));

    if (num_flags > 0) {
        void* alloc_heap = detail::resolveHeap(save_heap);
        auto* flags_buf = static_cast<Flag*>(detail::heapAlloc(
            alloc_heap, static_cast<u32>(num_flags) * static_cast<u32>(sizeof(Flag))));
        if (flags_buf) {
            for (s32 i = 0; i < num_flags; ++i) {
                botw::abi::call<void>(kFlagCtor, &flags_buf[i]);
            }
            file->flags.capacity = num_flags;
            file->flags.head = 0;
            file->flags.size = 0;
            file->flags.buffer = flags_buf;
        }
    }

    for (s32 i = 0; i < num_flags; ++i) {
        botw::abi::call<void>(kByamlIterCtor, &loc->flag_iter);
        if (botw::abi::call<u32>(kByamlTryGetIterByIndex, &loc->flags_iter, &loc->flag_iter, i) ==
            0u) {
            continue;
        }
        botw::abi::call<void>(kFlagCtor, &loc->flag_tmp);
        botw::abi::call<void>(kByamlTryGetIntByKey, &loc->flag_iter, &loc->flag_tmp.name_hash,
                              detail::rodataStr<0x1032df50u>("HashValue"));
        loc->data_name = detail::rodataStr<0x1032df00u>("");
        botw::abi::call<void>(kByamlTryGetStringByKey, &loc->flag_iter, &loc->data_name,
                              detail::rodataStr<0x1032df9cu>("DataName"));

        botw::GuestLocal<sead::SafeString> hash_ss;
        detail::initSafeString(hash_ss.ptr(), loc->data_name.get(), sead::SafeString::kWiiUVtable);
        hash_ss->callAssureTermination();
        const u32 crc = sead::HashCRC32::calcStringHash(hash_ss->cstr());
        if (static_cast<u32>(static_cast<s32>(loc->flag_tmp.name_hash)) != crc) {
            loc->flag_tmp.name_hash = static_cast<s32>(crc);
        }

        const s32 cur_sz = static_cast<s32>(file->flags.size);
        const s32 cap = static_cast<s32>(file->flags.capacity);
        if (cur_sz < cap) {
            s32 idx = static_cast<s32>(file->flags.head) + cur_sz;
            file->flags.size = cur_sz + 1;
            if (idx >= cap)
                idx -= cap;
            Flag* dst = &file->flags.buffer[idx];
            dst->name_hash = loc->flag_tmp.name_hash;
            dst->value = loc->flag_tmp.value;
            dst->field_8 = loc->flag_tmp.field_8;
            dst->type = loc->flag_tmp.type;
        }
    }

    const s32 fc = static_cast<s32>(mFileCount);
    if (fc < static_cast<s32>(mFileCapacity)) {
        mFiles[fc] = file;
        mFileCount = fc + 1;
    }
#else
    (void)buffer;
    (void)size;
    (void)heap;
#endif
}

BOTW_EXPORT(0x0389282c, &GameSaveData::doCreate_);

} // namespace ksys::res
