#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022cdd78(void* p) { return *(int*)((char*)p + 56) == 1; }

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_10076d8c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022ce058(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10076d8c;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" bool fn_022ce0ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ce0f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ce104(void* p) { return false; }

extern "C" bool fn_022ce10c(void* p) { return false; }

extern "C" bool fn_022ce114(void* p) { return true; }

extern "C" bool fn_022ce11c(void* p) { return true; }

extern "C" bool fn_022ce124(void* p) { return false; }

extern "C" bool fn_022ce12c(void* p) { return false; }

extern "C" bool fn_022ce134(void* p) { return true; }

extern "C" void* fn_022ce140(void*, void*) { return 0; }

extern "C" int fn_022ce148(const void*) { return 0; }

extern "C" bool fn_022ce150(void* p) { return true; }

extern "C" void* fn_022ce158(const void*) { return 0; }

extern "C" bool fn_022ce160(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ce174(void*) {}

extern "C" void* fn_022ce178(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ce180(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104898b4, data_104898b8, data_10076d40, Pointer,
                            data_10487130, data_10487158, data_10076d30, Pointer, data_10485ed4,
                            data_10486d3c, data_10076d20, Pointer, data_10485ed0, data_10486d38,
                            data_10076d10);

extern "C" bool fn_022ce188(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
