// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/System/physMaterialTable.h"
#include "botw/globals.h"

#include <cstring>

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kMaterialToTextAddr = 0x0332f278u;
constexpr u32 kApplyMaterialTableArchiveAddr = 0x034c6ddcu;
constexpr u32 kApplySubMaterialTableArchiveAddr = 0x034c6fc4u;
constexpr u32 kFrameHeapCreateAddr = 0x030a8734u;
constexpr u32 kOperatorNewHeapAddr = 0x0308e5a0u;
constexpr u32 kFormatFixedSafeString32CtorAddr = 0x034c8214u;
constexpr u32 kMemMoveAddr = 0x04004fd0u;

constexpr u32 kZeroVec2Addr = 0x10549db0u;
constexpr u32 kEmptySafeStringAddr = 0x10549fecu;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString32InnerVtable = 0x102cc72cu;
constexpr u32 kFixedSafeString32OuterVtable = 0x102cc75cu;
constexpr u32 kMaterialTableMetaAddr = 0x102cc728u;
constexpr u32 kSubMaterialTableMetaAddr = 0x102cc729u;
constexpr u32 kSubMatFormatAddr = 0x102cc9e8u;

const agl::utl::ResParameterListData* getRootListData(const void* archive_data) {
    const auto* base = static_cast<const u8*>(archive_data);
    const u32 root_offset = static_cast<u32>(*reinterpret_cast<const be<u32>*>(base + 0x14u));
    return reinterpret_cast<const agl::utl::ResParameterListData*>(base + root_offset + 0x30u);
}

const agl::utl::ResParameterListData* getChildListData(const agl::utl::ResParameterListData* list,
                                                       s32 index) {
    const auto* base = reinterpret_cast<const u8*>(list) + list->getListsOffset();
    return reinterpret_cast<const agl::utl::ResParameterListData*>(base) + index;
}

const agl::utl::ResParameterObjData* getChildObjData(const agl::utl::ResParameterListData* list,
                                                     s32 index) {
    const auto* base = reinterpret_cast<const u8*>(list) + list->getObjectsOffset();
    return reinterpret_cast<const agl::utl::ResParameterObjData*>(base) + index;
}

s32 calcLengthWithNul(const char* str, u8 nul) {
    s32 len = 0;
    if (static_cast<u8>(str[0]) != nul) {
        while (true) {
            ++len;
            if (len > sead::SafeString::kMaxLength) {
                return 0;
            }
            if (static_cast<u8>(str[len]) == nul) {
                break;
            }
        }
    }
    return len;
}

void copyIntoFixedSafeString(sead::FixedSafeString<32>& dst, const sead::SafeString* src,
                             u32 src_top_raw, u32 src_vtbl_raw, u8 nul) {
    const u32 assure_fn = *botw::guest_to_host<be<u32>>(src_vtbl_raw + 0x1cu);
    botw::abi::call<void>(assure_fn, src);
    const u32 dst_top_raw = dst.mStringTop.raw();
    if (dst_top_raw == src_top_raw) {
        return;
    }
    const u32 assure_fn2 = *botw::guest_to_host<be<u32>>(src_vtbl_raw + 0x1cu);
    botw::abi::call<void>(assure_fn2, src);
    s32 len = calcLengthWithNul(botw::guest_to_host<const char>(src_top_raw), nul);
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size) {
        len = buf_size - 1;
    }
    botw::abi::call<void>(kMemMoveAddr, dst_top_raw, src_top_raw, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_top_raw + static_cast<u32>(len)) = nul;
}

void initSubMaterialRows(agl::utl::ParameterList& plist, MaterialTable::SubValues* rows,
                         const agl::utl::ResParameterListData* res_list, void* str_heap,
                         sead::FixedSafeString<32>& temp) {
    if (res_list->getNumObjects() <= 0) {
        return;
    }
    const u8 nul = *botw::guest_to_host<u8>(kNullCharAddr);
    const auto* empty_str = botw::guest_to_host<const sead::SafeString>(kEmptySafeStringAddr);

    for (s32 i = 0; i < MaterialTable::kNumMaterials && i < res_list->getNumObjects(); ++i) {
        MaterialTable::SubValues& obj = rows[i];

        botw::GuestLocal<be<s32>> mat_arg(i);
        const char* material_name =
            botw::abi::call<const char*>(kMaterialToTextAddr, mat_arg.ptr());
        botw::GuestLocal<sead::SafeString> ss_mat(material_name);
        plist.addObj(&obj, *ss_mat);

        obj.num_values = static_cast<s32>(getChildObjData(res_list, i)->getNumParameters());

        const u32 empty_top_raw = empty_str->mStringTop.raw();
        const u32 empty_vtbl_raw = empty_str->mVtable.raw();

        for (s32 submat = 0; submat < MaterialTable::kNumSubMaterials; ++submat) {
            auto* key = botw::abi::call<sead::SafeString*>(kOperatorNewHeapAddr, 44u, str_heap, 4u);
            if (key != nullptr) {
                key = botw::abi::call<sead::SafeString*>(
                    kFormatFixedSafeString32CtorAddr, key,
                    botw::guest_to_host<const char>(kSubMatFormatAddr), submat);
            }

            temp.mStringTop = temp.mBuffer;
            temp.mVtable = gptr<const void>::from_raw(kBufferedSafeStringVtable);
            temp.mBufferSize = 32;
            temp.assureTerminationImpl_();
            temp.mVtable = gptr<const void>::from_raw(kFixedSafeString32InnerVtable);
            copyIntoFixedSafeString(temp, empty_str, empty_top_raw, empty_vtbl_raw, nul);
            temp.mVtable = gptr<const void>::from_raw(kFixedSafeString32OuterVtable);

            auto& param = obj.values[submat];
            botw::GuestLocal<sead::SafeString> ss_meta(
                sead::SafeString::fromGuestAddr(kSubMaterialTableMetaAddr));
            param.initializeListNodeImpl(key, key, ss_meta.ptr(), &obj);

            temp.callAssureTermination();
            const u32 temp_top_raw = temp.mStringTop.raw();
            const u32 dst_top_raw = param.mValue.mStringTop.raw();
            if (dst_top_raw != temp_top_raw) {
                temp.callAssureTermination();
                s32 len = calcLengthWithNul(temp.cstr(), nul);
                const s32 buf_size = static_cast<s32>(param.mValue.mBufferSize);
                if (len >= buf_size) {
                    len = buf_size - 1;
                }
                botw::abi::call<void>(kMemMoveAddr, dst_top_raw, temp_top_raw,
                                      static_cast<u32>(len), 0u);
                *botw::guest_to_host<u8>(dst_top_raw + static_cast<u32>(len)) = nul;
            }
        }
    }
}
#endif

} // namespace

void MaterialTable::loadMaterialTable(sead::Heap* heap,
                                      const agl::utl::ResParameterArchive* archive) {
    (void)heap;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> arch_copy;
    void* archive_data = archive->mData.get();
    {
        botw::GuestLocal<sead::SafeString> list_name(botw::guest_rodata_cstr("MaterialTable"));
        mMaterialTablePIO.addList(&mMaterialTablePList, *list_name);
    }

    const auto* zero_vec = botw::guest_to_host<const sead::Vector2f>(kZeroVec2Addr);
    for (s32 i = 0; i < kNumMaterials; ++i) {
        Values& obj = mMaterialTable[i];

        botw::GuestLocal<be<s32>> mat_arg(i);
        const char* material_name =
            botw::abi::call<const char*>(kMaterialToTextAddr, mat_arg.ptr());
        botw::GuestLocal<sead::SafeString> ss_mat(material_name);
        mMaterialTablePList.addObj(&obj, *ss_mat);

        sead::Vector2f zero_copy;
        std::memcpy(&zero_copy, zero_vec, sizeof(sead::Vector2f));

        for (s32 j = 0; j < kNumMaterials; ++j) {
            botw::GuestLocal<be<s32>> target_arg(j);
            const char* target_name =
                botw::abi::call<const char*>(kMaterialToTextAddr, target_arg.ptr());

            botw::GuestLocal<sead::SafeString> ss_name(target_name);
            botw::GuestLocal<sead::SafeString> ss_label(target_name);
            botw::GuestLocal<sead::SafeString> ss_meta(
                sead::SafeString::fromGuestAddr(kMaterialTableMetaAddr));
            auto& param = obj.values[j];
            param.initializeListNode(*ss_name, *ss_label, *ss_meta, &obj);
            std::memcpy(&param.mValue, &zero_copy, sizeof(sead::Vector2f));
        }
    }

    arch_copy->mData = archive_data;
    botw::abi::call<void>(kApplyMaterialTableArchiveAddr, this, arch_copy.ptr());
#else
    (void)archive;
#endif
}

void MaterialTable::loadSubMaterialTable(sead::Heap* heap,
                                         const agl::utl::ResParameterArchive* archive) {
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<agl::utl::ResParameterArchive> arch_copy;
    void* archive_data = archive->mData.get();
    {
        botw::GuestLocal<sead::SafeString> list_name(botw::guest_rodata_cstr("SubMaterialTable"));
        mSubMaterialTablePIO.addList(&mSubMaterialTablePList, *list_name);
    }

    const auto* sub_mat_list = getChildListData(getRootListData(archive_data), 0);

    botw::GuestLocal<sead::SafeString> heap_name(botw::guest_rodata_cstr("SubMaterialString"));
    void* str_heap =
        botw::abi::call<void*>(kFrameHeapCreateAddr, 0u, heap_name.ptr(), heap, 4u, 1u, 0u);

    botw::GuestLocal<sead::FixedSafeString<32>> temp;
    initSubMaterialRows(mSubMaterialTablePList, mSubMaterialTable, sub_mat_list, str_heap, *temp);

    if (getRootListData(archive_data)->getNumLists() >= 2u) {
        botw::GuestLocal<sead::SafeString> list_name(
            botw::guest_rodata_cstr("SoundSubMaterialTable"));
        mSubMaterialTablePIO.addList(&mSoundSubMaterialTablePList, *list_name);
        initSubMaterialRows(mSoundSubMaterialTablePList, mSoundSubMaterialTable, sub_mat_list,
                            str_heap, *temp);
    }

    if (getRootListData(archive_data)->getNumLists() >= 3u) {
        botw::GuestLocal<sead::SafeString> list_name(
            botw::guest_rodata_cstr("SoundMatchingSubMaterialTable"));
        mSubMaterialTablePIO.addList(&mSoundMatchingSubMaterialTablePList, *list_name);
        const auto* matching_list = getChildListData(getRootListData(archive_data), 2);
        initSubMaterialRows(mSoundMatchingSubMaterialTablePList, mSoundMatchingSubMaterialTable,
                            matching_list, str_heap, *temp);
    }

    const u32 heap_vtbl = *botw::guest_to_host<be<u32>>(botw::host_to_guest(str_heap) + 0x0cu);
    const u32 adjust_fn = *botw::guest_to_host<be<u32>>(heap_vtbl + 0x2cu);
    botw::abi::call<void>(adjust_fn, str_heap);

    arch_copy->mData = archive_data;
    botw::abi::call<void>(kApplySubMaterialTableArchiveAddr, this, arch_copy.ptr());
#else
    (void)heap;
    (void)archive;
#endif
}

BOTW_EXPORT(0x034c6e08, &MaterialTable::loadMaterialTable);
BOTW_EXPORT(0x034c6ff4, &MaterialTable::loadSubMaterialTable);

} // namespace ksys::phys
