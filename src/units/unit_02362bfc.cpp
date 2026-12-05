#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0236101c(void*, const void*);

extern "C" unsigned char data_1008f9f8[];

extern "C" void* fn_02362994(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_0236101c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1008f9f8;
    return storage;
}

extern "C" void fn_0236114c(void* object, unsigned flags);

extern "C" void fn_023629f8(void* object, unsigned flags) {
    teardown::destroy<fn_0236114c, 0, 0>(object, flags);
}

extern "C" bool fn_02362a60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02362a6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02362a78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02362a84(void*) { return false; }

extern "C" bool fn_02362a8c(void*) { return false; }

extern "C" bool fn_02362a94(void* p) { return true; }

extern "C" bool fn_02362a9c(void* p) { return false; }

extern "C" bool fn_02362aa4(void* p) { return false; }

extern "C" bool fn_02362aac(void*) { return true; }

extern "C" void fn_02362ab4(void*) {}

extern "C" void* fn_02362ab8(void*, void*) { return 0; }

extern "C" int fn_02362ac0(const void*) { return 0; }

extern "C" bool fn_02362ac8(void*, void*, void*) { return true; }

extern "C" void* fn_02362ad0(const void*) { return 0; }

extern "C" bool fn_02362ad8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02362aec(void*) {}

extern "C" void* fn_02362af0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02362af8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a114, data_1048a118, data_1008f9e8, Pointer,
                            data_1048a100, data_1048a0fc, data_1008f9d8, Pointer, data_10485ed4,
                            data_10486d3c, data_1008f9c8, Pointer, data_10485ed0, data_10486d38,
                            data_1008f9b8);

extern "C" bool fn_02362b00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" unsigned data_104bbc1c;

extern "C" float data_104bbc20;

extern "C" float data_104bbc24;

extern "C" unsigned data_104bbc28;

extern "C" const float data_1008fb58;

extern "C" const float data_1008fb5c;

extern "C" void fn_02362bfc() {
    data_104bbc1c = 0;
    data_104bbc20 = data_1008fb58;
    data_104bbc24 = data_1008fb5c;
    data_104bbc28 = 0x8004efu;
}
