#pragma once

struct Service {
    virtual bool Initialize(void* configuration) {}
    virtual void Shutdown() {}

}; // struct Service

#define RAPTOR_DECLARE_SERVICE(Type) static Type* Instance();