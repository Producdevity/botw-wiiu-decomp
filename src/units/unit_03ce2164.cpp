extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWordPair {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c6ebb4(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWordPair));
        if (!storage)
            return storage;
    }
    ZeroedWordPair* result = static_cast<ZeroedWordPair*>(storage);
    result->first = 0;
    result->second = 0;
    return result;
}

extern "C" int fn_03c6ef74(int value) { return value & 0xfffff; }

extern "C" void fn_03c70318() {}

extern "C" int fn_03c72d44(void* object) {
    return ((*(int*)((char*)object + 128)) * (*(int*)((char*)object + 144))) << 2;
}

extern "C" int fn_03c72db8() { return 18600; }

extern "C" int fn_03c72e50(int value) { return value * 12; }

extern "C" void* fn_0434d1d8(void*, int, unsigned int);

extern "C" void fn_03c73170(void* buffer, unsigned int size) { fn_0434d1d8(buffer, 0, size); }

extern "C" void fn_03c73a40(void*, int);

extern "C" void fn_03c73ac0(void* object, int value) {
    fn_03c73a40(object, 0xFF);
    fn_03c73a40(object, value);
}

typedef int s32;

extern "C" void fn_03c73ac0(void*, int);

extern "C" void fn_03c73b08(void*, int);

namespace {
struct ValueFieldTarget {
    char unknown_0[0xEC];
    s32 value_ec;
};
} // namespace

extern "C" void fn_03c73f44(void* object) {
    fn_03c73ac0(object, 0xDD);
    fn_03c73b08(object, 4);
    fn_03c73b08(object, static_cast<ValueFieldTarget*>(object)->value_ec);
}

extern "C" int fn_03c758b4(int value) {
    if (value <= 0) {
        return 5000;
    }
    if (value > 100) {
        return 0;
    }
    if (value < 50) {
        return 5000 / value;
    }
    return 200 - value * 2;
}

extern "C" void fn_0434bd00(int, int, int);

extern "C" void fn_03c7e51c(void* object, int value) {
    fn_0434bd00(*(int*)((char*)object + 24), value, 4);
}

extern "C" void fn_0434bdb8(int);

extern "C" void fn_03c7e528(void* object) { fn_0434bdb8(*(int*)((char*)object + 24)); }

extern "C" void fn_03c7e530(void* object, int value) {
    fn_0434bd00(*(int*)((char*)object + 24), value, 4);
}

extern "C" void fn_03c7e53c(void* object) { fn_0434bdb8(*(int*)((char*)object + 24)); }

extern "C" void fn_0434be48(int);

extern "C" void fn_03c7e544(void* object) { fn_0434be48(*(int*)((char*)object + 24)); }

extern "C" int fn_03c7e564() { return 0; }

extern "C" void fn_03c7e56c(void*) {}

extern "C" int fn_03c916ac(int flags) {
    int offset = 0;
    if (flags & 1) {
        offset = 0xA0000;
    }
    if (flags & 2) {
        offset += 0x120000;
    }
    return 0x01980000 - offset;
}

extern "C" void fn_0434bd70(void*);

extern "C" void fn_0434c1c0(void*);

extern "C" int (*data_105b88a0)();

extern "C" void* data_105b8914;

extern "C" void* data_105b8918;

extern "C" void fn_03c91cd0(void) {
    data_105b88a0();
    fn_0434c1c0(data_105b8918);
    fn_0434bd70(data_105b8914);
}

extern "C" void fn_03c928c4(int);

extern "C" void fn_03c92120(int value) { fn_03c928c4(value); }

extern "C" void fn_03c92968(int);

extern "C" void fn_03c92124(int value) { fn_03c92968(value); }

extern "C" void fn_03c92a10(int);

extern "C" void fn_03c92128(int value) { fn_03c92a10(value); }

extern "C" void fn_03c92ab8(int);

extern "C" void fn_03c9212c(int value) { fn_03c92ab8(value); }

extern "C" unsigned fn_03c92138(unsigned value) { return value == 0 ? -2 : -1; }

struct SeekableRange {
    unsigned char unknown_0[8];
    long long position;
    long long start;
    long long size;
};

extern "C" long long fn_03c92e3c(void* object, int offset, unsigned origin) {
    long long position = 0;
    switch (origin) {
    case 1:
        position = offset;
        break;
    case 2:
        position = static_cast<SeekableRange*>(object)->position + offset;
        break;
    case 3:
        position = static_cast<SeekableRange*>(object)->size +
                   static_cast<SeekableRange*>(object)->start - offset;
        if (position < 0)
            position = 0;
        break;
    }
    if (position >
        static_cast<SeekableRange*>(object)->size + static_cast<SeekableRange*>(object)->start)
        return -1;
    static_cast<SeekableRange*>(object)->position = position;
    return position;
}

namespace {
struct OutputView {
    unsigned field_0;
    unsigned char unknown_4[4];
    unsigned field_8;
    unsigned field_c;
    unsigned char field_10;
    unsigned char unknown_11[3];
    unsigned field_14;
    unsigned field_18;
    unsigned field_1c;
    unsigned field_20;
    unsigned char field_24;
};
} // namespace

extern "C" void fn_03c92f6c(void* output) {
    static_cast<OutputView*>(output)->field_1c = 0u;
    static_cast<OutputView*>(output)->field_10 = 0u;
    static_cast<OutputView*>(output)->field_24 = 0u;
    static_cast<OutputView*>(output)->field_20 = 0u;
    static_cast<OutputView*>(output)->field_18 = 0u;
    static_cast<OutputView*>(output)->field_8 = 0u;
    static_cast<OutputView*>(output)->field_c = 0u;
    static_cast<OutputView*>(output)->field_0 = 0u;
    static_cast<OutputView*>(output)->field_14 = 0u;
}

extern "C" int fn_03c93668(int value) { return (value < 0) ? -1 : 0; }

extern "C" int fn_03c9367c(int value, int low, int high) {
    if (value < low || value >= high) {
        return -1;
    }
    return 0;
}

extern "C" int fn_03c9369c(unsigned int value, unsigned int begin, unsigned int end) {
    if (value < begin || value >= end) {
        return -1;
    }
    return 0;
}

extern "C" int fn_03c936bc(unsigned int value, unsigned int low, unsigned int high) {
    if (value < low || value > high) {
        return -1;
    }
    return 0;
}

extern "C" int fn_03c936dc(unsigned int mode) {
    switch (mode) {
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0;
    }
}

extern "C" void* fn_03c9380c(unsigned int, void* storage) { return storage; }

extern "C" void fn_03c93814(void* p) { *(int*)((char*)p + 0) = -1; }

extern "C" void fn_03c93858(void* object, int value, int index, int count, int extra) {
    *(int*)((char*)object + 100) = count;
    *(int*)((char*)object + 88) = extra;
    *(int*)((char*)object + 96) = index;
}

extern "C" void* fn_03c93d58(unsigned int, void* storage) { return storage; }

extern "C" void fn_03c9409c(unsigned* output) {
    output[12] = 0u;
    output[17] = 0u;
    output[14] = 0u;
    output[18] = 0u;
    output[13] = 0u;
    output[16] = 0u;
    output[19] = 0u;
}

struct State {
    unsigned words[21];
    unsigned char flags[3];
};
// Volatile preserves the observed initialization store order; original volatility is unconfirmed.
extern "C" void fn_03c965e4(volatile State* state) {
    state->flags[2] = 0;
    state->words[10] = 100;
    state->words[14] = 0;
    state->words[11] = 100;
    state->words[16] = 0;
    state->words[12] = 100;
    state->words[13] = 0;
    state->words[2] = 0;
    state->words[17] = 0;
    state->words[6] = 0;
    state->words[9] = 0;
    state->words[3] = 0;
    state->words[18] = 0;
    state->words[1] = 0;
    state->words[8] = 0;
    state->words[0] = 0;
    state->words[19] = 0;
    state->words[5] = 0;
    state->words[20] = 0;
    state->flags[1] = 0;
    state->words[15] = 0;
    state->flags[0] = 0;
}

extern "C" void* fn_03c98cec(unsigned int, void* storage) { return storage; }

extern "C" void fn_03c98df4(void* object) {
    *(int*)((char*)object + 4) = 0;
    *(int*)object = 0;
}

extern "C" void* fn_03c9a430(unsigned int, void* storage) { return storage; }

extern "C" void* fn_03c9a80c(unsigned int, void* storage) { return storage; }

namespace {
struct InferredObject {
    unsigned char unknown_0[74];
    unsigned short value;
};
} // namespace

extern "C" unsigned int fn_03c9f390(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) << 3) & 0xfffffff8u);
}

extern "C" unsigned int fn_03c9f39c(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) << 3) & 0xfffffff8u);
}

extern "C" unsigned char fn_03ca1558(void* p) { return *((unsigned char*)p + 76); }

extern "C" void fn_03ca1b24(void* object) {
    *(int*)((char*)object + 60) = 0;
    *(unsigned short*)((char*)object + 56) = 0;
    *(unsigned short*)((char*)object + 64) = 0;
}

namespace {
struct Owner {
    char unknown_0[0x470];
    int id1;
    int id2;
    int id3;
    unsigned char kind1;
    unsigned char kind2;
    unsigned char kind3;
};
} // namespace

extern "C" void fn_03ca28b4(void* self, int kind, int id, unsigned int slot) {
    switch (slot) {
    case 1:
        if (static_cast<Owner*>(self)->kind1 == 0xFF || kind == 0xFF) {
            static_cast<Owner*>(self)->kind1 = kind;
        }
        if (static_cast<Owner*>(self)->id1 == -1 || id == -1) {
            static_cast<Owner*>(self)->id1 = id;
            return;
        }
        return;
    case 2:
        if (static_cast<Owner*>(self)->kind2 == 0xFF || kind == 0xFF) {
            static_cast<Owner*>(self)->kind2 = kind;
        }
        if (static_cast<Owner*>(self)->id2 == -1 || id == -1) {
            static_cast<Owner*>(self)->id2 = id;
            return;
        }
        break;
    case 3:
        if (static_cast<Owner*>(self)->kind3 == 0xFF || kind == 0xFF) {
            static_cast<Owner*>(self)->kind3 = kind;
        }
        if (static_cast<Owner*>(self)->id3 == -1 || id == -1) {
            static_cast<Owner*>(self)->id3 = id;
            return;
        }
        break;
    }
}

extern "C" void fn_03ca2a68(void* object, int value, int index, int count) {
    *(unsigned char*)((char*)object + 1049) = index;
    *(unsigned char*)((char*)object + 1050) = count;
    *(unsigned char*)((char*)object + 1048) = value;
}

extern "C" void fn_03ca2b04(void* object, int value, int index, int count) {
    *(unsigned char*)((char*)object + 1072) = index;
    *(unsigned char*)((char*)object + 1073) = count;
    *(unsigned char*)((char*)object + 1071) = value;
}

extern "C" void* fn_03ca32fc(unsigned int, void* storage) { return storage; }

extern "C" unsigned fn_03ca47d0(void* p) { return *(unsigned*)((char*)p + 56); }

extern "C" void fn_03ca63cc(void* object) {
    *(int*)((char*)object + 60) = 0;
    *(unsigned short*)((char*)object + 56) = 0;
    *(unsigned short*)((char*)object + 64) = 0;
}

extern "C" int fn_03ca6a98(void* object, int value) {
    *(int*)((char*)object + 76) = value;
    return 0;
}

extern "C" void fn_03ca75dc(void* object) {
    *(unsigned short*)((char*)object + 56) = 0;
    *(int*)((char*)object + 60) = 0;
    *(unsigned short*)((char*)object + 64) = 0;
}

extern "C" int fn_03ca2fc4(void*, void*);

namespace {
struct Entry {
    char unknown_0[0x388];
    int id;
};
} // namespace

extern "C" int fn_03ca9244(void* key, void* table) {
    Entry* entry;
    int result;

    result = -1;
    entry = (Entry*)fn_03ca2fc4(table, key);
    if (entry != 0) {
        result = entry->id;
    }
    return result;
}

namespace {
struct Source {
    char unknown_0[0x78];
    int first;
    int second;
};
} // namespace

extern "C" int fn_03cab8e8(void* self, int* firstOut, int* secondOut) {
    if (firstOut == 0 || secondOut == 0) {
        return 0xFF676984;
    }
    Source* source = static_cast<Source*>(self);
    *firstOut = source->first;
    *secondOut = source->second;
    return 0;
}

extern "C" int fn_03cacab4(void*, void*);

extern "C" int fn_03caccb0(void* object, void* target) {
    void* value = target;
    int result = fn_03cacab4(object, value);
    if (result != 0) {
        return result;
    }
    *(void**)((char*)object + 0x18) = value;
    return 0;
}

extern "C" void* fn_03caed14(unsigned int, void* storage) { return storage; }

extern "C" void fn_03caf9b0(void* context, void* member);

extern "C" int fn_03caffac(void* context, void* member) {
    fn_03caf9b0(context, member);
    return 0;
}

extern "C" void* fn_03caffd0(unsigned int, void* storage) { return storage; }

extern "C" int fn_03cb0508(void*, int, void*, void*, void*, void*, void*);

extern "C" void fn_03cb268c(void* object) {
    fn_03cb0508(object, 1, 0, 0, 0, 0, 0);
    fn_03cb0508(object, 2, 0, 0, 0, 0, 0);
    fn_03cb0508(object, 3, 0, 0, 0, 0, 0);
}

extern "C" void* fn_03cb28fc(unsigned int, void* storage) { return storage; }

extern "C" void fn_03cb332c(void* p, unsigned v) { *(unsigned*)((char*)p + 520) = v; }

extern "C" void* fn_03cb33e0(void* context);

extern "C" void* fn_03cb33f0(void* context) { return fn_03cb33e0(context); }

extern "C" unsigned fn_03cb3410(void* context) {
    fn_03cb33e0(context);
    return 0u;
}

extern "C" void* fn_03cb3494(unsigned int, void* storage) { return storage; }

extern "C" long long fn_03cb3548(void* object) { return *(long long*)((char*)object + 144); }

extern "C" long long fn_03cb3554(void* object) { return *(long long*)((char*)object + 152); }

extern "C" void fn_03cb4204(void* p) { *(int*)((char*)p + 56) = 0; }

extern "C" void fn_03cb5c5c() {}

extern "C" void fn_03c92f98(void*);

extern "C" int fn_03cb5c60(void* context) {
    fn_03c92f98(context);
    return 0;
}

extern "C" void fn_03cb7cb8(unsigned int* output) {
    output[3] = 0u;
    output[2] = 0u;
    output[12] = 0u;
}

extern "C" void fn_03cb8e58(void* object) {
    *(int*)((char*)object + 48) = 0;
    *(int*)((char*)object + 52) = 0;
}

extern "C" void fn_03cbadd8(void* object) {
    *(unsigned short*)((char*)object + 56) = 0;
    *(int*)((char*)object + 60) = 0;
    *(unsigned short*)((char*)object + 64) = 0;
}

extern "C" void fn_03cbb60c(unsigned* output) {
    output[18] = 0u;
    output[17] = 0u;
    output[14] = 0u;
    output[16] = 0u;
    output[15] = 0u;
}

extern "C" void fn_03cbcd00(unsigned* output) {
    output[14] = 0u;
    output[21] = 0u;
    output[16] = 0u;
    output[17] = 0u;
    output[15] = 0u;
    output[20] = 0u;
    output[18] = 0u;
}

extern "C" void fn_03cbeae8(void* context);

extern "C" unsigned fn_03cbeb38(void* context) {
    fn_03cbeae8(context);
    return 0u;
}

extern "C" void* fn_03cbefd4(unsigned int, void* storage) { return storage; }

extern "C" void fn_03cc0398(void* object) {
    *(int*)((char*)object + 48) = 0;
    *(int*)((char*)object + 52) = 0;
}

extern "C" void fn_03cb76a4(void*);

extern "C" void fn_03cc2128(void* object) {
    *(int*)((char*)object + 72) = 0;
    *(int*)((char*)object + 76) = 0;
    *(int*)((char*)object + 80) = 0;
    fn_03cb76a4(object);
}

extern "C" void fn_03c92f6c(void* output);

extern "C" void fn_03cc18a8(void*);

extern "C" void fn_03cc2128(void* object);

extern "C" s32 data_103e4380;

extern "C" s32 data_103e6408;

namespace {
struct OutputObject {
    char unknown_0[0x28];
    s32* vtable;
};
} // namespace

extern "C" void* fn_03cc213c(void* object) {
    ((OutputObject*)object)->vtable = &data_103e4380;
    fn_03c92f6c(object);
    ((OutputObject*)object)->vtable = &data_103e6408;
    fn_03cc18a8((char*)object + 0x58);
    fn_03cc2128(object);
    return object;
}

extern "C" unsigned fn_03cc2e4c(void* p) { return *(unsigned*)((char*)p + 120); }

extern "C" void fn_03cc6294(void* object) {
    int offset = 56;
    int* second = (int*)((char*)object + 60);
    char* first = (char*)object + offset;
    *(int*)first = 0;
    *second = 0;
}

namespace {
struct Header {
    unsigned short kind;
    unsigned short variant;
};
} // namespace

extern "C" int fn_03cc85bc(void* object, int* size_out) {
    if (object == 0 || size_out == 0) {
        return -1;
    }
    if ((unsigned int)(((Header*)object)->kind - 3) >= 9U ||
        (((Header*)object)->variant != 1 && ((Header*)object)->variant != 2 &&
         ((Header*)object)->variant != 6)) {
        return -2;
    }
    *size_out = 0x27CCC;
    return 0;
}

extern "C" int fn_03cca248(void* object) {
    return (*(int*)((char*)object + 103900)) - (*(int*)((char*)object + 103892));
}

extern "C" int fn_03ccc6f4(int dividend, int divisor) {
    int remainder = dividend;
    int quotient = 0;
    if (remainder >= divisor) {
        do {
            remainder -= divisor;
            quotient += 1;
        } while (remainder >= divisor);
    }
    return quotient;
}

extern "C" int fn_03cd5888(int value) { return (value + 65536) + 9548; }

extern "C" int fn_03cd5894(int value) { return (value + 65536) + 15692; }

extern "C" int fn_03cd7d0c(int value) { return (value + 65536) + 29584; }

extern "C" int fn_03cd7d18(int value) { return (value + 131072) - 29808; }

extern "C" int fn_03cd7d24(int value) { return (value + 131072) - 29712; }

namespace {
struct Block {
    char unknown_0[0xC];
    int value_c;
    char member_10[0xA0];
    int value_b0;
};
} // namespace

extern "C" void fn_03ccc65c(void*, void*, int);

extern "C" void fn_03cde9f4(void* dest, void* source) {
    fn_03ccc65c(((Block*)dest)->member_10, ((Block*)source)->member_10, 0x8C);
    ((Block*)dest)->value_b0 = ((Block*)source)->value_b0;
    ((Block*)dest)->value_c = ((Block*)source)->value_c;
}

extern "C" int fn_03cdf6c0(int value, const signed char* table, int last, bool ascending) {
    if (value <= table[0])
        return table[0];
    if (value >= table[last])
        return table[last];
    if (ascending) {
        last = 0;
        while (table[last] < value)
            ++last;
        return table[last];
    } else {
        int index = last;
        while (table[index] > value)
            --index;
        return table[index];
    }
}

extern "C" int fn_03ce1384(void* object) {
    return (*(int*)((char*)object + 20)) - (*(int*)((char*)object + 16));
}

extern "C" unsigned char data_105b891c[];

extern "C" void* fn_03ce2158() { return data_105b891c; }
