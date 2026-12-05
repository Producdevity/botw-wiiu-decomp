#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021db02c(void*);

extern "C" int fn_02409c8c(void*);

extern "C" void fn_030ea2e0(void*);

extern "C" void fn_0240a0c8(void* object) {
    fn_021db02c(object);
    if (fn_02409c8c(object) == 0) {
        fn_030ea2e0(object);
    }
}

namespace {
struct Source {
    char padding_0[0xA4];
    int x;
    int y;
    int z;
};

struct Vec3i {
    int x;
    int y;
    int z;
};
} // namespace

extern "C" void fn_0240a1ec(void* object, void* result) {
    if (result != 0) {
        static_cast<Vec3i*>(result)->x = static_cast<Source*>(object)->x;
        static_cast<Vec3i*>(result)->y = static_cast<Source*>(object)->y;
        static_cast<Vec3i*>(result)->z = static_cast<Source*>(object)->z;
    }
}

extern "C" bool fn_0240a46c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0240a478(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0240a484(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0240a490(void* p) { return false; }

extern "C" bool fn_0240a498(void* p) { return false; }

extern "C" bool fn_0240a4a0(void* p) { return true; }

extern "C" bool fn_0240a4a8(void* p) { return false; }

extern "C" bool fn_0240a4b0(void* p) { return false; }

extern "C" bool fn_0240a4b8(void* p) { return true; }

extern "C" void* fn_0240a4c4(void*, void*) { return 0; }

extern "C" int fn_0240a4cc(const void*) { return 0; }

extern "C" bool fn_0240a4d4(void* p) { return true; }

extern "C" void* fn_0240a4dc(const void*) { return 0; }

extern "C" bool fn_0240a4e4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0240a4f8(void*) {}

extern "C" void* fn_0240a4fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0240a504(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aa48, data_1048aa4c, data_100abf70, Pointer,
                            data_104879ac, data_104879a8, data_100abf60, Pointer, data_10485ed4,
                            data_10486d3c, data_100abf50, Pointer, data_10485ed0, data_10486d38,
                            data_100abf40);

extern "C" bool fn_0240a50c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
