#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0233e80c(void* p) { return (char*)p + 16; }

extern "C" bool fn_0233e814(void* p) { return false; }

extern "C" bool fn_0233e81c(void* p) { return false; }

extern "C" void* fn_0233e82c(void* p) { return (char*)p + 16; }

extern "C" void* fn_0233e834(void* p) { return (char*)p + 16; }

extern "C" void* fn_0233e83c(void* p) { return (char*)p + 16; }

extern "C" void* fn_0233e844(void* p) { return (char*)p + 16; }

extern "C" bool fn_0233e84c(void* p) { return false; }

extern "C" void fn_02103b74(void* object, unsigned flags);

extern "C" void fn_0233e9bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02103b74, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104b9ac0;

extern "C" float data_104b9ac4;

extern "C" float data_104b9ac8;

extern "C" unsigned data_104b9acc;

extern "C" const float data_10089020;

extern "C" const float data_10089024;

extern "C" void fn_0233f58c() {
    data_104b9ac0 = 0;
    data_104b9ac4 = data_10089020;
    data_104b9ac8 = data_10089024;
    data_104b9acc = 0x8004efu;
}

extern "C" bool fn_0233f5cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233f5d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233f5e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233f5f0(void* p) { return false; }

extern "C" bool fn_0233f5f8(void* p) { return false; }

extern "C" bool fn_0233f600(void* p) { return true; }

extern "C" bool fn_0233f608(void* p) { return false; }

extern "C" bool fn_0233f610(void* p) { return false; }

extern "C" bool fn_0233f618(void* p) { return true; }

extern "C" void* fn_0233f624(void*, void*) { return 0; }

extern "C" int fn_0233f62c(const void*) { return 0; }

extern "C" bool fn_0233f634(void* p) { return true; }

extern "C" void* fn_0233f63c(const void*) { return 0; }

extern "C" bool fn_0233f644(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233f658(void*) {}

extern "C" void* fn_0233f65c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233f664(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489f04, data_10489f08, data_10088f90, Pointer,
                            data_10487868, data_10487864, data_10088f80, Pointer, data_1048784c,
                            data_10487850, data_10088f70, Token, data_10485ed4, data_10486d3c,
                            data_10088f60, Token, data_10485ed0, data_10486d38, data_10088f50);

extern "C" bool fn_0233f66c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
