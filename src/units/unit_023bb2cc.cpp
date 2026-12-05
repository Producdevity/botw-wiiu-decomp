#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1009ff60;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023baa84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1009ff60;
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

extern "C" void fn_023bab18(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023bab6c(void* p) { return true; }

extern "C" void fn_02dc8934(void*, void*);

extern "C" int fn_035fd7c8(void*);

extern "C" void fn_035fede0(void*, void*);

extern "C" void* data_1047b054;

extern "C" void* data_1046407c;

extern "C" void fn_023bab74(void** object) {
    void* instance;

    fn_02dc8934(data_1046407c, *object);
    instance = data_1047b054;
    if (instance != 0 && fn_035fd7c8(instance) != 0) {
        fn_035fede0(instance, 0);
    }
}

extern "C" void fn_023bba2c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023bbb14(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023bbcd0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023bbda4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_023bbdb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023bbdc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023bbdd0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023bbddc(void* p) { return false; }

extern "C" bool fn_023bbde4(void* p) { return false; }

extern "C" bool fn_023bbdec(void* p) { return true; }

extern "C" bool fn_023bbdf4(void* p) { return false; }

extern "C" bool fn_023bbdfc(void* p) { return false; }

extern "C" bool fn_023bbe04(void* p) { return true; }

extern "C" void* fn_023bbe10(void*, void*) { return 0; }

extern "C" int fn_023bbe18(const void*) { return 0; }

extern "C" bool fn_023bbe20(void* p) { return true; }

extern "C" void* fn_023bbe28(const void*) { return 0; }

extern "C" bool fn_023bbe30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023bbe44(void*) {}

extern "C" void* fn_023bbe48(const void*, unsigned int) { return 0; }

extern "C" bool fn_023bc000(void*, const void*) { return true; }

extern "C" BufferedSafeString* fn_023bc0f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023bc1c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a6a4, data_1048a6a8, data_1009fc00, Token,
                            data_10485ed4, data_10486d3c, data_1009fbf0, Token, data_10485ed0,
                            data_10486d38, data_1009fbe0);

extern "C" bool fn_023bc1d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
