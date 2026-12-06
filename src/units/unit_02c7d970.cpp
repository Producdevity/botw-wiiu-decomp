#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cc8b0[];

extern "C" void* fn_02c7cbdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cc8b0;
    return storage;
}

namespace {
struct OwnerModeContext {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344a898(void*, void*);

extern "C" void fn_02c7d934(void* context) {
    void* state = fn_037966a8(static_cast<OwnerModeContext*>(context)->owner);
    if (state) {
        unsigned mode = 1;
        fn_0344a898(state, &mode);
    }
}

extern "C" bool fn_02c7db98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c7dba4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c7dbb0(void*) { return false; }

extern "C" bool fn_02c7dbb8(void*) { return false; }

extern "C" bool fn_02c7dbc0(void* p) { return true; }

extern "C" bool fn_02c7dbc8(void*, void*) { return true; }

extern "C" bool fn_02c7dbd4(void* p) { return false; }

extern "C" bool fn_02c7dbdc(void* p) { return false; }

extern "C" bool fn_02c7dbe4(void*) { return true; }

extern "C" void fn_02c7dbec(void*) {}

extern "C" void* fn_02c7dbf0(void*, void*) { return 0; }

extern "C" int fn_02c7dbf8(const void*) { return 0; }

extern "C" bool fn_02c7dc00(void*, void*, void*) { return true; }

extern "C" void* fn_02c7dc08(const void*) { return 0; }

extern "C" bool fn_02c7dc10(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c7dc24(void*) {}

extern "C" void* fn_02c7dc28(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c7dc30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fec0, data_10490f64, data_101cc7fc, Pointer,
                            data_1048999c, data_104899a0, data_101cc7ec, Pointer, data_10487130,
                            data_10487158, data_101cc7cc, Token, data_10485ed4, data_10486d3c,
                            data_101cc7bc, Token, data_10485ed0, data_10486d38, data_101cc7ac);

extern "C" bool fn_02c7dc38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
