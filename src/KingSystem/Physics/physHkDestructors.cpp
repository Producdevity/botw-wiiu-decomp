// Verified against Wii U v208.
#include "basis/seadTypes.h"
#include "botw/abi.h"

namespace ksys::phys {

namespace {

#if BOTW_GUEST_LAYOUT
constexpr u32 kTlsGetMemoryRouterAddr = 0x04005288u;
constexpr u32 kMemoryRouterTlsKeyAddr = 0x1045cc14u;
constexpr u32 kContainerHeapAllocAddr = 0x105baf50u;
#endif

struct HkReferencedObject {
    gptr<const void> mVtable;
    be<u32> mMemSizeAndFlags;
};
BOTW_CHECK_SIZE(HkReferencedObject, 0x08);

struct HkArrayBase {
    gptr<void> mData;
    be<s32> mSize;
    be<u32> mCapacityAndFlags;
};
BOTW_CHECK_SIZE(HkArrayBase, 0x0c);

[[maybe_unused]] void freeViaMemoryRouter(void* ptr, u32 byte_size) {
#if BOTW_GUEST_LAYOUT
    auto* slot = botw::abi::call<gptr<u8>*>(kTlsGetMemoryRouterAddr,
                                            botw::guest_to_host<void>(kMemoryRouterTlsKeyAddr));
    u8* router = *slot;
    u8* heap = *reinterpret_cast<gptr<u8>*>(router + 0x2c);
    const u32 vtbl = *reinterpret_cast<const be<u32>*>(heap);
    const u32 block_free_fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x1cu);
    botw::abi::call<void>(block_free_fn, heap, ptr, byte_size);
#else
    (void)ptr;
    (void)byte_size;
#endif
}

template <u32 StaticSize>
[[maybe_unused]] void destroyHkReferencedObject(HkReferencedObject* self, s32 flags) {
    if (self == nullptr || (flags & 1) == 0)
        return;
    const u32 mem_size = static_cast<u32>(self->mMemSizeAndFlags) >> 16;
    const u32 free_size = (mem_size == 0xffffu) ? StaticSize : mem_size;
    freeViaMemoryRouter(self, free_size);
}

template <u32 BaseDtorAddr, u32 StaticSize>
[[maybe_unused]] void destroyDerivedHkReferencedObject(HkReferencedObject* self, s32 flags) {
    if (self == nullptr)
        return;
    botw::abi::call<void>(BaseDtorAddr, self, 0);
    if ((flags & 1) == 0)
        return;
    const u32 mem_size = static_cast<u32>(self->mMemSizeAndFlags) >> 16;
    const u32 free_size = (mem_size == 0xffffu) ? StaticSize : mem_size;
    freeViaMemoryRouter(self, free_size);
}

template <u32 ElemSize> [[maybe_unused]] void destroyHkArray(HkArrayBase* self, s32 flags) {
    if (self == nullptr)
        return;
    const u32 cap_and_flags = static_cast<u32>(self->mCapacityAndFlags);
    self->mSize = 0;
    if ((cap_and_flags & 0x80000000u) == 0) {
#if BOTW_GUEST_LAYOUT
        auto* alloc = botw::guest_to_host<u8>(kContainerHeapAllocAddr);
        const u32 vtbl = *reinterpret_cast<const be<u32>*>(alloc);
        const u32 buf_free_fn = *botw::guest_to_host<const be<u32>>(vtbl + 0x2cu);
        botw::abi::call<void>(buf_free_fn, alloc, static_cast<void*>(self->mData),
                              cap_and_flags * ElemSize);
#endif
    }
    self->mData = nullptr;
    self->mCapacityAndFlags = 0x80000000u;
    if ((flags & 1) != 0)
        freeViaMemoryRouter(self, 12u);
}

} // namespace

BOTW_EXPORT(0x0344fd74, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x0344fdec, &destroyHkReferencedObject<112u>);
BOTW_EXPORT(0x0345b458, &destroyHkReferencedObject<208u>);
BOTW_EXPORT(0x0345f66c, &destroyHkReferencedObject<176u>);
BOTW_EXPORT(0x03469b50, &destroyHkReferencedObject<112u>);
BOTW_EXPORT(0x03472790, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03472808, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03472898, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x03472928, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x03480108, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x034ac74c, &destroyHkReferencedObject<64u>);
BOTW_EXPORT(0x034b1044, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x034b10c4, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x034b2128, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x0394b720, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0394d068, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x03ce1618, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x03ce6750, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x03ceac90, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03cead08, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x03cf249c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03e66c74, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x03e73270, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03e73318, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03ed4d14, &destroyHkReferencedObject<36u>);
BOTW_EXPORT(0x03edbef8, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x03f4320c, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x03f796f8, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03f79bbc, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x03f7f060, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x03f98834, &destroyHkReferencedObject<72u>);
BOTW_EXPORT(0x03ff6c70, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x040005ac, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0400062c, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0400182c, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x040018a4, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0400954c, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0400c8c8, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0400db78, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0400dbf8, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0400def0, &destroyHkReferencedObject<64u>);
BOTW_EXPORT(0x0400f468, &destroyHkReferencedObject<40u>);
BOTW_EXPORT(0x0400f4e0, &destroyHkReferencedObject<40u>);
BOTW_EXPORT(0x040179f0, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0401e090, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0401e108, &destroyHkReferencedObject<144u>);
BOTW_EXPORT(0x0401e75c, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0401e7d4, &destroyHkReferencedObject<144u>);
BOTW_EXPORT(0x04020b34, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04021188, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x04021e38, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04021ec0, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x040224d8, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04022558, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x04022678, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0402dddc, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0402de5c, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0402ea00, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0402ea80, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x04030cac, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04030d2c, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x04030db4, &destroyHkReferencedObject<96u>);
BOTW_EXPORT(0x04030e4c, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x040323f4, &destroyHkReferencedObject<48u>);
BOTW_EXPORT(0x04032a0c, &destroyHkReferencedObject<128u>);
BOTW_EXPORT(0x0403b1dc, &destroyHkReferencedObject<44u>);
BOTW_EXPORT(0x0403b254, &destroyHkReferencedObject<44u>);
BOTW_EXPORT(0x0403cf78, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0403d4f8, &destroyHkReferencedObject<36u>);
BOTW_EXPORT(0x0403e0a0, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0403e120, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0403e198, &destroyHkReferencedObject<64u>);
BOTW_EXPORT(0x04040c04, &destroyHkReferencedObject<128u>);
BOTW_EXPORT(0x04041e94, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04041f14, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0404217c, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x040422c8, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04042d04, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04048094, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0404810c, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0404a83c, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0404a8b4, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0404c168, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0404c1e8, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0404c3ac, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x0404cd64, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0404dc90, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x0404dd08, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x040500b8, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x04050130, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0405109c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04052bcc, &destroyHkReferencedObject<96u>);
BOTW_EXPORT(0x0405a578, &destroyHkReferencedObject<96u>);
BOTW_EXPORT(0x0405b118, &destroyHkReferencedObject<176u>);
BOTW_EXPORT(0x0405bd18, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0405c9d0, &destroyHkReferencedObject<208u>);
BOTW_EXPORT(0x0405d3bc, &destroyHkReferencedObject<208u>);
BOTW_EXPORT(0x04060af0, &destroyHkReferencedObject<128u>);
BOTW_EXPORT(0x04061900, &destroyHkReferencedObject<176u>);
BOTW_EXPORT(0x04067db0, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x040711cc, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x04078a50, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x04081354, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x040813f0, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0408a22c, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x0408a340, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x04099e90, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04099f30, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04099fb0, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x040a4fb4, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x040bb1f8, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x040bf4d0, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x040c9d8c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x040c9e5c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x040ced78, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x040dab18, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x040f8068, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x040ffb44, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x04104710, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x041364e0, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0415b8a0, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0415c1e8, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x041743c8, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x04178f88, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x041989e8, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x041a33d0, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x041bd08c, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x041c9d30, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x041ca4c8, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x041ce0b0, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x041d0148, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x041d0474, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x041e176c, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x041e4518, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x041f6670, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x041f7524, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x041f759c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x041f82b0, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x041f8c8c, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x041f9460, &destroyHkReferencedObject<52u>);
BOTW_EXPORT(0x041feca0, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x0421e30c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0421e384, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x0421e598, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0421e610, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x0421f908, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042202dc, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0422245c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042226d4, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04222ef4, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04223250, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04227790, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04227808, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x04227a18, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04227a90, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x04228ccc, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04228d44, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x0422b758, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0422b88c, &destroyHkReferencedObject<160u>);
BOTW_EXPORT(0x0422baa0, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0422bb18, &destroyHkReferencedObject<160u>);
BOTW_EXPORT(0x04237014, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x0423a91c, &destroyHkReferencedObject<128u>);
BOTW_EXPORT(0x0423be00, &destroyHkReferencedObject<128u>);
BOTW_EXPORT(0x04240224, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x04243524, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x04243c7c, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x04244c74, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042454c4, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04246228, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042466f4, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042469a0, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0427289c, &destroyHkReferencedObject<112u>);
BOTW_EXPORT(0x04276ea0, &destroyHkReferencedObject<36u>);
BOTW_EXPORT(0x04278214, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x0427828c, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x04278304, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x0427a62c, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x0427a7a4, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x0428e350, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x0429016c, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x042919e4, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042db264, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042db364, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042dfd80, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042dfe00, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042e9978, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042ef030, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042ef0b0, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042f1508, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042f20f8, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042f2178, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042f3e74, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042f5504, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042f5584, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042f6a28, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042f6aa8, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042f95b4, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042f9634, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042fa8e8, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042fa968, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042fb004, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042fb698, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042fc54c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x042fc5cc, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x042fc644, &destroyHkReferencedObject<160u>);
BOTW_EXPORT(0x04302730, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x043027b0, &destroyHkReferencedObject<16u>);
BOTW_EXPORT(0x043030ec, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04304a7c, &destroyHkReferencedObject<352u>);
BOTW_EXPORT(0x04305384, &destroyHkReferencedObject<176u>);
BOTW_EXPORT(0x04306288, &destroyHkReferencedObject<176u>);
BOTW_EXPORT(0x04306700, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04307124, &destroyHkReferencedObject<224u>);
BOTW_EXPORT(0x04307548, &destroyHkReferencedObject<144u>);
BOTW_EXPORT(0x04307a2c, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04307b08, &destroyHkReferencedObject<112u>);
BOTW_EXPORT(0x04307fa4, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04308080, &destroyHkReferencedObject<384u>);
BOTW_EXPORT(0x04308840, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x043088b8, &destroyHkReferencedObject<40u>);
BOTW_EXPORT(0x04309724, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0430979c, &destroyHkReferencedObject<36u>);
BOTW_EXPORT(0x04309814, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0430988c, &destroyHkReferencedObject<28u>);
BOTW_EXPORT(0x04309904, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0430997c, &destroyHkReferencedObject<32u>);
BOTW_EXPORT(0x04309bd4, &destroyHkReferencedObject<208u>);
BOTW_EXPORT(0x0430f750, &destroyHkReferencedObject<216u>);
BOTW_EXPORT(0x04310138, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04313064, &destroyHkReferencedObject<288u>);
BOTW_EXPORT(0x04315380, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x04315c18, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x043271d8, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x043275a0, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x04327618, &destroyHkReferencedObject<144u>);
BOTW_EXPORT(0x04327988, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x04327a00, &destroyHkReferencedObject<112u>);
BOTW_EXPORT(0x0432b320, &destroyHkReferencedObject<80u>);
BOTW_EXPORT(0x04334958, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04335474, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x04336058, &destroyHkReferencedObject<48u>);
BOTW_EXPORT(0x043367b4, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0433682c, &destroyHkReferencedObject<24u>);
BOTW_EXPORT(0x04336cc8, &destroyHkReferencedObject<48u>);
BOTW_EXPORT(0x04338b1c, &destroyHkReferencedObject<216u>);
BOTW_EXPORT(0x04339834, &destroyHkReferencedObject<20u>);
BOTW_EXPORT(0x0433c024, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x0433dc70, &destroyHkReferencedObject<12u>);
BOTW_EXPORT(0x043447fc, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x04344874, &destroyHkReferencedObject<8u>);
BOTW_EXPORT(0x03469bf4, &destroyDerivedHkReferencedObject<0x03e97808u, 8u>);
BOTW_EXPORT(0x03472704, &destroyDerivedHkReferencedObject<0x03e97808u, 8u>);
BOTW_EXPORT(0x034a2774, &destroyDerivedHkReferencedObject<0x04077470u, 288u>);
BOTW_EXPORT(0x038189fc, &destroyDerivedHkReferencedObject<0x040412f4u, 208u>);
BOTW_EXPORT(0x03818cf4, &destroyDerivedHkReferencedObject<0x040412f4u, 208u>);
BOTW_EXPORT(0x04071138, &destroyDerivedHkReferencedObject<0x04077470u, 288u>);
BOTW_EXPORT(0x04077328, &destroyDerivedHkReferencedObject<0x04077470u, 288u>);
BOTW_EXPORT(0x04077a24, &destroyDerivedHkReferencedObject<0x04077470u, 288u>);
BOTW_EXPORT(0x0407ef40, &destroyDerivedHkReferencedObject<0x04077470u, 288u>);
BOTW_EXPORT(0x040b8d20, &destroyDerivedHkReferencedObject<0x04077470u, 288u>);
BOTW_EXPORT(0x041a0c68, &destroyDerivedHkReferencedObject<0x0420b020u, 160u>);
BOTW_EXPORT(0x04209f20, &destroyDerivedHkReferencedObject<0x0420b020u, 128u>);
BOTW_EXPORT(0x0420a3f4, &destroyDerivedHkReferencedObject<0x0420b020u, 112u>);
BOTW_EXPORT(0x0420a724, &destroyDerivedHkReferencedObject<0x0420b020u, 144u>);
BOTW_EXPORT(0x0420aa84, &destroyDerivedHkReferencedObject<0x0420b020u, 144u>);
BOTW_EXPORT(0x0420ac64, &destroyDerivedHkReferencedObject<0x0420b020u, 96u>);
BOTW_EXPORT(0x0420af94, &destroyDerivedHkReferencedObject<0x0420b020u, 144u>);
BOTW_EXPORT(0x0420b3c4, &destroyDerivedHkReferencedObject<0x0420b020u, 160u>);
BOTW_EXPORT(0x0420b748, &destroyDerivedHkReferencedObject<0x0420b020u, 160u>);
BOTW_EXPORT(0x0420bb70, &destroyDerivedHkReferencedObject<0x0420b020u, 128u>);
BOTW_EXPORT(0x04319244, &destroyDerivedHkReferencedObject<0x0431a3b8u, 20u>);
BOTW_EXPORT(0x0432e638, &destroyDerivedHkReferencedObject<0x043130dcu, 64u>);
BOTW_EXPORT(0x0432e6c4, &destroyDerivedHkReferencedObject<0x0432c048u, 112u>);
BOTW_EXPORT(0x0432f0bc, &destroyDerivedHkReferencedObject<0x043130dcu, 80u>);
BOTW_EXPORT(0x04335964, &destroyDerivedHkReferencedObject<0x043349d0u, 20u>);
BOTW_EXPORT(0x0433b004, &destroyDerivedHkReferencedObject<0x043349d0u, 24u>);
BOTW_EXPORT(0x0433d18c, &destroyDerivedHkReferencedObject<0x043349d0u, 24u>);
BOTW_EXPORT(0x03470d54, &destroyHkArray<16u>);
BOTW_EXPORT(0x03ea97d0, &destroyHkArray<4u>);
BOTW_EXPORT(0x03ea9888, &destroyHkArray<4u>);
BOTW_EXPORT(0x03eb0344, &destroyHkArray<4u>);
BOTW_EXPORT(0x03eb0d60, &destroyHkArray<8u>);
BOTW_EXPORT(0x03eb14dc, &destroyHkArray<4u>);
BOTW_EXPORT(0x03eb4210, &destroyHkArray<4u>);
BOTW_EXPORT(0x03ecef6c, &destroyHkArray<4u>);
BOTW_EXPORT(0x03eeed80, &destroyHkArray<16u>);
BOTW_EXPORT(0x03ef6cf4, &destroyHkArray<128u>);
BOTW_EXPORT(0x03f3f028, &destroyHkArray<4u>);
BOTW_EXPORT(0x03f70b5c, &destroyHkArray<16u>);
BOTW_EXPORT(0x042d73e8, &destroyHkArray<4u>);
BOTW_EXPORT(0x042d7560, &destroyHkArray<4u>);
BOTW_EXPORT(0x042d7c0c, &destroyHkArray<4u>);

} // namespace ksys::phys
