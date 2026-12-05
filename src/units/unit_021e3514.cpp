#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221d928(void*, const void*);

extern "C" unsigned char data_1004aebc[];

extern "C" void* fn_021e3220(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0221d928(storage, a);
    *(const void**)((char*)storage + 12) = data_1004aebc;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_021e3290(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" unsigned char data_1004ae98[];

extern "C" unsigned char data_1004aea0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_021e3498(void* self) {
    SafeString key;
    if (true) {
        fn_0221da1c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004ae98;
        fn_030e9b44(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004aea0;
    }
    fn_030ea284(self, (char*)self + 28, &key);
}

extern "C" unsigned data_104aab20;

extern "C" float data_104aab24;

extern "C" float data_104aab28;

extern "C" unsigned data_104aab2c;

extern "C" const float data_1004aeb4;

extern "C" const float data_1004aeb8;

extern "C" void fn_021e3514() {
    data_104aab20 = 0;
    data_104aab24 = data_1004aeb4;
    data_104aab28 = data_1004aeb8;
    data_104aab2c = 0x8004efu;
}

extern "C" bool fn_021e3554(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e3560(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e356c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e3578(void*) { return false; }

extern "C" bool fn_021e3580(void*) { return false; }

extern "C" bool fn_021e3588(void* p) { return true; }

extern "C" bool fn_021e3590(void* p) { return false; }

extern "C" bool fn_021e3598(void* p) { return false; }

extern "C" bool fn_021e35a0(void*) { return true; }

extern "C" void fn_021e35a8(void*) {}

extern "C" void* fn_021e35ac(void*, void*) { return 0; }

extern "C" int fn_021e35b4(const void*) { return 0; }

extern "C" bool fn_021e35bc(void*, void*, void*) { return true; }

extern "C" void* fn_021e35c4(const void*) { return 0; }

extern "C" bool fn_021e35cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e35e0(void*) {}

extern "C" void* fn_021e35e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e35ec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104887d4, data_104887d8, data_1004ae58, Pointer,
                            data_10487c80, data_10487c84, data_1004ae48, Pointer, data_10485ed4,
                            data_10486d3c, data_1004ae38, Pointer, data_10485ed0, data_10486d38,
                            data_1004ae28);

extern "C" bool fn_021e35f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
