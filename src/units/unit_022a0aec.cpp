#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02361b1c(void*, const void*);

extern "C" void fn_02b614e0(void*);

extern "C" unsigned char data_100704f4[];

extern "C" void* fn_022a0950(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(184);
        if (!storage)
            return storage;
    }
    fn_02361b1c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100704f4;
    fn_02b614e0((char*)storage + 176);
    return storage;
}

extern "C" void fn_02361c10(void*, void*);

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

namespace {
struct SingleBlockOwner {
    char unknown_0[0xB0];
    char block_b0[1];
};
} // namespace

extern "C" void fn_022a09bc(void* object, unsigned int flags) {
    if (object != 0) {
        fn_02b61568(static_cast<SingleBlockOwner*>(object)->block_b0, 2U);
        fn_02361c10(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_022a0b40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a0b4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a0b58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a0b64(void* p) { return false; }

extern "C" bool fn_022a0b6c(void* p) { return false; }

extern "C" bool fn_022a0b74(void* p) { return true; }

extern "C" bool fn_022a0b7c(void* p) { return false; }

extern "C" bool fn_022a0b84(void* p) { return false; }

extern "C" bool fn_022a0b8c(void* p) { return true; }

extern "C" void* fn_022a0b98(void*, void*) { return 0; }

extern "C" int fn_022a0ba0(const void*) { return 0; }

extern "C" bool fn_022a0ba8(void* p) { return true; }

extern "C" void* fn_022a0bb0(const void*) { return 0; }

extern "C" bool fn_022a0bb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a0bcc(void*) {}

extern "C" void* fn_022a0bd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a0bd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104895e8, data_104895ec, data_100704dc, Pointer,
                            data_104895e0, data_104895e4, data_100704cc, Pointer, data_10485ed4,
                            data_10486d3c, data_100704bc, Pointer, data_10485ed0, data_10486d38,
                            data_100704ac);

extern "C" bool fn_022a0be8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
