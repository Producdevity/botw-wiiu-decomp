#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02072040(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02072094(void*) { return true; }

extern "C" unsigned char data_1000c3e0[];

extern "C" unsigned char data_1000c41c[];

extern "C" unsigned char data_1000c438[];

extern "C" unsigned char data_1000c3fc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct DemoMotorcyclePutMaterials {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_02072fe4(DemoMotorcyclePutMaterials* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1000c3e0;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000c41c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000c438;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000c3fc;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" void fn_02073430(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02073444(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02073458(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0207352c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_02073614(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02073620(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207362c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02073638(void*) { return false; }

extern "C" bool fn_02073640(void*) { return false; }

extern "C" bool fn_02073648(void*) { return true; }

extern "C" bool fn_02073650(void*) { return false; }

extern "C" bool fn_02073658(void*) { return false; }

extern "C" bool fn_02073660(void*) { return true; }

extern "C" void* fn_0207366c(void*, void*) { return 0; }

extern "C" int fn_02073674(const void*) { return 0; }

extern "C" bool fn_0207367c(void*) { return true; }

extern "C" void* fn_02073684(const void*) { return 0; }

extern "C" bool fn_0207368c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020736a0(void*) {}

extern "C" void* fn_020736a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020736ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486e74, data_10486e70, data_1000c244, Token,
                            data_10485ed4, data_10486d3c, data_1000c234, Token, data_10485ed0,
                            data_10486d38, data_1000c224);

extern "C" bool fn_020736f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
