#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026625b8(void* object, unsigned flags);

extern "C" void fn_02768bec(void* object, unsigned flags) {
    teardown::destroy<fn_026625b8, 0, 0>(object, flags);
}

extern "C" unsigned char data_10128a6c[];

extern "C" unsigned char data_10128a58[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02663b64(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_02768de0(void* self) {
    SafeString key;
    if (true) {
        fn_02663b64(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10128a6c;
        fn_030e9b44(self, (char*)self + 464, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10128a58;
    }
    fn_030ea23c(self, (char*)self + 460, &key);
}

extern "C" bool fn_02768fc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02768fcc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02768fd8(void* p) { return false; }

extern "C" bool fn_02768fe0(void* p) { return false; }

extern "C" bool fn_02768fe8(void* p) { return true; }

extern "C" bool fn_02768ff0(void* p) { return false; }

extern "C" bool fn_02768ff8(void* p) { return true; }

extern "C" int fn_02769010(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02769018(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02769038(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02769040(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048cc94, data_1048cc98, data_10128a08, Pointer,
                            data_1048c298, data_1048c29c, data_101289f8, Pointer, data_104892c8,
                            data_1048b1fc, data_101289e8, Token, data_10485ed8, data_10486e88,
                            data_101289d8, Token, data_10485ed0, data_10486d38, data_101289c8);

extern "C" bool fn_02769088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
