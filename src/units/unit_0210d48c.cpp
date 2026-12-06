#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0210c1c4(void*, const void*);

extern "C" unsigned char data_100230d0[];

extern "C" void* fn_0210be88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(192);
        if (!storage)
            return storage;
    }
    fn_0210c1c4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100230d0;
    return storage;
}

extern "C" void fn_0210c344(void* object, unsigned flags);

extern "C" void fn_0210beec(void* object, unsigned flags) {
    teardown::destroy<fn_0210c344, 0, 0>(object, flags);
}

extern "C" bool fn_0210bf60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210bf6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210bf78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210bf84(void*) { return false; }

extern "C" bool fn_0210bf8c(void*) { return false; }

extern "C" bool fn_0210bf94(void* p) { return true; }

extern "C" bool fn_0210bf9c(void* p) { return false; }

extern "C" bool fn_0210bfa4(void* p) { return false; }

extern "C" bool fn_0210bfac(void*) { return true; }

extern "C" void fn_0210bfb4(void*) {}

extern "C" void* fn_0210bfb8(void*, void*) { return 0; }

extern "C" int fn_0210bfc0(const void*) { return 0; }

extern "C" bool fn_0210bfc8(void*, void*, void*) { return true; }

extern "C" void* fn_0210bfd0(const void*) { return 0; }

extern "C" bool fn_0210bfd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210bfec(void*) {}

extern "C" void* fn_0210bff0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210bff8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0210c000, Token, data_104878ec, data_104878f0,
                            data_100230b0, Token, data_104878e4, data_104878e8, data_100230a0,
                            Pointer, data_104878a8, data_104878a4, data_10023090, Token,
                            data_104877a8, data_104877a4, data_10023080, Token, data_104877a0,
                            data_1048779c, data_10023070, Pointer, data_10485ed4, data_10486d3c,
                            data_10023060, Token, data_10485ed0, data_10486d38, data_10023050);

extern "C" bool fn_0210c000(const void*, const RuntimeTag* other) {
    return RuntimeType_0210c000::isDerivedFrom(other);
}

extern "C" void fn_020f4538(void* object, unsigned flags);

extern "C" void fn_0210c344(void* object, unsigned flags) {
    teardown::destroy<fn_020f4538, 0, 0>(object, flags);
}

typedef float f32;

extern "C" void fn_0210daa0(void*);

extern "C" void fn_02b74344(float);

extern "C" void* fn_037966a8(void*);

extern "C" f32 data_1002328c;

namespace {
struct OwnerValueGate {
    void* owner;
    char unknown_4[0x7C];
    f32* value;
};
} // namespace

extern "C" void fn_0210c518(void* object) {
    fn_0210daa0(object);
    if (*static_cast<OwnerValueGate*>(object)->value < data_1002328c &&
        fn_037966a8(static_cast<OwnerValueGate*>(object)->owner) != 0) {
        fn_02b74344(*static_cast<OwnerValueGate*>(object)->value);
    }
}

extern "C" bool fn_0210d4e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210d4ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210d4f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210d504(void* p) { return false; }

extern "C" bool fn_0210d50c(void* p) { return false; }

extern "C" bool fn_0210d514(void* p) { return true; }

extern "C" bool fn_0210d51c(void* p) { return false; }

extern "C" bool fn_0210d524(void* p) { return false; }

extern "C" bool fn_0210d52c(void* p) { return true; }

extern "C" void* fn_0210d538(void*, void*) { return 0; }

extern "C" int fn_0210d540(const void*) { return 0; }

extern "C" bool fn_0210d548(void* p) { return true; }

extern "C" void* fn_0210d550(const void*) { return 0; }

extern "C" bool fn_0210d558(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210d56c(void*) {}

extern "C" void* fn_0210d570(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210d578(void*, const void*) { return true; }
