#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0292204c(void* object, unsigned flags);

extern "C" void fn_025f93cc(void* object, unsigned flags) {
    teardown::destroy<fn_0292204c, 0, 0>(object, flags);
}

extern "C" unsigned char data_100f32f8[];

extern "C" unsigned char data_100f3304[];

extern "C" unsigned char data_100f3310[];

extern "C" unsigned char data_100f331c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02922440(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

struct EnemyTargetInAreaSelect {
    unsigned char unknown_0[36];
    void* params[4];
};

extern "C" void fn_025f9430(EnemyTargetInAreaSelect* self) {
    SafeString key;
    SafeString* k = &key;
    fn_02922440(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100f32f8;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f3304;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f3310;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f331c;
    }
    fn_030e9c7c(self, &self->params[3], k);
}

extern "C" bool fn_025f9824(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025f9830(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025f983c(void* p) { return false; }

extern "C" bool fn_025f9844(void* p) { return false; }

extern "C" bool fn_025f984c(void* p) { return true; }

extern "C" bool fn_025f9854(void* p) { return false; }

extern "C" bool fn_025f985c(void* p) { return false; }

extern "C" bool fn_025f9864(void* p) { return true; }

extern "C" int fn_025f987c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_025f9884(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_025f98a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025f98ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048be78, data_1048be74, data_100f32d8, Pointer,
                            data_1048b4e0, data_1048b4e4, data_100f32c8, Pointer, data_10485ed8,
                            data_10486e88, data_100f32b8, Pointer, data_10485ed0, data_10486d38,
                            data_100f32a8);

extern "C" bool fn_025f98bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
