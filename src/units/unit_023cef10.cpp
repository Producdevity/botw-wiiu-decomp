#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_023c46f4(void* object, unsigned flags);

extern "C" void fn_023ceb3c(void* object, unsigned flags) {
    teardown::destroy<fn_023c46f4, 0, 0>(object, flags);
}

extern "C" unsigned char data_100a2c34[];

extern "C" unsigned char data_100a2c44[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023c5f48(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_023cec3c(void* self) {
    SafeString key;
    if (true) {
        fn_023c5f48(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a2c34;
        fn_030e9be0(self, (char*)self + 276, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a2c44;
    }
    fn_030e9be0(self, (char*)self + 280, &key);
}

extern "C" bool fn_023cef84(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023cef90(void*) { return false; }

extern "C" bool fn_023cef98(void*) { return false; }

extern "C" bool fn_023cefa0(void* p) { return true; }

extern "C" bool fn_023cefa8(void* p) { return false; }

extern "C" bool fn_023cefb0(void* p) { return false; }

extern "C" bool fn_023cefb8(void*) { return true; }

extern "C" void fn_023cefc0(void*) {}

extern "C" void* fn_023cefc4(void*, void*) { return 0; }

extern "C" int fn_023cefcc(const void*) { return 0; }

extern "C" bool fn_023cefd4(void*, void*, void*) { return true; }

extern "C" void* fn_023cefdc(const void*) { return 0; }

extern "C" bool fn_023cefe4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023ceff8(void*) {}

extern "C" void* fn_023ceffc(const void*, unsigned int) { return 0; }

extern "C" bool fn_023cf004(void*, const void*) { return true; }

extern "C" bool fn_023cf00c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a74c, data_1048a750, data_100a2c24, Pointer,
                            data_1048a70c, data_1048a710, data_100a2c14, Pointer, data_1048a704,
                            data_1048a708, data_100a2c04, Token, data_10485ed4, data_10486d3c,
                            data_100a2bf4, Token, data_10485ed0, data_10486d38, data_100a2be4);

extern "C" bool fn_023cf02c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
