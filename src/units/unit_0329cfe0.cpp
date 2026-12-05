#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_0329cdf8(void* p) { return false; }

extern "C" bool fn_0329ce00(void* p) { return false; }

extern "C" bool fn_0329ce0c(void* p) { return true; }

extern "C" int data_102a2b84;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0329ce18(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = &data_102a2b84;
    *(int*)((char*)storage + 20) = 0;
    void* field = (char*)storage + 20;
    void* member = (char*)field + 4;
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

extern "C" void fn_0329ceb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0329cecc(void* p) { return true; }

extern "C" unsigned char data_102a2b6c[];

extern "C" unsigned char data_102a2b60[];

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_0329cf6c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102a2b6c;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102a2b60;
    }
    fn_030ff740(self, (char*)self + 24, &key);
}
