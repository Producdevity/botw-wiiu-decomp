#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0245a838(void*, const void*);

extern "C" unsigned char data_100bc214[];

extern "C" void* fn_024624d0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0245a838(storage, a);
    *(const void**)((char*)storage + 12) = data_100bc214;
    *(unsigned*)((char*)storage + 84) = 0;
    *(unsigned*)((char*)storage + 88) = 0;
    return storage;
}

extern "C" void fn_0245a92c(void* object, unsigned flags);

extern "C" void fn_02462540(void* object, unsigned flags) {
    teardown::destroy<fn_0245a92c, 0, 0>(object, flags);
}

extern "C" unsigned char data_100bc208[];

extern "C" unsigned char data_100bc1fc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0245ae00(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_024625d8(void* self) {
    SafeString key;
    if (true) {
        fn_0245ae00(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bc208;
        fn_030e9be0(self, (char*)self + 84, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bc1fc;
    }
    fn_030e9be0(self, (char*)self + 88, &key);
}

extern "C" bool fn_02462664(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02462670(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0246267c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02462688(void*) { return false; }

extern "C" bool fn_02462690(void*) { return false; }

extern "C" bool fn_02462698(void* p) { return true; }

extern "C" bool fn_024626a0(void* p) { return false; }

extern "C" bool fn_024626a8(void* p) { return false; }

extern "C" bool fn_024626b0(void*) { return true; }

extern "C" void fn_024626b8(void*) {}

extern "C" void* fn_024626bc(void*, void*) { return 0; }

extern "C" int fn_024626c4(const void*) { return 0; }

extern "C" bool fn_024626cc(void*, void*, void*) { return true; }

extern "C" void* fn_024626d4(const void*) { return 0; }

extern "C" bool fn_024626dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024626f0(void*) {}

extern "C" void* fn_024626f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_024626fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048afb8, data_1048afbc, data_100bc1ec, Pointer,
                            data_1048af2c, data_1048af30, data_100bc1dc, Pointer, data_10485ed4,
                            data_10486d3c, data_100bc1cc, Pointer, data_10485ed0, data_10486d38,
                            data_100bc1bc);

extern "C" bool fn_02462704(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
