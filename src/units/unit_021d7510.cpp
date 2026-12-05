#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021d6acc(void*, const void*);

extern "C" unsigned char data_10047ae4[];

extern "C" void* fn_021d73f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_021d6acc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10047ae4;
    return storage;
}

extern "C" void fn_021d6ba8(void* object, unsigned flags);

extern "C" void fn_021d7458(void* object, unsigned flags) {
    teardown::destroy<fn_021d6ba8, 0, 0>(object, flags);
}

extern "C" bool fn_021d7564(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d7570(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d757c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d7588(void*) { return false; }

extern "C" bool fn_021d7590(void*) { return false; }

extern "C" bool fn_021d7598(void* p) { return true; }

extern "C" bool fn_021d75a0(void* p) { return false; }

extern "C" bool fn_021d75a8(void* p) { return false; }

extern "C" bool fn_021d75b0(void*) { return true; }

extern "C" void fn_021d75b8(void*) {}

extern "C" void* fn_021d75bc(void*, void*) { return 0; }

extern "C" int fn_021d75c4(const void*) { return 0; }

extern "C" bool fn_021d75cc(void*, void*, void*) { return true; }

extern "C" void* fn_021d75d4(const void*) { return 0; }

extern "C" bool fn_021d75dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d75f0(void*) {}

extern "C" void* fn_021d75f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d75fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104886a4, data_104886a8, data_10047abc, Pointer,
                            data_1048869c, data_104886a0, data_10047aac, Pointer, data_10488680,
                            data_1048867c, data_10047a9c, Token, data_10485ed4, data_10486d3c,
                            data_10047a8c, Token, data_10485ed0, data_10486d38, data_10047a7c);

extern "C" bool fn_021d760c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
