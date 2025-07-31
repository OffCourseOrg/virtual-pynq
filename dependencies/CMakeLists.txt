include(FetchContent)

FetchContent_Declare(
  SDL3
  URL       https://github.com/libsdl-org/SDL/archive/refs/tags/release-3.2.18.tar.gz
  URL_HASH  MD5=efb599fd061b2e943502dcc377ceedd9
)
FetchContent_Declare(
  SDL3_image
  URL       https://github.com/libsdl-org/SDL_image/archive/refs/tags/release-3.2.4.tar.gz
  URL_HASH  MD5=e190316ff34f87a80dd6f030915b0e97
)

add_subdirectory(SDL3)
add_subdirectory(SDL3_image)