#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_020efa3c(void* object, unsigned flags);

extern "C" void fn_020ef270(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020efa3c, 0, 0>(object, release_flags);
}

extern "C" void fn_020ef3b4(void*);

extern "C" void fn_020f0054(void*);

namespace {
struct Vtable50Holder {
    char unknown_0[0x50];
    void* const* vtable_50;
};
} // namespace

extern "C" void fn_020ef50c(void* object) {
    fn_020f0054(object);
    fn_020ef3b4(object);
    (reinterpret_cast<int (*)(void*)>(static_cast<Vtable50Holder*>(object)->vtable_50[19]))(
        static_cast<char*>(object) + 0x48);
}

extern "C" bool fn_020ef720(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ef72c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ef738(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020ef744(void* p) { return false; }

extern "C" bool fn_020ef74c(void* p) { return false; }

extern "C" bool fn_020ef754(void* p) { return true; }

extern "C" bool fn_020ef75c(void* p) { return false; }

extern "C" bool fn_020ef764(void* p) { return false; }

extern "C" bool fn_020ef76c(void* p) { return true; }

extern "C" void* fn_020ef778(void*, void*) { return 0; }

extern "C" int fn_020ef780(const void*) { return 0; }

extern "C" bool fn_020ef788(void* p) { return true; }

extern "C" void* fn_020ef790(const void*) { return 0; }

extern "C" bool fn_020ef798(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ef7ac(void*) {}

extern "C" void* fn_020ef7b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ef7b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487724, data_10487728, data_1001def4, Pointer,
                            data_10487708, data_1048770c, data_1001dee4, Pointer, data_10485ed4,
                            data_10486d3c, data_1001ded4, Pointer, data_10485ed0, data_10486d38,
                            data_1001dec4);

extern "C" bool fn_020ef7c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
