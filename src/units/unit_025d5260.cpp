#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025d46e0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_100ef678[];

extern "C" unsigned char data_100ef690[];

extern "C" unsigned char data_100ef6ac[];

extern "C" unsigned char data_100ef66c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct EnemyPursuingAttackCheck {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_025d51ac(EnemyPursuingAttackCheck* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100ef678;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ef690;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ef6ac;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100ef66c;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_025d52b4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025d5428(void* p) { return false; }

extern "C" bool fn_025d5430(void* p) { return false; }

extern "C" bool fn_025d5438(void* p) { return true; }

extern "C" bool fn_025d5440(void* p) { return true; }

extern "C" bool fn_025d5448(void* p) { return false; }

extern "C" bool fn_025d5450(void* p) { return false; }

extern "C" bool fn_025d5458(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025d55bc(const void* object) {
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

extern "C" void* fn_025d55c4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025d55e4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d55ec(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bdd8, data_1048bdd4, data_100ef5b8, Token,
                            data_10485ed8, data_10486e88, data_100ef5a8, Token, data_10485ed0,
                            data_10486d38, data_100ef598);

extern "C" bool fn_025d55f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
