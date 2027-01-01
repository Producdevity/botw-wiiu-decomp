// Verified against Wii U v208.
#include "hkMemory.h"

namespace hcl {

struct NamedObject {
    hk::HkReferencedObjectHeader reference;
    gptr<const char> name;

    void finish(u32 baseVtable, u32 finishing) {
#if BOTW_GUEST_LAYOUT
        reference.mVtable = gptr<const void>::from_raw(baseVtable);
#endif
        botw::GuestLocal<be<u32>> flag(finishing);
        hk::finishString(&name, flag.ptr());
    }
};
BOTW_CHECK_SIZE(NamedObject, 0x0c);
BOTW_CHECK_OFFSET(NamedObject, name, 0x08);

struct TypedObject {
    NamedObject base;
    be<u32> type;
};
BOTW_CHECK_SIZE(TypedObject, 0x10);
BOTW_CHECK_OFFSET(TypedObject, type, 0x0c);

template <u32 Vtable, u32 Type> void finishConstraintSet(TypedObject* self, u32 finishing) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    hk::threadRouter();
#endif
    self->base.finish(0x103efde4u, finishing);
#if BOTW_GUEST_LAYOUT
    self->base.reference.mVtable = gptr<const void>::from_raw(Vtable);
#endif
    self->type = Type;
}

template <u32 Vtable, u32 Type, bool UsesRouter = true>
void finishOperator(TypedObject* self, u32 finishing) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    if constexpr (UsesRouter)
        hk::threadRouter();
#endif
    self->base.finish(0x103ee070u, finishing);
    self->type = Type;
#if BOTW_GUEST_LAYOUT
    self->base.reference.mVtable = gptr<const void>::from_raw(Vtable);
#endif
}

struct BufferDefinition {
    NamedObject base;
    BOTW_PAD(0x0c, 0x10);
    be<u32> elements[4];
    be<u16> slots[4];
    BOTW_PAD(0x34, 4);
};
BOTW_CHECK_SIZE(BufferDefinition, 0x38);
BOTW_CHECK_OFFSET(BufferDefinition, elements, 0x1c);
BOTW_CHECK_OFFSET(BufferDefinition, slots, 0x2c);

template <u32 Vtable, u32 ElementCtor, u32 SlotCtor>
void finishBufferDefinition(BufferDefinition* self, u32 finishing) {
    if (!self)
        return;
#if BOTW_GUEST_LAYOUT
    hk::threadRouter();
#endif
    self->base.finish(0x103ef840u, finishing);
#if BOTW_GUEST_LAYOUT
    botw::abi::call<void>(0x0420cbd8u, self->elements, 4u, 4u, ElementCtor);
    botw::abi::call<void>(0x0420cbd8u, self->slots, 4u, 2u, SlotCtor);
    self->base.reference.mVtable = gptr<const void>::from_raw(Vtable);
#endif
}

template <typename T> T* constructBufferField(T* self) {
    if (self)
        return self;
    return static_cast<T*>(hk::allocateObject(sizeof(T)));
}

} // namespace hcl

BOTW_EXPORT(0x0421a930, &hcl::finishConstraintSet<0x103f3718u, 19u>);
BOTW_EXPORT(0x0421abcc, &hcl::finishConstraintSet<0x10422138u, 14u>);
BOTW_EXPORT(0x0421af00, &hcl::finishConstraintSet<0x10422088u, 3u>);
BOTW_EXPORT(0x0421b18c, &hcl::finishConstraintSet<0x104222c0u, 16u>);
BOTW_EXPORT(0x0421b4c0, &hcl::finishConstraintSet<0x10422204u, 4u>);
BOTW_EXPORT(0x0421b9f4, &hcl::finishConstraintSet<0x10422394u, 10u>);
BOTW_EXPORT(0x0421e690, &hcl::finishConstraintSet<0x1042250cu, 21u>);
BOTW_EXPORT(0x0421e9c4, &hcl::finishConstraintSet<0x10422448u, 20u>);
BOTW_EXPORT(0x04223b2c, &hcl::finishConstraintSet<0x104225e8u, 5u>);
BOTW_EXPORT(0x04228dc4, &hcl::finishConstraintSet<0x10422970u, 13u>);
BOTW_EXPORT(0x042290f8, &hcl::finishConstraintSet<0x104228b8u, 1u>);
BOTW_EXPORT(0x0422992c, &hcl::finishConstraintSet<0x10422af4u, 15u>);
BOTW_EXPORT(0x04229c60, &hcl::finishConstraintSet<0x10422a40u, 2u>);
BOTW_EXPORT(0x0422bb94, &hcl::finishConstraintSet<0x103ef63cu, 8u>);
BOTW_EXPORT(0x0422c48c, &hcl::finishConstraintSet<0x10422e08u, 17u>);
BOTW_EXPORT(0x0422c8fc, &hcl::finishConstraintSet<0x10422cecu, 6u>);

BOTW_EXPORT(0x0421b75c, &hcl::finishOperator<0x103f0b08u, 10u>);
BOTW_EXPORT(0x0421c6a8, &hcl::finishOperator<0x103f0c78u, 27u>);
BOTW_EXPORT(0x0421c9f4, &hcl::finishOperator<0x103f0e58u, 29u>);
BOTW_EXPORT(0x0421cd40, &hcl::finishOperator<0x103f1000u, 28u>);
BOTW_EXPORT(0x0421d08c, &hcl::finishOperator<0x103f113cu, 26u>);
BOTW_EXPORT(0x0421d44c, &hcl::finishOperator<0x103f1318u, 19u>);
BOTW_EXPORT(0x0421d788, &hcl::finishOperator<0x103f15a8u, 21u>);
BOTW_EXPORT(0x0421dac4, &hcl::finishOperator<0x103f17d8u, 20u>);
BOTW_EXPORT(0x0421de00, &hcl::finishOperator<0x103f194cu, 18u>);
BOTW_EXPORT(0x042232c8, &hcl::finishOperator<0x103f1a08u, 4u, false>);
BOTW_EXPORT(0x04223484, &hcl::finishOperator<0x103f1ac8u, 2u>);
BOTW_EXPORT(0x04223680, &hcl::finishOperator<0x103f1b90u, 3u>);
BOTW_EXPORT(0x04223ddc, &hcl::finishOperator<0x103f2f6cu, 16u>);
BOTW_EXPORT(0x04224084, &hcl::finishOperator<0x103f3030u, 5u>);
BOTW_EXPORT(0x04224388, &hcl::finishOperator<0x103f1d3cu, 11u>);
BOTW_EXPORT(0x04225400, &hcl::finishOperator<0x103f1eb4u, 31u>);
BOTW_EXPORT(0x04225800, &hcl::finishOperator<0x103f20a0u, 33u>);
BOTW_EXPORT(0x04225c00, &hcl::finishOperator<0x103f225cu, 32u>);
BOTW_EXPORT(0x04226000, &hcl::finishOperator<0x103f23b0u, 30u>);
BOTW_EXPORT(0x04226474, &hcl::finishOperator<0x103f25a0u, 23u>);
BOTW_EXPORT(0x04226868, &hcl::finishOperator<0x103f2840u, 25u>);
BOTW_EXPORT(0x04226c5c, &hcl::finishOperator<0x103f2a80u, 24u>);
BOTW_EXPORT(0x04227050, &hcl::finishOperator<0x103f2c0cu, 22u>);
BOTW_EXPORT(0x04228264, &hcl::finishOperator<0x103f328cu, 17u>);
BOTW_EXPORT(0x0422863c, &hcl::finishOperator<0x103f35b0u, 1u>);
BOTW_EXPORT(0x04228838, &hcl::finishOperator<0x103f0584u, 8u>);
BOTW_EXPORT(0x0422be28, &hcl::finishOperator<0x103f064cu, 12u>);
BOTW_EXPORT(0x0422c0d4, &hcl::finishOperator<0x103f0898u, 13u>);

BOTW_EXPORT(0x04227b08, &hcl::finishBufferDefinition<0x104227b8u, 0x04227d4cu, 0x04227dbcu>);
BOTW_EXPORT(0x04227f44, &hcl::finishBufferDefinition<0x1041fc70u, 0x04228180u, 0x042281f0u>);
BOTW_EXPORT(0x04229578, &hcl::finishBufferDefinition<0x10420a64u, 0x04229844u, 0x042298b4u>);

BOTW_EXPORT(0x03ceff10, &hcl::constructBufferField<be<u32>>);
BOTW_EXPORT(0x03ceff80, &hcl::constructBufferField<be<u16>>);
BOTW_EXPORT(0x03cf02a0, &hcl::constructBufferField<be<u32>>);
BOTW_EXPORT(0x03cf0310, &hcl::constructBufferField<be<u16>>);
BOTW_EXPORT(0x04227d4c, &hcl::constructBufferField<be<u32>>);
BOTW_EXPORT(0x04227dbc, &hcl::constructBufferField<be<u16>>);
BOTW_EXPORT(0x04228180, &hcl::constructBufferField<be<u32>>);
BOTW_EXPORT(0x042281f0, &hcl::constructBufferField<be<u16>>);
BOTW_EXPORT(0x04229844, &hcl::constructBufferField<be<u32>>);
BOTW_EXPORT(0x042298b4, &hcl::constructBufferField<be<u16>>);
