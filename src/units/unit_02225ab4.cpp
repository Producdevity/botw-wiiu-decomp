#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221d928(void*, const void*);

extern "C" unsigned char data_1005ab7c[];

extern "C" const float data_1005ab60;

extern "C" void* fn_022258c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    fn_0221d928(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005ab7c;
    *(float*)((char*)storage + 24) = data_1005ab60;
    return storage;
}

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02225930(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" void fn_0221da18();

extern "C" void fn_02225aac() { fn_0221da18(); }

extern "C" unsigned data_104adf58;

extern "C" float data_104adf5c;

extern "C" float data_104adf60;

extern "C" unsigned data_104adf64;

extern "C" const float data_1005ab70;

extern "C" const float data_1005ab74;

extern "C" void fn_02225ab4() {
    data_104adf58 = 0;
    data_104adf5c = data_1005ab70;
    data_104adf60 = data_1005ab74;
    data_104adf64 = 0x8004efu;
}

extern "C" bool fn_02225af4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02225b00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02225b0c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02225b18(void* p) { return false; }

extern "C" bool fn_02225b20(void* p) { return false; }

extern "C" bool fn_02225b28(void* p) { return true; }

extern "C" bool fn_02225b30(void* p) { return false; }

extern "C" bool fn_02225b38(void* p) { return false; }

extern "C" bool fn_02225b40(void* p) { return true; }

extern "C" void* fn_02225b4c(void*, void*) { return 0; }

extern "C" int fn_02225b54(const void*) { return 0; }

extern "C" bool fn_02225b5c(void* p) { return true; }

extern "C" void* fn_02225b64(const void*) { return 0; }

extern "C" bool fn_02225b6c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02225b80(void*) {}

extern "C" void* fn_02225b84(const void*, unsigned int) { return 0; }

extern "C" bool fn_02225b8c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488198, data_1048819c, data_1005ab50, Pointer,
                            data_10487c80, data_10487c84, data_1005ab40, Pointer, data_10485ed4,
                            data_10486d3c, data_1005ab30, Pointer, data_10485ed0, data_10486d38,
                            data_1005ab20);

extern "C" bool fn_02225b94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
