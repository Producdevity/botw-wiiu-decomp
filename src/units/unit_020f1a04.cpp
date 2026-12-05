#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" const float data_10549dd0[];

extern "C" void fn_020f0b94(void* p, float* q) {
    q[0] = data_10549dd0[0];
    q[1] = data_10549dd0[1];
    q[2] = data_10549dd0[2];
}

extern "C" void fn_020f0bb4(void* p, float* out) {
    const char* q = *(const char* const*)((const char*)p + 0);
    out[0] = *(const float*)(q + 516);
    out[1] = *(const float*)(q + 532);
    out[2] = *(const float*)(q + 548);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_020f1d14(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_020f1de8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_020f1dfc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020f1e08(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020f1e14(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020f1e20(void* p) { return false; }

extern "C" bool fn_020f1e28(void* p) { return false; }

extern "C" bool fn_020f1e30(void* p) { return true; }

extern "C" bool fn_020f1e38(void* p) { return false; }

extern "C" bool fn_020f1e40(void* p) { return false; }

extern "C" bool fn_020f1e48(void* p) { return true; }

extern "C" void* fn_020f1e54(void*, void*) { return 0; }

extern "C" int fn_020f1e5c(const void*) { return 0; }

extern "C" bool fn_020f1e64(void* p) { return true; }

extern "C" void* fn_020f1e6c(const void*) { return 0; }

extern "C" bool fn_020f1e74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020f1e88(void*) {}

extern "C" void* fn_020f1e8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f1e94(void*, const void*) { return true; }

extern "C" void* fn_020f1e9c(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_020f1ea4(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* second = bytes + 16;
        fn_0378da14(bytes + 28);
        fn_0378da14(second);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487734, data_10487738, data_1001e390, Token,
                            data_10485ed4, data_10486d3c, data_1001e2d8, Token, data_10485ed0,
                            data_10486d38, data_1001e2c8);

extern "C" bool fn_020f1f08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
