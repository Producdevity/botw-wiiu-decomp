#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021fd248(void*, const void*);

extern "C" unsigned char data_10050b00[];

extern "C" void* fn_021fcd60(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_021fd248(storage, arg);
    *(const void**)((char*)storage + 12) = data_10050b00;
    return storage;
}

extern "C" void fn_021fd2dc(void* object, unsigned flags);

extern "C" void fn_021fcdc4(void* object, unsigned flags) {
    teardown::destroy<fn_021fd2dc, 0, 0>(object, flags);
}

extern "C" bool fn_021fd0ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fd0b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fd0c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fd0d0(void*) { return false; }

extern "C" bool fn_021fd0d8(void*) { return false; }

extern "C" bool fn_021fd0e0(void* p) { return true; }

extern "C" bool fn_021fd0e8(void* p) { return false; }

extern "C" bool fn_021fd0f0(void* p) { return false; }

extern "C" bool fn_021fd0f8(void*) { return true; }

extern "C" void fn_021fd100(void*) {}

extern "C" void* fn_021fd104(void*, void*) { return 0; }

extern "C" int fn_021fd10c(const void*) { return 0; }

extern "C" bool fn_021fd114(void*, void*, void*) { return true; }

extern "C" void* fn_021fd11c(const void*) { return 0; }

extern "C" bool fn_021fd124(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fd138(void*) {}

extern "C" void* fn_021fd13c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fd144(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a3c, data_10488a40, data_10050adc, Pointer,
                            data_10488a34, data_10488a38, data_10050acc, Pointer, data_10485ed4,
                            data_10486d3c, data_10050abc, Pointer, data_10485ed0, data_10486d38,
                            data_10050aac);

extern "C" bool fn_021fd14c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
