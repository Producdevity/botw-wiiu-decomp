#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0246634c(void*, const void*);

extern "C" unsigned char data_100bcbf4[];

extern "C" void* fn_02465400(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(100);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0246634c(storage, a);
    *(const void**)((char*)storage + 12) = data_100bcbf4;
    *(unsigned*)((char*)storage + 92) = 0;
    *(unsigned*)((char*)storage + 96) = 0;
    return storage;
}

extern "C" void fn_02466430(void* object, unsigned flags);

extern "C" void fn_02465470(void* object, unsigned flags) {
    teardown::destroy<fn_02466430, 0, 0>(object, flags);
}

extern "C" unsigned char data_100bcbdc[];

extern "C" unsigned char data_100bcbd0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02466d68(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_024655d8(void* self) {
    SafeString key;
    if (true) {
        fn_02466d68(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bcbdc;
        fn_030e9b44(self, (char*)self + 92, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bcbd0;
    }
    fn_030e9d18(self, (char*)self + 96, &key);
}

extern "C" bool fn_024656a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024656b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024656c0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024656cc(void*) { return false; }

extern "C" bool fn_024656d4(void*) { return false; }

extern "C" bool fn_024656dc(void* p) { return true; }

extern "C" bool fn_024656e4(void* p) { return false; }

extern "C" bool fn_024656ec(void* p) { return false; }

extern "C" bool fn_024656f4(void*) { return true; }

extern "C" void fn_024656fc(void*) {}

extern "C" void* fn_02465700(void*, void*) { return 0; }

extern "C" int fn_02465708(const void*) { return 0; }

extern "C" bool fn_02465710(void*, void*, void*) { return true; }

extern "C" void* fn_02465718(const void*) { return 0; }

extern "C" bool fn_02465720(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02465734(void*) {}

extern "C" void* fn_02465738(const void*, unsigned int) { return 0; }

extern "C" bool fn_02465740(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b008, data_1048b00c, data_100bcbb8, Pointer,
                            data_1048b000, data_1048b004, data_100bcba8, Pointer, data_10485ed4,
                            data_10486d3c, data_100bcb98, Pointer, data_10485ed0, data_10486d38,
                            data_100bcb88);

extern "C" bool fn_02465748(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
