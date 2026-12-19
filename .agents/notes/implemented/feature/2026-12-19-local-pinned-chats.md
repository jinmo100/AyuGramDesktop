# Agent Note: 纯本地置顶会话

Status: implemented

## Problem

Telegram 服务端按 help.getAppConfig 下发的 dialogs_pinned_limit_default / dialogs_pinned_limit_premium 限制主聊天列表置顶数量（非 Premium 默认 5，Premium 默认 10），超过上限时 messages.toggleDialogPin 返回 400 PINNED_DIALOGS_TOO_MUCH。仅放宽客户端上限会被服务端拒绝，并在下次同步 getPinnedDialogs 时丢失，因此需要一个不依赖服务端、在官方服务器上也能置顶更多会话的本地方案。

## Decision

主聊天列表新增独立的“本地置顶 / 取消本地置顶”右键菜单项，与 Telegram 置顶共存、互不替代：

1. 本地置顶状态按账号保存在 tdata/ayu_settings.json 的 localPinnedDialogs 字段，格式为账号 ID 到 {peer ID: 递增排序号} 的映射；新置顶的排序号最大，因此排在本地置顶区最前，没有数量上限，不联网也不同步。
2. 只作用于主聊天列表：Dialogs::Entry::computeSortPosition 只在 filterId == 0 且历史不属于归档时读取本地置顶。排序键位于服务端置顶区间之下、未读/日期排序键之上，所以本地置顶排在 Telegram 置顶之后、普通会话之前；同一会话同时被服务端置顶和本地置顶时只按服务端置顶位置显示一次。
3. 菜单只在主列表的普通会话右键菜单出现；自定义文件夹、归档、收藏夹子列表、论坛话题、折叠社区成员不提供该动作。切换本地置顶只调用 Entry::updateChatListSortPosition() 重排当前列表，不发送任何 MTP 请求。
4. 不提供本地置顶区内的拖拽重排；顺序由持久化排序号决定（后置顶的在前）。

## Consequences

- 非 Premium 账号也能在主列表置顶任意多个会话；原有 Telegram 置顶的跨设备同步和 5/10 上限不变。
- 本地置顶只在本机、本账号的 tdata 中生效，换设备或换数据目录不会恢复。
- 归档或删除会话不会清理设置里的本地置顶记录；取消归档或会话重新出现且 peer ID 仍存在时，会重新按本地置顶排序。
- 不能拖拽调整本地置顶顺序，只能取消后再重新置顶。

## Alternatives considered

- **让原“置顶到顶部”在服务端超限时自动落到本地置顶**：体验最接近无缝，但服务端置顶与本地置顶的双状态在取消、重排、跨端同步时复杂度明显更高，先保持两个独立动作。
- **直接用本地置顶替换官方置顶**：会失去 Telegram 的跨设备置顶同步，还要迁移已有服务端置顶状态，影响面过大。
- **把本地置顶存进 AyuDatabase（SQLite）**：数据量很小且本身是本地账号级设置，放进已有 ayu_settings.json 更简单，也无需表结构迁移。
- **排序键用列表下标**：新增置顶会让已有项下标整体后移，需要批量刷新所有本地置顶项；改为持久化递增排序号后只刷新被切换的那一项。
