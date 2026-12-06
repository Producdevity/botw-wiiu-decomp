#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_022c7de4(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 96) + 0);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024252d4(void*, const void*);

extern "C" unsigned char data_10075d64[];

extern "C" const float data_10075d2c;

extern "C" void* fn_022c7df0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(112);
        if (!storage)
            return storage;
    }
    fn_024252d4(storage, arg);
    *(const void**)((char*)storage + 12) = data_10075d64;
    *(unsigned*)((char*)storage + 96) = 0;
    *(unsigned*)((char*)storage + 100) = 0;
    *(float*)((char*)storage + 104) = data_10075d2c;
    *(unsigned char*)((char*)storage + 108) = 0;
    return storage;
}

extern "C" bool fn_022c7f00(void* p) { return true; }

namespace {
struct FlagPairRecord {
    unsigned char unknown_0[85];
    unsigned char second;
    unsigned char unknown_56[22];
    unsigned char first;
};
} // namespace

extern "C" bool fn_022c7fb4(const FlagPairRecord* object) {
    return object->first == 0 && object->second != 0;
}

extern "C" unsigned char data_10075d4c[];

extern "C" unsigned char data_10075d30[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02425604(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_022c80fc(void* self) {
    SafeString key;
    if (true) {
        fn_02425604(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10075d4c;
        fn_030e9be0(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10075d30;
    }
    fn_030ea23c(self, (char*)self + 100, &key);
}

extern "C" unsigned data_104b3ca8;

extern "C" float data_104b3cac;

extern "C" float data_104b3cb0;

extern "C" unsigned data_104b3cb4;

extern "C" const float data_10075d5c;

extern "C" const float data_10075d60;

extern "C" void fn_022c8178() {
    data_104b3ca8 = 0;
    data_104b3cac = data_10075d5c;
    data_104b3cb0 = data_10075d60;
    data_104b3cb4 = 0x8004efu;
}

extern "C" bool fn_022c81b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c81c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c81d0(void* p) { return false; }

extern "C" bool fn_022c81d8(void* p) { return false; }

extern "C" bool fn_022c81e0(void* p) { return true; }

extern "C" bool fn_022c81e8(void* p) { return false; }

extern "C" bool fn_022c81f0(void* p) { return false; }

extern "C" bool fn_022c81f8(void* p) { return true; }

extern "C" void* fn_022c8204(void*, void*) { return 0; }

extern "C" int fn_022c820c(const void*) { return 0; }

extern "C" bool fn_022c8214(void* p) { return true; }

extern "C" void* fn_022c821c(const void*) { return 0; }

extern "C" bool fn_022c8224(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c8238(void*) {}

extern "C" void* fn_022c823c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c8244(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489858, data_1048985c, data_10075d1c, Pointer,
                            data_1048729c, data_104872a0, data_10075d0c, Pointer, data_10487130,
                            data_10487158, data_10075cd4, Token, data_10485ed4, data_10486d3c,
                            data_10075cc4, Token, data_10485ed0, data_10486d38, data_10075cb4);

extern "C" bool fn_022c824c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
