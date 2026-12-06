#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022a0ce4(void*, const void*);

extern "C" unsigned char data_100bdef8[];

extern "C" void* fn_0246c118(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022a0ce4(storage, a);
    *(const void**)((char*)storage + 12) = data_100bdef8;
    *(unsigned*)((char*)storage + 116) = 0;
    *(unsigned*)((char*)storage + 120) = 0;
    return storage;
}

extern "C" void fn_022a0d8c(void* object, unsigned flags);

extern "C" void fn_0246c188(void* object, unsigned flags) {
    teardown::destroy<fn_022a0d8c, 0, 0>(object, flags);
}

namespace {
struct FlagPointerTarget {
    char unknown_0[0x78];
    unsigned char* flag;
};
} // namespace

extern "C" void fn_022a0ea0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_0246c1e4(void* object) {
    fn_022a0ea0(object);
    if ((*static_cast<FlagPointerTarget*>(object)->flag != 0) && (fn_03794838(object, 0, 0) != 0)) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_100bdec0[];

extern "C" unsigned char data_100bded0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022a0ee4(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_0246c244(void* self) {
    SafeString key;
    if (true) {
        fn_022a0ee4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bdec0;
        fn_030e9d18(self, (char*)self + 116, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bded0;
    }
    fn_030e9d18(self, (char*)self + 120, &key);
}

extern "C" unsigned data_104c91ec;

extern "C" float data_104c91f0;

extern "C" float data_104c91f4;

extern "C" unsigned data_104c91f8;

extern "C" const float data_100bdee4;

extern "C" const float data_100bdee8;

extern "C" void fn_0246c2e8() {
    data_104c91ec = 0;
    data_104c91f0 = data_100bdee4;
    data_104c91f4 = data_100bdee8;
    data_104c91f8 = 0x8004efu;
}

extern "C" bool fn_0246c328(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246c334(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0246c340(void*) { return false; }

extern "C" bool fn_0246c348(void*) { return false; }

extern "C" bool fn_0246c350(void* p) { return true; }

extern "C" bool fn_0246c358(void* p) { return false; }

extern "C" bool fn_0246c360(void* p) { return false; }

extern "C" bool fn_0246c368(void*) { return true; }

extern "C" void fn_0246c370(void*) {}

extern "C" void* fn_0246c374(void*, void*) { return 0; }

extern "C" int fn_0246c37c(const void*) { return 0; }

extern "C" bool fn_0246c384(void*, void*, void*) { return true; }

extern "C" void* fn_0246c38c(const void*) { return 0; }

extern "C" bool fn_0246c394(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246c3a8(void*) {}

extern "C" void* fn_0246c3ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0246c3b4(void*, const void*) { return true; }
