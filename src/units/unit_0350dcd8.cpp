#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef signed char s8;

extern "C" void fn_0327eecc(void*);

extern "C" int fn_03580de8(void*);

namespace {
struct Target {
    char unknown_0[0x270];
    s8 flag;
};
struct TargetFlagSetTarget {
    char unknown_0[0x74];
    Target* target;
};
} // namespace

extern "C" void fn_0350db90(void* object) {
    fn_0327eecc(object);
    if (fn_03580de8(static_cast<TargetFlagSetTarget*>(object)->target) == 0) {
        static_cast<TargetFlagSetTarget*>(object)->target->flag = 1;
    }
}

extern "C" void fn_0350dc54(void* object) {
    *(unsigned char*)(*(char**)((char*)object + 116) + 624) = 0;
}

extern "C" unsigned char data_102d3b98[];

extern "C" unsigned char data_102d3ba8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea03c(void*, void*, void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_0350dc64(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d3b98;
        fn_030ea03c(self, (char*)self + 28, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d3ba8;
    }
    fn_030ea0cc(self, (char*)self + 32, &key);
}

extern "C" void* fn_0350dd58(void* p) { return (char*)p + 36; }

extern "C" bool fn_0350dd60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350dd6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350dd78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0350dd84(void* p) { return false; }

extern "C" bool fn_0350dd8c(void* p) { return false; }

extern "C" bool fn_0350dd94(void* p) { return true; }

extern "C" bool fn_0350dd9c(void* p) { return false; }

extern "C" bool fn_0350dda4(void* p) { return true; }

extern "C" void* fn_0350ddb0(void*, void*) { return 0; }

extern "C" int fn_0350ddb8(const void*) { return 0; }

extern "C" bool fn_0350ddc0(void* p) { return true; }

extern "C" void* fn_0350ddc8(const void*) { return 0; }

extern "C" bool fn_0350ddd0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0350dde4(void*) {}

extern "C" void* fn_0350dde8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0350ddf0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486d7c, data_104940d8, data_102d3b78, Pointer,
                            data_10486d78, data_10486e2c, data_102d3b68, Pointer, data_10485ed4,
                            data_10486d3c, data_102d3b58, Pointer, data_10485ed0, data_10486d38,
                            data_102d3b48);

extern "C" bool fn_0350de00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
