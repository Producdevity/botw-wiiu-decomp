extern "C" void fn_02e56268(int);

extern "C" void fn_02e563e0(int value) { fn_02e56268(value); }

struct Opaque_02e563e4 {
    unsigned char handle[12];
    int source;
    int state;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02e563e4(Opaque_02e563e4* self, int source) {
    if (source) {
        fn_0378da14(self);
        self->source = source;
        self->state = 2;
    }
}

namespace {
struct ValueModeSetter {
    char unknown_0[0xC];
    int value;
    int mode;
};
} // namespace

extern "C" void fn_0378dc60(int, int);

extern "C" void fn_02e56548(int object, int other, int value) {
    ValueModeSetter* self = reinterpret_cast<ValueModeSetter*>(object);
    fn_0378dc60(object, other);
    self->value = value;
    self->mode = 2;
}

namespace {
struct Pair {
    char unknown_0[0xC];
    int first;
    int second;
};
} // namespace

extern "C" void fn_02e5658c(int destination, int source) {
    Pair* dst = (Pair*)destination;
    Pair* src = (Pair*)source;
    fn_0378dc60(destination, source);
    int first = src->first;
    dst->first = first;
    dst->second = src->second;
}

extern "C" int data_10467e08;

extern "C" int fn_02e57cac() { return data_10467e08; }

extern "C" void fn_02e57de0(char* self, unsigned expected) {
    if (*(unsigned*)(self + 16) == expected)
        *(unsigned*)(self + 16) = 0;
}

extern "C" void fn_02e57e78(int a0) {}

extern "C" int data_10467e10;

extern "C" void fn_02e58568(int value) { data_10467e10 = value; }

extern "C" void* fn_02da9ff8(void);

extern "C" int fn_02de33e8(void*, void*);

extern "C" int fn_033a2c28(void);

extern "C" void* data_104640d8;

extern "C" int fn_02e5c308(void) {
    int sp8;
    void* object;
    if (fn_033a2c28() == 0 || (object = fn_02da9ff8()) == 0 ||
        *((unsigned char*)object + 0x7C) == 0) {
        int result = 0;
        return result;
    }
    if (data_104640d8 == 0) {
        return 1;
    }
    sp8 = 3;
    return fn_02de33e8(data_104640d8, &sp8);
}

extern "C" int fn_02e5f09c() { return 0; }

extern "C" {
extern float data_102164c0;
}

extern "C" float fn_02e5f0a4(void) { return data_102164c0; }
