include(FetchContent)

FetchContent_Declare(
    hidapi
    GIT_REPOSITORY https://github.com/libusb/hidapi.git
    GIT_TAG hidapi-0.15.0
)

FetchContent_MakeAvailable(hidapi)
