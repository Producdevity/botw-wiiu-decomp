#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0241d048(void*, const void*);

extern "C" unsigned char data_100afce4[];

extern "C" void* fn_0241d9e8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0241d048(storage, a);
    *(const void**)((char*)storage + 12) = data_100afce4;
    *(unsigned*)((char*)storage + 88) = 0;
    return storage;
}

extern "C" void fn_0241d100(void* object, unsigned flags);

extern "C" void fn_0241da54(void* object, unsigned flags) {
    teardown::destroy<fn_0241d100, 0, 0>(object, flags);
}

extern "C" bool fn_0241dec4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0241df08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241df14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241df20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241df2c(void*) { return false; }

extern "C" bool fn_0241df34(void*) { return false; }

extern "C" bool fn_0241df3c(void* p) { return true; }

extern "C" bool fn_0241df44(void* p) { return false; }

extern "C" bool fn_0241df4c(void* p) { return false; }

extern "C" bool fn_0241df54(void*) { return true; }

extern "C" void fn_0241df5c(void*) {}

extern "C" void* fn_0241df60(void*, void*) { return 0; }

extern "C" int fn_0241df68(const void*) { return 0; }

extern "C" bool fn_0241df70(void*, void*, void*) { return true; }

extern "C" void* fn_0241df78(const void*) { return 0; }

extern "C" bool fn_0241df80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241df94(void*) {}

extern "C" void* fn_0241df98(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241e130(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048aba0, data_1048ab9c, data_100afcb0, Pointer,
                            data_1048ab98, data_1048ab94, data_100afca0, Pointer, data_10485ed4,
                            data_10486d3c, data_100afc90, Pointer, data_10485ed0, data_10486d38,
                            data_100afc80);

extern "C" bool fn_0241e138(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
