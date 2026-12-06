#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02216f28(void* object, unsigned flags);

extern "C" void fn_021f96b8(void* object, unsigned flags) {
    teardown::destroy<fn_02216f28, 0, 0>(object, flags);
}

namespace {
struct Follower {
    unsigned char unknown_0[0x68];
    void* target;
    unsigned char unknown_6c[4];
    float amount;
};
} // namespace

extern "C" void fn_02216fbc(void*);

extern "C" void fn_034aa718(void*, float);

extern "C" void fn_021f9b18(void* object) {
    Follower* follower = (Follower*)object;
    if (follower->target != 0) {
        fn_034aa718(follower->target, follower->amount);
    }
    fn_02216fbc(object);
}

extern "C" unsigned char data_1004fcbc[];

extern "C" unsigned char data_1004fcc8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02216ff0(void* arg0);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_021f9b5c(void* self) {
    SafeString key;
    if (true) {
        fn_02216ff0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004fcbc;
        fn_030e9b44(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004fcc8;
    }
    fn_030e9be0(self, (char*)self + 100, &key);
}

extern "C" bool fn_021f9c18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f9c24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f9c30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f9c3c(void* p) { return false; }

extern "C" bool fn_021f9c44(void* p) { return false; }

extern "C" bool fn_021f9c4c(void* p) { return true; }

extern "C" bool fn_021f9c54(void* p) { return false; }

extern "C" bool fn_021f9c5c(void* p) { return false; }

extern "C" bool fn_021f9c64(void* p) { return true; }

extern "C" void* fn_021f9c70(void*, void*) { return 0; }

extern "C" int fn_021f9c78(const void*) { return 0; }

extern "C" bool fn_021f9c80(void* p) { return true; }

extern "C" void* fn_021f9c88(const void*) { return 0; }

extern "C" bool fn_021f9c90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f9ca4(void*) {}

extern "C" void* fn_021f9ca8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f9cb0(void*, const void*) { return true; }

extern "C" bool fn_021f9cb8(void* p) { return true; }
