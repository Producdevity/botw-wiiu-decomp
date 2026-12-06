#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029daaa4(void*, const void*);

extern "C" unsigned char data_101826d0[];

extern "C" void* fn_029db2bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(232);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029daaa4(storage, a);
    *(const void**)((char*)storage + 16) = data_101826d0;
    *(unsigned*)((char*)storage + 228) = 0;
    return storage;
}

extern "C" void fn_029dab68(void* object, unsigned flags);

extern "C" void fn_029db328(void* object, unsigned flags) {
    teardown::destroy<fn_029dab68, 0, 0>(object, flags);
}

extern "C" void fn_029dac9c(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_101826bc;

namespace {
struct SubobjectOwner {
    char unknown_0[0xe4];
    char member_e4[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029db380(void* object) {
    Pair pair;
    fn_029dac9c(object);
    pair.second = &data_10263910;
    pair.first = &data_101826bc;
    fn_030ff774(object, static_cast<SubobjectOwner*>(object)->member_e4, &pair);
}

extern "C" bool fn_029db46c(void* p) { return false; }

extern "C" bool fn_029db474(void* p) { return false; }

extern "C" bool fn_029db47c(void* p) { return true; }

extern "C" bool fn_029db48c(void* p) { return true; }

extern "C" void fn_029db524(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029db538(void* p) { return true; }

extern "C" unsigned char data_10182764[];

extern "C" unsigned char data_10182758[];

extern "C" unsigned char data_10182770[];

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029db5b4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10182758;
            key.string = (const char*)data_10182764;
            key_ref = &key;
            fn_030ff774(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff810(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182770;
    }
    last_ref = key_ref;
    fn_030ff810(self, (char*)self + 28, last_ref);
}

extern "C" unsigned data_104fa690;

extern "C" float data_104fa694;

extern "C" float data_104fa698;

extern "C" unsigned data_104fa69c;

extern "C" const float data_10182784;

extern "C" const float data_10182788;

extern "C" void fn_029db648() {
    data_104fa690 = 0;
    data_104fa694 = data_10182784;
    data_104fa698 = data_10182788;
    data_104fa69c = 0x8004efu;
}
