#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02ced560(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02ced568(void* storage) {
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

extern "C" void* fn_02c8cc68(void*, const void*);

extern "C" unsigned char data_101dbb88[];

extern "C" void* fn_02ced5a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c8cc68(storage, a);
    *(const void**)((char*)storage + 12) = data_101dbb88;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_02c8d6c4(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_101dbb68;

namespace {
struct Object {
    char padding_0[0x20];
    char member_20[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02ced874(void* object) {
    Pair pair;
    fn_02c8d6c4(object);
    pair.second = &data_10263910;
    pair.first = &data_101dbb68;
    fn_030e9be0(object, static_cast<Object*>(object)->member_20, &pair);
}

extern "C" bool fn_02cedaf0(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cedafc(void*) { return false; }

extern "C" bool fn_02cedb04(void*) { return false; }

extern "C" bool fn_02cedb0c(void* p) { return true; }

extern "C" bool fn_02cedb14(void*, void*) { return true; }

extern "C" bool fn_02cedb1c(void* p) { return false; }

extern "C" bool fn_02cedb24(void* p) { return false; }

extern "C" bool fn_02cedb2c(void*) { return true; }

extern "C" void fn_02cedb34(void*) {}

extern "C" void* fn_02cedb38(void*, void*) { return 0; }

extern "C" int fn_02cedb40(const void*) { return 0; }

extern "C" bool fn_02cedb48(void*, void*, void*) { return true; }

extern "C" void* fn_02cedb50(const void*) { return 0; }

extern "C" bool fn_02cedb58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cedb6c(void*) {}

extern "C" void* fn_02cedb70(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cedb78(void*, const void*) { return true; }
