#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef unsigned char u8;

extern "C" int fn_021d0df0(void*);

namespace {
struct DisabledFlagOwner {
    char unknown_0[0x24];
    u8 disabled;
};
} // namespace

extern "C" u8 fn_0217bf1c(void* object) {
    DisabledFlagOwner* self = static_cast<DisabledFlagOwner*>(object);

    int result = 0;

    if (self->disabled == 0 && fn_021d0df0(self) != 0) {
        result = 1;
    }
    return result;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" unsigned char data_100370f0[];

extern "C" void* fn_0217bf64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023fe8ec(storage, a);
    *(const void**)((char*)storage + 12) = data_100370f0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0217bfd0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_104a57d0;

extern "C" float data_104a57d4;

extern "C" float data_104a57d8;

extern "C" unsigned data_104a57dc;

extern "C" const float data_100370e8;

extern "C" const float data_100370ec;

extern "C" void fn_0217c2e8() {
    data_104a57d0 = 0;
    data_104a57d4 = data_100370e8;
    data_104a57d8 = data_100370ec;
    data_104a57dc = 0x8004efu;
}

extern "C" bool fn_0217c328(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217c334(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217c340(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217c34c(void*) { return false; }

extern "C" bool fn_0217c354(void*) { return false; }

extern "C" bool fn_0217c35c(void* p) { return true; }

extern "C" bool fn_0217c364(void*, void*) { return true; }

extern "C" bool fn_0217c36c(void* p) { return false; }

extern "C" bool fn_0217c374(void* p) { return false; }

extern "C" bool fn_0217c37c(void*) { return true; }

extern "C" void fn_0217c384(void*) {}

extern "C" void* fn_0217c388(void*, void*) { return 0; }

extern "C" int fn_0217c390(const void*) { return 0; }

extern "C" bool fn_0217c398(void*, void*, void*) { return true; }

extern "C" void* fn_0217c3a0(const void*) { return 0; }

extern "C" bool fn_0217c3a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217c3bc(void*) {}

extern "C" void* fn_0217c3c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217c3c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104880f8, data_104880fc, data_100370b8, Pointer,
                            data_10487388, data_10487384, data_100370a8, Pointer, data_10487130,
                            data_10487158, data_10037098, Token, data_10485ed4, data_10486d3c,
                            data_10037088, Token, data_10485ed0, data_10486d38, data_10037078);

extern "C" bool fn_0217c3d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
