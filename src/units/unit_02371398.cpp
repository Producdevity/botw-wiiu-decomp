#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023710b0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0237196c(void*, const void*);

extern "C" unsigned char data_10092024[];

extern "C" void* fn_023710b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(676);
        if (!storage)
            return storage;
    }
    fn_0237196c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10092024;
    return storage;
}

extern "C" void fn_023719e4(void* object, unsigned flags);

extern "C" void fn_0237111c(void* object, unsigned flags) {
    teardown::destroy<fn_023719e4, 0, 0>(object, flags);
}

extern "C" unsigned data_104bc8e4;

extern "C" float data_104bc8e8;

extern "C" float data_104bc8ec;

extern "C" unsigned data_104bc8f0;

extern "C" const float data_1009201c;

extern "C" const float data_10092020;

extern "C" void fn_02371398() {
    data_104bc8e4 = 0;
    data_104bc8e8 = data_1009201c;
    data_104bc8ec = data_10092020;
    data_104bc8f0 = 0x8004efu;
}

extern "C" bool fn_023713d8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023713e4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023713f0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023713fc(void*) { return false; }

extern "C" bool fn_02371404(void*) { return false; }

extern "C" bool fn_0237140c(void* p) { return true; }

extern "C" bool fn_02371414(void*) { return true; }

extern "C" void fn_0237141c(void*) {}

extern "C" void* fn_02371420(void*, void*) { return 0; }

extern "C" int fn_02371428(const void*) { return 0; }

extern "C" bool fn_02371430(void*, void*, void*) { return true; }

extern "C" void* fn_02371438(const void*) { return 0; }

extern "C" bool fn_02371440(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02371454(void*) {}

extern "C" void* fn_02371458(const void*, unsigned int) { return 0; }

extern "C" bool fn_02371460(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a200, data_1048a204, data_1009200c, Pointer,
                            data_1048a1f0, data_1048a1f4, data_10091ffc, Pointer, data_10485ed4,
                            data_10486d3c, data_10091fdc, Pointer, data_10485ed0, data_10486d38,
                            data_10091fcc);

extern "C" bool fn_02371468(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
