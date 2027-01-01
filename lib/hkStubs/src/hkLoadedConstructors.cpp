// Verified against Wii U v208.
#include "hkMemory.h"

namespace hk::loaded {

template <u32 Size, u32 Vtable, bool HasArrays>
HkReferencedObjectHeader* constructReferenced(HkReferencedObjectHeader* self, const be<u32>*) {
#if BOTW_GUEST_LAYOUT
    if (HasArrays || !self) {
        const auto* router = threadRouter();
        if (!self)
            self = reinterpret_cast<HkReferencedObjectHeader*>((*router)->heap->blockAlloc(Size));
    }
    if (self)
        self->mVtable = gptr<const void>::from_raw(Vtable);
#else
    if (!self)
        self = static_cast<HkReferencedObjectHeader*>(allocateObject(Size));
#endif
    return self;
}

BOTW_EXPORT(0x03cf0438, &constructReferenced<32u, 0x103efd38u, true>);
BOTW_EXPORT(0x03e737a4, &constructReferenced<16u, 0x103f7094u, false>);
BOTW_EXPORT(0x03e79fb0, &constructReferenced<88u, 0x103f7298u, true>);
BOTW_EXPORT(0x03e7c678, &constructReferenced<48u, 0x103f7700u, true>);
BOTW_EXPORT(0x03e97978, &constructReferenced<16u, 0x103f7a14u, false>);
BOTW_EXPORT(0x03e97b00, &constructReferenced<144u, 0x103f7a68u, true>);
BOTW_EXPORT(0x03e98354, &constructReferenced<72u, 0x103f7b1cu, true>);
BOTW_EXPORT(0x03ed2e08, &constructReferenced<112u, 0x103f8780u, true>);
BOTW_EXPORT(0x03eda240, &constructReferenced<48u, 0x103f89f4u, true>);
BOTW_EXPORT(0x03edeec8, &constructReferenced<64u, 0x103f8e90u, false>);
BOTW_EXPORT(0x03ee1930, &constructReferenced<16u, 0x103f99a4u, false>);
BOTW_EXPORT(0x03ee3ef0, &constructReferenced<32u, 0x103f9af0u, true>);
BOTW_EXPORT(0x03ef1124, &constructReferenced<48u, 0x103f9f98u, true>);
BOTW_EXPORT(0x03ef60e0, &constructReferenced<56u, 0x103fa270u, true>);
BOTW_EXPORT(0x03f06bec, &constructReferenced<24u, 0x103fac44u, false>);
BOTW_EXPORT(0x03f08e80, &constructReferenced<16u, 0x103fad9cu, false>);
BOTW_EXPORT(0x03f27214, &constructReferenced<36u, 0x103fafd8u, true>);
BOTW_EXPORT(0x03f72434, &constructReferenced<48u, 0x103fc078u, true>);
BOTW_EXPORT(0x03f7e688, &constructReferenced<32u, 0x103fda24u, true>);
BOTW_EXPORT(0x0405b640, &constructReferenced<12u, 0x10406b44u, false>);
BOTW_EXPORT(0x041c9da8, &constructReferenced<20u, 0x10413404u, true>);
BOTW_EXPORT(0x041caee0, &constructReferenced<32u, 0x10413ee8u, true>);
BOTW_EXPORT(0x04246ae8, &constructReferenced<152u, 0x104289fcu, true>);
BOTW_EXPORT(0x04279afc, &constructReferenced<16u, 0x10434be8u, false>);
BOTW_EXPORT(0x0427a134, &constructReferenced<64u, 0x10434c8cu, false>);
BOTW_EXPORT(0x0427a2d8, &constructReferenced<80u, 0x10434cbcu, true>);
BOTW_EXPORT(0x04285ff4, &constructReferenced<128u, 0x10435208u, true>);
BOTW_EXPORT(0x04290088, &constructReferenced<24u, 0x10439840u, false>);
BOTW_EXPORT(0x04291924, &constructReferenced<12u, 0x1043a71cu, false>);
BOTW_EXPORT(0x0429f534, &constructReferenced<3456u, 0x1043b044u, false>);
BOTW_EXPORT(0x042ebf0c, &constructReferenced<104u, 0x10441d6cu, true>);
BOTW_EXPORT(0x042ec0cc, &constructReferenced<44u, 0x10441d94u, true>);
BOTW_EXPORT(0x042ee1e4, &constructReferenced<80u, 0x10441fd0u, true>);
BOTW_EXPORT(0x04314040, &constructReferenced<36u, 0x1044eb08u, true>);
BOTW_EXPORT(0x04314104, &constructReferenced<32u, 0x1044eaa4u, true>);
BOTW_EXPORT(0x0433fe04, &constructReferenced<72u, 0x1045b16cu, true>);
BOTW_EXPORT(0x04341810, &constructReferenced<36u, 0x1045b75cu, true>);
BOTW_EXPORT(0x04343750, &constructReferenced<20u, 0x1045c384u, true>);

} // namespace hk::loaded
