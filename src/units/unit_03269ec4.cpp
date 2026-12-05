#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03269050(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0326905c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03269068(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03269074(void* p) { return false; }

extern "C" bool fn_0326907c(void* p) { return false; }

extern "C" bool fn_03269084(void* p) { return true; }

extern "C" bool fn_0326908c(void* p) { return true; }

extern "C" bool fn_03269094(void* p) { return false; }

extern "C" bool fn_0326909c(void* p) { return false; }

extern "C" bool fn_032690a4(void* p) { return true; }

extern "C" void* fn_032690b0(void*, void*) { return 0; }

extern "C" int fn_032690b8(const void*) { return 0; }

extern "C" bool fn_032690c0(void* p) { return true; }

extern "C" void* fn_032690c8(const void*) { return 0; }

extern "C" bool fn_032690d0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032690e4(void*) {}

extern "C" void* fn_032690e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_032690f0(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032691c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0326921c(void* p) { return true; }

extern "C" bool fn_0326979c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_032697e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032697ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032697f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03269804(void* p) { return false; }

extern "C" bool fn_0326980c(void* p) { return false; }

extern "C" bool fn_03269814(void* p) { return true; }

extern "C" bool fn_0326981c(void* p) { return false; }

extern "C" bool fn_03269824(void* p) { return false; }

extern "C" bool fn_0326982c(void* p) { return true; }

extern "C" void* fn_03269838(void*, void*) { return 0; }

extern "C" int fn_03269840(const void*) { return 0; }

extern "C" bool fn_03269848(void* p) { return true; }

extern "C" void* fn_03269850(const void*) { return 0; }

extern "C" bool fn_03269858(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0326986c(void*) {}

extern "C" void* fn_03269870(const void*, unsigned int) { return 0; }

extern "C" bool fn_03269bb8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd44, data_10492920, data_1029ad10, Token,
                            data_10485ed4, data_10486d3c, data_1029ad00, Token, data_10485ed0,
                            data_10486d38, data_1029acf0);

extern "C" bool fn_03269bc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1029aea4[];

extern "C" void* fn_03269c7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1029aea4;
    return storage;
}

extern "C" bool fn_03269ce0(void*, void*) { return true; }

extern "C" bool fn_03269f18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03269f24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03269f30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03269f3c(void*) { return false; }

extern "C" bool fn_03269f44(void*) { return false; }

extern "C" bool fn_03269f4c(void* p) { return true; }

extern "C" bool fn_03269f54(void* p) { return false; }

extern "C" bool fn_03269f5c(void* p) { return false; }

extern "C" bool fn_03269f64(void*) { return true; }

extern "C" void fn_03269f6c(void*) {}

extern "C" void* fn_03269f70(void*, void*) { return 0; }

extern "C" int fn_03269f78(const void*) { return 0; }

extern "C" bool fn_03269f80(void*, void*, void*) { return true; }

extern "C" void* fn_03269f88(const void*) { return 0; }

extern "C" bool fn_03269f90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03269fa4(void*) {}

extern "C" void* fn_03269fa8(const void*, unsigned int) { return 0; }

extern "C" bool fn_03269fb0(void*, const void*) { return true; }
