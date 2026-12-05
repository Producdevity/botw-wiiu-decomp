#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0242a57c(void*, const void*);

extern "C" unsigned char data_10028970[];

extern "C" void* fn_0212ffec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_0242a57c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10028970;
    return storage;
}

extern "C" bool fn_02130318(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02130324(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02130330(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213033c(void*) { return false; }

extern "C" bool fn_02130344(void*) { return false; }

extern "C" bool fn_0213034c(void* p) { return true; }

extern "C" bool fn_02130354(void* p) { return false; }

extern "C" bool fn_0213035c(void* p) { return false; }

extern "C" bool fn_02130364(void*) { return true; }

extern "C" void fn_0213036c(void*) {}

extern "C" void* fn_02130370(void*, void*) { return 0; }

extern "C" int fn_02130378(const void*) { return 0; }

extern "C" bool fn_02130380(void*, void*, void*) { return true; }

extern "C" void* fn_02130388(const void*) { return 0; }

extern "C" bool fn_02130390(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021303a4(void*) {}

extern "C" void* fn_021303a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021303b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_021303b8, Token, data_10487b00, data_10487b04,
                            data_1002894c, Token, data_10487af8, data_10487afc, data_1002893c,
                            Pointer, data_104876f0, data_104876f4, data_1002892c, Token,
                            data_10487388, data_10487384, data_1002891c, Token, data_10487130,
                            data_10487158, data_1002890c, Pointer, data_10485ed4, data_10486d3c,
                            data_100288fc, Token, data_10485ed0, data_10486d38, data_100288ec);

extern "C" bool fn_021303b8(const void*, const RuntimeTag* other) {
    return RuntimeType_021303b8::isDerivedFrom(other);
}
