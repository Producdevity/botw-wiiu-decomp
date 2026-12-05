#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02370ccc(void*, const void*);

extern "C" unsigned char data_1009218c[];

extern "C" void* fn_02371564(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(680);
        if (!storage)
            return storage;
    }
    fn_02370ccc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009218c;
    return storage;
}

extern "C" void fn_02370d38(void* object, unsigned flags);

extern "C" void fn_023715c8(void* object, unsigned flags) {
    teardown::destroy<fn_02370d38, 0, 0>(object, flags);
}

extern "C" unsigned data_104bc8f4;

extern "C" float data_104bc8f8;

extern "C" float data_104bc8fc;

extern "C" unsigned data_104bc900;

extern "C" const float data_10092184;

extern "C" const float data_10092188;

extern "C" void fn_0237175c() {
    data_104bc8f4 = 0;
    data_104bc8f8 = data_10092184;
    data_104bc8fc = data_10092188;
    data_104bc900 = 0x8004efu;
}

extern "C" bool fn_0237179c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023717a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023717b4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023717c0(void*) { return false; }

extern "C" bool fn_023717c8(void*) { return false; }

extern "C" bool fn_023717d0(void* p) { return true; }

extern "C" bool fn_023717d8(void*) { return true; }

extern "C" void fn_023717e0(void*) {}

extern "C" void* fn_023717e4(void*, void*) { return 0; }

extern "C" int fn_023717ec(const void*) { return 0; }

extern "C" bool fn_023717f4(void*, void*, void*) { return true; }

extern "C" void* fn_023717fc(const void*) { return 0; }

extern "C" bool fn_02371804(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02371818(void*) {}

extern "C" void* fn_0237181c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02371824(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a208, data_1048a20c, data_10092174, Pointer,
                            data_1048a1f8, data_1048a1fc, data_10092164, Pointer, data_1048a1f0,
                            data_1048a1f4, data_10092154, Token, data_10485ed4, data_10486d3c,
                            data_10092134, Token, data_10485ed0, data_10486d38, data_10092124);

extern "C" bool fn_0237182c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
