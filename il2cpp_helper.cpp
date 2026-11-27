#include "il2cpp_helper.h"
#include <dlfcn.h>
namespace il2 {
using P = void*;
static void* lib;
static P (*domain_get)();
static P (*thread_attach)(P);
static P (*asm_open)(P, const char*);
static P (*asm_image)(P);
static P (*class_from_name)(P, const char*, const char*);
static P (*get_method)(P, const char*, int);
static P (*invoke)(P, P, void**, P*);
static P (*unbox)(P);
static P domain;

bool Init() {
    if (domain) return true;
    lib = dlopen("libil2cpp.so", RTLD_NOW | RTLD_NOLOAD);
    if (!lib) return false;
#define R(f, n) f = (decltype(f))dlsym(lib, n); if (!f) return false;
    R(domain_get, "il2cpp_domain_get") R(thread_attach, "il2cpp_thread_attach")
    R(asm_open, "il2cpp_domain_assembly_open") R(asm_image, "il2cpp_assembly_get_image")
    R(class_from_name, "il2cpp_class_from_name") R(get_method, "il2cpp_class_get_method_from_name")
    R(invoke, "il2cpp_runtime_invoke") R(unbox, "il2cpp_object_unbox")
#undef R
    domain = domain_get();
    if (domain) thread_attach(domain);
    return domain != nullptr;
}
void* Class(const char* a, const char* ns, const char* n) {
    if (!Init()) return nullptr;
    P as = asm_open(domain, a); if (!as) return nullptr;
    return class_from_name(asm_image(as), ns, n);
}
void* Method(void* k, const char* n, int argc) { return k ? get_method(k, n, argc) : nullptr; }
void* MethodPtr(void* m) { return m ? *(void**)m : nullptr; }  // MethodInfo begins with methodPointer
void* Invoke(void* m, void* obj, void** args) {
    if (!m) return nullptr;
    P exc = nullptr; P r = invoke(m, obj, args, &exc);
    return exc ? nullptr : r;
}
void* Unbox(void* b) { return b ? unbox(b) : nullptr; }
}
