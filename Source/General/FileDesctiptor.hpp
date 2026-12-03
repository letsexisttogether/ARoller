#pragma once

#include <filesystem>

namespace ARLL
{
    class FileDescriptor
    {
    public:
        FileDescriptor() = default;

        FileDescriptor(const FileDescriptor&) = delete;
        FileDescriptor(FileDescriptor&& fileDesc) noexcept;

        FileDescriptor(const std::filesystem::path& filePath,
            const std::uint32_t flags);

        ~FileDescriptor();

        auto IsDescEmpty() const noexcept -> bool;

        auto operator = (const FileDescriptor&)
            -> FileDescriptor& = delete;
        auto operator = (FileDescriptor&&)
            -> FileDescriptor& = delete;

        auto operator * () -> std::int32_t;

    private:
        static constexpr auto s_EmptyDescCode = -1;

    private:
        std::int32_t m_RawDesc{ s_EmptyDescCode };
    };
};
