#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_032b86f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_032b8718(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032b87ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032b88c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_032b88d4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" int data_102a6188;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_032b8914(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102a6188;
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

extern "C" void fn_032b89a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b8a4c(void* p) { return true; }

extern "C" unsigned data_1054d154;

extern "C" float data_1054d158;

extern "C" float data_1054d15c;

extern "C" unsigned data_1054d160;

extern "C" const float data_102a6180;

extern "C" const float data_102a6184;

extern "C" void fn_032b8bc4() {
    data_1054d154 = 0;
    data_1054d158 = data_102a6180;
    data_1054d15c = data_102a6184;
    data_1054d160 = 0x8004efu;
}

extern "C" bool fn_032b8c04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b8c10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b8c1c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b8c28(void* p) { return false; }

extern "C" bool fn_032b8c30(void* p) { return false; }

extern "C" bool fn_032b8c40(void* p) { return false; }

extern "C" bool fn_032b8c48(void* p) { return false; }

extern "C" bool fn_032b8c50(void* p) { return true; }

extern "C" void* fn_032b8c5c(void*, void*) { return 0; }

extern "C" int fn_032b8c64(const void*) { return 0; }

extern "C" bool fn_032b8c6c(void* p) { return true; }

extern "C" void* fn_032b8c74(const void*) { return 0; }

extern "C" bool fn_032b8c7c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b8c90(void*) {}

extern "C" void* fn_032b8c94(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b8e50(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd94, data_10492ca0, data_102a6164, Token,
                            data_10485ed4, data_10486d3c, data_102a6154, Token, data_10485ed0,
                            data_10486d38, data_102a6144);

extern "C" bool fn_032b8e58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
