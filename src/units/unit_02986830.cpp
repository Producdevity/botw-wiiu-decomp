#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02985e34(void* p) { return false; }

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned size);

extern "C" int data_101743d8;

namespace {
struct Triple {
    int first;
    int second;
    int third;
};

struct Object {
    char unknown_0[0xC];
    int* vtable;
    char unknown_10[0x10];
    Triple list;
    int flag;
};
} // namespace

extern "C" void* fn_02985e3c(void* self, const void* source) {
    if (self != 0 || (self = fn_0308e578(0x30)) != 0) {
        fn_037b7cf0(self, source);
        Triple* list = &((Object*)self)->list;
        ((Object*)self)->vtable = &data_101743d8;
        if (list != 0 || (list = (Triple*)fn_0308e578(sizeof(Triple))) != 0) {
            list->first = 0;
            list->second = 0;
            list->third = 0;
        }
        ((Object*)self)->flag = 0;
    }
    return self;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02985ecc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02985f20(void* p) { return true; }

extern "C" unsigned char data_10174388[];

extern "C" unsigned char data_10174374[];

extern "C" unsigned char data_1017439c[];

extern "C" unsigned char data_101743b4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

struct WizzrobeFindPlayer {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_0298677c(WizzrobeFindPlayer* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10174388;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10174374;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017439c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101743b4;
    }
    fn_030ea23c(self, &self->params[3], &key);
}

extern "C" bool fn_02986884(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029869f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02986a04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02986a10(void* p) { return false; }

extern "C" bool fn_02986a18(void* p) { return false; }

extern "C" bool fn_02986a20(void* p) { return true; }

extern "C" bool fn_02986a28(void* p) { return false; }

extern "C" bool fn_02986a30(void* p) { return false; }

extern "C" bool fn_02986a38(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02986b9c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02986ba4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02986bc4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02986bcc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e300, data_1048e304, data_1017430c, Token,
                            data_10485ed8, data_10486e88, data_101742fc, Token, data_10485ed0,
                            data_10486d38, data_101742ec);

extern "C" bool fn_02986bd8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
