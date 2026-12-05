// Host-only renderer interface fake; production uses the pinned template header.
#pragma once
#include <cstdint>
#include <string_view>
namespace ps5::demo {
enum class Color : std::uint32_t { background, white, cyan, yellow };
class Canvas { public: void clear(Color) noexcept; void text(unsigned,unsigned,std::string_view,unsigned,Color) noexcept; };
using DrawScene=void(*)(Canvas&) noexcept;
[[noreturn]] void run_frames(DrawScene,std::string_view) noexcept;
}
