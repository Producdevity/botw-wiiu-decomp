#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03591b60(void* storage) {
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

extern "C" char* data_1047c390;

extern "C" int fn_03591ba0() { return *(int*)((char*)data_1047c390 + 48); }

struct ByamlIter;

extern "C" int fn_0396ce3c(const ByamlIter* iter);

extern "C" void fn_035921fc(int value, int index) { fn_0396ce3c((const ByamlIter*)index); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486c60, data_10495410, data_102e6a7c, Pointer,
                            data_10485f08, data_1048b0d8, data_102e6a6c, Pointer, data_10485eec,
                            data_104868ec, data_102e6a5c, Pointer, data_10485ee8, data_10486a8c,
                            data_102e6a4c);

extern "C" bool fn_035927d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int fn_035928cc(void* p) { return 128; }

extern "C" bool fn_035928d4(void* p) { return true; }

extern "C" void fn_038fc02c(char*);

extern "C" void fn_03900f60(void*);

extern "C" void fn_035932c4(char* self) {
    fn_038fc02c(self + 0x24);
    fn_03900f60(self + 0xA0);
}

extern "C" void fn_03593430(void*, void*, void*, void*, void*);

extern "C" void fn_035935b8(void*);

extern "C" const unsigned char data_10263910;

extern "C" int data_102e70a4;

namespace {
struct Object {
    char padding_0[0xe2c];
    char member_e2c[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_03593684(void* object) {
    Pair pair;
    fn_035935b8(object);
    pair.second = &data_10263910;
    pair.first = &data_102e70a4;
    fn_03593430(object, static_cast<Object*>(object)->member_e2c, &pair, 0, 0);
}

extern "C" void fn_0359429c() {}

extern "C" void fn_035942a0(void*, void*) {}
