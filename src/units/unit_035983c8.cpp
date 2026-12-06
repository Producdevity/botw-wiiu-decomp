typedef float f32;

extern "C" void fn_03597158(void*);

extern "C" int fn_03ba9c30(void*);

struct LinearRamp;

extern "C" void fn_03bb5814(LinearRamp*);

namespace {
struct RampValueTarget {
    unsigned char unknown_0[4];
    unsigned char member_4;
    unsigned char unknown_5[7];
    f32 value_c;
    unsigned char unknown_10[4];
    f32 value_14;
};
} // namespace

extern "C" void fn_035971e0(void* object) {
    if (static_cast<RampValueTarget*>(object)->value_c !=
        static_cast<RampValueTarget*>(object)->value_14) {
        fn_03bb5814(reinterpret_cast<LinearRamp*>(&static_cast<RampValueTarget*>(object)->value_c));
    }
    if (fn_03ba9c30(&static_cast<RampValueTarget*>(object)->member_4) != 0) {
        fn_03597158(object);
    }
}
