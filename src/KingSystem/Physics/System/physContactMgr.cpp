// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "botw/globals.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace sead {
class Heap;
} // namespace sead

namespace ksys::phys {

struct HeapView {
    BOTW_PAD(0x00, 0x0c);
#if BOTW_GUEST_LAYOUT
    gptr<const void> mVtable;
#endif
};

struct ContactInfoTableRow : public agl::utl::IParameterObj {
    be<u32> mField1c;
    be<u32> mField20;
    be<u32> mField24;
    be<u32> mField28;
    u8 mEntries[32 * 16];
};
BOTW_CHECK_SIZE(ContactInfoTableRow, 0x22c);
BOTW_CHECK_OFFSET(ContactInfoTableRow, mEntries, 0x2c);

struct ContactInfoTableHolder {
    BOTW_PAD(0x00, 0x18c);
    u8 mList[0x24];
    be<s32> mRowCount;
    gptr<ContactInfoTableRow> mRows;
};
BOTW_CHECK_SIZE(ContactInfoTableHolder, 0x1b8);
BOTW_CHECK_OFFSET(ContactInfoTableHolder, mList, 0x18c);
BOTW_CHECK_OFFSET(ContactInfoTableHolder, mRowCount, 0x1b0);
BOTW_CHECK_OFFSET(ContactInfoTableHolder, mRows, 0x1b4);

struct ResArchiveHandle {
    gptr<const u8> mData;
};

class ContactMgr {
  public:
    static constexpr u32 kAddList = 0x03ad41f4u;
    static constexpr u32 kHeapMgrGetCurrentHeap = 0x030aa1acu;
    static constexpr u32 kConstructArray = 0x0420cbd8u;
    static constexpr u32 kContactRowElemCtor = 0x034b8b10u;
    static constexpr u32 kApplyContactInfoArchive = 0x034b869cu;

    void loadContactInfoTable(sead::Heap* heap, const ResArchiveHandle* archive, u32 type);

    BOTW_PAD(0x00, 0x1a0);
    ContactInfoTableHolder mTables[2];
};
BOTW_CHECK_OFFSET(ContactMgr, mTables, 0x1a0);

void ContactMgr::loadContactInfoTable(sead::Heap* heap, const ResArchiveHandle* archive, u32 type) {
#if BOTW_GUEST_LAYOUT
    const u8* res_data = archive->mData;
    ContactInfoTableHolder& holder = (type < 2u) ? mTables[type] : mTables[0];

    botw::GuestLocal<sead::SafeString> list_name(sead::SafeString::fromGuestAddr(0x102cc024u));
    botw::abi::call<void>(kAddList, &holder, holder.mList, list_name.ptr());

    const u32 res_addr = botw::host_to_guest(res_data);
    const u32 root_off = *reinterpret_cast<const be<u32>*>(res_data + 0x14);
    const u8* root = botw::guest_to_host<const u8>(res_addr + root_off);
    const u16 num_sub = *reinterpret_cast<const be<u16>*>(root + 0x3a);
    const u32 word = *reinterpret_cast<const be<u32>*>(root + num_sub * 4u + 0x34);
    const s32 count = static_cast<s32>(word >> 16);

    if (count > 0) {
        if (!heap) {
            void* heap_mgr = botw::global_at<gptr<void>, 0x1046c8b0u>();
            heap = botw::abi::call<sead::Heap*>(kHeapMgrGetCurrentHeap, heap_mgr);
        }
        auto* hv = reinterpret_cast<HeapView*>(heap);
        const u32 alloc_fn = *botw::guest_to_host<be<u32>>(hv->mVtable.raw() + 0x34u);
        auto* rows = botw::abi::call<ContactInfoTableRow*>(alloc_fn, heap,
                                                           static_cast<u32>(count * 556), 4u);
        if (rows) {
            for (s32 i = 0; i < count; ++i) {
                ContactInfoTableRow* row = &rows[i];
                botw::abi::call<void>(agl::utl::kIParameterObjCtor, row);
                row->mVtable = gptr<const void>::from_raw(0x102cc038u);
                row->mField28 = 0u;
                row->mField1c = 0u;
                row->mField20 = 0u;
                row->mField24 = 0u;
                botw::abi::call<void>(kConstructArray, row->mEntries, 32u, 16u,
                                      kContactRowElemCtor);
            }
            holder.mRows = rows;
            holder.mRowCount = count;
        }
    }

    botw::GuestLocal<ResArchiveHandle> arch_copy;
    arch_copy->mData = res_data;
    botw::abi::call<void>(kApplyContactInfoArchive, this, arch_copy.ptr(), type, 0u);
#else
    (void)heap;
    (void)archive;
    (void)type;
#endif
}

BOTW_EXPORT(0x034b891c, &ContactMgr::loadContactInfoTable);

} // namespace ksys::phys
