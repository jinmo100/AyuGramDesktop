// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include "base/basic_types.h"

#include <optional>

namespace Main {
class Session;
} // namespace Main

class History;

namespace AyuFeatures::LocalPin {

[[nodiscard]] bool IsPinned(Main::Session &session, uint64 peerId);
[[nodiscard]] std::optional<uint64> TrySortKey(
	Main::Session &session,
	uint64 peerId);
[[nodiscard]] bool Toggle(not_null<History*> history);

} // namespace AyuFeatures::LocalPin
