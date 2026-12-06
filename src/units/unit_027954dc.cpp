#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02794560(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027945b4(void* p) { return true; }

extern "C" unsigned char data_1012dc20[];

extern "C" unsigned char data_1012dc38[];

extern "C" unsigned char data_1012dc2c[];

extern "C" unsigned char data_1012dc44[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn02795428Self {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_02795428(Fn02795428Self* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1012dc20;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012dc38;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012dc2c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012dc44;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" bool fn_02795724(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02795898(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027958a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027958b0(void* p) { return false; }

extern "C" bool fn_027958b8(void* p) { return false; }

extern "C" bool fn_027958c0(void* p) { return true; }

extern "C" bool fn_027958c8(void* p) { return false; }

extern "C" bool fn_027958d0(void* p) { return false; }

extern "C" bool fn_027958d8(void* p) { return true; }

extern "C" int fn_02795a3c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02795a44(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02795a64(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02795a6c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce20, data_1048ce1c, data_1012db28, Token,
                            data_10485ed8, data_10486e88, data_1012db18, Token, data_10485ed0,
                            data_10486d38, data_1012db08);

extern "C" bool fn_02795a78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
