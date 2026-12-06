#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028737b4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02873808(void*, void*) { return true; }

extern "C" void fn_02873b9c(void* object) { *(unsigned char*)(*(char**)((char*)object + 40)) = 0; }

extern "C" bool fn_02873e30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02873e74(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02873fe8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02873ff4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02874000(void*) { return false; }

extern "C" bool fn_02874008(void*) { return false; }

extern "C" bool fn_02874010(void* p) { return true; }

extern "C" bool fn_02874018(void* p) { return false; }

extern "C" bool fn_02874020(void* p) { return false; }

extern "C" bool fn_02874028(void*) { return true; }

extern "C" void fn_02874030(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0287431c(const void* object) {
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

extern "C" void* fn_02874324(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02874344(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0287434c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d7c8, data_1048d7cc, data_1014ada8, Token,
                            data_10485ed8, data_10486e88, data_1014ad98, Token, data_10485ed0,
                            data_10486d38, data_1014ad88);

extern "C" bool fn_02874358(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_028744a4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028744f8(void* p) { return true; }

extern "C" unsigned char data_1014afc8[];

extern "C" unsigned char data_1014afb0[];

extern "C" unsigned char data_1014afe4[];

extern "C" unsigned char data_1014affc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct ReturnFromReactionSelect {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_028746f4(ReturnFromReactionSelect* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1014afc8;
    if (true) {
        fn_030e9d18(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014afb0;
    }
    if (true) {
        fn_030e9d18(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014afe4;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1014affc;
    }
    fn_030e9d18(self, &self->params[3], &key);
}

extern "C" unsigned data_104ea990;

extern "C" float data_104ea994;

extern "C" float data_104ea998;

extern "C" unsigned data_104ea99c;

extern "C" const float data_1014b01c;

extern "C" const float data_1014b020;

extern "C" void fn_02874888() {
    data_104ea990 = 0;
    data_104ea994 = data_1014b01c;
    data_104ea998 = data_1014b020;
    data_104ea99c = 0x8004efu;
}

extern "C" bool fn_028748c8(void* p) { return false; }

extern "C" bool fn_028748d0(void* p) { return false; }

extern "C" bool fn_028748d8(void* p) { return true; }

extern "C" bool fn_028748e0(void* p) { return false; }

extern "C" bool fn_028748e8(void* p) { return false; }

extern "C" bool fn_028748f0(void* p) { return true; }

extern "C" int fn_02874908(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02874910(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02874930(void*, const void*) { return false; }

extern "C" void fn_02874938(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
