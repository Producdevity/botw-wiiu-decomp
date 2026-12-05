#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cc2a14(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02cc2a68(void* p) { return true; }

extern "C" void fn_02cc7b58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02cc7b6c(const SafeString* self, const SafeString* other) {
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

extern "C" void* fn_02cc7c54(void* p, unsigned i) {
    char* base = *(char**)((char*)p + 4);
    if (i < *(unsigned*)((char*)p + 0))
        base += i * 4;
    return base;
}

extern "C" float fn_02cc7c88(float value) { return value * value; }

extern "C" float fn_02cc7c90(float x, float y) { return y < x ? x : y; }

// Observed behavior: select float by ordered less-than comparison. Original types and names are
// unknown.
extern "C" float fn_02cc7c9c(float left, float right) { return left < right ? left : right; }

extern "C" float data_101d684c;

extern "C" float fn_02cc7ca8(float x) { return x * data_101d684c; }

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02cc7d60(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02cc7d70(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

extern "C" bool fn_02cc7da4(void* object, int value) {
    unsigned char* field = (unsigned char*)((char*)object + 0);
    int bits = *field & value;
    return bits != 0;
}

// Observed behavior: read a 32-bit word. Original type and symbol names are unknown.
extern "C" unsigned fn_02cc7db8(const unsigned* value) { return *value; }

extern "C" bool fn_02cc7e28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02cc7e6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cc7e78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cc7e84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02cc7e90(void* p) { return false; }

extern "C" bool fn_02cc7e98(void* p) { return false; }

extern "C" bool fn_02cc7ea0(void* p) { return true; }

extern "C" bool fn_02cc7ea8(void* p) { return false; }

extern "C" bool fn_02cc7eb0(void* p) { return false; }

extern "C" bool fn_02cc7eb8(void* p) { return true; }

extern "C" void* fn_02cc7ec4(void*, void*) { return 0; }

extern "C" int fn_02cc7ecc(const void*) { return 0; }

extern "C" bool fn_02cc7ed4(void* p) { return true; }

extern "C" void* fn_02cc7edc(const void*) { return 0; }

extern "C" bool fn_02cc7ee4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cc7ef8(void*) {}

extern "C" void* fn_02cc7efc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cc8094(void*, const void*) { return true; }

extern "C" void* fn_02cc809c(void* p) { return (char*)p + 604; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ffe8, data_10491088, data_101d6708, Token,
                            data_10485ed4, data_10486d3c, data_101d66f8, Token, data_10485ed0,
                            data_10486d38, data_101d66e8);

extern "C" bool fn_02cc86d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned char* fn_02cc89e4(unsigned char* base, unsigned index) {
    if (index < 5) {
        return base + index * 4;
    }
    return base;
}
