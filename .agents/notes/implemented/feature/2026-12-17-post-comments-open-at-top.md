# Agent Note: 帖子评论区未指定目标时从头展示

Status: implemented

## Problem

从热度榜单的卡片进入帖子后再点开评论，评论区停在最下方的最新评论，要看第一条回复需要往上滚。实测发现这不是榜单导航本身造成的：频道帖子的评论初始定位（滚到 "Discussion started" 分隔符）只在评论从未读过（`computeInboxReadTillFull() == MsgId(1)`）时生效；已读帖子再次打开时评论 memento 没有设置 `aroundPosition`，`RepliesList` 从最新一端取数据并落到底部。榜单里多是之前浏览过的老帖，所以从榜单进入时更容易遇到。

## Decision

评论帖子的入口没有指定具体评论（`commentId == 0`）时，一律按“从第一条回复开始”处理：

1. `ChatMemento` 构造时（`highlightId` 为空）通过 `repliesRootId` 查回根消息；若它 `isDiscussionPost()` 为真，就把列表 memento 的 `aroundPosition` 与 `scrollTopState` 设为 `Data::MinMessagePosition`。上游重构移除了评论专用的 `ChatMemento::Comments` 标签构造，这段判断因此放在通用构造路径里；论坛 topic 的根消息不是 discussion post，不受影响。
2. `ChatWidget::restoreState` 对 `isDiscussionPost()` 的评论帖子去掉 `computeInboxReadTillFull() == MsgId(1)` 限制，只要没有 `highlightId` 就通过 `overrideInitialScroll` 滚到 "Discussion started" 分隔符。
3. 带 `commentId` 的入口（从某条评论的链接或高亮跳转）保持原有定位逻辑，不受影响。

## Consequences

从任意入口点开帖子的评论（含从榜单进入、以及已经读过的老帖）都从第一条回复开始显示；想追最新评论需要自己滚到底。论坛 topic 与 sublist 的初始滚动逻辑没有改动，`restoreState` 的覆盖滚动也只对 `isDiscussionPost()` 为真的帖子生效。

## Alternatives considered

- **只在榜单进入时强制从头**：需要让榜单导航把“来自榜单”状态带进评论 section，且正常帖子已读后再点评论仍会落到底部，不符合“正常帖子应该从第一条回复开始”的预期。
- **放宽 `ChatWidget::restoreState` 的读状态判断即可，不改 memento**：仅去掉 restoreState 的条件还不够，`ListWidget::restoreState` 仍会按空的 `aroundPosition` 请求最新一屏，初始位置仍会是底部；所以两处一起改。
- **改 `RepliesList` 默认行为**：会影响所有回复列表（含论坛 topic），波及面大；把改动收在评论帖子的 memento 初始化与恢复逻辑更精确。
