#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_100a6028[];

extern "C" unsigned char data_100a6034[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023e6234(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_023e4fe4(void* self) {
    SafeString key;
    if (true) {
        fn_023e6234(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a6028;
        fn_030e9be0(self, (char*)self + 104, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a6034;
    }
    fn_030e9c7c(self, (char*)self + 108, &key);
}

extern "C" bool fn_023e53c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e53d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e53dc(void* p) { return false; }

extern "C" bool fn_023e53e4(void* p) { return false; }

extern "C" bool fn_023e53ec(void* p) { return true; }

extern "C" bool fn_023e53f4(void* p) { return false; }

extern "C" bool fn_023e53fc(void* p) { return false; }

extern "C" bool fn_023e5404(void* p) { return true; }

extern "C" void* fn_023e5410(void*, void*) { return 0; }

extern "C" int fn_023e5418(const void*) { return 0; }

extern "C" bool fn_023e5420(void* p) { return true; }

extern "C" void* fn_023e5428(const void*) { return 0; }

extern "C" bool fn_023e5430(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e5444(void*) {}

extern "C" void* fn_023e5448(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e5450(void*, const void*) { return true; }

extern "C" unsigned fn_023e5464(void* p) { return *(unsigned*)((char*)p + 64); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a81c, data_1048a818, data_100a5f1c, Pointer,
                            data_1048a814, data_1048a810, data_100a5f0c, Pointer, data_10485ed4,
                            data_10486d3c, data_100a5efc, Pointer, data_10485ed0, data_10486d38,
                            data_100a5eec);

extern "C" bool fn_023e546c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
