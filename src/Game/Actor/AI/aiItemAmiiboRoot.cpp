#include "Game/Actor/AI/aiItemAmiiboRoot.h"

#include <array>

#include "Game/Actor/AI/aiGuest.h"
#include "Game/Actor/Action/actionGuestHelpers.h"

namespace uking::ai {

namespace detail = uking::action::detail;

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kOSBlockMoveAddr = 0x04004fd0u;
constexpr u32 kSafeStringAssureTermAddr = 0x030b0fbcu;
constexpr u32 kLockCtxAddr = 0x030ac77cu;
constexpr u32 kLockAcquireAddr = 0x030bb668u;
constexpr u32 kLockReleaseAddr = 0x030bb69cu;
constexpr u32 kSeriesTableLookupAddr = 0x026d9f98u;
constexpr u32 kDestroyFixedSafeStringAddr = 0x026da048u;

constexpr u32 kBufferedSafeStringVtableAddr = 0x10263950u;
constexpr u32 kFixedStr48VtableAddr = 0x10114f2cu;
constexpr u32 kEmptyStringAddr = 0x10263a00u;
constexpr u32 kAmiiboMgrPtrAddr = 0x104634acu;

constexpr u32 kWolfLinkChildNameAddr = 0x10114fbcu;
constexpr u32 kEponaLinkChildNameAddr = 0x10114f64u;
constexpr u32 kDropTableChildNameAddr = 0x10114f8cu;

constexpr u32 kRegionKeyDataGuardAddr = 0x1048685cu;
constexpr u32 kRegionKeyGuardAddr = 0x10486860u;
constexpr u32 kRegionKeyHeaderAddr = 0x104896e0u;
constexpr u32 kRegionKeyDataAddr = 0x104896f8u;

constexpr u32 kSubTypeDataGuardAddr = 0x10486854u;
constexpr u32 kSubTypeGuardAddr = 0x10486858u;
constexpr u32 kSubTypeHeaderAddr = 0x10489790u;
constexpr u32 kSubTypeDataAddr = 0x10489798u;

constexpr u32 kSeriesDataGuardAddr = 0x10486864u;
constexpr u32 kSeriesGuardAddr = 0x10486868u;
constexpr u32 kSeriesHeaderAddr = 0x1048972cu;
constexpr u32 kSeriesDataAddr = 0x10489734u;

constexpr u32 kNameBufCap = 0x30u;
constexpr u32 kMaxStrScanLen = 0x80000u;

constexpr u32 kSubTypeSeriesCheck = 256u;
constexpr u32 kSubTypeWolfLink = 259u;
constexpr u32 kSeriesEponaA = 4u;
constexpr u32 kSeriesEponaB = 845u;

constexpr std::array<u32, 13> kRegionKeyValues = {
    0x00ffffffu, 0x00010000u, 0x00010001u, 0x00010100u, 0x00010101u, 0x00010201u, 0x00010300u,
    0x00010500u, 0x00010800u, 0x00010700u, 0x00010600u, 0x00014000u, 0x00014100u,
};

constexpr std::array<u32, 11> kSubTypeValues = {
    65535u, 256u, 257u, 258u, 259u, 261u, 264u, 263u, 262u, 320u, 321u,
};

constexpr std::array<u32, 23> kSeriesValues = {
    99999u, 4u,   22u,  14u,  23u,  27u,  591u, 851u, 852u, 854u, 856u, 859u,
    858u,   857u, 853u, 860u, 843u, 844u, 845u, 846u, 847u, 848u, 850u,
};

template <std::size_t N>
void ensureEnumTable(u32 outer_guard, u32 inner_guard, u32 header_addr, u32 data_addr,
                     const std::array<u32, N>& values) {
    if (detail::readGlobal<u32>(outer_guard) != 0u)
        return;

    detail::writeGlobal<u32>(header_addr, 0u);
    detail::writeGlobal<u32>(header_addr + 4u, 0u);
    detail::writeGlobal<u32>(outer_guard, 1u);

    void* const lock_ctx = botw::abi::call<void*>(kLockCtxAddr);
    botw::abi::call<void>(kLockAcquireAddr, lock_ctx);
    if (detail::readGlobal<u32>(header_addr + 4u) == 0u) {
        if (detail::readGlobal<u32>(inner_guard) == 0u) {
            detail::writeGlobal<u32>(inner_guard, 1u);
            for (std::size_t i = 0; i < N; ++i)
                detail::writeGlobal<u32>(data_addr + static_cast<u32>(i * 4u), values[i]);
        }
        detail::writeGlobal<u32>(header_addr, static_cast<u32>(N));
        detail::writeGlobal<u32>(header_addr + 4u, data_addr);
    }
    botw::abi::call<void>(kLockReleaseAddr, lock_ctx);
}

void copySafeStringToFixed48(void* dst_str, const void* src_str, u8 null_ch) {
    const u32 dst_buf_addr = detail::readField<u32>(dst_str, 0x0);
    detail::vcallAt<void>(src_str, 0x4, 0x1c);
    const u32 src_buf_addr = detail::readField<u32>(src_str, 0x0);
    if (dst_buf_addr == src_buf_addr)
        return;

    detail::vcallAt<void>(src_str, 0x4, 0x1c);
    const u8* const src_chars = ptrFromGuest<const u8>(detail::readField<u32>(src_str, 0x0));
    s32 len = 0;
    while (src_chars[len] != null_ch) {
        ++len;
        if (len > static_cast<s32>(kMaxStrScanLen)) {
            len = 0;
            break;
        }
    }

    const s32 cap = detail::readField<s32>(dst_str, 0x8);
    if (len >= cap)
        len = cap - 1;
    u8* const dst_chars = ptrFromGuest<u8>(dst_buf_addr);
    botw::abi::call<void>(kOSBlockMoveAddr, dst_chars, src_buf_addr, static_cast<u32>(len), 0u);
    dst_chars[len] = null_ch;
}
#endif

} // namespace

void ItemAmiiboRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
#if BOTW_GUEST_LAYOUT
    botw::GuestLocal<std::array<u8, 0xe4u>> info_buf{};
    info_buf.ptr()->fill(0u);

    botw::GuestLocal<std::array<u8, 0x3cu>> name_buf{};
    void* const name_str = name_buf.ptr()->data();
    void* const name_chars = detail::addOffset(name_str, 0x0c);
    detail::writeField<u32>(name_str, 0x0, detail::guestAddrOf(name_chars));
    detail::writeGuestPtr(name_str, 0x4, kBufferedSafeStringVtableAddr);
    detail::writeField<u32>(name_str, 0x8, kNameBufCap);
    botw::abi::call<void>(kSafeStringAssureTermAddr, name_str);

    const u8 null_ch = detail::readGlobal<u8>(kEmptyStringAddr);
    detail::writeField<u8>(name_chars, 0x0, null_ch);
    detail::writeGuestPtr(name_str, 0x4, kFixedStr48VtableAddr);

    void* const amiibo_mgr = botw::global_at<gptr<void>, kAmiiboMgrPtrAddr>();
    detail::copyWords(info_buf.ptr()->data(), detail::addOffset(amiibo_mgr, 0xe0), 57u);
    copySafeStringToFixed48(name_str, detail::addOffset(amiibo_mgr, 0x1c4), null_ch);

    const u32 region_idx = detail::readField<u32>(info_buf.ptr()->data(), 0x0);
    ensureEnumTable(kRegionKeyGuardAddr, kRegionKeyDataGuardAddr, kRegionKeyHeaderAddr,
                    kRegionKeyDataAddr, kRegionKeyValues);
    const u32 region_count = detail::readGlobal<u32>(kRegionKeyHeaderAddr);
    const u32 region_table = detail::readGlobal<u32>(kRegionKeyHeaderAddr + 4u);
    const u32 region_key =
        detail::readGlobal<u32>(region_table + (region_idx < region_count ? region_idx * 4u : 0u));

    ensureEnumTable(kSubTypeGuardAddr, kSubTypeDataGuardAddr, kSubTypeHeaderAddr, kSubTypeDataAddr,
                    kSubTypeValues);
    const s32 sub_count = detail::readGlobal<s32>(kSubTypeHeaderAddr);
    const u32 sub_table = detail::readGlobal<u32>(kSubTypeHeaderAddr + 4u);
    const u32 target_sub_key = (region_key >> 8u) & 0xffffu;
    s32 matched_idx = -1;
    for (s32 i = 0; i < sub_count; ++i) {
        if (detail::readGlobal<u32>(sub_table + static_cast<u32>(i * 4)) == target_sub_key) {
            matched_idx = i;
            break;
        }
    }
    const u32 lookup_idx = matched_idx != -1 ? static_cast<u32>(matched_idx) : 0u;
    ensureEnumTable(kSubTypeGuardAddr, kSubTypeDataGuardAddr, kSubTypeHeaderAddr, kSubTypeDataAddr,
                    kSubTypeValues);
    const u32 sub_count_u = detail::readGlobal<u32>(kSubTypeHeaderAddr);
    const u32 sub_table_u = detail::readGlobal<u32>(kSubTypeHeaderAddr + 4u);
    const u32 sub_val =
        detail::readGlobal<u32>(sub_table_u + (lookup_idx < sub_count_u ? lookup_idx * 4u : 0u));
    if (sub_val == kSubTypeWolfLink) {
        botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(kWolfLinkChildNameAddr),
                              0u);
        return;
    }

    u32 child_name_addr = kDropTableChildNameAddr;
    if (sub_val == kSubTypeSeriesCheck) {
        ensureEnumTable(kSeriesGuardAddr, kSeriesDataGuardAddr, kSeriesHeaderAddr, kSeriesDataAddr,
                        kSeriesValues);
        const u32 series_id = detail::readField<u32>(info_buf.ptr()->data(), 0x4);
        const be<u32>* const series_entry = botw::abi::call<const be<u32>*>(
            kSeriesTableLookupAddr, detail::globalPtr(kSeriesHeaderAddr), series_id);
        const u32 series_val = static_cast<u32>(*series_entry);
        if (series_val == kSeriesEponaA || series_val == kSeriesEponaB)
            child_name_addr = kEponaLinkChildNameAddr;
    }
    botw::abi::call<void>(kAiChangeChildByName, this, detail::globalPtr(child_name_addr), 0u);
    botw::abi::call<void>(kDestroyFixedSafeStringAddr, name_str, 0u);
#endif
}

bool ItemAmiiboRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c738u, 0x1048c73cu, 0x10114eecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10114edcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10114eccu>>(type);
}

BOTW_EXPORT(0x026d8df0, (&constructAiZero<ItemAmiiboRoot, kAiCtor, 0x1011506cu>));
BOTW_EXPORT(0x026d8e60, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026d8ebc, &ItemAmiiboRoot::enter_);
BOTW_EXPORT(0x026da000, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026da03c, &aiPostLeave);
BOTW_EXPORT(0x026da218, &ItemAmiiboRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
