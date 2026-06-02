# 俄罗斯方块 — 程序完整执行流程

---

## 第一步：程序启动 — `main()`

```c
int main(void) {
    srand((unsigned)time(NULL));          // ① 初始化随机数种子
    rank_load_from_file("rank.txt");      // ② 从文件加载历史排行榜
    int end = run_game_raylib() ? 0 : 1;  // ③ 进入游戏主循环
    rank_save_to_file("rank.txt");        // ④ 退出时保存排行榜
    return end;
}
```

**涉及的全局变量初始值：**

| 变量 | 初始值 | 含义 |
|------|--------|------|
| `board[20][10]` | 全 0 | 棋盘，0=空格，1=有方块 |
| `cur_h` / `cur_w` | 0 / 0 | 当前活动方块的左上角坐标 |
| `cur_type` / `cur_rot` | 0 / 0 | 当前方块类型和旋转状态 |
| `score` | 0 | 分数 |
| `total_lines` | 0 | 总消行数 |
| `level` | 1 | 等级 |
| `current_drop_speed` | 1200 | 自动下落间隔(毫秒) |
| `head` (score.c) | NULL | 排行榜链表头指针 |

---

## 第二步：进入 `run_game_raylib()` — 初始化

```c
InitWindow(640, 620, "My Tetris");   // 创建图形窗口
SetTargetFPS(60);                     // 锁定60帧/秒
```

**然后初始化 6 个局部变量（标志位）：**

| 变量 | 初始值 | 含义 |
|------|--------|------|
| `started` | **0** | 游戏是否已开始（0=没开始，1=进行中） |
| `game_over` | **0** | 当前局是否结束（0=进行中，1=已结束） |
| `score_saved` | **0** | 分数是否已保存（0=未保存，1=已保存） |
| `name_buf[32]` | `"Player"` | 玩家名字缓冲区 |
| `name_len` | 6 | 当前名字长度 |
| `drop_ms` | 0.0 | 下落计时器累计值 |

---

## 第三步：主循环 `while (!WindowShouldClose())` — 逐行拆解

循环体结构是一个 if-else 链 + 最后一行绘图，共 **5 个入口**：

```
第203行  if (!started)              → 分支A（开始界面）
第223行  if (!game_over)            → 分支B（游戏进行中）
第248行  else if (!score_saved)     → 分支C（结束，等输入名字）
第266行  else if (IsKeyPressed)     → 分支D（结束，等返回菜单）
第275行  draw_board_raylib(...)     → 每帧必定执行
```

每次 while 循环只走 **一个** 分支（A/B/C/D 互斥），然后必定执行第275行绘图。

---

### 分支A：`if (!started)` — 第203行

**进入条件：** `started == 0`

逐行拆解：

| 行号 | 代码 | 检测什么 | 后果 |
|------|------|----------|------|
| 204 | `if (IsKeyPressed(KEY_ESCAPE))` | 按了 Esc | `break;` 跳出 while，程序结束 |
| 207 | `if (IsKeyPressed(KEY_ENTER))` | 按了 Enter | 执行 209~217 行（初始化游戏），详见下方 |
| 219 | `draw_start_screen()` | — | 画开始界面（标题、按键说明、排行榜） |
| 220 | `continue;` | — | **回到 while 顶部**，跳过第275行 |

---

#### 第207行按 Enter 后执行的代码块（209~217行）：

```c
start_new_round();                                         // ①
started = 1;                                               // ②
game_over = 0;                                             // ③
score_saved = 0;                                           // ④
strncpy(name_buf, "Player", sizeof(name_buf) - 1);         // ⑤
name_buf[sizeof(name_buf) - 1] = '\0';                    // ⑥
name_len = 6;                                              // ⑦
drop_ms = 0.0f;                                            // ⑧
```

#### 这个代码块怎么"退出"开始界面？

**它不是当场退出。它只是改了标志位。** 真正的画面切换发生在下一帧：

```
【本帧】                              【下一帧】
  Enter 被检测到                        while 回到顶部
  → 执行上面 ①~⑧ 共 8 行代码           → 判断 if (!started)
  → started 变成 1                     → started=1，条件为假
  → 继续往下走到第219行                 → 跳过整个分支A
     draw_start_screen() 画开始界面     → 进入分支B（游戏进行中）
  → 第220行 continue 回到 while 顶部    → 画面变成游戏界面！
```

**关键点：按 Enter 的这一帧，画面还是开始界面。下一帧才变成游戏画面。** 不过每帧只有 ~16ms（60FPS），人眼完全看不出来，感觉像是"按了 Enter 马上进入游戏"。

#### 逐句解释每行代码的作用：

| 行 | 代码 | 做了什么 | 为什么需要 |
|----|------|----------|------------|
| ① | `start_new_round()` | 调用 `reset_game()` 清空棋盘/分数/等级，再调用 `spawn_piece()` 随机生成第一个方块 | 准备一局全新游戏的初始状态 |
| ② | `started = 1` | 标志位改为 1 | **这是核心！下次循环 `!started` 为假，跳过分支A** |
| ③ | `game_over = 0` | 标为未结束 | 如果是从"上一局结束→回到菜单→再开新局"，需要重置这个 |
| ④ | `score_saved = 0` | 标为未保存 | 新一局分数还没存 |
| ⑤ | `strncpy(...)` | 把 `"Player"` 拷进 `name_buf` | 重置为默认名字（上一局可能改了） |
| ⑥ | `name_buf[31] = '\0'` | 手动补字符串结束符 | `strncpy` 当源字符串长度 < 目标长度时，不会自动补 `\0`，必须手动补 |
| ⑦ | `name_len = 6` | 名字长度重置 | `"Player"` 有 6 个字符 |
| ⑧ | `drop_ms = 0.0f` | 下落计时器归零 | 防止上一局残留的计时值导致新方块一出来就掉一格 |

---

### 分支B：`if (!game_over)` — 第223行

**进入条件：** `started == 1` 且 `game_over == 0`
（因为第203行 `!started` 为假才走到这里）

逐行拆解：

| 行号 | 代码 | 检测什么 | 后果 |
|------|------|----------|------|
| 224 | `if (IsKeyPressed(KEY_ESCAPE))` | 按了 Esc | `break;` 跳出 while，程序结束（**注意：不保存本局分数**） |
| 227 | `if (IsKeyPressed(KEY_LEFT))` | 按了 ← | `move_left()` → 调用 `can_place()` 检测左移是否合法 → 能放就 `cur_w -= 1`，不能放就什么都不发生 |
| 228 | `if (IsKeyPressed(KEY_RIGHT))` | 按了 → | `move_right()` → 能放就 `cur_w += 1` |
| 229 | `if (IsKeyPressed(KEY_UP))` | 按了 ↑ | `rotate_piece()` → 计算 `nxt = (cur_rot + 1) % 4` → `can_place(type, nxt, cur_h, cur_w)` 检测 → 能放就 `cur_rot = nxt`，不能放就保持原旋转 |
| 230 | `if (IsKeyPressed(KEY_DOWN))` | 按了 ↓ | `move_down()` → 能放就 `cur_h += 1`（失败也什么都不发生） |
| 231 | `if (IsKeyPressed(KEY_SPACE))` | 按了空格 | `drop()` → `while(try_move_piece(...))` 循环下移直到碰到底部 |

#### 自动下落计时：

| 行号 | 代码 | 检测什么 | 后果 |
|------|------|----------|------|
| 233 | `drop_ms += GetFrameTime() * 1000.0f` | — | 累加本帧耗时。60FPS 下每帧约 +16.67ms，约 72 帧（1.2秒）后 `drop_ms` 达到 1200 |
| 234 | `if (drop_ms >= current_drop_speed)` | 累计值 ≥ 下落间隔（初始1200ms） | **是 →** 进入自动下落。**否 →** 跳过整个下落块，直接去第275行绘图 |
| 235 | `drop_ms = 0.0f` | — | 计时器归零，重新开始累计 |

#### 自动下落到底后的"落地三件套"：

| 行号 | 代码 | 检测什么 | 后果 |
|------|------|----------|------|
| 237 | `if (!move_down())` | `move_down()` 返回 0（向下走不通，到底了） | 执行落地三件套 |
| 237 | （续上） | `move_down()` 返回 1（下移成功） | 无事发生，本帧结束 |
| 238 | `lock_piece()` | — | 遍历 4×4，把 `shapes[cur_type][cur_rot][r][c] == 1` 的格子写入 `board[cur_h+r][cur_w+c] = 1`。活动方块变成棋盘的一部分。 |
| 240 | `clear_lines()` | — | 从底向上(i=19→0)扫描满行 → 消除 → 上方行下移 → 如果消了行，调用 `add_score_by_lines(cleared)` 加分数/升级/调速 |
| 241 | `if (!spawn_piece())` | `spawn_piece()` 返回 0（新方块出生就被挡住） | **第243行: `game_over = 1`** → 下次循环进分支C！ |
| 241 | （续上） | 返回 1（正常） | `cur_type/rot/h/w` 已更新为新方块，游戏继续 |

---

### 分支C：`else if (!score_saved)` — 第248行

**进入条件：** `started == 1` 且 `game_over == 1` 且 `score_saved == 0`

（因为第203行 `!started` 为假，且第223行 `!game_over` 为假，才走到这个 else if）

逐行拆解：

| 行号 | 代码 | 检测什么 | 后果 |
|------|------|----------|------|
| 250 | `handle_name_input(name_buf, &name_len, sizeof(name_buf))` | — | 循环读 `GetCharPressed()`。是普通字符(32~126)就追加到 `name_buf[name_len]`，`name_len++`。是 Backspace 就 `name_len--` 删除。无输入则什么也不做。 |
| 251 | `if (IsKeyPressed(KEY_ENTER))` | 按了 Enter | 执行保存分数逻辑（253~263行） |
| 251 | （续上） | 没按 Enter | 什么都不发生，直接去第275行绘图 |

#### 按 Enter 后逐句解释（253~263行）：

```c
Player p;                                     // ① 栈上声明一个 Player 变量
memset(&p, 0, sizeof(p));                     // ② p 全部字节清零（安全习惯）
strncpy(p.name, name_buf, sizeof(p.name)-1);  // ③ 把输入的名字拷进 p.name（最多31字符）
p.score = score;                              // ④ 把本局分数拷进 p
p.level = level;                              // ⑤ 把本局等级拷进 p
p.lines = total_lines;                        // ⑥ 把本局消行数拷进 p
rank_add(p);                                  // ⑦ 插入排行榜链表（malloc + 头插 + 冒泡排序）
score_saved = 1;                              // ⑧ 标志位变化！下次循环进分支D
```

---

### 分支D：`else if (IsKeyPressed(KEY_ENTER))` — 第266行

**进入条件：** `started == 1` 且 `game_over == 1` 且 `score_saved == 1`

（前面三个条件全部为假，才走到这里。这是 if-else 链的最后一环。）

| 行号 | 代码 | 检测什么 | 后果 |
|------|------|----------|------|
| 266 | `if (IsKeyPressed(KEY_ENTER))` | 按了 Enter | 执行 267~271 行：回到菜单 |
| 266 | （续上） | 没按 Enter | 什么都不发生 |

#### 按 Enter 后逐句解释（267~271行）：

```c
started = 0;                                               // ① 核心！下次循环进分支A（开始界面）
strncpy(name_buf, "Player", sizeof(name_buf) - 1);         // ② 重置默认名字
name_buf[sizeof(name_buf) - 1] = '\0';                    // ③ 手动补结束符
name_len = 6;                                              // ④ 重置名字长度
drop_ms = 0.0f;                                            // ⑤ 重置下落计时
```

---

### 第275行：`draw_board_raylib(game_over, score_saved, name_buf)` — 每帧最后必执行

**除非**分支A走了 `continue` 跳过（因为开始界面已经用 `draw_start_screen()` 画了）。

不管什么状态，这行都会画：棋盘格子 + 活动方块 + 右侧分数/等级/消行 + 按键说明 + 排行榜前3名。

| 参数 | 值为 1 时额外显示什么 |
|------|----------------------|
| `game_over = 1` | 画面下方显示 "GAME OVER" 橙色大字 + 名字输入区域 |
| `score_saved = 0`（且 game_over=1） | "Input name: xxx_" + "Press Enter to save score" |
| `score_saved = 1`（且 game_over=1） | "Score saved" 绿色字 + "Press Enter to menu" |
| `name_buf` | 显示当前输入的名字 + 闪烁的下划线 `_` |

---

## 分支流转全图（文字版）

```
while (!WindowShouldClose()) {
    │
    ├─ started==0 ─────────────────────────── 分支A（第203行）
    │    ├─ Esc  → break ──→ 退出程序
    │    ├─ Enter→ start_new_round() → reset + spawn
    │    │         started=1, game_over=0, score_saved=0
    │    │         重置 name_buf/name_len/drop_ms
    │    ├─ draw_start_screen()  ← 画开始界面
    │    └─ continue  ← 回到 while 顶部
    │
    ├─ started==1, game_over==0 ───────────── 分支B（第223行）
    │    ├─ Esc        → break ──→ 退出程序（不保存分数）
    │    ├─ ←/→/↑/↓/空格 → 对应移动/旋转/硬降
    │    ├─ drop_ms += 帧耗时
    │    └─ if drop_ms >= current_drop_speed:
    │         ├─ move_down() 返回 1 → 下移一格，本帧结束
    │         └─ move_down() 返回 0 → lock_piece()
    │                                   clear_lines() → add_score_by_lines()
    │                                   if (!spawn_piece())
    │                                     → game_over=1
    │
    ├─ started==1, game_over==1, score_saved==0 ── 分支C（第248行）
    │    ├─ handle_name_input() ← 每帧读键盘，拼名字/删名字
    │    └─ Enter → 创建Player → rank_add() → score_saved=1
    │
    ├─ started==1, game_over==1, score_saved==1 ── 分支D（第266行）
    │    └─ Enter → started=0, 重置名字/长度/计时
    │
    └─ draw_board_raylib(game_over, score_saved, name_buf)
       ↑ 每帧最后必执行（分支A除外，因为 continue 跳过了）
```

---

## 三个标志位能组合出的实际状态（只有4种）

```
started  game_over  score_saved   走哪个分支    画面显示内容
───────  ─────────  ───────────   ───────────   ──────────────
  0         *           *           分支A        开始界面（标题+按键说明+排行榜）

  1         0           0           分支B        游戏画面（棋盘+方块+分数）

  1         1           0           分支C        游戏画面 + "GAME OVER"
                                                + 输入名字 + "Press Enter to save"

  1         1           1           分支D        游戏画面 + "GAME OVER"
                                                + "Score saved" + "Press Enter to menu"

不可能出现的组合：
  (1, 0, 1) — game_over=0 时进分支B，不会走到 else if 判断 score_saved
  (0, 1, *) — started=0 时进分支A，后面全都跳过
```

---

## 第四步：退出程序

两种方式：

| 在哪里 | 按键 | 发生什么 |
|--------|------|----------|
| 分支A（开始界面） | Esc | `break;` → CloseWindow() → main() 保存排行榜 → 程序结束 |
| 分支B（游戏中） | Esc | `break;` → CloseWindow() → main() 保存排行榜 → 程序结束 |

**`rank_save_to_file` 做的事：**

```c
fopen("rank.txt", "w");                             // 以写模式打开
遍历链表每一条记录：
  fprintf(fp, "%s %d %d %d\n", name, score, level, lines);  // 写入一行
fclose(fp);                                         // 关闭文件
rank_free();                                        // 释放链表内存，head = NULL
```

---

## 标志位完整状态转换表

```
       started   game_over   score_saved   含义              实际画面
       ───────   ─────────   ───────────   ──────────────    ────────────
初始     0          0            0          开始界面           标题+按键+排行榜
按Enter  1          0            0          游戏进行中         棋盘+方块+分数
方块堆满  1          1            0          游戏结束未存盘     输入名字
按Enter  1          1            1          已存盘等确认       显示"Score saved"
按Enter  0          1            1→0        回到开始界面       标题+按键+排行榜

任何时候按 Esc → 退出程序
```
