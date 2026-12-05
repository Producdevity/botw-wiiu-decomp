#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021ab9dc(void*, const void*);

extern "C" unsigned char data_1003f4d0[];

extern "C" void* fn_021ac490(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_021ab9dc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003f4d0;
    return storage;
}

extern "C" void fn_021aba50(void* object, unsigned flags);

extern "C" void fn_021ac4f4(void* object, unsigned flags) {
    teardown::destroy<fn_021aba50, 0, 0>(object, flags);
}

extern "C" bool fn_021ac820(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ac82c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ac838(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ac844(void*) { return false; }

extern "C" bool fn_021ac84c(void*) { return false; }

extern "C" bool fn_021ac854(void* p) { return true; }

extern "C" bool fn_021ac85c(void* p) { return false; }

extern "C" bool fn_021ac864(void* p) { return false; }

extern "C" bool fn_021ac86c(void*) { return true; }

extern "C" void fn_021ac874(void*) {}

extern "C" void* fn_021ac878(void*, void*) { return 0; }

extern "C" int fn_021ac880(const void*) { return 0; }

extern "C" bool fn_021ac888(void*, void*, void*) { return true; }

extern "C" void* fn_021ac890(const void*) { return 0; }

extern "C" bool fn_021ac898(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ac8ac(void*) {}

extern "C" void* fn_021ac8b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ac8b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104883f4, data_104883f8, data_1003f47c, Pointer,
                            data_104883ec, data_104883f0, data_1003f46c, Pointer, data_10485ed4,
                            data_10486d3c, data_1003f45c, Pointer, data_10485ed0, data_10486d38,
                            data_1003f44c);

extern "C" bool fn_021ac8c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
