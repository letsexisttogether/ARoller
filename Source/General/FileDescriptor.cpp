#include "FileDesctiptor.hpp"

#include <string>
#include <stdexcept>

#include <fcntl.h>
#include <unistd.h>

using namespace std::string_literals;

namespace ARLL
{

    FileDescriptor::FileDescriptor(FileDescriptor&& fileDesc) noexcept
    {
         m_RawDesc = fileDesc.m_RawDesc;
         fileDesc.m_RawDesc = s_EmptyDescCode;
    }

    FileDescriptor::FileDescriptor(const std::filesystem::path& filePath,
        const std::uint32_t flags) 
        : m_RawDesc{ ::open(filePath.c_str(), flags) }
    {
        if (IsDescEmpty())
        {
            throw std::runtime_error
            { 
                "Can't open file \""s + filePath.c_str() + "\""
            };
        }
    }

    FileDescriptor::~FileDescriptor()
    {
        if (!IsDescEmpty())
        {
            ::close(m_RawDesc);
        }
    }

    auto FileDescriptor::IsDescEmpty() const noexcept -> bool
    {
        return m_RawDesc == s_EmptyDescCode;
    }

    auto FileDescriptor::operator * () -> std::int32_t
    {
        return m_RawDesc;
    }
};
