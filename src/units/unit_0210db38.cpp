#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0210da34(void*, const void*);

extern "C" unsigned char data_100234ac[];

extern "C" void* fn_0210d700(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_0210da34(storage, arg);
    *(const void**)((char*)storage + 12) = data_100234ac;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_0210da9c(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_100234a4;

extern "C" s32 data_100234a8;

extern "C" void fn_0210d764(void* object) {
    fn_0210da9c(object);
    fn_037946f0(object, (s32)&data_100234a8, 1, 0, 0, data_100234a4);
}

extern "C" bool fn_0210d7b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210d7c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210d7cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210d7d8(void*) { return false; }

extern "C" bool fn_0210d7e0(void*) { return false; }

extern "C" bool fn_0210d7e8(void* p) { return true; }

extern "C" bool fn_0210d7f0(void* p) { return false; }

extern "C" bool fn_0210d7f8(void* p) { return false; }

extern "C" bool fn_0210d800(void*) { return true; }

extern "C" void fn_0210d808(void*) {}

extern "C" void* fn_0210d80c(void*, void*) { return 0; }

extern "C" int fn_0210d814(const void*) { return 0; }

extern "C" bool fn_0210d81c(void*, void*, void*) { return true; }

extern "C" void* fn_0210d824(const void*) { return 0; }

extern "C" bool fn_0210d82c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210d840(void*) {}

extern "C" void* fn_0210d844(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210d84c(void*, const void*) { return true; }

extern "C" float fn_0210d854(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_020f4538(void* object, unsigned flags);

extern "C" void fn_0210d9e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020f4538, 0, 0>(object, release_flags);
}

extern "C" void* fn_020f44cc(void*, const void*);

extern "C" unsigned char data_10023644[];

extern "C" void* fn_0210da34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_020f44cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10023644;
    return storage;
}

extern "C" int fn_03396390(void*);

extern "C" int fn_033976b4(void*);

namespace {
struct MemberQueryHolder {
    char unknown_0[4];
    char member[1];
};
} // namespace

extern "C" int fn_0210dad4(int unused, void* object) {
    if (fn_03396390(static_cast<MemberQueryHolder*>(object)->member) != 0 ||
        fn_033976b4(static_cast<MemberQueryHolder*>(object)->member) != 0) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_0210db8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210db98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210dba4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210dbb0(void* p) { return false; }

extern "C" bool fn_0210dbb8(void* p) { return false; }

extern "C" bool fn_0210dbc0(void* p) { return true; }

extern "C" bool fn_0210dbc8(void* p) { return false; }

extern "C" bool fn_0210dbd0(void* p) { return false; }

extern "C" bool fn_0210dbd8(void* p) { return true; }

extern "C" void* fn_0210dbe4(void*, void*) { return 0; }

extern "C" int fn_0210dbec(const void*) { return 0; }

extern "C" bool fn_0210dbf4(void* p) { return true; }

extern "C" void* fn_0210dbfc(const void*) { return 0; }

extern "C" bool fn_0210dc04(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210dc18(void*) {}

extern "C" void* fn_0210dc1c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210dc24(void*, const void*) { return true; }

extern "C" float fn_0210dc2c(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104878a8, data_104878a4, data_1002362c, Pointer,
                            data_104877a8, data_104877a4, data_1002361c, Pointer, data_104877a0,
                            data_1048779c, data_1002360c, Token, data_10485ed4, data_10486d3c,
                            data_100235fc, Token, data_10485ed0, data_10486d38, data_100235ec);

extern "C" bool fn_0210dc38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
