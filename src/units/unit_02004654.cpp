#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024b6648(void*, const void*);

extern "C" unsigned char data_100018b4[];

extern "C" unsigned char data_10001a6c[];

extern "C" void* fn_0200452c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_024b6648(storage, a);
    *(const void**)((char*)storage + 28) = data_100018b4;
    *(const void**)((char*)storage + 32) = data_10001a6c;
    return storage;
}

extern "C" bool fn_020048ac(void*) { return false; }

extern "C" const float data_100018a8;

extern "C" float fn_020048b4(void* p) { return data_100018a8; }

extern "C" bool fn_020048c0(void*) { return false; }

extern "C" bool fn_020048c8(void*) { return false; }

extern "C" bool fn_020048d4(void*) { return true; }

extern "C" int fn_020048e0(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 44); }

extern "C" int fn_020048e8(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 48); }

extern "C" int fn_020048f0(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 52); }

extern "C" int fn_020048f8(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 60); }

extern "C" bool fn_02004900(void*) { return false; }

extern "C" bool fn_02004908(void*) { return false; }

extern "C" bool fn_02004910(void*) { return false; }

extern "C" bool fn_02004918(void*) { return false; }

extern "C" bool fn_02004920(void*) { return false; }

extern "C" bool fn_02004930(void*) { return true; }

extern "C" bool fn_02004938(void*) { return false; }

extern "C" int fn_02004940(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 80); }

extern "C" unsigned char fn_02004948(void* p) { return *(static_cast<unsigned char*>(p) + 88); }

extern "C" int fn_02004950(void*) { return 2; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104864c0, data_104864c4, data_10001870, Pointer,
                            data_104864b4, data_104864b8, data_10001860, Pointer, data_1048643c,
                            data_104864b0, data_10001850, Token, data_1048624c, data_104864ac,
                            data_10001830, Token, data_1048623c, data_104864a8, data_10001810);

extern "C" bool fn_02004958(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
