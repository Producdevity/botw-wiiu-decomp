extern "C" {
extern unsigned char data_1047c108;
}

extern "C" unsigned char fn_03713e70(void) { return data_1047c108; }

extern "C" void fn_03714238(void* object) { *(unsigned char*)(*(char**)object + 135) = 0; }

namespace {
struct InferredInner {
    unsigned char padding_0[112];
    float value;
};

struct InferredObject {
    InferredInner* inner;
};
} // namespace

extern "C" float fn_03715ec4(const InferredObject* object) { return object->inner->value; }

typedef int s32;

typedef float f32;

extern "C" int fn_03715d24(void);

extern "C" f32 data_1030afec;

namespace {
struct Settings {
    char padding_0[4];
    f32 value;
};
} // namespace

extern "C" f32 fn_037162d8(void) {
    Settings* settings;

    settings = (Settings*)fn_03715d24();
    if (settings == 0) {
        return data_1030afec;
    }
    return settings->value;
}

extern "C" void fn_0385e8b4(int);

extern "C" void fn_03716e34(void* object) { fn_0385e8b4(*(int*)object); }

extern "C" unsigned data_105594f4;

extern "C" float data_105594f8;

extern "C" float data_105594fc;

extern "C" unsigned data_10559500;

extern "C" const float data_1030b18c;

extern "C" const float data_1030b190;

extern "C" void fn_03716e3c() {
    data_105594f4 = 0;
    data_105594f8 = data_1030b18c;
    data_105594fc = data_1030b190;
    data_10559500 = 0x8004efu;
}
