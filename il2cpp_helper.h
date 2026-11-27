#pragma once
// Name-based Il2Cpp lookups via libil2cpp.so's exported C API. No hard-coded offsets,
// so it keeps working across game updates as long as class/method names stay the same.
namespace il2 {
bool Init();                                                  // true once libil2cpp is loaded
void* Class(const char* assembly, const char* ns, const char* name);
void* Method(void* klass, const char* name, int argc);        // static or instance
void* MethodPtr(void* method);                                // native function address (for hooking)
void* Invoke(void* method, void* obj, void** args);           // returns boxed object or null
void* Unbox(void* boxed);                                     // pointer to the value inside
}
