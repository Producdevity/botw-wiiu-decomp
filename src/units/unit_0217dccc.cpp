#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0217daf4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" int data_10037798;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0217bf64(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0217db34(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0217bf64(storage, a);
    *(const void**)((char*)storage + 12) = &data_10037798;
    void* member = (char*)storage + 28;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_0217bfd0(void* object, unsigned flags);

extern "C" void fn_0217dbc8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0217bfd0, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_0217c274(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10037784;

namespace {
struct Object {
    char unknown_0[0x1C];
    char member_1c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0217dc1c(void* object) {
    Pair pair;

    fn_0217c274(object);
    pair.second = &data_10263910;
    pair.first = &data_10037784;
    fn_030e9aa8(object, static_cast<Object*>(object)->member_1c, &pair.first);
}

extern "C" unsigned data_104a5940;

extern "C" float data_104a5944;

extern "C" float data_104a5948;

extern "C" unsigned data_104a594c;

extern "C" const float data_10037790;

extern "C" const float data_10037794;

extern "C" void fn_0217dccc() {
    data_104a5940 = 0;
    data_104a5944 = data_10037790;
    data_104a5948 = data_10037794;
    data_104a594c = 0x8004efu;
}

extern "C" bool fn_0217dd0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0217dd18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0217dd24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0217dd30(void* p) { return false; }

extern "C" bool fn_0217dd38(void* p) { return false; }

extern "C" bool fn_0217dd40(void* p) { return true; }

extern "C" bool fn_0217dd48(void* p) { return true; }

extern "C" bool fn_0217dd50(void* p) { return false; }

extern "C" bool fn_0217dd58(void* p) { return false; }

extern "C" bool fn_0217dd60(void* p) { return true; }

extern "C" void* fn_0217dd6c(void*, void*) { return 0; }

extern "C" int fn_0217dd74(const void*) { return 0; }

extern "C" bool fn_0217dd7c(void* p) { return true; }

extern "C" void* fn_0217dd84(const void*) { return 0; }

extern "C" bool fn_0217dd8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0217dda0(void*) {}

extern "C" void* fn_0217dda4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0217ddac(void*, const void*) { return true; }
