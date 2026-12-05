#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d0a30(void* p, unsigned char v) { *((unsigned char*)p + 24) = v; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021d0464(void*, const void*);

extern "C" unsigned char data_100463ac[];

extern "C" void* fn_021d0a38(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021d0464(storage, a);
    *(const void**)((char*)storage + 12) = data_100463ac;
    *(unsigned*)((char*)storage + 28) = 0;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_021d04d8(void* object, unsigned flags);

extern "C" void fn_021d0aa8(void* object, unsigned flags) {
    teardown::destroy<fn_021d04d8, 0, 0>(object, flags);
}

extern "C" void* fn_02de0730(void* object);

extern "C" void* fn_021d0d20(void* object) { return fn_02de0730(*(char**)object); }

extern "C" bool fn_021d1784(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d1790(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d179c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d17a8(void*) { return false; }

extern "C" bool fn_021d17b0(void*) { return false; }

extern "C" bool fn_021d17b8(void* p) { return true; }

extern "C" bool fn_021d17c0(void* p) { return false; }

extern "C" bool fn_021d17c8(void*) { return true; }

extern "C" void fn_021d17d0(void*) {}

extern "C" void* fn_021d17d4(void*, void*) { return 0; }

extern "C" int fn_021d17dc(const void*) { return 0; }

extern "C" bool fn_021d17e4(void*, void*, void*) { return true; }

extern "C" void* fn_021d17ec(const void*) { return 0; }

extern "C" bool fn_021d17f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d1808(void*) {}

extern "C" void* fn_021d180c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d1814(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104880e0, data_104880e4, data_10046164, Pointer,
                            data_104880d8, data_104880dc, data_10046154, Pointer, data_10485ed4,
                            data_10486d3c, data_10046144, Pointer, data_10485ed0, data_10486d38,
                            data_10046134);

extern "C" bool fn_021d181c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
