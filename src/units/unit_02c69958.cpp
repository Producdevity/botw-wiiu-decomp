#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_101c995c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c698d0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101c995c;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

typedef unsigned* (*Getter)(void*);

extern "C" bool fn_02c69910(void* self, void* object) {
    return *((Getter)(*(void* const* const*)object)[9])(object) == 125829125u;
}

extern "C" bool fn_02c69b80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c69b8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c69b98(void* p) { return false; }

extern "C" bool fn_02c69ba0(void* p) { return false; }

extern "C" bool fn_02c69ba8(void* p) { return true; }

extern "C" bool fn_02c69bb0(void* p) { return true; }

extern "C" bool fn_02c69bb8(void* p) { return false; }

extern "C" bool fn_02c69bc0(void* p) { return true; }

extern "C" void* fn_02c69bcc(void*, void*) { return 0; }

extern "C" int fn_02c69bd4(const void*) { return 0; }

extern "C" bool fn_02c69bdc(void* p) { return true; }

extern "C" void* fn_02c69be4(const void*) { return 0; }

extern "C" bool fn_02c69bec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c69c00(void*) {}

extern "C" void* fn_02c69c04(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c69c0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe7c, data_10490ef0, data_101c9904, Pointer,
                            data_1048999c, data_104899a0, data_101c98f4, Pointer, data_10487130,
                            data_10487158, data_101c98b4, Token, data_10485ed4, data_10486d3c,
                            data_101c98a4, Token, data_10485ed0, data_10486d38, data_101c9894);

extern "C" bool fn_02c69c14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
