// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "xlink2/xlink2ResourceParamCreator.h"

#include "prim/seadSafeString.h"

namespace xlink2 {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kAppendDumpLine = 0x03ba4950u;
constexpr u32 kDumpCommonResourceFront = 0x03ba4a6cu;
constexpr u32 kDumpUserBin = 0x03ba5404u;
constexpr u32 kDumpCommonResourceRear = 0x03ba5df4u;
constexpr u32 kBufferedSafeStringInit = 0x030b0fbcu;
constexpr u32 kBufferedSafeStringFormat = 0x030b0e10u;

constexpr u32 kBufferedSafeStringVtable = 0x10263950u;
constexpr u32 kFixedSafeString5Vtable = 0x103c74a8u;
constexpr u32 kEmptyCharAddr = 0x10263a00u;

template <typename... Args> void appendDump(void* out_buf, u32 fmt_addr, Args&&... args) {
    botw::abi::call<void>(kAppendDumpLine, out_buf, botw::guest_to_host<const char>(fmt_addr),
                          std::forward<Args>(args)...);
}
#endif

} // namespace

void ResourceParamCreator::dumpRomResource_(const ResourceHeader* header,
                                            const CommonResourceParam* common,
                                            const BinAccessor* bin_accessor,
                                            const ParamDefineTable* param_define, void* heap,
                                            u32 dump_user_flag, void* out_buf) {
#if BOTW_GUEST_LAYOUT
    appendDump(out_buf, 0x103c8328u);
    appendDump(out_buf, 0x103c83acu, header, 72u);

    botw::GuestLocal<sead::FixedSafeString<5>> magic_str;
    magic_str->mStringTop = magic_str->mBuffer;
    magic_str->mVtable = botw::guest_to_host<const void>(kBufferedSafeStringVtable);
    magic_str->mBufferSize = 5;
    botw::abi::call<void>(kBufferedSafeStringInit, magic_str.ptr());
    magic_str->mBuffer[0] = static_cast<char>(*botw::guest_to_host<u8>(kEmptyCharAddr));
    magic_str->mVtable = botw::guest_to_host<const void>(kFixedSafeString5Vtable);
    botw::abi::call<void>(kBufferedSafeStringFormat, magic_str.ptr(), header);
    {
        const u32 vtbl = magic_str->mVtable.raw();
        const u32 fn = *botw::guest_to_host<be<u32>>(vtbl + 28u);
        botw::abi::call<void>(fn, magic_str.ptr());
    }
    appendDump(out_buf, 0x103c83d8u, magic_str->mStringTop.get());

    appendDump(out_buf, 0x103c827cu, header->dataSize.get());
    appendDump(out_buf, 0x103c83e8u, header->version.get());
    appendDump(out_buf, 0x103c83f8u, header->numResParam.get());
    appendDump(out_buf, 0x103c828cu, header->numResAssetParam.get());
    appendDump(out_buf, 0x103c840cu, header->numResTriggerOverwriteParam.get());
    appendDump(out_buf, 0x103c8430u, header->triggerOverwriteParamTablePos.get());
    appendDump(out_buf, 0x103c82ccu, header->localPropertyNameRefTablePos.get());
    appendDump(out_buf, 0x103c82f0u, header->numLocalPropertyNameRefTable.get());
    appendDump(out_buf, 0x103c82a4u, header->numLocalPropertyEnumNameRefTable.get());
    appendDump(out_buf, 0x103c8458u, header->numDirectValueTable.get());
    appendDump(out_buf, 0x103c8348u, header->numRandomTable.get());
    appendDump(out_buf, 0x103c8474u, header->numCurveTable.get());
    appendDump(out_buf, 0x103c8360u, header->numCurvePointTable.get());
    appendDump(out_buf, 0x103c848cu, header->numUser.get());
    appendDump(out_buf, 0x103c849cu, header->conditionTablePos.get());
    appendDump(out_buf, 0x103c8314u, header->nameTablePos.get());
    appendDump(out_buf, 0x103c8278u);

    const u32 num_user = header->numUser.get();
    const u32 table_bytes = num_user << 2;
    appendDump(out_buf, 0x103c837cu, common->userDataOffsetTable.get(), 4u, num_user, table_bytes);

    for (u32 i = 0; i < header->numUser.get(); ++i) {
        const u32 offset = common->userDataOffsetTable.get()[i].get();
        const u32 hash = common->userDataHashTable.get()[i].get();
        appendDump(out_buf, 0x103c84b8u, i, offset, hash);
    }

    appendDump(out_buf, 0x103c8278u);
    const u32 param_define_addr = common->userDataOffsetTable.raw() + table_bytes;
    appendDump(out_buf, 0x103c84d8u, param_define_addr, param_define->totalSize.get());
    appendDump(out_buf, 0x103c8508u);

    botw::abi::call<void>(kDumpCommonResourceFront, common, bin_accessor, dump_user_flag, out_buf);

    if (dump_user_flag != 0u) {
        for (u32 i = 0; i < header->numUser.get(); ++i) {
            const u32 user_off = common->userDataOffsetTable.get()[i].get();
            const u32 user_bin_addr = user_off + bin_accessor->userBinBase.get();
            botw::GuestLocal<sead::SafeString> prefix(sead::SafeString::fromGuestAddr(0x103c827au));
            botw::abi::call<void>(kDumpUserBin, i, prefix.ptr(), user_bin_addr, param_define,
                                  out_buf);
        }
    }

    botw::abi::call<void>(kDumpCommonResourceRear, common, bin_accessor, header->dataSize.get(),
                          heap, dump_user_flag, out_buf);
#else
    (void)header;
    (void)common;
    (void)bin_accessor;
    (void)param_define;
    (void)heap;
    (void)dump_user_flag;
    (void)out_buf;
#endif
}

BOTW_EXPORT(0x03ba60a0, &ResourceParamCreator::dumpRomResource_);

} // namespace xlink2
