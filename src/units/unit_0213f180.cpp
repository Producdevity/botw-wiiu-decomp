#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021819e8(void*, const void*);

extern "C" unsigned char data_1002b404[];

extern "C" void* fn_0213edc4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(88);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021819e8(storage, a);
    *(const void**)((char*)storage + 12) = data_1002b404;
    *(unsigned*)((char*)storage + 80) = 0;
    *(unsigned*)((char*)storage + 84) = 0;
    return storage;
}

extern "C" void fn_02181ae8(void* object, unsigned flags);

extern "C" void fn_0213ee34(void* object, unsigned flags) {
    teardown::destroy<fn_02181ae8, 0, 0>(object, flags);
}

extern "C" unsigned char data_1002b3e0[];

extern "C" unsigned char data_1002b3f0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02182104(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0213efc0(void* self) {
    SafeString key;
    if (true) {
        fn_02182104(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002b3e0;
        fn_030e9d18(self, (char*)self + 80, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002b3f0;
    }
    fn_030e9b44(self, (char*)self + 84, &key);
}

extern "C" bool fn_0213f1d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0213f1e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213f1ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213f1f8(void* p) { return false; }

extern "C" bool fn_0213f200(void* p) { return false; }

extern "C" bool fn_0213f208(void* p) { return true; }

extern "C" bool fn_0213f210(void* p) { return false; }

extern "C" bool fn_0213f218(void* p) { return false; }

extern "C" bool fn_0213f220(void* p) { return true; }

extern "C" void* fn_0213f22c(void*, void*) { return 0; }

extern "C" int fn_0213f234(const void*) { return 0; }

extern "C" bool fn_0213f23c(void* p) { return true; }

extern "C" void* fn_0213f244(const void*) { return 0; }

extern "C" bool fn_0213f24c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0213f260(void*) {}

extern "C" void* fn_0213f264(const void*, unsigned int) { return 0; }

extern "C" bool fn_0213f26c(void*, const void*) { return true; }

extern "C" unsigned fn_0213f274(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" unsigned fn_0213f280(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487c40, data_10487c44, data_1002b3cc, Pointer,
                            data_10487c38, data_10487c3c, data_1002b3bc, Pointer, data_10485ed4,
                            data_10486d3c, data_1002b3ac, Pointer, data_10485ed0, data_10486d38,
                            data_1002b39c);

extern "C" bool fn_0213f28c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
