#include "botw/runtime_type_chain.h"

extern "C" bool fn_033affc4(void* p) { return false; }

extern "C" bool fn_033affcc(void* p) { return false; }

extern "C" bool fn_033affdc(void* p) { return false; }

extern "C" bool fn_033affe4(void* p) { return false; }

extern "C" void fn_0371b140(int, int);

extern "C" void fn_033b1408(void* object) {
    fn_0371b140(*(int*)(*(char**)((char*)object + 924) + 104), 0x2b533845);
}

struct Opaque_033b89bc {
    unsigned char unknown_00[0x5f8];
    signed char state;
    unsigned char unknown_5f9[0x17];
    unsigned char handle_a[0x18];
    unsigned char handle_b[0x18];
};

extern "C" void fn_0339f860(void* self);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_033b89bc(Opaque_033b89bc* self) {
    fn_0339f860(self);
    fn_0378da14(self->handle_a);
    fn_0378da14(self->handle_b);
    self->state = -1;
}

extern "C" void fn_0378dc60(int, int);

extern "C" void fn_0379c1b4(void*, void*, void*);

namespace {
struct FieldCopyTarget {
    char unknown_0[0x610];
    char field_610[0xC];
    char field_61c;
};
} // namespace

extern "C" void fn_033b8d24(void* object) {
    FieldCopyTarget* self = static_cast<FieldCopyTarget*>(object);
    fn_0378dc60((int)&self->field_61c, (int)self->field_610);
    fn_0379c1b4(object, (void*)0x2C, (void*)1);
}

extern "C" void fn_0378da14(void*);

extern "C" void fn_033b8d68(int value) { fn_0378da14((void*)(value + 1564)); }

typedef signed char s8;

typedef int s32;

namespace {
struct Linked {
    unsigned char unknown_0[0x61C];
    s8 flag;
};

struct Entity {
    unsigned char unknown_0[0xE8];
    void* const* vtable;
    unsigned char unknown_ec[0x63C];
    s8 flag;
};
} // namespace

extern "C" void fn_033b8e4c(void* self, s8 flag, s32 propagate) {
    Linked* linked;
    Entity* entity = (Entity*)self;

    entity->flag = flag;
    if (propagate != 0) {
        linked = (Linked*)((void* (*)())entity->vtable[325])();
        if (linked != 0) {
            linked->flag = flag;
        }
    }
}

extern "C" unsigned data_1054f7fc;

extern "C" float data_1054f800;

extern "C" float data_1054f804;

extern "C" unsigned data_1054f808;

extern "C" const float data_102baa08;

extern "C" const float data_102ba934;

extern "C" void fn_033bc43c() {
    data_1054f7fc = 0;
    data_1054f800 = data_102baa08;
    data_1054f804 = data_102ba934;
    data_1054f808 = 0x8004efu;
}

extern "C" bool fn_033bc64c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486348, data_104864bc, data_102ba8e8, Token,
                            data_10485cd8, data_10485cdc, data_102ba8c8, Token, data_10485cd0,
                            data_10485cd4, data_102ba850);

extern "C" bool fn_033bc67c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_033bca24(void* p) { return false; }

extern "C" const float data_102ba8f8;

extern "C" float fn_033bca68(void* p) { return data_102ba8f8; }
