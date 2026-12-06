#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_029115f0(void* p) { return 4; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02911760(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_101629d4[];

extern "C" unsigned char data_101629c8[];

extern "C" unsigned char data_101629b0[];

extern "C" unsigned char data_101629bc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct SwimEnemyRoam {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_02912338(SwimEnemyRoam* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101629d4;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101629c8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101629b0;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101629bc;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_02912460(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029125d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029125e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029125ec(void* p) { return false; }

extern "C" bool fn_029125f4(void* p) { return false; }

extern "C" bool fn_029125fc(void* p) { return true; }

extern "C" bool fn_02912604(void* p) { return true; }

extern "C" bool fn_0291260c(void* p) { return false; }

extern "C" bool fn_02912614(void* p) { return false; }

extern "C" bool fn_0291261c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02912780(const void* object) {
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

extern "C" void* fn_02912788(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029127a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029127b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dd70, data_1048dd6c, data_10162920, Token,
                            data_10485ed8, data_10486e88, data_10162910, Token, data_10485ed0,
                            data_10486d38, data_10162900);

extern "C" bool fn_029127bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
