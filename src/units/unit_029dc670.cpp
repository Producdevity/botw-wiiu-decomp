#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_029db688(void* p) { return false; }

extern "C" bool fn_029db690(void* p) { return false; }

extern "C" bool fn_029db69c(void* p) { return true; }

extern "C" void fn_030ff92c(void*, void*, void*);

extern "C" unsigned char data_10182870[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029dbaa8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182870;
    }
    fn_030ff92c(self, (char*)self + 20, &key);
}

extern "C" bool fn_029dbae8(void* p) { return false; }

extern "C" bool fn_029dbaf0(void* p) { return false; }

extern "C" bool fn_029dbafc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10488980, data_10488984, data_1018280c, Pointer,
                               data_10488988, data_1048898c, data_1018281c, Pointer, data_10485ecc,
                               data_10487120, data_101827fc);

extern "C" bool fn_029dbb80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_029dbc3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_029dc024(void* object, unsigned flags);

extern "C" void fn_029dbd38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029dc024, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10182904[];

extern "C" unsigned char data_10182910[];

extern "C" void fn_029dc4fc(void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029dbd9c(void* self) {
    SafeString key;
    if (true) {
        fn_029dc4fc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182904;
        fn_030ff740(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182910;
    }
    fn_030ff740(self, (char*)self + 84, &key);
}

extern "C" bool fn_029dbeb8(void* p) { return false; }

extern "C" bool fn_029dbec0(void* p) { return false; }

extern "C" bool fn_029dbecc(void* p) { return true; }

extern "C" unsigned data_104fa6a0;

extern "C" float data_104fa6a4;

extern "C" float data_104fa6a8;

extern "C" unsigned data_104fa6ac;

extern "C" const float data_10182acc;

extern "C" const float data_10182ad0;

extern "C" void fn_029dc670() {
    data_104fa6a0 = 0;
    data_104fa6a4 = data_10182acc;
    data_104fa6a8 = data_10182ad0;
    data_104fa6ac = 0x8004efu;
}

extern "C" bool fn_029dc6b0(void* p) { return false; }

extern "C" bool fn_029dc6b8(void* p) { return false; }

extern "C" bool fn_029dc6c4(void* p) { return true; }
