#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102a4fa8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_032b2418(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102a4fa8;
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

extern "C" void fn_032b24ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b27e0(void* p) { return true; }

extern "C" unsigned data_1054cfe8;

extern "C" float data_1054cfec;

extern "C" float data_1054cff0;

extern "C" unsigned data_1054cff4;

extern "C" const float data_102a4fa0;

extern "C" const float data_102a4fa4;

extern "C" void fn_032b2958() {
    data_1054cfe8 = 0;
    data_1054cfec = data_102a4fa0;
    data_1054cff0 = data_102a4fa4;
    data_1054cff4 = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_032b2a80(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032b2b54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_032b2b68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b2b74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b2b80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b2b8c(void* p) { return false; }

extern "C" bool fn_032b2b94(void* p) { return false; }

extern "C" bool fn_032b2ba4(void* p) { return false; }

extern "C" bool fn_032b2bac(void* p) { return false; }

extern "C" bool fn_032b2bb4(void* p) { return true; }

extern "C" void* fn_032b2bc0(void*, void*) { return 0; }

extern "C" int fn_032b2bc8(const void*) { return 0; }

extern "C" bool fn_032b2bd0(void* p) { return true; }

extern "C" void* fn_032b2bd8(const void*) { return 0; }

extern "C" bool fn_032b2be0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b2bf4(void*) {}

extern "C" void* fn_032b2bf8(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b2db4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd6c, data_10492c74, data_102a4ea4, Token,
                            data_10485ed4, data_10486d3c, data_102a4e94, Token, data_10485ed0,
                            data_10486d38, data_102a4e84);

extern "C" bool fn_032b2dbc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
