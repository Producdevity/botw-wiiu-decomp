#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1001ba3c[];

extern "C" void fn_0327fc84(void* object, unsigned flags);

extern "C" void fn_020dcc70(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 24) =
            data_1001ba3c;
        fn_0327fc84(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_020dcf08(void* object) {
    *(int*)((char*)object + 132) = *(int*)(*(char**)((char*)object + 136));
}

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" unsigned char data_1001b8e4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_020dcfc0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1001b8e4;
    }
    fn_030e9ff4(self, (char*)self + 136, &key);
}

extern "C" unsigned data_1049e55c;

extern "C" float data_1049e560;

extern "C" float data_1049e564;

extern "C" unsigned data_1049e568;

extern "C" const float data_1001b8fc;

extern "C" const float data_1001b900;

extern "C" void fn_020dd230() {
    data_1049e55c = 0;
    data_1049e560 = data_1001b8fc;
    data_1049e564 = data_1001b900;
    data_1049e568 = 0x8004efu;
}

extern "C" void* fn_020dd270(void* p) { return (char*)p + 44; }

extern "C" bool fn_020dd278(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020dd284(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020dd290(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020dd29c(void* p) { return false; }

extern "C" bool fn_020dd2a4(void* p) { return false; }

extern "C" bool fn_020dd2ac(void* p) { return true; }

extern "C" bool fn_020dd2b8(void* p) { return false; }

extern "C" bool fn_020dd2c0(void* p) { return true; }

extern "C" void* fn_020dd2cc(void*, void*) { return 0; }

extern "C" int fn_020dd2d4(const void*) { return 0; }

extern "C" bool fn_020dd2dc(void* p) { return true; }

extern "C" void* fn_020dd2e4(const void*) { return 0; }

extern "C" bool fn_020dd2ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020dd300(void*) {}

extern "C" void* fn_020dd304(const void*, unsigned int) { return 0; }

extern "C" bool fn_020dd30c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487624, data_10487628, data_1001b894, Pointer,
                            data_10487614, data_10487618, data_1001b884, Pointer, data_10486d78,
                            data_10486e2c, data_1001b874, Token, data_10485ed4, data_10486d3c,
                            data_1001b864, Token, data_10485ed0, data_10486d38, data_1001b854);

extern "C" bool fn_020dd398(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
