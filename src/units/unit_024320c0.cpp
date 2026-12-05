#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022e75e8(void*, const void*);

extern "C" unsigned char data_100b41a0[];

extern "C" void* fn_02431658(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022e75e8(storage, a);
    *(const void**)((char*)storage + 12) = data_100b41a0;
    *(unsigned*)((char*)storage + 128) = 0;
    *(unsigned char*)((char*)storage + 132) = 0;
    return storage;
}

extern "C" void fn_022e764c(void* object, unsigned flags);

extern "C" void fn_024316c8(void* object, unsigned flags) {
    teardown::destroy<fn_022e764c, 0, 0>(object, flags);
}

extern "C" bool fn_024322e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0243232c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02432338(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02432344(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02432350(void*) { return false; }

extern "C" bool fn_02432358(void*) { return false; }

extern "C" bool fn_02432360(void* p) { return false; }

extern "C" bool fn_02432368(void* p) { return false; }

extern "C" bool fn_02432370(void*) { return true; }

extern "C" void fn_02432378(void*) {}

extern "C" void* fn_0243237c(void*, void*) { return 0; }

extern "C" int fn_02432384(const void*) { return 0; }

extern "C" bool fn_0243238c(void*, void*, void*) { return true; }

extern "C" void* fn_02432394(const void*) { return 0; }

extern "C" bool fn_0243239c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024323b0(void*) {}

extern "C" void* fn_024323b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0243254c(void*, const void*) { return true; }

extern "C" unsigned fn_02432558(void* p) { return *(unsigned*)((char*)p + 124); }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02432560, Token, data_1048ad48, data_1048ad44,
                            data_100b417c, Token, data_104899ac, data_104899b0, data_100b416c,
                            Pointer, data_104899a4, data_104899a8, data_100b414c, Token,
                            data_1048999c, data_104899a0, data_100b413c, Token, data_10487130,
                            data_10487158, data_100b410c, Pointer, data_10485ed4, data_10486d3c,
                            data_100b40fc, Token, data_10485ed0, data_10486d38, data_100b40ec);

extern "C" bool fn_02432560(const void*, const RuntimeTag* other) {
    return RuntimeType_02432560::isDerivedFrom(other);
}
