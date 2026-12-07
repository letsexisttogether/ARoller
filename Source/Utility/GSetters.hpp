#pragma once 

// TODO #1: Move to ASYS
namespace ASYS
{
    #define ASYSDeclareGet(type, name)                                      \
        auto Get##name() const noexcept -> type

    #define ASYSDeclareSet(type, name)                                      \
        auto Set##name(const type name) -> void

    #define ASYSDeclareGetSet(type, name)                                   \
        ASYSDeclareGet(type, name);                                         \
        ASYSDeclareSet(type, name)                     

    #define ASYSDefineGet(className, name, code)                      \
        auto className::Get##name() const noexcept                          \
            -> decltype(className::Get##name())\
        {                                                                   \
            return code;                                                    \
        }
};
