#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023d11b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023d1208(void* p) { return true; }

struct Object;

typedef void (*Action)(Object*);

struct Table {
    char unknown_0[260];
    Action second;
    char unknown_108[20];
    Action first;
};

struct Object {
    char unknown_0[12];
    Table* table;
};

extern "C" void fn_023d19d0(Object* p) {
    p->table->first(p);
    p->table->second(p);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023d21ec(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_023d22c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_023d22d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023d2318(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d2324(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023d2330(void* p) { return false; }

extern "C" bool fn_023d2338(void* p) { return false; }

extern "C" bool fn_023d2340(void* p) { return true; }

extern "C" bool fn_023d2348(void* p) { return false; }

extern "C" bool fn_023d2350(void* p) { return false; }

extern "C" bool fn_023d2358(void* p) { return true; }

extern "C" void* fn_023d2364(void*, void*) { return 0; }

extern "C" int fn_023d236c(const void*) { return 0; }

extern "C" bool fn_023d2374(void* p) { return true; }

extern "C" void* fn_023d237c(const void*) { return 0; }

extern "C" bool fn_023d2384(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d2398(void*) {}

extern "C" void* fn_023d239c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d2534(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a770, data_1048a76c, data_100a31ac, Token,
                            data_10485ed4, data_10486d3c, data_100a319c, Token, data_10485ed0,
                            data_10486d38, data_100a318c);

extern "C" bool fn_023d253c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
