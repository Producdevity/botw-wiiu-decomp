#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_021a6bf0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_021a6cc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1003e6f4[];

extern "C" void* fn_021a6cd8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1003e6f4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021a6d44(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void* fn_031968e4(void*);

extern "C" void* fn_031979fc(void*, void*, void*, void*, void*, void*);

extern "C" int fn_021a6d98(void* self) {
    void* owner = *(void**)((char*)self + 0);
    char* vtable = *(char**)((char*)owner + 0xE8);
    void* target = (*(void* (**)(void*))(vtable + 0x30C))(owner);
    if (target != 0) {
        if (**(unsigned char**)((char*)self + 0x10) != 0) {
            fn_031968e4(target);
            return 1;
        }
        fn_031979fc(target, 0, (void*)2, 0, (void*)1, 0);
    }
    return 1;
}

extern "C" bool fn_021a6e14(void*, void*) { return true; }

extern "C" unsigned data_104a81a0;

extern "C" float data_104a81a4;

extern "C" float data_104a81a8;

extern "C" unsigned data_104a81ac;

extern "C" const float data_1003e6ec;

extern "C" const float data_1003e6f0;

extern "C" void fn_021a6f84() {
    data_104a81a0 = 0;
    data_104a81a4 = data_1003e6ec;
    data_104a81a8 = data_1003e6f0;
    data_104a81ac = 0x8004efu;
}

extern "C" bool fn_021a6fc4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021a7008(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021a7014(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021a7020(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021a702c(void*) { return false; }

extern "C" bool fn_021a7034(void*) { return false; }

extern "C" void fn_021a7040(void*) {}

extern "C" bool fn_021a7044(void* p) { return false; }

extern "C" bool fn_021a704c(void* p) { return false; }

extern "C" bool fn_021a7054(void*) { return true; }

extern "C" void fn_021a705c(void*) {}

extern "C" void* fn_021a7060(void*, void*) { return 0; }

extern "C" int fn_021a7068(const void*) { return 0; }

extern "C" bool fn_021a7070(void*, void*, void*) { return true; }

extern "C" void* fn_021a7078(const void*) { return 0; }

extern "C" bool fn_021a7080(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021a7094(void*) {}

extern "C" void* fn_021a7098(const void*, unsigned int) { return 0; }

extern "C" bool fn_021a7234(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104883a4, data_104883a8, data_1003e6d0, Token,
                            data_10485ed4, data_10486d3c, data_1003e6c0, Token, data_10485ed0,
                            data_10486d38, data_1003e6b0);

extern "C" bool fn_021a723c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
