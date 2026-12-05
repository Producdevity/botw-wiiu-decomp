extern "C" void* fn_04345878(void* p) { return (char*)p + 32; }

extern "C" void* fn_04345880(void* p) { return (char*)p + 32; }

extern "C" void* fn_04345888(void* p) { return (char*)p + 32; }

extern "C" void* fn_043458a0(void* p) { return (char*)p + 48; }

extern "C" float fn_04347730(float x, float y) { return y < x ? x : y; }

// Observed behavior: select float by ordered less-than comparison. Original types and names are
// unknown.
extern "C" float fn_04347830(float left, float right) { return left < right ? left : right; }

extern "C" void fn_04347860(__vec2x32float__* output, float x, float y, float z, float w) {
    const __vec2x32float__ first = {x, y};
    const __vec2x32float__ second = {z, w};
    output[0] = first;
    output[1] = second;
}

extern "C" void fn_0434793c(const __vec2x32float__* input, __vec2x32float__* output) {
    output[0] = input[0];
    output[1] = input[1];
}
