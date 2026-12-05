#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021f61f8(void*, const void*);

extern "C" unsigned char data_1004f524[];

extern "C" void* fn_021f709c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021f61f8(storage, a);
    *(const void**)((char*)storage + 12) = data_1004f524;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_021f6280(void* object, unsigned flags);

extern "C" void fn_021f710c(void* object, unsigned flags) {
    teardown::destroy<fn_021f6280, 0, 0>(object, flags);
}

extern "C" unsigned char data_1004f4fc[];

extern "C" unsigned char data_1004f4e0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021f6598(void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_021f7270(void* self) {
    SafeString key;
    if (true) {
        fn_021f6598(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f4fc;
        fn_030ea164(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004f4e0;
    }
    fn_030ea23c(self, (char*)self + 28, &key);
}

extern "C" unsigned data_104ab888;

extern "C" float data_104ab88c;

extern "C" float data_104ab890;

extern "C" unsigned data_104ab894;

extern "C" const float data_1004f51c;

extern "C" const float data_1004f520;

extern "C" void fn_021f72ec() {
    data_104ab888 = 0;
    data_104ab88c = data_1004f51c;
    data_104ab890 = data_1004f520;
    data_104ab894 = 0x8004efu;
}

extern "C" bool fn_021f732c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f7338(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f7344(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f7350(void*) { return false; }

extern "C" bool fn_021f7358(void*) { return false; }

extern "C" bool fn_021f7360(void* p) { return true; }

extern "C" bool fn_021f7368(void* p) { return false; }

extern "C" bool fn_021f7370(void* p) { return false; }

extern "C" bool fn_021f7378(void*) { return true; }

extern "C" void fn_021f7380(void*) {}

extern "C" void* fn_021f7384(void*, void*) { return 0; }

extern "C" int fn_021f738c(const void*) { return 0; }

extern "C" bool fn_021f7394(void*, void*, void*) { return true; }

extern "C" void* fn_021f739c(const void*) { return 0; }

extern "C" bool fn_021f73a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f73b8(void*) {}

extern "C" void* fn_021f73bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f73c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104889a0, data_104889a4, data_1004f4b0, Pointer,
                            data_10488990, data_10488994, data_1004f4a0, Pointer, data_10485ed4,
                            data_10486d3c, data_1004f490, Pointer, data_10485ed0, data_10486d38,
                            data_1004f480);

extern "C" bool fn_021f73cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
