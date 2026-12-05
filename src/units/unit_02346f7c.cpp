#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1008b4ec;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02346968(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1008b4ec;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023469fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02346a50(void* p) { return true; }

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02347278(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_0234734c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02347360(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0234736c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02347378(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02347384(void* p) { return false; }

extern "C" bool fn_0234738c(void* p) { return false; }

extern "C" bool fn_02347394(void* p) { return true; }

extern "C" bool fn_0234739c(void* p) { return false; }

extern "C" bool fn_023473a4(void* p) { return false; }

extern "C" bool fn_023473ac(void* p) { return true; }

extern "C" void* fn_023473b8(void*, void*) { return 0; }

extern "C" int fn_023473c0(const void*) { return 0; }

extern "C" bool fn_023473c8(void* p) { return true; }

extern "C" void* fn_023473d0(const void*) { return 0; }

extern "C" bool fn_023473d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023473ec(void*) {}

extern "C" void* fn_023473f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023475a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489fbc, data_10489fc0, data_1008b450, Token,
                            data_10485ed4, data_10486d3c, data_1008b440, Token, data_10485ed0,
                            data_10486d38, data_1008b430);

extern "C" bool fn_023475b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
