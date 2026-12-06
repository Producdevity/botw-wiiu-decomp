#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" float fn_0242b2e4(void* p) { return *(float*)((char*)p + 80); }

typedef float f32;

extern "C" void fn_02362a54(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_0379241c(void*, float);

extern "C" f32 data_100b2ad0;

extern "C" f32 data_100b2ae0;

namespace {
struct FloatValueTarget {
    char unknown_0[0x68];
    f32 value;
};
} // namespace

extern "C" void fn_0242b3f8(void* object) {
    fn_02362a54(object);
    fn_0379241c(&static_cast<FloatValueTarget*>(object)->value, data_100b2ae0);
    if (static_cast<FloatValueTarget*>(object)->value < data_100b2ad0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_100b2ae4[];

extern "C" unsigned char data_100b2aec[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02362a5c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0242b454(void* self) {
    SafeString key;
    if (true) {
        fn_02362a5c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b2ae4;
        fn_030e9b44(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b2aec;
    }
    fn_030e9b44(self, (char*)self + 100, &key);
}

extern "C" bool fn_0242b4d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242b4dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242b4e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242b4f4(void*) { return false; }

extern "C" bool fn_0242b4fc(void*) { return false; }

extern "C" bool fn_0242b504(void* p) { return true; }

extern "C" bool fn_0242b50c(void* p) { return false; }

extern "C" bool fn_0242b514(void* p) { return false; }

extern "C" bool fn_0242b51c(void*) { return true; }

extern "C" void fn_0242b524(void*) {}

extern "C" void* fn_0242b528(void*, void*) { return 0; }

extern "C" int fn_0242b530(const void*) { return 0; }

extern "C" bool fn_0242b538(void*, void*, void*) { return true; }

extern "C" void* fn_0242b540(const void*) { return 0; }

extern "C" bool fn_0242b548(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242b55c(void*) {}

extern "C" void* fn_0242b560(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242b568(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048aca4, data_1048aca8, data_100b2ac0, Pointer,
                            data_1048a114, data_1048a118, data_100b2ab0, Pointer, data_1048a100,
                            data_1048a0fc, data_100b2aa0, Token, data_10485ed4, data_10486d3c,
                            data_100b2a90, Token, data_10485ed0, data_10486d38, data_100b2a80);

extern "C" bool fn_0242b570(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_023629f8(void* object, unsigned flags);

extern "C" void fn_0242b6b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023629f8, 0, 0>(object, release_flags);
}
