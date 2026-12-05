#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02202a44(void*, const void*);

extern "C" unsigned char data_10050fac[];

extern "C" void* fn_021fdfc8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02202a44(storage, a);
    *(const void**)((char*)storage + 12) = data_10050fac;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_02202aa8(void* object, unsigned flags);

extern "C" void fn_021fe034(void* object, unsigned flags) {
    teardown::destroy<fn_02202aa8, 0, 0>(object, flags);
}

extern "C" bool fn_021fe55c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_021fe5a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fe5ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fe5b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fe5c4(void*) { return false; }

extern "C" bool fn_021fe5cc(void*) { return false; }

extern "C" bool fn_021fe5d4(void* p) { return true; }

extern "C" bool fn_021fe5dc(void* p) { return false; }

extern "C" bool fn_021fe5e4(void* p) { return false; }

extern "C" bool fn_021fe5ec(void*) { return true; }

extern "C" void fn_021fe5f4(void*) {}

extern "C" void* fn_021fe5f8(void*, void*) { return 0; }

extern "C" int fn_021fe600(const void*) { return 0; }

extern "C" bool fn_021fe608(void*, void*, void*) { return true; }

extern "C" void* fn_021fe610(const void*) { return 0; }

extern "C" bool fn_021fe618(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fe62c(void*) {}

extern "C" void* fn_021fe630(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fe7c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488a54, data_10488a58, data_10050f6c, Pointer,
                            data_10488a4c, data_10488a50, data_10050f5c, Pointer, data_10487c80,
                            data_10487c84, data_10050f4c, Token, data_10485ed4, data_10486d3c,
                            data_10050f3c, Token, data_10485ed0, data_10486d38, data_10050f2c);

extern "C" bool fn_021fe7d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
