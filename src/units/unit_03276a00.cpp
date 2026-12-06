#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0327658c(void* storage) {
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

extern "C" bool fn_032766a0(void* p) { return true; }

extern "C" unsigned char data_1029d6b4[];

extern "C" unsigned char data_1029d6a0[];

extern "C" unsigned char data_1029d6a8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_0327696c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1029d6a0;
            key.string = (const char*)data_1029d6b4;
            key_ref = &key;
            fn_030e9ff4(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9fac(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1029d6a8;
    }
    last_ref = key_ref;
    fn_030e9fac(self, (char*)self + 44, last_ref);
}

extern "C" bool fn_03276b4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03276b58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03276b64(void* p) { return false; }

extern "C" bool fn_03276b6c(void* p) { return false; }

extern "C" bool fn_03276b74(void* p) { return true; }

extern "C" bool fn_03276b7c(void* p) { return false; }

extern "C" bool fn_03276b84(void* p) { return false; }

extern "C" bool fn_03276b8c(void* p) { return true; }

extern "C" int fn_03276ba4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_03276bac(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_03276bcc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_03276bd4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049024c, data_10492960, data_1029d650, Token,
                            data_10485ed8, data_10486e88, data_1029d640, Token, data_10485ed0,
                            data_10486d38, data_1029d630);

extern "C" bool fn_03276be0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
