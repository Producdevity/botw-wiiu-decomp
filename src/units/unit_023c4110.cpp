#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02256558(void* object, unsigned flags);

extern "C" void fn_023c39f0(void* object, unsigned flags) {
    teardown::destroy<fn_02256558, 0, 0>(object, flags);
}

extern "C" unsigned char data_100a1508[];

extern "C" unsigned char data_100a151c[];

extern "C" unsigned char data_100a1530[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022566f0(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_023c4074(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022566f0(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100a1508;
            fn_030e9d18(self, (char*)self + 260, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_100a151c;
        }
        fn_030e9c7c(self, (char*)self + 264, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a1508;
        key.string = (const char*)data_100a1530;
    }
    fn_030e9c7c(self, (char*)self + 268, &key);
}

extern "C" bool fn_023c4338(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_023c4344(void* p) { return false; }

extern "C" bool fn_023c434c(void* p) { return false; }

extern "C" bool fn_023c4354(void* p) { return true; }

extern "C" bool fn_023c435c(void* p) { return false; }

extern "C" bool fn_023c4364(void* p) { return false; }

extern "C" bool fn_023c436c(void* p) { return true; }

extern "C" void* fn_023c4378(void*, void*) { return 0; }

extern "C" int fn_023c4380(const void*) { return 0; }

extern "C" bool fn_023c4388(void* p) { return true; }

extern "C" void* fn_023c4390(const void*) { return 0; }

extern "C" bool fn_023c4398(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c43ac(void*) {}

extern "C" void* fn_023c43b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c43b8(void*, const void*) { return true; }

extern "C" bool fn_023c43c0(void* p) { return false; }

extern "C" const float data_100a1554;

extern "C" float fn_023c43d4(void* p) { return data_100a1554; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a6fc, data_1048a700, data_100a148c, Pointer,
                            data_1048909c, data_10489098, data_100a147c, Pointer, data_1048908c,
                            data_10489088, data_100a146c, Token, data_10485ed4, data_10486d3c,
                            data_100a144c, Token, data_10485ed0, data_10486d38, data_100a143c);

extern "C" bool fn_023c43e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
