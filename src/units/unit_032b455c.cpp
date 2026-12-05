#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a50f0[];

extern "C" void* fn_032b2e78(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a50f0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" bool fn_032b3130(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032b3174(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b3180(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b318c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b3198(void*) { return false; }

extern "C" bool fn_032b31a0(void*) { return false; }

extern "C" bool fn_032b31a8(void*, void*) { return true; }

extern "C" void fn_032b31b4(void*) {}

extern "C" bool fn_032b31b8(void* p) { return false; }

extern "C" bool fn_032b31c0(void* p) { return false; }

extern "C" bool fn_032b31c8(void*) { return true; }

extern "C" void fn_032b31d0(void*) {}

extern "C" void* fn_032b31d4(void*, void*) { return 0; }

extern "C" int fn_032b31dc(const void*) { return 0; }

extern "C" bool fn_032b31e4(void*, void*, void*) { return true; }

extern "C" void* fn_032b31ec(const void*) { return 0; }

extern "C" bool fn_032b31f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b3208(void*) {}

extern "C" void* fn_032b320c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b33a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd70, data_10492c78, data_102a50c8, Token,
                            data_10485ed4, data_10486d3c, data_102a50b8, Token, data_10485ed0,
                            data_10486d38, data_102a50a8);

extern "C" bool fn_032b33b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032b346c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_102a5238;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_032b34c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102a5238;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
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

extern "C" void fn_032b3560(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b35f0(void* p) { return true; }

extern "C" bool fn_032b3884(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032b38c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b38d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b38e0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b38ec(void* p) { return false; }

extern "C" bool fn_032b38f4(void* p) { return false; }

extern "C" bool fn_032b3904(void* p) { return false; }

extern "C" bool fn_032b390c(void* p) { return false; }

extern "C" bool fn_032b3914(void* p) { return true; }

extern "C" void* fn_032b3920(void*, void*) { return 0; }

extern "C" int fn_032b3928(const void*) { return 0; }

extern "C" bool fn_032b3930(void* p) { return true; }

extern "C" void* fn_032b3938(const void*) { return 0; }

extern "C" bool fn_032b3940(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b3954(void*) {}

extern "C" void* fn_032b3958(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b3ca4(void*, const void*) { return true; }

extern "C" int data_102a5420;

extern "C" void* fn_032b3d68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102a5420;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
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

extern "C" unsigned data_1054cff8;

extern "C" float data_1054cffc;

extern "C" float data_1054d000;

extern "C" unsigned data_1054d004;

extern "C" const float data_102a5418;

extern "C" const float data_102a541c;

extern "C" void fn_032b455c() {
    data_1054cff8 = 0;
    data_1054cffc = data_102a5418;
    data_1054d000 = data_102a541c;
    data_1054d004 = 0x8004efu;
}

extern "C" bool fn_032b459c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032b45e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b45ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b45f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b4604(void* p) { return false; }

extern "C" bool fn_032b460c(void* p) { return false; }

extern "C" bool fn_032b4614(void* p) { return true; }

extern "C" bool fn_032b4624(void* p) { return false; }

extern "C" bool fn_032b462c(void* p) { return false; }

extern "C" bool fn_032b4634(void* p) { return true; }

extern "C" void* fn_032b4640(void*, void*) { return 0; }

extern "C" int fn_032b4648(const void*) { return 0; }

extern "C" bool fn_032b4650(void* p) { return true; }

extern "C" void* fn_032b4658(const void*) { return 0; }

extern "C" bool fn_032b4660(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b4674(void*) {}

extern "C" void* fn_032b4678(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b49c4(void*, const void*) { return true; }

extern "C" void fn_032b49cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_032b49e0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_032b4ab4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032b4b88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
