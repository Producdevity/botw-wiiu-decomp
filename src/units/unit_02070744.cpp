#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_020706f0(void*) { return true; }

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" unsigned char data_1000bcc4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02070704(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000bcc4;
    }
    fn_030e9fac(self, (char*)self + 28, &key);
}

extern "C" bool fn_02070798(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020707a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020707b0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020707bc(void*) { return false; }

extern "C" bool fn_020707c4(void*) { return false; }

extern "C" bool fn_020707cc(void*) { return true; }

extern "C" bool fn_020707d4(void*) { return false; }

extern "C" bool fn_020707dc(void*) { return true; }

extern "C" void* fn_020707e8(void*, void*) { return 0; }

extern "C" int fn_020707f0(const void*) { return 0; }

extern "C" bool fn_020707f8(void*) { return true; }

extern "C" void* fn_02070800(const void*) { return 0; }

extern "C" bool fn_02070808(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207081c(void*) {}

extern "C" void* fn_02070820(const void*, unsigned int) { return 0; }

extern "C" bool fn_02070828(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486e34, data_10486e38, data_1000bca4, Pointer,
                            data_10486d78, data_10486e2c, data_1000bc94, Pointer, data_10485ed4,
                            data_10486d3c, data_1000bc84, Pointer, data_10485ed0, data_10486d38,
                            data_1000bc74);

extern "C" bool fn_02070840(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
