#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_020c5dec(void*, const void*);

extern "C" unsigned char data_10017a0c[];

extern "C" void* fn_020c5a34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_020c5dec(storage, a);
    *(const void**)((char*)storage + 12) = data_10017a0c;
    *(unsigned*)((char*)storage + 56) = 0;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_020c5e98(void* object, unsigned flags);

extern "C" void fn_020c5aa4(void* object, unsigned flags) {
    teardown::destroy<fn_020c5e98, 0, 0>(object, flags);
}

extern "C" unsigned char data_100179ec[];

extern "C" unsigned char data_100179f8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020c68f4(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_020c5b08(void* self) {
    SafeString key;
    if (true) {
        fn_020c68f4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100179ec;
        fn_030e9b44(self, (char*)self + 56, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100179f8;
    }
    fn_030e9be0(self, (char*)self + 60, &key);
}

extern "C" bool fn_020c5c48(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c5c54(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c5c60(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c5c6c(void*) { return false; }

extern "C" bool fn_020c5c74(void*) { return false; }

extern "C" bool fn_020c5c7c(void* p) { return true; }

extern "C" bool fn_020c5c84(void* p) { return false; }

extern "C" bool fn_020c5c8c(void* p) { return false; }

extern "C" bool fn_020c5c94(void*) { return true; }

extern "C" void fn_020c5c9c(void*) {}

extern "C" void* fn_020c5ca0(void*, void*) { return 0; }

extern "C" int fn_020c5ca8(const void*) { return 0; }

extern "C" bool fn_020c5cb0(void*, void*, void*) { return true; }

extern "C" void* fn_020c5cb8(const void*) { return 0; }

extern "C" bool fn_020c5cc0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c5cd4(void*) {}

extern "C" void* fn_020c5cd8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c5ce0(void*, const void*) { return true; }

extern "C" unsigned fn_020c5ce8(void* p) { return *(unsigned*)((char*)p + 48); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104873cc, data_104873d0, data_100179dc, Pointer,
                            data_104873c4, data_104873c8, data_100179cc, Pointer, data_10485ed4,
                            data_10486d3c, data_100179bc, Pointer, data_10485ed0, data_10486d38,
                            data_100179ac);

extern "C" bool fn_020c5cf0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
