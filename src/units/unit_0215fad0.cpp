#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0211ba28(void*, const void*);

extern "C" unsigned char data_100319c8[];

extern "C" void* fn_0215f9a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(212);
        if (!storage)
            return storage;
    }
    fn_0211ba28(storage, arg);
    *(const void**)((char*)storage + 12) = data_100319c8;
    return storage;
}

extern "C" void fn_0211bb00(void* object, unsigned flags);

extern "C" void fn_0215fa04(void* object, unsigned flags) {
    teardown::destroy<fn_0211bb00, 0, 0>(object, flags);
}

extern "C" bool fn_0215fb24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0215fb30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0215fb3c(void*) { return false; }

extern "C" bool fn_0215fb44(void*) { return false; }

extern "C" bool fn_0215fb4c(void* p) { return true; }

extern "C" bool fn_0215fb54(void* p) { return false; }

extern "C" bool fn_0215fb5c(void* p) { return false; }

extern "C" bool fn_0215fb64(void*) { return true; }

extern "C" void fn_0215fb6c(void*) {}

extern "C" void* fn_0215fb70(void*, void*) { return 0; }

extern "C" int fn_0215fb78(const void*) { return 0; }

extern "C" bool fn_0215fb80(void*, void*, void*) { return true; }

extern "C" void* fn_0215fb88(const void*) { return 0; }

extern "C" bool fn_0215fb90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0215fba4(void*) {}

extern "C" void* fn_0215fba8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0215fbb0(void*, const void*) { return true; }

extern "C" unsigned fn_0215fbb8(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487ec8, data_10487ecc, data_100319b0, Pointer,
                            data_1048710c, data_10487110, data_100319a0, Pointer, data_10487104,
                            data_10487108, data_10031990, Token, data_10485ed4, data_10486d3c,
                            data_10031980, Token, data_10485ed0, data_10486d38, data_10031970);

extern "C" bool fn_0215fbc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
