#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021fffd0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_02200024() { return 1; }

// Observed behavior: set bit 2 in byte at offset 11. Original types and names are unknown.
extern "C" void fn_0220002c(unsigned char* object) { object[11] |= 4; }

extern "C" void fn_0220003c() {}

typedef unsigned char u8;

extern "C" void* fn_031271f0(void*, const void*);

extern "C" unsigned char data_1057f3c4[];

namespace {
struct Type {
    char unknown_0[0xE8];
    void* const* vtable;
};

struct TypeVtableMemberOwner {
    Type* type;
    char unknown_4[0x30 - 4];
    char member[1];
};
} // namespace

extern "C" u8* fn_022001d8(void** object) {
    TypeVtableMemberOwner* self = reinterpret_cast<TypeVtableMemberOwner*>(object);
    Type* type = self->type;
    void* source = ((void* (*)(void*))type->vtable[203])(type);
    u8* result = data_1057f3c4;

    if (source != 0) {
        result = (u8*)fn_031271f0(source, self->member);
    }
    return result;
}

extern "C" bool fn_02200790(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220079c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022007a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022007b4(void* p) { return false; }

extern "C" bool fn_022007bc(void* p) { return false; }

extern "C" bool fn_022007c4(void* p) { return true; }

extern "C" bool fn_022007cc(void* p) { return false; }

extern "C" bool fn_022007d4(void* p) { return false; }

extern "C" bool fn_022007dc(void* p) { return true; }

extern "C" void* fn_022007e8(void*, void*) { return 0; }

extern "C" int fn_022007f0(const void*) { return 0; }

extern "C" bool fn_022007f8(void* p) { return true; }

extern "C" void* fn_02200800(const void*) { return 0; }

extern "C" bool fn_02200808(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220081c(void*) {}

extern "C" void* fn_02200820(const void*, unsigned int) { return 0; }

extern "C" bool fn_02200828(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104888cc, data_104888d0, data_100516b8, Token,
                            data_10485ed4, data_10486d3c, data_10051698, Token, data_10485ed0,
                            data_10486d38, data_10051688);

extern "C" bool fn_02200830(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
