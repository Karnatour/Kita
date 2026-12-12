#pragma once

#ifndef NOMINMAX
//github.com/skypjack/entt/wiki/Frequently-Asked-Questions#warning-c4003-the-min-the-max-and-the-macro
#define NOMINMAX
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <Windows.h>
#include <dwmapi.h>

#undef NEAR
#undef FAR
#undef near
#undef far
#undef OPAQUE
#undef TRANSPARENT

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <tuple>
#include <filesystem>
#include <chrono>
#include <ranges>
#include <fstream>
#include <expected>
#include <span>
#include <thread>
#include <typeindex>
#include <format>
#include <type_traits>
#include <cstring>
#include <cstddef>
#include <typeinfo>
#include <array>

#include <glm/glm.hpp>
#include <magic_enum/magic_enum.hpp>
#include <xxhash.h>
#include <Jolt/Jolt.h>

#include "Core/Logger.h"
#include "File/FileReader.h"
#include "Core/Assert.h"
#include "Core/Profiler.h"
#include "Util/StringUtil.h"