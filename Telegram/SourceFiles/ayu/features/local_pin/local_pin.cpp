// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "ayu/features/local_pin/local_pin.h"

#include "ayu/ayu_settings.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "history/history.h"
#include "main/main_session.h"

namespace AyuFeatures::LocalPin {
namespace {

// 位于服务端置顶区间之下、未读/日期排序键之上（见 Dialogs::Entry）。
constexpr auto kSortBase = 0xFFFFFFFE00000000ULL;

} // namespace

bool IsPinned(Main::Session &session, uint64 peerId) {
	return AyuSettings::getInstance().localPinnedDialogOrder(
		session.userId().bare,
		peerId
	).has_value();
}

std::optional<uint64> TrySortKey(Main::Session &session, uint64 peerId) {
	const auto order = AyuSettings::getInstance().localPinnedDialogOrder(
		session.userId().bare,
		peerId
	);
	if (!order || !*order) {
		return std::nullopt;
	}
	return kSortBase + *order;
}

bool Toggle(not_null<History*> history) {
	auto &settings = AyuSettings::getInstance();
	const auto userId = history->session().userId().bare;
	const auto peerId = history->peer->id.value;
	const auto pinned = !settings.localPinnedDialogOrder(
		userId,
		peerId
	).has_value();
	settings.setLocalPinnedDialog(userId, peerId, pinned);
	auto id = PeerId();
	id.value = peerId;
	if (const auto loaded = history->owner().historyLoaded(id)) {
		loaded->updateChatListSortPosition();
	}
	return pinned;
}

} // namespace AyuFeatures::LocalPin
