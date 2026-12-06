#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026ee320(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_026ee374(void* p) { return true; }

namespace {
typedef int (*Method)(void*);

struct Object {
    char unknown_0[0xC];
    void* const* vtable;
    char unknown_10[0x68];
    int value_78;
};
} // namespace

extern "C" void fn_026ee37c(void*, float);

extern "C" float data_101189f8;

extern "C" void fn_026ee3ec(void* object) {
    Object* view = (Object*)object;
    fn_026ee37c(object, data_101189f8);
    ((Method)view->vtable[79])(object);
    view->value_78 = 0;
}

extern "C" void* fn_033a6198(void*);

extern "C" void fn_026ee968(char* self, float* out) {
    const float* value = (const float*)fn_033a6198(self + 0x30);
    out[0] = value[0];
    out[1] = value[1];
    out[2] = value[2];
}

extern "C" void fn_026ef160(void*) {}

extern "C" unsigned char data_10118b48[];

extern "C" unsigned char data_10118b2c[];

extern "C" unsigned char data_10118b14[];

extern "C" unsigned char data_10118b38[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea03c(void*, void*, void*);

struct Fn026ef164Self {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_026ef164(void* object) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10118b48;
    if (true) {
        fn_030e9be0(object, &static_cast<Fn026ef164Self*>(object)->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10118b2c;
    }
    if (true) {
        fn_030e9be0(object, &static_cast<Fn026ef164Self*>(object)->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10118b14;
    }
    if (true) {
        fn_030e9d18(object, &static_cast<Fn026ef164Self*>(object)->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10118b38;
    }
    fn_030ea03c(object, &static_cast<Fn026ef164Self*>(object)->params[3], &key);
}

extern "C" unsigned data_104df6cc;

extern "C" float data_104df6d0;

extern "C" float data_104df6d4;

extern "C" unsigned data_104df6d8;

extern "C" const float data_10118c0c;

extern "C" const float data_10118c10;

extern "C" void fn_026efa7c() {
    data_104df6cc = 0;
    data_104df6d0 = data_10118c0c;
    data_104df6d4 = data_10118c10;
    data_104df6d8 = 0x8004efu;
}

extern "C" bool fn_026efabc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026efc30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026efc3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026efc48(void* p) { return false; }

extern "C" bool fn_026efc50(void* p) { return false; }

extern "C" bool fn_026efc58(void* p) { return true; }

extern "C" bool fn_026efc60(void* p) { return false; }

extern "C" bool fn_026efc68(void* p) { return false; }

extern "C" bool fn_026efc70(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026efdd4(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026efddc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026efdfc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026efe04(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c710, data_1048c714, data_101189e8, Token,
                            data_10485ed8, data_10486e88, data_101189d8, Token, data_10485ed0,
                            data_10486d38, data_101189c8);

extern "C" bool fn_026efe10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
