#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_02289ccc(int value, void* object) {
    return *(unsigned char*)((char*)object + 440);
}

extern "C" bool fn_02294918(const SafeString* self, const SafeString* other) {
    safe_string_assure_termination(self);
    if (safe_string_cstr(self) == safe_string_cstr(other))
        return true;
    for (int i = 0; i <= 0x80000; i++) {
        if (self->string[i] != other->string[i])
            return false;
        if (self->string[i] == (char)data_10263a00[0])
            return true;
    }
    return false;
}

extern "C" void* fn_02294a00(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" int fn_02294a1c(int left, int right) {
    if (left > right)
        left = right;
    return left;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02294a50(const unsigned* value) { return *value; }

extern "C" bool fn_02294a58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02294a64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02294a70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02294a7c(void* p) { return false; }

extern "C" bool fn_02294a84(void* p) { return false; }

extern "C" bool fn_02294a8c(void* p) { return true; }

extern "C" bool fn_02294a94(void* p) { return false; }

extern "C" bool fn_02294a9c(void* p) { return false; }

extern "C" bool fn_02294aa4(void* p) { return true; }

extern "C" void* fn_02294ab0(void*, void*) { return 0; }

extern "C" int fn_02294ab8(const void*) { return 0; }

extern "C" bool fn_02294ac0(void* p) { return true; }

extern "C" void* fn_02294ac8(const void*) { return 0; }

extern "C" bool fn_02294ad0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02294ae4(void*) {}

extern "C" void* fn_02294ae8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02294af0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489480, data_1048947c, data_1006cd34, Token,
                            data_10485ed4, data_10486d3c, data_1006cd24, Token, data_10485ed0,
                            data_10486d38, data_1006cd14);

extern "C" bool fn_022951f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
