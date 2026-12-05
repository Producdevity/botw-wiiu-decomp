#include "botw/safe_string.h"

extern "C" unsigned fn_02441ec0(void* p) { return *(unsigned*)((char*)p + 76); }

extern "C" void fn_02440ebc(void*, void*, void*);

extern "C" unsigned char data_100b621c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_024423e0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b621c;
    }
    fn_02440ebc(self, (char*)self + 12, &key);
}

extern "C" bool fn_024425c8(void* p) { return (*(unsigned char*)((char*)p + 4) >> 1) & 1; }

extern "C" int fn_024425d4(void* object) { return (*(unsigned char*)((char*)object + 4)) & 1; }

extern "C" bool fn_024425e0(void* p) { return true; }

extern "C" bool fn_024425f8(void* p) { return true; }
