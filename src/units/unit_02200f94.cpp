#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10051924[];

extern "C" unsigned char data_10051930[];

extern "C" unsigned char data_10051940[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02200044(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_02200e84(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_02200044(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10051924;
            fn_030e9be0(self, (char*)self + 72, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10051930;
        }
        fn_030e9d18(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10051924;
        key.string = (const char*)data_10051940;
    }
    fn_030e9d18(self, (char*)self + 80, &key);
}

extern "C" bool fn_02200fe8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02200ff4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02201000(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220100c(void* p) { return false; }

extern "C" bool fn_02201014(void* p) { return false; }

extern "C" bool fn_0220101c(void* p) { return true; }

extern "C" bool fn_02201024(void* p) { return false; }

extern "C" bool fn_0220102c(void* p) { return false; }

extern "C" bool fn_02201034(void* p) { return true; }

extern "C" void* fn_02201040(void*, void*) { return 0; }

extern "C" int fn_02201048(const void*) { return 0; }

extern "C" bool fn_02201050(void* p) { return true; }

extern "C" void* fn_02201058(const void*) { return 0; }

extern "C" bool fn_02201060(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02201074(void*) {}

extern "C" void* fn_02201078(const void*, unsigned int) { return 0; }

extern "C" bool fn_02201080(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a7c, data_10488a80, data_100518c4, Pointer,
                            data_104888cc, data_104888d0, data_100518b4, Pointer, data_10485ed4,
                            data_10486d3c, data_10051894, Pointer, data_10485ed0, data_10486d38,
                            data_10051884);

extern "C" bool fn_02201088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
