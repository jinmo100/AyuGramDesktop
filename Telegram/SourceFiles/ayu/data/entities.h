// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>

using ID = long long;

class AyuMessageBase {
public:
	ID fakeId = 0;
	ID userId = 0;
	ID dialogId = 0;
	ID groupedId = 0;
	ID peerId = 0;
	ID fromId = 0;
	ID topicId = 0;
	int messageId = 0;
	int date = 0;
	int flags = 0;
	int editDate = 0;
	int views = 0;
	int fwdFlags = 0;
	ID fwdFromId = 0;
	std::string fwdName;
	int fwdDate = 0;
	std::string fwdPostAuthor;
	std::string postAuthor;
	int replyFlags = 0;
	int replyMessageId = 0;
	ID replyPeerId = 0;
	int replyTopId = 0;
	bool replyForumTopic = false;
	std::vector<char> replySerialized;
	std::vector<char> replyMarkupSerialized;
	int entityCreateDate = 0;
	std::string text;
	std::vector<char> textEntities;
	std::string mediaPath;
	std::string hqThumbPath;
	int documentType = 0;
	std::vector<char> documentSerialized;
	std::vector<char> thumbsSerialized;
	std::vector<char> documentAttributesSerialized;
	std::string mimeType;

};

class DeletedMessage : public AyuMessageBase {
};

class EditedMessage : public AyuMessageBase {
};

class DeletedDialog {
public:
	ID fakeId = 0;
	ID userId = 0;
	ID dialogId = 0;
	ID peerId = 0;
	std::unique_ptr<int> folderId; // nullable
	int topMessage = 0;
	int lastMessageDate = 0;
	int flags = 0;
	int entityCreateDate = 0;

};

class RegexFilter {
public:
	std::vector<char> id;
	std::string text;
	bool enabled = false;
	bool reversed = false;
	bool caseInsensitive = false;
	std::optional<ID> dialogId; // nullable

	bool operator==(const RegexFilter &other) const {
		return id == other.id
			&& text == other.text
			&& caseInsensitive == other.caseInsensitive
			&& reversed == other.reversed
			&& dialogId == other.dialogId
			&& enabled == other.enabled;
	}

};

class RegexFilterGlobalExclusion {
public:
	ID fakeId = 0;
	ID dialogId = 0;
	std::vector<char> filterId;

	bool operator==(const RegexFilterGlobalExclusion &other) const {
		return dialogId == other.dialogId && filterId == other.filterId;
	}

};

class SpyMessageRead {
public:
	ID fakeId = 0;
	ID userId = 0;
	ID dialogId = 0;
	int messageId = 0;
	int entityCreateDate = 0;

};

class SpyMessageContentsRead {
public:
	ID fakeId = 0;
	ID userId = 0;
	ID dialogId = 0;
	int messageId = 0;
	int entityCreateDate = 0;

};

enum class TopPostMediaType : int {
	None = 0,
	Photo = 1,
	Video = 2,
	Document = 3,
	Grouped = 4,
};

class ChannelTopPost
{
public:
	ID id = 0;
	ID channelId = 0;
	ID groupedId = 0;
	std::string textSnippet;
	std::string reactionsJson;
	int messageId = 0;
	int date = 0;
	int reactionsCount = 0;
	int commentsCount = 0;
	int viewsCount = 0;
	int mediaType = 0;
	int scanTime = 0;
	int groupedCount = 1;
	int positiveCount = 0;
	int negativeCount = 0;

	[[nodiscard]] TopPostMediaType type() const {
		return static_cast<TopPostMediaType>(mediaType);
	}
	void setType(TopPostMediaType t) {
		mediaType = static_cast<int>(t);
	}
	[[nodiscard]] bool isGrouped() const {
		return type() == TopPostMediaType::Grouped || groupedId != 0;
	}

	bool operator==(const ChannelTopPost &other) const {
		return channelId == other.channelId
			&& messageId == other.messageId
			&& date == other.date
			&& reactionsCount == other.reactionsCount
			&& commentsCount == other.commentsCount
			&& viewsCount == other.viewsCount
			&& textSnippet == other.textSnippet
			&& mediaType == other.mediaType
			&& reactionsJson == other.reactionsJson
			&& scanTime == other.scanTime
			&& groupedId == other.groupedId
			&& groupedCount == other.groupedCount;
	}

};

class ChannelTopPostState
{
public:
	ID channelId = 0;
	int sortOrder = 0;
	int filter = 0;
	int scanWindow = 0;
	int oldestScannedId = 0;
	int lastScanTime = 0;
	int lastAccessTime = 0;

	bool operator==(const ChannelTopPostState &other) const {
		return channelId == other.channelId
			&& sortOrder == other.sortOrder
			&& filter == other.filter
			&& scanWindow == other.scanWindow
			&& oldestScannedId == other.oldestScannedId
			&& lastScanTime == other.lastScanTime
			&& lastAccessTime == other.lastAccessTime;
	}

};

class ChannelTopPostScanRange
{
public:
	ID id = 0;
	ID channelId = 0;
	int fromDate = 0;
	int toDate = 0;
	int fromId = 0;
	int toId = 0;
	int messagesScanned = 0;
	int lastScanTime = 0;

	bool operator==(const ChannelTopPostScanRange &other) const {
		return channelId == other.channelId
			&& fromDate == other.fromDate
			&& toDate == other.toDate
			&& fromId == other.fromId
			&& toId == other.toId
			&& messagesScanned == other.messagesScanned
			&& lastScanTime == other.lastScanTime;
	}

};
