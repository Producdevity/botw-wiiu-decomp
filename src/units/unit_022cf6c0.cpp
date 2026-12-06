#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ce7e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022ce8e0(void* p) { return true; }

extern "C" unsigned char data_100771f8[];

extern "C" unsigned char data_10077204[];

extern "C" unsigned char data_10077224[];

extern "C" unsigned char data_10077214[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct LastBossChemicalPillarAttack {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_022cf394(LastBossChemicalPillarAttack* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100771f8;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10077204;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10077224;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10077214;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" void fn_022cfa58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_022cfa6c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_022cfa94(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_022cfb68(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_022cfc3c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022cfc48(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022cfc54(void* p) { return false; }

extern "C" bool fn_022cfc5c(void* p) { return false; }

extern "C" bool fn_022cfc64(void* p) { return true; }

extern "C" bool fn_022cfc6c(void* p) { return false; }

extern "C" bool fn_022cfc74(void* p) { return false; }

extern "C" bool fn_022cfc7c(void* p) { return true; }

extern "C" void* fn_022cfc88(void*, void*) { return 0; }

extern "C" int fn_022cfc90(const void*) { return 0; }

extern "C" bool fn_022cfc98(void* p) { return true; }

extern "C" void* fn_022cfca0(const void*) { return 0; }

extern "C" bool fn_022cfca8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022cfcbc(void*) {}

extern "C" void* fn_022cfcc0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022cfcc8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104898c8, data_104898c4, data_100770f4, Token,
                            data_10485ed4, data_10486d3c, data_1007706c, Token, data_10485ed0,
                            data_10486d38, data_1007705c);

extern "C" bool fn_022cfcd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
