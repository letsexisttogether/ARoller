#pragma once

#include <cstdint>

auto main(std::int32_t argc, char** argv) -> std::int32_t;

namespace ARLL
{
    class Application final
    {
    public:
        /**
        * @brief Returns globally shared Application instance
        * @details Initializes the instance at first call
        */
        static auto GetApplication() -> Application&;
        
    private:
        Application() noexcept;

        auto Execute() -> std::int32_t;

        Application(const Application&) = delete;
        auto operator = (const Application&) -> Application& = delete;

    private:
        /**
        * @brief Sets outside-provided arguments 
        * @details It's better to change the API of GetApplication
        */
        auto SetArgs(const std::int32_t argc,
            const char* const * const argv) -> void;

    private:
        friend auto ::main(std::int32_t argc, char** argv) -> std::int32_t;

    private:
        bool m_IsInit{};
        std::int32_t m_Argc{};
        const char* const * m_Argv{};
    };
};
