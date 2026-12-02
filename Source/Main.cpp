#include <iostream>
#include <cstdint>
#include <fstream>
#include <linux/input.h>

using namespace std::string_literals;

auto main() -> std::int32_t
{
    std::cout << "Hello, ARoller" << std::endl;

    try
    {
        auto controllerStream = std::fstream
        { 
            "/dev/input/event9",
            std::ios::binary | std::ios::in
        };

        if (!controllerStream)
        {
            throw std::runtime_error
            { 
                "Can't open file for controller. State: "s + 
                    std::to_string(controllerStream.rdstate())
            };
        }

        auto inputEvent = input_event{};

        while (controllerStream.read(reinterpret_cast<char*>
            (&inputEvent), sizeof(inputEvent)))
        {
            std::cout << "EVENT FOUND:\n" << "Time: " << inputEvent.time.tv_sec
                << "(s) Code: " << inputEvent.code << " Type: " 
                << inputEvent.type << " Value: "<< inputEvent.value << '\n';
        }
    }
    catch (const std::exception& exp)
    {
        std::cout << "[ARoller::Error] " << exp.what() << std::endl;

        return EXIT_FAILURE;
    }


    return EXIT_SUCCESS;
}
