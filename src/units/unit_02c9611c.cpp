#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c9583c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c95890(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d036c[];

extern "C" void* fn_02c9589c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d036c;
    return storage;
}

namespace {
struct OwnerModeContext {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344a898(void*, void*);

extern "C" void fn_02c960e0(void* context) {
    void* state = fn_037966a8(static_cast<OwnerModeContext*>(context)->owner);
    if (state) {
        unsigned mode = 1;
        fn_0344a898(state, &mode);
    }
}

extern "C" bool fn_02c96344(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c96350(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c9635c(void*) { return false; }

extern "C" bool fn_02c96364(void*) { return false; }

extern "C" bool fn_02c9636c(void* p) { return true; }

extern "C" bool fn_02c96374(void*, void*) { return true; }

extern "C" bool fn_02c96380(void* p) { return false; }

extern "C" bool fn_02c96388(void* p) { return false; }

extern "C" bool fn_02c96390(void*) { return true; }

extern "C" void fn_02c96398(void*) {}

extern "C" void* fn_02c9639c(void*, void*) { return 0; }

extern "C" int fn_02c963a4(const void*) { return 0; }

extern "C" bool fn_02c963ac(void*, void*, void*) { return true; }

extern "C" void* fn_02c963b4(const void*) { return 0; }

extern "C" bool fn_02c963bc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c963d0(void*) {}

extern "C" void* fn_02c963d4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c963dc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff38, data_10490fd8, data_101d0328, Pointer,
                            data_1048999c, data_104899a0, data_101d0318, Pointer, data_10487130,
                            data_10487158, data_101d0308, Token, data_10485ed4, data_10486d3c,
                            data_101d02f8, Token, data_10485ed0, data_10486d38, data_101d02e8);

extern "C" bool fn_02c963e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
