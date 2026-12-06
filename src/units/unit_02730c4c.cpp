#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0273075c(void* p) { return true; }

extern "C" unsigned char data_1011fd68[];

extern "C" unsigned char data_1011fd40[];

extern "C" unsigned char data_1011fd74[];

extern "C" unsigned char data_1011fd58[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct LinkTagCheck {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_02730b98(LinkTagCheck* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1011fd68;
    if (true) {
        fn_030e9b44(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011fd40;
    }
    if (true) {
        fn_030e9b44(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011fd74;
    }
    if (true) {
        fn_030e9d18(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011fd58;
    }
    fn_030e9d18(self, &self->params[3], &key);
}

extern "C" unsigned data_104e1b04;

extern "C" float data_104e1b08;

extern "C" float data_104e1b0c;

extern "C" unsigned data_104e1b10;

extern "C" const float data_1011fd84;

extern "C" const float data_1011fd88;

extern "C" void fn_02730c4c() {
    data_104e1b04 = 0;
    data_104e1b08 = data_1011fd84;
    data_104e1b0c = data_1011fd88;
    data_104e1b10 = 0x8004efu;
}

extern "C" bool fn_02730c8c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02730c98(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02730ca4(void* p) { return false; }

extern "C" bool fn_02730cac(void* p) { return false; }

extern "C" bool fn_02730cb4(void* p) { return true; }

extern "C" bool fn_02730cbc(void* p) { return false; }

extern "C" bool fn_02730cc4(void* p) { return false; }

extern "C" bool fn_02730ccc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02730ce4(const void* object) {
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

extern "C" void* fn_02730cec(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02730d0c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02730d14(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca58, data_1048ca5c, data_1011fd00, Token,
                            data_10485ed8, data_10486e88, data_1011fcf0, Token, data_10485ed0,
                            data_10486d38, data_1011fce0);

extern "C" bool fn_02730d20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
