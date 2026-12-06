#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0214bdb0(void* p) { return true; }

extern "C" bool fn_0214c008(void* p) { return true; }

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_03479bc8(void*, void*);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" void* data_1046fe50;

namespace {
struct LinkedEntryOwner {
    unsigned char unknown_0[0x140];
    s32 linkHead;
    u8 linkFlag;
    unsigned char unknown_145[3];
    void* entry;
};
} // namespace

extern "C" void fn_0214c93c(void* object) {
    void* entry;

    if ((static_cast<LinkedEntryOwner*>(object)->linkHead != 0) ||
        (static_cast<LinkedEntryOwner*>(object)->linkFlag != 0)) {
        fn_0378c734(reinterpret_cast<ProcLink*>(&static_cast<LinkedEntryOwner*>(object)->linkHead));
    }
    entry = static_cast<LinkedEntryOwner*>(object)->entry;
    if (entry != 0) {
        fn_03479bc8(data_1046fe50, entry);
    }
}

extern "C" unsigned char data_1002dec0[];

extern "C" unsigned char data_1002dedc[];

extern "C" unsigned char data_1002deec[];

extern "C" unsigned char data_1002deb0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct CreateEpona {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_0214c99c(CreateEpona* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1002dec0;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002dedc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002deec;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002deb0;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_0214caa4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214cab0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214cabc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214cac8(void* p) { return false; }

extern "C" bool fn_0214cad0(void* p) { return false; }

extern "C" bool fn_0214cad8(void* p) { return true; }

extern "C" bool fn_0214cae0(void* p) { return false; }

extern "C" bool fn_0214cae8(void* p) { return false; }

extern "C" bool fn_0214caf0(void* p) { return true; }

extern "C" void* fn_0214cafc(void*, void*) { return 0; }

extern "C" int fn_0214cb04(const void*) { return 0; }

extern "C" bool fn_0214cb0c(void* p) { return true; }

extern "C" void* fn_0214cb14(const void*) { return 0; }

extern "C" bool fn_0214cb1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214cb30(void*) {}

extern "C" void* fn_0214cb34(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214cb3c(void*, const void*) { return true; }

extern "C" void fn_0214cb44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0214cc0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_0214cc20(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0214ccf4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0214cdc8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d58, data_10487d5c, data_1002ddc0, Token,
                            data_10485ed4, data_10486d3c, data_1002dd38, Token, data_10485ed0,
                            data_10486d38, data_1002dd28);

extern "C" bool fn_0214cddc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
