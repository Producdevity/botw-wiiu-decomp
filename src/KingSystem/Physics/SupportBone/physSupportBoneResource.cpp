// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "KingSystem/Physics/SupportBone/physSupportBoneResource.h"

#include <bit>
#include <cstring>

#include "botw/globals.h"

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kSupportBoneResObjVtable = 0x10322ab8u;
constexpr u32 kSupportBoneResListVtable = 0x10322a70u;
#endif
constexpr u32 kSupportBoneResParamBoolVtable = 0x10322710u;
constexpr u32 kSupportBoneResParamS32Vtable = 0x103227a0u;
constexpr u32 kSupportBoneResParamF32Vtable = 0x10322830u;
constexpr u32 kSupportBoneResParamVec2Vtable = 0x103228c0u;
constexpr u32 kSupportBoneResParamVec4Vtable = 0x10322950u;
constexpr u32 kSupportBoneResParamStr64Vtable = 0x103229e0u;

constexpr u32 kSupportBoneResObj0Vtable = 0x10322b00u;
constexpr u32 kSupportBoneResObj1Vtable = 0x10322b48u;
constexpr u32 kSupportBoneResObj2Vtable = 0x10322b90u;
constexpr u32 kSupportBoneResObj3Vtable = 0x10322bd8u;
constexpr u32 kSupportBoneResObj4Vtable = 0x10322c20u;

constexpr u32 kFixedStr64BaseVtable = 0x10322670u;
constexpr u32 kFixedStr64Vtable = 0x103226a0u;

constexpr u32 kApplyResParamObjImpl = 0x03ad51fcu;

constexpr u32 kSec4ElemAt = 0x0381e1ecu;
constexpr u32 kSec4InitF32 = 0x0381ddd0u;
constexpr u32 kSec4InitS32 = 0x0381dd20u;
constexpr u32 kAllocBaseBones = 0x0381e208u;
constexpr u32 kGetBaseBone = 0x0381e2b4u;
constexpr u32 kAllocEntries = 0x0381e2d0u;
constexpr u32 kGetEntry = 0x0381e37cu;

#if BOTW_GUEST_LAYOUT
constexpr u32 kFormatFixedStr32 = 0x0381db4cu;
constexpr u32 kGetCurrentHeap = 0x030aa1acu;
constexpr u32 kBlockMove = 0x0434bff8u;
constexpr u32 kBufferedStrVtable = 0x10263950u;
constexpr u32 kNullCharAddr = 0x10263a00u;
constexpr u32 kEmptySafeStrAddr = 0x10549fecu;
constexpr u32 kHeapMgrAddr = 0x1046c8b0u;
#endif

template <typename T> T& rawField(void* base, u32 offset) {
    return *reinterpret_cast<T*>(static_cast<u8*>(base) + offset);
}

#if BOTW_GUEST_LAYOUT
void setVtableAt(void* base, u32 offset, u32 vtable) { rawField<be<u32>>(base, offset) = vtable; }
#else
void setVtableAt(void*, u32, u32) {}
#endif

void initSection(SupportBoneSection<u8>& section, agl::utl::IParameterObj* header, u32 name_addr,
                 u32 label_addr) {
    agl::utl::ParameterBase* param = &section.num_param;
#if BOTW_GUEST_LAYOUT
    if (!param)
        param = botw::abi::call<agl::utl::ParameterBase*>(agl::utl::kOperatorNew, 0x10u);
#endif
    if (param) {
        botw::abi::call<void>(agl::utl::kParameterBaseCtor, param);
        setVtableAt(param, 0x08u, kSupportBoneResParamS32Vtable);
        botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(name_addr));
        botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(label_addr));
        botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::fromGuestAddr(0x103225e1u));
        param->initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(), ss_meta.ptr(), header);
        section.num = 0;
    }
    botw::abi::call<void>(agl::utl::kIParameterListCtor, &section.list);
#if BOTW_GUEST_LAYOUT
    section.list.mVtable = gptr<const void>::from_raw(kSupportBoneResListVtable);
#endif
    section.items.mBuffer = nullptr;
    section.items.mSize = 0;
}

void initParamNode(void* param_ptr, u32 name_addr, u32 label_addr, u32 meta_addr,
                   agl::utl::IParameterObj* owner) {
    auto* param = static_cast<agl::utl::ParameterBase*>(param_ptr);
    botw::GuestLocal<sead::SafeString> ss_name(sead::SafeString::fromGuestAddr(name_addr));
    botw::GuestLocal<sead::SafeString> ss_label(sead::SafeString::fromGuestAddr(label_addr));
    botw::GuestLocal<sead::SafeString> ss_meta(sead::SafeString::fromGuestAddr(meta_addr));
    param->initializeListNodeImpl(ss_name.ptr(), ss_label.ptr(), ss_meta.ptr(), owner);
}

void initFixedStr64(sead::FixedSafeString<64>* str, u32 final_vtable, bool write_null) {
    str->mStringTop = str->mBuffer;
    str->mBufferSize = 64;
#if BOTW_GUEST_LAYOUT
    str->mVtable = gptr<const void>::from_raw(kBufferedStrVtable);
#endif
    str->assureTerminationImpl_();
#if BOTW_GUEST_LAYOUT
    str->mVtable = gptr<const void>::from_raw(final_vtable);
    if (write_null)
        *botw::guest_to_host<u8>(str->mStringTop.raw()) = *botw::guest_to_host<u8>(kNullCharAddr);
#else
    (void)final_vtable;
    if (write_null)
        str->mBuffer[0] = '\0';
#endif
}

void copySafeString(sead::BufferedSafeString& dst, const sead::SafeString& src) {
#if BOTW_GUEST_LAYOUT
    const u32 dst_addr = dst.mStringTop.raw();
    src.callAssureTermination();
    const u32 src_addr = src.mStringTop.raw();
    if (dst_addr == src_addr)
        return;
    src.callAssureTermination();
    const u8 nul = *botw::guest_to_host<const u8>(kNullCharAddr);
    const auto* scan = botw::guest_to_host<const u8>(src_addr);
    s32 len = 0;
    if (*scan != nul) {
        while (true) {
            ++len;
            if (len > sead::SafeString::kMaxLength) {
                len = 0;
                break;
            }
            ++scan;
            if (*scan == nul)
                break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = static_cast<s32>(static_cast<u32>(buf_size) - 1u);
    botw::abi::call<void>(kBlockMove, dst_addr, src_addr, static_cast<u32>(len), 0u);
    *botw::guest_to_host<u8>(dst_addr + static_cast<u32>(len)) = nul;
#else
    auto* dst_buf = const_cast<char*>(dst.cstr());
    const char* src_buf = src.cstr();
    if (!dst_buf || !src_buf || dst_buf == src_buf)
        return;
    s32 len = 0;
    while (src_buf[len] != '\0') {
        ++len;
        if (len > sead::SafeString::kMaxLength) {
            len = 0;
            break;
        }
    }
    const s32 buf_size = static_cast<s32>(dst.mBufferSize);
    if (len >= buf_size)
        len = buf_size - 1;
    if (len > 0)
        std::memmove(dst_buf, src_buf, static_cast<size_t>(len));
    dst_buf[len] = '\0';
#endif
}

u8* allocFromHeap(sead::Heap* heap, u32 size) {
#if BOTW_GUEST_LAYOUT
    if (!heap)
        heap = botw::abi::call<sead::Heap*>(
            kGetCurrentHeap, static_cast<u32>(botw::global_at<be<u32>, kHeapMgrAddr>()));
    const u32 heap_addr = botw::host_to_guest(heap);
    const u32 vtbl = *botw::guest_to_host<const be<u32>>(heap_addr + 0x0cu);
    const u32 fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x34u);
    return botw::abi::call<u8*>(fn, heap, size, 4u);
#else
    (void)heap;
    (void)size;
    return nullptr;
#endif
}

u8* addGuestOffset(u8* base, u32 offset) {
#if BOTW_GUEST_LAYOUT
    return botw::guest_to_host<u8>(botw::host_to_guest(base) + offset);
#else
    return base + offset;
#endif
}

u8* rawElemAt(const sead::Buffer<u8>& buf, u32 idx, u32 stride) {
#if BOTW_GUEST_LAYOUT
    u32 addr = buf.mBuffer.raw();
    if (idx < static_cast<u32>(static_cast<s32>(buf.mSize)))
        addr += idx * stride;
    return botw::guest_to_host<u8>(addr);
#else
    u8* entry = buf.mBuffer;
    if (idx < static_cast<u32>(static_cast<s32>(buf.mSize)))
        entry += idx * stride;
    return entry;
#endif
}

void formatItemName(sead::FixedSafeString<32>* out, u32 fmt_addr, u32 idx) {
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(kFormatFixedStr32, out, botw::guest_to_host<const char>(fmt_addr), idx);
#else
    (void)out;
    (void)fmt_addr;
    (void)idx;
#endif
}

u32 readConstBits(u32 addr) {
#if BOTW_GUEST_LAYOUT
    return static_cast<u32>(*botw::guest_to_host<const be<u32>>(addr));
#else
    (void)addr;
    return 0u;
#endif
}

template <typename T, u32 VtableAddr> T* constructSupportBoneObj(T* self) {
    if (!self) {
        self = botw::abi::call<T*>(agl::utl::kOperatorNew, static_cast<u32>(sizeof(T)));
        if (!self)
            return nullptr;
    }
    new (self) T;
#if BOTW_GUEST_LAYOUT
    self->mVtable = gptr<const void>::from_raw(VtableAddr);
#else
    (void)VtableAddr;
#endif
    return self;
}

} // namespace

SupportBoneBaseBone::SupportBoneBaseBone()
    : bone(-1, "bone", "bone", "", this, kSupportBoneParamS32Vtable),
      aim(sead::Vector3f::ez(), "aim", "aim", "", this, kSupportBoneParamVec3Vtable),
      up(sead::Vector3f::ey(), "up", "up", "", this, kSupportBoneParamVec3Vtable),
      space(-1, "space", "space", "", this, kSupportBoneParamS32Vtable),
      base_rotate(sead::Quatf::unit(), "base_rotate", "base_rotate", "", this,
                  kSupportBoneParamQuatVtable),
      base_translate(sead::Vector3f::zero(), "base_translate", "base_translate", "", this,
                     kSupportBoneParamVec3Vtable) {}

SupportBoneEntry::SupportBoneEntry()
    : bendH(-1, "bendH", "bendH", "", this, kSupportBoneParamS32Vtable),
      bendV(-1, "bendV", "bendV", "", this, kSupportBoneParamS32Vtable),
      roll(-1, "roll", "roll", "", this, kSupportBoneParamS32Vtable),
      translateX(-1, "translateX", "translateX", "", this, kSupportBoneParamS32Vtable),
      translateY(-1, "translateY", "translateY", "", this, kSupportBoneParamS32Vtable),
      translateZ(-1, "translateZ", "translateZ", "", this, kSupportBoneParamS32Vtable) {}

BOTW_EXPORT(0x0394d0e0, &constructSupportBoneObj<SupportBoneBaseBone, 0x10340414u>);
BOTW_EXPORT(0x0394d700, &constructSupportBoneObj<SupportBoneEntry, 0x10340308u>);

SupportBoneResource* SupportBoneResource::construct(SupportBoneResource* self) {
    if (!self) {
        self = botw::abi::call<SupportBoneResource*>(agl::utl::kOperatorNew,
                                                     static_cast<u32>(sizeof(SupportBoneResource)));
        if (!self)
            return nullptr;
    }
    new (self) sead::DirectResource;
    {
        botw::GuestLocal<sead::SafeString> io_name(sead::SafeString::fromGuestAddr(0x10322c68u));
        self->mParamIO.constructIO(*io_name, 0u);
    }
    self->setVtable(0x10322f08u);
#if BOTW_GUEST_LAYOUT
    self->mParamIO.mVtable = gptr<const void>::from_raw(0x10322f38u);
#endif
    botw::abi::call<void>(agl::utl::kIParameterObjCtor, &self->mHeaderObj);
#if BOTW_GUEST_LAYOUT
    self->mHeaderObj.mVtable = gptr<const void>::from_raw(kSupportBoneResObjVtable);
#endif
    botw::abi::call<void>(agl::utl::kIParameterListCtor, &self->mParamList);
#if BOTW_GUEST_LAYOUT
    self->mParamList.mVtable = gptr<const void>::from_raw(kSupportBoneResListVtable);
#endif

    initSection(self->mBoneList, &self->mHeaderObj, 0x10322cfcu, 0x10322cfcu);
    initSection(self->mSection1, &self->mHeaderObj, 0x10322c84u, 0x10322c84u);
    initSection(self->mSection2, &self->mHeaderObj, 0x10322d08u, 0x10322d08u);
    initSection(self->mSection3, &self->mHeaderObj, 0x10322c9cu, 0x10322c9cu);
    initSection(self->mSection4, &self->mHeaderObj, 0x10322cb0u, 0x10322cb0u);
    initSection(reinterpret_cast<SupportBoneSection<u8>&>(self->mBaseBones), &self->mHeaderObj,
                0x10322cc4u, 0x10322d20u);
    initSection(reinterpret_cast<SupportBoneSection<u8>&>(self->mEntries), &self->mHeaderObj,
                0x10322d30u, 0x10322cd4u);

    {
        botw::GuestLocal<sead::SafeString> obj_name(sead::SafeString::fromGuestAddr(0x10322c70u));
        self->mParamIO.addObj(&self->mHeaderObj, *obj_name);
    }
    {
        botw::GuestLocal<sead::SafeString> list_name(sead::SafeString::fromGuestAddr(0x10322ce8u));
        self->mParamIO.addList(&self->mParamList, *list_name);
    }
    return self;
}

bool SupportBoneResource::init(const agl::utl::ResParameterArchive& archive, sead::Heap* heap) {
    const u32 c_2d44 = readConstBits(0x10322d44u);
#if BOTW_GUEST_LAYOUT
    const u32 data_addr = archive.mData.raw();
    const u32 root_addr =
        data_addr + static_cast<u32>(*botw::guest_to_host<const be<u32>>(data_addr + 0x14u));
    const u16 list_word_off = *botw::guest_to_host<const be<u16>>(root_addr + 0x36u);
    const u16 obj_word_off = *botw::guest_to_host<const be<u16>>(root_addr + 0x3au);
    const u32 res_base_addr = root_addr + 0x30u;
    auto* res_list_data = botw::guest_to_host<agl::utl::ResParameterListData>(
        res_base_addr + static_cast<u32>(list_word_off) * 4u);
    auto* res_obj_data = botw::guest_to_host<agl::utl::ResParameterObjData>(
        res_base_addr + static_cast<u32>(obj_word_off) * 4u);
#else
    auto* data = static_cast<u8*>(static_cast<void*>(archive.mData));
    auto* root = data + static_cast<u32>(rawField<be<u32>>(data, 0x14u));
    const u16 list_word_off = rawField<be<u16>>(root, 0x36u);
    const u16 obj_word_off = rawField<be<u16>>(root, 0x3au);
    auto* res_list_data =
        reinterpret_cast<agl::utl::ResParameterListData*>(root + 0x30u + list_word_off * 4u);
    auto* res_obj_data =
        reinterpret_cast<agl::utl::ResParameterObjData*>(root + 0x30u + obj_word_off * 4u);
#endif

    {
        botw::GuestLocal<agl::utl::ResParameterObj> res_obj(res_obj_data);
        botw::GuestLocal<agl::utl::ResParameterObj> empty_obj(nullptr);
        botw::abi::call<void>(kApplyResParamObjImpl, &mHeaderObj, 0u, res_obj.ptr(),
                              empty_obj.ptr(), nullptr, std::bit_cast<f32>(c_2d44));
    }

    const s32 count0 = static_cast<s32>(mBoneList.num);
    if (count0 <= 0)
        return false;

    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322dc4u));
        mParamList.addList(&mBoneList.list, *name);
    }
    if (u8* buf0 = allocFromHeap(heap, static_cast<u32>(count0) * 0x74u)) {
        for (s32 i = 0; i < count0; ++i) {
            u8* elem = addGuestOffset(buf0, static_cast<u32>(i) * 0x74u);
            if (!elem)
                continue;
            botw::abi::call<void>(agl::utl::kIParameterObjCtor, elem);
            setVtableAt(elem, 0x18u, kSupportBoneResObj0Vtable);
            u8* param = elem + 0x1cu;
            botw::abi::call<void>(agl::utl::kParameterBaseCtor, param);
            setVtableAt(param, 0x08u, kSupportBoneResParamStr64Vtable);
            initFixedStr64(reinterpret_cast<sead::FixedSafeString<64>*>(param + 0x0cu),
                           kFixedStr64BaseVtable, true);
            setVtableAt(param, 0x10u, kFixedStr64Vtable);
        }
        mBoneList.items.mBuffer = buf0;
        mBoneList.items.mSize = count0;
    }
    for (u32 i = 0; i < static_cast<u32>(count0); ++i) {
        botw::GuestLocal<sead::FixedSafeString<32>> item_name;
        formatItemName(item_name.ptr(), 0x10322d54u, i);
        mBoneList.list.addObj(
            reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mBoneList.items, i, 0x74u)),
            *item_name);

        u8* elem = rawElemAt(mBoneList.items, i, 0x74u);
        botw::GuestLocal<sead::FixedSafeString<64>> tmp_str;
        initFixedStr64(tmp_str.ptr(), kFixedStr64BaseVtable, false);
#if BOTW_GUEST_LAYOUT
        copySafeString(*tmp_str, *botw::guest_to_host<const sead::SafeString>(kEmptySafeStrAddr));
        tmp_str->mVtable = gptr<const void>::from_raw(kFixedStr64Vtable);
#else
        tmp_str->mBuffer[0] = '\0';
#endif
        initParamNode(
            elem + 0x1cu, 0x10322d74u, 0x10322d74u, 0x103225e6u,
            reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mBoneList.items, i, 0x74u)));
        copySafeString(*reinterpret_cast<sead::BufferedSafeString*>(elem + 0x28u), *tmp_str);
    }

    const u32 c_2d48 = readConstBits(0x10322d48u);
    const s32 count1 = static_cast<s32>(mSection1.num);
    if (count1 > 0) {
        {
            botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322dfcu));
            mParamList.addList(&mSection1.list, *name);
        }
        if (u8* buf1 = allocFromHeap(heap, static_cast<u32>(count1) * 0x40u)) {
            for (s32 i = 0; i < count1; ++i) {
                u8* elem = addGuestOffset(buf1, static_cast<u32>(i) * 0x40u);
                if (!elem)
                    continue;
                botw::abi::call<void>(agl::utl::kIParameterObjCtor, elem);
                setVtableAt(elem, 0x18u, kSupportBoneResObj1Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x1cu);
                setVtableAt(elem, 0x24u, kSupportBoneResParamS32Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x2cu);
                setVtableAt(elem, 0x34u, kSupportBoneResParamVec2Vtable);
            }
            mSection1.items.mBuffer = buf1;
            mSection1.items.mSize = count1;
        }
        const u32 c_2d4c = readConstBits(0x10322d4cu);
        for (u32 i = 0; i < static_cast<u32>(count1); ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> item_name;
            formatItemName(item_name.ptr(), 0x10322e14u, i);
            mSection1.list.addObj(
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection1.items, i, 0x40u)),
                *item_name);

            u8* elem = rawElemAt(mSection1.items, i, 0x40u);
            initParamNode(
                elem + 0x1cu, 0x10322e2cu, 0x10322e2cu, 0x103225e2u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection1.items, i, 0x40u)));
            rawField<be<u32>>(elem, 0x28u) = 0u;

            elem = rawElemAt(mSection1.items, i, 0x40u);
            initParamNode(
                elem + 0x2cu, 0x10322d84u, 0x10322d84u, 0x103225e4u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection1.items, i, 0x40u)));
            rawField<be<u32>>(elem, 0x38u) = c_2d48;
            rawField<be<u32>>(elem, 0x3cu) = c_2d4c;
        }
    }

    const s32 count2 = static_cast<s32>(mSection2.num);
    if (count2 > 0) {
        {
            botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322dd0u));
            mParamList.addList(&mSection2.list, *name);
        }
        if (u8* buf2 = allocFromHeap(heap, static_cast<u32>(count2) * 0xa0u)) {
            for (s32 i = 0; i < count2; ++i) {
                u8* elem = addGuestOffset(buf2, static_cast<u32>(i) * 0xa0u);
                if (!elem)
                    continue;
                botw::abi::call<void>(agl::utl::kIParameterObjCtor, elem);
                setVtableAt(elem, 0x18u, kSupportBoneResObj2Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x1cu);
                setVtableAt(elem, 0x24u, kSupportBoneResParamS32Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x2cu);
                setVtableAt(elem, 0x34u, kSupportBoneResParamBoolVtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x3cu);
                setVtableAt(elem, 0x44u, kSupportBoneResParamBoolVtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x4cu);
                setVtableAt(elem, 0x54u, kSupportBoneResParamVec4Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x68u);
                setVtableAt(elem, 0x70u, kSupportBoneResParamVec4Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x84u);
                setVtableAt(elem, 0x8cu, kSupportBoneResParamVec4Vtable);
            }
            mSection2.items.mBuffer = buf2;
            mSection2.items.mSize = count2;
        }
        const u32 c_2d50 = readConstBits(0x10322d50u);
        for (u32 i = 0; i < static_cast<u32>(count2); ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> item_name;
            formatItemName(item_name.ptr(), 0x10322da4u, i);
            mSection2.list.addObj(
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection2.items, i, 0xa0u)),
                *item_name);

            u8* elem = rawElemAt(mSection2.items, i, 0xa0u);
            initParamNode(
                elem + 0x1cu, 0x10322e2cu, 0x10322e2cu, 0x103225e2u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection2.items, i, 0xa0u)));
            rawField<be<s32>>(elem, 0x28u) = -1;

            elem = rawElemAt(mSection2.items, i, 0xa0u);
            initParamNode(
                elem + 0x2cu, 0x10322db8u, 0x10322db8u, 0x103225e0u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection2.items, i, 0xa0u)));
            rawField<u8>(elem, 0x38u) = 1u;

            elem = rawElemAt(mSection2.items, i, 0xa0u);
            initParamNode(
                elem + 0x3cu, 0x10322e3cu, 0x10322e3cu, 0x103225e0u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection2.items, i, 0xa0u)));
            rawField<u8>(elem, 0x48u) = 1u;

            elem = rawElemAt(mSection2.items, i, 0xa0u);
            initParamNode(
                elem + 0x4cu, 0x10322d5cu, 0x10322d5cu, 0x103225e5u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection2.items, i, 0xa0u)));
            rawField<be<u32>>(elem, 0x60u) = c_2d48;
            rawField<be<u32>>(elem, 0x64u) = c_2d48;
            rawField<be<u32>>(elem, 0x58u) = c_2d44;
            rawField<be<u32>>(elem, 0x5cu) = c_2d44;

            elem = rawElemAt(mSection2.items, i, 0xa0u);
            initParamNode(
                elem + 0x68u, 0x10322d64u, 0x10322d64u, 0x103225e5u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection2.items, i, 0xa0u)));
            rawField<be<u32>>(elem, 0x7cu) = c_2d48;
            rawField<be<u32>>(elem, 0x80u) = c_2d48;
            rawField<be<u32>>(elem, 0x74u) = c_2d50;
            rawField<be<u32>>(elem, 0x78u) = c_2d50;

            elem = rawElemAt(mSection2.items, i, 0xa0u);
            initParamNode(
                elem + 0x84u, 0x10322d6cu, 0x10322d6cu, 0x103225e5u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection2.items, i, 0xa0u)));
            rawField<be<u32>>(elem, 0x90u) = c_2d48;
            rawField<be<u32>>(elem, 0x94u) = c_2d48;
            rawField<be<u32>>(elem, 0x98u) = c_2d48;
            rawField<be<u32>>(elem, 0x9cu) = c_2d48;
        }
    }

    const s32 count3 = static_cast<s32>(mSection3.num);
    if (count3 > 0) {
        {
            botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322e4cu));
            mParamList.addList(&mSection3.list, *name);
        }
        if (u8* buf3 = allocFromHeap(heap, static_cast<u32>(count3) * 0x3cu)) {
            for (s32 i = 0; i < count3; ++i) {
                u8* elem = addGuestOffset(buf3, static_cast<u32>(i) * 0x3cu);
                if (!elem)
                    continue;
                botw::abi::call<void>(agl::utl::kIParameterObjCtor, elem);
                setVtableAt(elem, 0x18u, kSupportBoneResObj3Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x1cu);
                setVtableAt(elem, 0x24u, kSupportBoneResParamS32Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x2cu);
                setVtableAt(elem, 0x34u, kSupportBoneResParamF32Vtable);
            }
            mSection3.items.mBuffer = buf3;
            mSection3.items.mSize = count3;
        }
        for (u32 i = 0; i < static_cast<u32>(count3); ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> item_name;
            formatItemName(item_name.ptr(), 0x10322e60u, i);
            mSection3.list.addObj(
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection3.items, i, 0x3cu)),
                *item_name);

            u8* elem = rawElemAt(mSection3.items, i, 0x3cu);
            initParamNode(
                elem + 0x1cu, 0x10322e74u, 0x10322e74u, 0x103225e2u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection3.items, i, 0x3cu)));
            rawField<be<u32>>(elem, 0x28u) = 0u;

            elem = rawElemAt(mSection3.items, i, 0x3cu);
            initParamNode(
                elem + 0x2cu, 0x10322d7cu, 0x10322d7cu, 0x103225e3u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection3.items, i, 0x3cu)));
            rawField<be<u32>>(elem, 0x38u) = c_2d44;
        }
    }

    const s32 count4 = static_cast<s32>(mSection4.num);
    if (count4 > 0) {
        {
            botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322e80u));
            mParamList.addList(&mSection4.list, *name);
        }
        if (u8* buf4 = allocFromHeap(heap, static_cast<u32>(count4) * 0x5cu)) {
            for (s32 i = 0; i < count4; ++i) {
                u8* elem = addGuestOffset(buf4, static_cast<u32>(i) * 0x5cu);
                if (!elem)
                    continue;
                botw::abi::call<void>(agl::utl::kIParameterObjCtor, elem);
                setVtableAt(elem, 0x18u, kSupportBoneResObj4Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x1cu);
                setVtableAt(elem, 0x24u, kSupportBoneResParamS32Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x2cu);
                setVtableAt(elem, 0x34u, kSupportBoneResParamF32Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x3cu);
                setVtableAt(elem, 0x44u, kSupportBoneResParamS32Vtable);
                botw::abi::call<void>(agl::utl::kParameterBaseCtor, elem + 0x4cu);
                setVtableAt(elem, 0x54u, kSupportBoneResParamF32Vtable);
            }
            mSection4.items.mBuffer = buf4;
            mSection4.items.mSize = count4;
        }
        for (u32 i = 0; i < static_cast<u32>(count4); ++i) {
            botw::GuestLocal<sead::FixedSafeString<32>> item_name;
            formatItemName(item_name.ptr(), 0x10322e94u, i);
            mSection4.list.addObj(
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection4.items, i, 0x5cu)),
                *item_name);

            u8* elem = rawElemAt(mSection4.items, i, 0x5cu);
            initParamNode(
                elem + 0x1cu, 0x10322ea8u, 0x10322ea8u, 0x103225e2u,
                reinterpret_cast<agl::utl::IParameterObj*>(rawElemAt(mSection4.items, i, 0x5cu)));
            rawField<be<u32>>(elem, 0x28u) = 0u;

            elem = rawElemAt(mSection4.items, i, 0x5cu);
            {
                botw::GuestLocal<be<u32>> init_f32(c_2d44);
                botw::GuestLocal<sead::SafeString> ss1(
                    sead::SafeString::fromGuestAddr(0x10322eb8u));
                botw::GuestLocal<sead::SafeString> ss2(
                    sead::SafeString::fromGuestAddr(0x10322eb8u));
                u8* owner = botw::abi::call<u8*>(kSec4ElemAt, &mSection4.items, i);
                botw::abi::call<void>(kSec4InitF32, elem + 0x2cu, init_f32.ptr(), ss1.ptr(),
                                      ss2.ptr(), owner);
            }
            {
                botw::GuestLocal<be<u32>> init_s32(0u);
                botw::GuestLocal<sead::SafeString> ss1(
                    sead::SafeString::fromGuestAddr(0x10322ec4u));
                botw::GuestLocal<sead::SafeString> ss2(
                    sead::SafeString::fromGuestAddr(0x10322ec4u));
                u8* owner = botw::abi::call<u8*>(kSec4ElemAt, &mSection4.items, i);
                u8* target = botw::abi::call<u8*>(kSec4ElemAt, &mSection4.items, i);
                botw::abi::call<void>(kSec4InitS32, target + 0x3cu, init_s32.ptr(), ss1.ptr(),
                                      ss2.ptr(), owner);
            }
            {
                botw::GuestLocal<be<u32>> init_f32(c_2d44);
                botw::GuestLocal<sead::SafeString> ss1(
                    sead::SafeString::fromGuestAddr(0x10322ed4u));
                botw::GuestLocal<sead::SafeString> ss2(
                    sead::SafeString::fromGuestAddr(0x10322ed4u));
                u8* owner = botw::abi::call<u8*>(kSec4ElemAt, &mSection4.items, i);
                u8* target = botw::abi::call<u8*>(kSec4ElemAt, &mSection4.items, i);
                botw::abi::call<void>(kSec4InitF32, target + 0x4cu, init_f32.ptr(), ss1.ptr(),
                                      ss2.ptr(), owner);
            }
        }
    }

    const s32 count5 = static_cast<s32>(mBaseBones.num);
    if (count5 <= 0)
        return false;
    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322ee0u));
        mParamList.addList(&mBaseBones.list, *name);
    }
    botw::abi::call<void>(kAllocBaseBones, &mBaseBones.items, static_cast<u32>(count5), heap, 4u);
    for (u32 i = 0; i < static_cast<u32>(count5); ++i) {
        botw::GuestLocal<sead::FixedSafeString<32>> item_name;
        formatItemName(item_name.ptr(), 0x10322ef0u, i);
        auto* elem = botw::abi::call<agl::utl::IParameterObj*>(kGetBaseBone, &mBaseBones.items, i);
        mBaseBones.list.addObj(elem, *item_name);
    }

    const s32 count6 = static_cast<s32>(mEntries.num);
    if (count6 <= 0)
        return false;
    {
        botw::GuestLocal<sead::SafeString> name(sead::SafeString::fromGuestAddr(0x10322de8u));
        mParamList.addList(&mEntries.list, *name);
    }
    botw::abi::call<void>(kAllocEntries, &mEntries.items, static_cast<u32>(count6), heap, 4u);
    for (u32 i = 0; i < static_cast<u32>(count6); ++i) {
        botw::GuestLocal<sead::FixedSafeString<32>> item_name;
        formatItemName(item_name.ptr(), 0x10322d94u, i);
        auto* elem = botw::abi::call<agl::utl::IParameterObj*>(kGetEntry, &mEntries.items, i);
        mEntries.list.addObj(elem, *item_name);
    }

    botw::GuestLocal<agl::utl::ResParameterList> res_list(res_list_data);
    mParamList.applyResParameterList(res_list.ptr());
    return true;
}

BOTW_EXPORT(0x0381bbf4, &SupportBoneResource::construct);
BOTW_EXPORT(0x0381c0dc, &SupportBoneResource::init);

} // namespace ksys::phys
