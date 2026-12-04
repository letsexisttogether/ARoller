#include <cstdint>

#include "Application/Application.hpp"

auto main(std::int32_t argc, char** argv) -> std::int32_t
{
    auto& app = ARLL::Application::GetApplication();
    app.SetArgs(argc, argv);

    return app.Execute();
}
