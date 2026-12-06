#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0222f1a4(void* object, unsigned flags);

extern "C" void fn_0222fbbc(void* object, unsigned flags) {
    teardown::destroy<fn_0222f1a4, 0, 0>(object, flags);
}

extern "C" unsigned char data_1005cc04[];

extern "C" unsigned char data_1005cc18[];

extern "C" unsigned char data_1005cc34[];

extern "C" unsigned char data_1005cc50[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0222f33c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct Fn0222fcdcSelf {
    unsigned char unknown_0[152];
    void* params[4];
};

extern "C" void fn_0222fcdc(Fn0222fcdcSelf* self) {
    SafeString key;
    SafeString* k = &key;
    fn_0222f33c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_1005cc04;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005cc18;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005cc34;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005cc50;
    }
    fn_030e9d18(self, &self->params[3], k);
}

extern "C" void fn_022305ac(void* p) {
    const float* s = *(const float**)((char*)p + 124);
    *(float*)((char*)p + 140) = s[0];
    *(float*)((char*)p + 144) = s[1];
    *(float*)((char*)p + 148) = s[2];
}

extern "C" unsigned data_104ae4b4;

extern "C" float data_104ae4b8;

extern "C" float data_104ae4bc;

extern "C" unsigned data_104ae4c0;

extern "C" const float data_1005cc80;

extern "C" const float data_1005cc84;

extern "C" void fn_022305cc() {
    data_104ae4b4 = 0;
    data_104ae4b8 = data_1005cc80;
    data_104ae4bc = data_1005cc84;
    data_104ae4c0 = 0x8004efu;
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_022306f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_022307c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_022307dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022307e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022307f4(void* p) { return false; }

extern "C" bool fn_022307fc(void* p) { return false; }

extern "C" bool fn_02230804(void* p) { return true; }

extern "C" bool fn_0223080c(void* p) { return false; }

extern "C" bool fn_02230814(void* p) { return false; }

extern "C" bool fn_0223081c(void* p) { return true; }

extern "C" void* fn_02230828(void*, void*) { return 0; }

extern "C" int fn_02230830(const void*) { return 0; }

extern "C" bool fn_02230838(void* p) { return true; }

extern "C" void* fn_02230840(const void*) { return 0; }

extern "C" bool fn_02230848(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223085c(void*) {}

extern "C" void* fn_02230860(const void*, unsigned int) { return 0; }

extern "C" bool fn_02230868(void*, const void*) { return true; }

extern "C" unsigned char fn_02230870(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 92) + 0);
}

extern "C" bool fn_0223087c(void* p) { return false; }

extern "C" float fn_02230884(void* p) { return *(float*)(*(char**)((char*)p + 80) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104882b0, data_104882ac, data_1005cb88, Pointer,
                            data_104882a8, data_104882a4, data_1005cb78, Pointer, data_104882a0,
                            data_1048829c, data_1005cb68, Token, data_10485ed4, data_10486d3c,
                            data_1005cb58, Token, data_10485ed0, data_10486d38, data_1005cb48);

extern "C" bool fn_02230890(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
