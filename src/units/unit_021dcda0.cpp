#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0327ee50(void*, const void*);

extern "C" unsigned char data_1004944c[];

extern "C" unsigned char data_10049554[];

extern "C" void* fn_021dcd18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0327ee50(storage, a);
    *(const void**)((char*)storage + 12) = data_1004944c;
    *(const void**)((char*)storage + 24) = data_10049554;
    return storage;
}

extern "C" bool fn_021dcd88(void*, void*) { return true; }

extern "C" void fn_021dcd98(void*) {}

extern "C" bool fn_021dcfc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021dcfd4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021dcfe0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021dcfec(void*) { return false; }

extern "C" bool fn_021dcff4(void*) { return false; }

extern "C" bool fn_021dcffc(void* p) { return true; }

extern "C" bool fn_021dd004(void* p) { return false; }

extern "C" bool fn_021dd00c(void*) { return true; }

extern "C" void fn_021dd014(void*) {}

extern "C" void* fn_021dd018(void*, void*) { return 0; }

extern "C" int fn_021dd020(const void*) { return 0; }

extern "C" bool fn_021dd028(void*, void*, void*) { return true; }

extern "C" void* fn_021dd030(const void*) { return 0; }

extern "C" bool fn_021dd038(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021dd04c(void*) {}

extern "C" void* fn_021dd050(const void*, unsigned int) { return 0; }

extern "C" bool fn_021dd058(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048871c, data_10488720, data_10049428, Pointer,
                            data_10486d78, data_10486e2c, data_10049418, Pointer, data_10485ed4,
                            data_10486d3c, data_10049408, Pointer, data_10485ed0, data_10486d38,
                            data_100493f8);

extern "C" bool fn_021dd070(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
