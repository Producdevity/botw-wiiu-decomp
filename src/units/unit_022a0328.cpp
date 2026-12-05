#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_0229ff1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229ff28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229ff34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229ff40(void* p) { return false; }

extern "C" bool fn_0229ff48(void* p) { return false; }

extern "C" bool fn_0229ff50(void* p) { return true; }

extern "C" bool fn_0229ff58(void* p) { return false; }

extern "C" bool fn_0229ff60(void* p) { return false; }

extern "C" bool fn_0229ff68(void* p) { return true; }

extern "C" void* fn_0229ff74(void*, void*) { return 0; }

extern "C" int fn_0229ff7c(const void*) { return 0; }

extern "C" bool fn_0229ff84(void* p) { return true; }

extern "C" void* fn_0229ff8c(const void*) { return 0; }

extern "C" bool fn_0229ff94(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229ffa8(void*) {}

extern "C" void* fn_0229ffac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229ffb4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487930, data_1048792c, data_10070020, Pointer,
                            data_10487928, data_10487924, data_10070010, Pointer, data_10487920,
                            data_1048791c, data_10070000, Token, data_10485ed4, data_10486d3c,
                            data_1006fff0, Token, data_10485ed0, data_10486d38, data_1006ffe0);

extern "C" bool fn_0229ffbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_022316e4(void* object, unsigned flags);

extern "C" void fn_022a00fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022316e4, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02231678(void*, const void*);

extern "C" unsigned char data_100701d0[];

extern "C" void* fn_022a0150(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02231678(storage, a);
    *(const void**)((char*)storage + 12) = data_100701d0;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" bool fn_022a037c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022a0388(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022a0394(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022a03a0(void* p) { return false; }

extern "C" bool fn_022a03a8(void* p) { return false; }

extern "C" bool fn_022a03b0(void* p) { return true; }

extern "C" bool fn_022a03b8(void* p) { return false; }

extern "C" bool fn_022a03c0(void* p) { return false; }

extern "C" bool fn_022a03c8(void* p) { return true; }

extern "C" void* fn_022a03d4(void*, void*) { return 0; }

extern "C" int fn_022a03dc(const void*) { return 0; }

extern "C" bool fn_022a03e4(void* p) { return true; }

extern "C" void* fn_022a03ec(const void*) { return 0; }

extern "C" bool fn_022a03f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022a0408(void*) {}

extern "C" void* fn_022a040c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022a0414(void*, const void*) { return true; }
