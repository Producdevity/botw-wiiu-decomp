#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0222a804(void* object, unsigned flags);

extern "C" void fn_0222d000(void* object, unsigned flags) {
    teardown::destroy<fn_0222a804, 0, 0>(object, flags);
}

extern "C" bool fn_0222e428(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222e434(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0222e440(void* p) { return false; }

extern "C" bool fn_0222e448(void* p) { return false; }

extern "C" bool fn_0222e450(void* p) { return true; }

extern "C" bool fn_0222e458(void* p) { return false; }

extern "C" bool fn_0222e460(void* p) { return false; }

extern "C" bool fn_0222e468(void* p) { return true; }

extern "C" void* fn_0222e474(void*, void*) { return 0; }

extern "C" int fn_0222e47c(const void*) { return 0; }

extern "C" bool fn_0222e484(void* p) { return true; }

extern "C" void* fn_0222e48c(const void*) { return 0; }

extern "C" bool fn_0222e494(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0222e4a8(void*) {}

extern "C" void* fn_0222e4ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0222e4b4(void*, const void*) { return true; }

extern "C" unsigned char fn_0222e4bc(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 92) + 0);
}

extern "C" bool fn_0222e4c8(void* p) { return false; }

extern "C" float fn_0222e4d0(void* p) { return *(float*)(*(char**)((char*)p + 80) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488ec0, data_10488ebc, data_1005c584, Pointer,
                            data_104882a0, data_1048829c, data_1005c574, Pointer, data_10485ed4,
                            data_10486d3c, data_1005c564, Pointer, data_10485ed0, data_10486d38,
                            data_1005c554);

extern "C" bool fn_0222e4dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
