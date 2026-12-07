#pragma once 

// TODO #1: Move to ASYS
namespace ASYS
{
    #define ASYSDeclareGet(type, name)                                      \
        auto Get##name() const noexcept -> type

    #define ASYSDeclareIsGet(type, name)                                    \
        auto Is##name() const noexcept -> bool

    #define ASYSDeclareSet(type, name)                                      \
        auto Set##name(const type name) -> void

    #define ASYSDeclareGetSet(type, name)                                   \
        ASYSDeclareGet(type, name);                                         \
        ASYSDeclareSet(type, name)                     

    #define ASYSDefineGetPrivate(getName, className, name, code)            \
        auto className::getName##name() const noexcept                      \
            -> decltype(className::getName##name())                         \
        {                                                                   \
            return code;                                                    \
        }


    #define ASYSDefineGet(className, name, code)                            \
        ASYSDefineGetPrivate(Get, className, name, code)                    \

    #define ASYSDefineIsGet(className, name, code)                          \
        ASYSDefineGetPrivate(Is, className, name, code)
};
