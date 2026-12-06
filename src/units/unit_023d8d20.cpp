#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023bd970(void*, const void*);

extern "C" unsigned char data_100a410c[];

extern "C" void* fn_023d8aa8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(244);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023bd970(storage, a);
    *(const void**)((char*)storage + 12) = data_100a410c;
    *(unsigned*)((char*)storage + 240) = 0;
    return storage;
}

extern "C" void fn_023bda00(void* object, unsigned flags);

extern "C" void fn_023d8b14(void* object, unsigned flags) {
    teardown::destroy<fn_023bda00, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_023bdcf8(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100a40f4;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0xF0];
    unsigned char member_f0[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_023d8c6c(void* object) {
    TypeRecord record;

    fn_023bdcf8(object);
    record.base = &data_10263910;
    record.type = &data_100a40f4;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_f0, &record.type);
}

extern "C" bool fn_023d8d74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023d8d80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023d8d8c(void*) { return false; }

extern "C" bool fn_023d8d94(void*) { return false; }

extern "C" bool fn_023d8d9c(void* p) { return true; }

extern "C" bool fn_023d8da4(void* p) { return false; }

extern "C" bool fn_023d8dac(void* p) { return false; }

extern "C" bool fn_023d8db4(void*) { return true; }

extern "C" void fn_023d8dbc(void*) {}

extern "C" void* fn_023d8dc0(void*, void*) { return 0; }

extern "C" int fn_023d8dc8(const void*) { return 0; }

extern "C" bool fn_023d8dd0(void*, void*, void*) { return true; }

extern "C" void* fn_023d8dd8(const void*) { return 0; }

extern "C" bool fn_023d8de0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023d8df4(void*) {}

extern "C" void* fn_023d8df8(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d8e00(void*, const void*) { return true; }

extern "C" bool fn_023d8e08(void* p) { return *(int*)((char*)p + 140) == 1; }

DECLARE_RUNTIME_TYPE_CHAIN7(SiteBossSpearBlownOffRuntimeType, Token, data_1048a7a4, data_1048a7a0,
                            data_100a40c4, Token, data_1048a6b4, data_1048a6b8, data_100a40b4,
                            Pointer, data_104898bc, data_104898c0, data_100a40a4, Token,
                            data_1048710c, data_10487110, data_100a4094, Token, data_10487104,
                            data_10487108, data_100a4084, Pointer, data_10485ed4, data_10486d3c,
                            data_100a4074, Token, data_10485ed0, data_10486d38, data_100a4064);

extern "C" bool fn_023d8e1c(const void*, const RuntimeTag* other) {
    return SiteBossSpearBlownOffRuntimeType::isDerivedFrom(other);
}
