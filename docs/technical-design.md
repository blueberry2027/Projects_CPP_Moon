# 贪吃蛇游戏 - 技术设计书

## 修订记录

| 版本 | 日期 | 描述 | 作者 |
|------|------|------|------|
| V1.0 | 2026/06/07 | 初稿 | |

---

## 1. 引言

### 1.1 目的
本文档旨在为基于标准 C++ 的控制台贪吃蛇游戏提供完整的技术设计方案，指导开发人员进行编码实现。

### 1.2 范围
本文档涵盖系统架构、模块划分、类设计、数据结构、算法设计、界面布局及测试策略。

### 1.3 参考文档
- 贪吃蛇游戏需求文档（`docs/requirements.md`）

### 1.4 术语表
| 术语 | 说明 |
|------|------|
| ASCII | 美国信息交换标准代码，本文指使用可打印字符进行画面渲染 |
| 帧 | 游戏循环中每一次画面刷新 |
| 游戏区域 | 墙壁包围的可活动矩形范围 |

---

## 2. 总体设计

### 2.1 系统架构
采用 **单线程游戏循环（Game Loop）** 架构，所有逻辑在主线程中顺序执行，包含三个核心阶段：

```
┌──────────────────────────────────────────────────┐
│                    main()                         │
│  ┌──────────┐  ┌──────────┐  ┌────────────────┐  │
│  │ 初始化阶段 │ →│ 游戏循环  │ →│  游戏结束清理   │  │
│  │          │  │(帧循环)   │  │                │  │
│  └──────────┘  └──────────┘  └────────────────┘  │
└──────────────────────────────────────────────────┘
```

**游戏循环每帧处理流程：**
```
┌──────────┐    ┌──────────┐    ┌──────────┐    ┌──────────┐
│ 输入处理   │ → │ 状态更新   │ → │ 碰撞检测   │ → │ 画面渲染   │
│ (非阻塞)  │    │          │    │          │    │          │
└──────────┘    └──────────┘    └──────────┘    └──────────┘
                       │
                       ↓
                  ┌──────────┐
                  │ 速度控制   │
                  │ (延时)    │
                  └──────────┘
```

### 2.2 关键技术决策

| 决策项 | 选择 | 理由 |
|--------|------|------|
| 渲染方式 | `gotoxy()` 光标定位 + 逐字符刷新 | 避免 `system("cls")` 全屏闪烁 |
| 输入处理 | `_kbhit()` + `_getch()` 非阻塞轮询 | 不阻塞游戏循环 |
| 光标隐藏 | `CONSOLE_CURSOR_INFO` API | 消除光标闪烁干扰视觉 |
| 控制台缓冲 | 调整窗口大小 + 禁用快速编辑模式 | 防止用户误操作阻塞程序 |
| 数据结构 | `std::deque` 存储蛇身坐标 | 双端操作效率最优（头插尾删） |

---

## 3. 模块划分

系统分为以下模块：

```
┌─────────────────────────────────────────────────────────┐
│                    贪吃蛇游戏系统                          │
├───────────┬──────────┬───────────┬──────────┬───────────┤
│  控制台    │  游戏    │  蛇实体    │  食物     │  工具     │
│  管理模块   │  引擎    │  模块      │  管理模块  │  函数模块  │
│           │          │           │          │           │
│ ConsoleMgr │ Game     │ Snake     │ FoodMgr  │ Utils     │
│           │ Engine   │           │          │           │
└───────────┴──────────┴───────────┴──────────┴───────────┘
```

### 3.1 模块职责

| 模块 | 文件名 | 职责概要 |
|------|--------|----------|
| 控制台管理模块 | `ConsoleMgr.h/cpp` | 控制台初始化、光标控制、颜色设置、窗口尺寸调整 |
| 游戏引擎模块 | `GameEngine.h/cpp` | 主游戏循环、状态机管理、帧率控制、场景切换 |
| 蛇实体模块 | `Snake.h/cpp` | 蛇的数据结构、移动逻辑、方向管理、碰撞自检、ASCII 渲染 |
| 食物管理模块 | `FoodMgr.h/cpp` | 食物坐标生成、放置策略、碰撞检测辅助 |
| 工具函数模块 | `Utils.h/cpp` | 坐标结构体定义、随机数生成、通用辅助函数 |

---

## 4. 详细设计

### 4.1 数据结构定义

#### 4.1.1 坐标结构 `Pos`
```cpp
struct Pos {
    int x;  // 列坐标（水平方向）
    int y;  // 行坐标（垂直方向）

    bool operator==(const Pos& other) const;
    bool operator!=(const Pos& other) const;
};
```

#### 4.1.2 方向枚举 `Direction`
```cpp
enum class Direction {
    Up,
    Down,
    Left,
    Right,
    None  // 初始无方向
};
```

#### 4.1.3 游戏状态枚举 `GameState`
```cpp
enum class GameState {
    Title,      // 标题画面
    Playing,    // 游戏中
    GameOver,   // 游戏结束
    Victory     // 胜利
};
```

### 4.2 控制台管理模块（ConsoleMgr）

#### 4.2.1 职责
- 获取和设置控制台句柄
- 隐藏/显示光标
- 设置光标位置（`gotoxy` 封装）
- 设置控制台窗口标题
- 调整控制台窗口和缓冲区大小
- 禁用鼠标选择（快速编辑模式）避免游戏阻塞
- 设置文本颜色
- 清屏操作

#### 4.2.2 关键接口
```cpp
class ConsoleMgr {
public:
    static void init();                     // 初始化控制台设置
    static void gotoxy(int x, int y);       // 移动光标到指定位置
    static void hideCursor();               // 隐藏光标
    static void setColor(int color);        // 设置文字颜色
    static void setTitle(const std::string& title);  // 设置窗口标题
    static void resizeWindow(int width, int height); // 调整窗口大小
    static void clearScreen();              // 清屏（填充空格）

private:
    static HANDLE hOut;
    static HANDLE hIn;
};
```

#### 4.2.3 设计要点
- 所有成员设计为 `static`，无需实例化，全局单一控制台上下文。
- `gotoxy(x, y)` 以 0-based 坐标定位，x 为列，y 为行。
- `init()` 在程序入口调用一次，完成所有控制台持久化设置。
- 颜色使用 Windows 控制台颜色值（0~15），通过 `SetConsoleTextAttribute` 设置。

### 4.3 蛇实体模块（Snake）

#### 4.3.1 职责
- 维护蛇的坐标序列（从蛇头到蛇尾）
- 实现移动逻辑（前进/增长）
- 方向管理及反向检测
- 自碰撞检测
- 蛇头/蛇身/蛇尾的 ASCII 画面渲染

#### 4.3.2 蛇的视觉设计

蛇头使用多行 ASCII 艺术组合呈现，根据方向旋转：

```
朝上(Up)       朝下(Down)      朝左(Left)     朝右(Right)
  ^               v               <              >
 ooo             ooo              ooo             ooo
< o >           < o >            ^ o v           v o ^
```

实际字符设计（示例）：
- 蛇头：由 3×3 字符块构成，包含眼睛（`o` / `O`）和嘴部方向指示
- 蛇身：`*` / `●` / `■` 等连续字符
- 蛇尾：`~` 或渐细形状

实际在控制台中简化为更易实现的方案：
- 蛇头：`@`（1个字符，简单清晰）
- 蛇身：`O` 
- 蛇尾：`o`

考虑到渲染复杂度与终端兼容性，推荐的最终方案：

| 部位 | 字符 | 说明 |
|------|------|------|
| 蛇头 | `◈` (char 4) 或自定义多字符组合 | ASCII 9 / 10 / 视实现复杂度而定 |
| 蛇身 | `●` (char 7) 或 `■` (char 219) | 实心方块更醒目 |
| 蛇尾 | `○` (char 9) 或 `·` (char 250) | 较小的点或空心圆 |
| 食物 | `★` (char 4) 或 `@` | 醒目特殊字符 |
| 墙壁 | `█` (char 219) 或 `#` | 全块或半块 |

#### 4.3.3 关键接口
```cpp
class Snake {
public:
    Snake(int startX, int startY);
    
    // 核心行为
    void setDirection(Direction dir);    // 设置移动方向（含反向检测）
    Direction getDirection() const;
    bool move();                         // 前进一步，返回 true=正常，false=撞墙
    void grow();                         // 下次移动时增长（吃食物后标记）
    
    // 碰撞检测
    bool checkSelfCollision() const;     // 检测蛇头是否撞到自身
    bool isOnSnake(const Pos& pos) const; // 判断某坐标是否被蛇占据
    
    // 渲染
    void render() const;                 // 在当前位置绘制蛇
    void clear() const;                  // 清除蛇的上一帧画面
    
    // 访问器
    const Pos& getHeadPos() const;
    const std::deque<Pos>& getBody() const;
    int getLength() const;
    bool willGrow() const;

private:
    std::deque<Pos> body;    // body[0] = 蛇头
    Direction currentDir;    // 当前方向
    Direction nextDir;       // 缓冲的下一个方向（用于帧间方向缓冲）
    bool pendingGrow;        // 待增长标记

    // 辅助方法
    Pos calculateNewHead() const;  // 根据方向计算下一个蛇头位置
    void renderHead() const;       // 绘制蛇头
    void renderBody() const;       // 绘制蛇身
    void renderTail() const;       // 绘制蛇尾
};
```

#### 4.3.4 方向缓冲机制
为解决以下问题：玩家在一帧内多次输入，或输入发生在渲染间隙，引入方向缓冲：

```
用户输入 → setDirection 校验合法性 → 存入 nextDir
                     ↓
    每帧开始 → move() 读取 nextDir → 更新 currentDir
```

- `setDirection()` 只更新 `nextDir` 而不直接修改 `currentDir`。
- `move()` 在计算新头部时使用 `nextDir`，然后将其赋给 `currentDir`。
- 合法性校验：`nextDir` 不能与 `currentDir` 相反。

#### 4.3.5 移动逻辑（`move()` 方法）

```
1. 读取 nextDir 更新 currentDir
2. 根据 currentDir 计算新蛇头坐标 (newHead)
3. 检查 newHead 是否撞墙 → 是则返回 false（game over）
4. 在 body 前端 push_front(newHead)
5. 如果 pendingGrow == false:
     body.pop_back() 移除尾部
   否则:
     pendingGrow = false（尾部保留，蛇身增长）
6. 检查蛇头是否与 body[1..n-1] 重叠 → 自碰撞检测
7. 返回 true
```

#### 4.3.6 渲染策略（增量更新）
- 不每帧全屏重绘，而是只擦除并重绘发生变化的区域。
- `clear()`：在蛇尾原位置绘制空格（除非本帧增长，尾部未移动）。
- `render()`：绘制整个蛇（开销小，蛇长度有限）。
- 对于蛇头的多字符组合，使用 `gotoxy` 逐行绘制 3 行内容。

### 4.4 食物管理模块（FoodMgr）

#### 4.4.1 职责
- 管理食物位置
- 在空位随机生成新食物
- 提供食物坐标访问

#### 4.4.2 关键接口
```cpp
class FoodMgr {
public:
    FoodMgr(int areaWidth, int areaHeight);
    
    void generate(const Snake& snake);    // 在空位生成新食物
    const Pos& getPosition() const;
    void render() const;                   // 绘制食物

private:
    Pos position;
    int areaWidth;
    int areaHeight;
    
    bool isValidFoodPos(const Pos& pos, const Snake& snake) const;
};
```

#### 4.4.3 生成算法
```
1. 计算游戏区内可用空格总数 maxCells = areaWidth * areaHeight
2. 如果 maxCells - snake.getLength() <= 0 → 蛇已填满，触发胜利
3. 否则，随机选择一个空格位置：
   a. 生成随机坐标（x: [0, areaWidth-1], y: [0, areaHeight-1]）
   b. 检查是否被蛇占据（isOnSnake）
   c. 如果被占据则重新生成（拒绝采样）
   d. TODO：如果区域过大而蛇很小，拒绝采样可能效率低，可改用候选列表
```

**优化**：当游戏区域较大时，纯随机拒绝采样效率尚可；当蛇占据大部分区域时，效率会下降。简单优化：当蛇长度 > 面积 50% 时，构建空闲坐标列表再随机选取。

### 4.5 游戏引擎模块（GameEngine）

#### 4.5.1 职责
- 管理游戏状态机（标题 → 游戏中 → 游戏结束/胜利）
- 协调各模块协作
- 控制帧率和游戏速度
- 管理得分
- 处理标题画面和结束画面的渲染

#### 4.5.2 关键接口
```cpp
class GameEngine {
public:
    GameEngine();
    
    void run();              // 主入口：依次调用 init → gameLoop → shutdown
    void setSpeed(int level); // 设置游戏速度等级

private:
    // 组件
    Snake* snake;
    FoodMgr* foodMgr;
    
    // 状态
    GameState state;
    int score;
    
    // 常量
    static const int AREA_WIDTH = 40;    // 游戏区宽度（字符数）
    static const int AREA_HEIGHT = 20;   // 游戏区高度（字符数）
    static const int INIT_SPEED_MS = 150; // 初始帧间隔（毫秒）
    
    // 核心方法
    void init();             // 初始化各组件
    void gameLoop();         // 帧循环
    void shutdown();         // 清理资源
    
    // 各状态处理
    void handleTitle();      // 标题画面
    void handlePlaying();    // 游戏进行中
    void handleGameOver();   // 游戏结束
    
    // 帧子步骤
    void processInput();     // 处理键盘输入
    void update();           // 更新游戏状态
    void checkCollisions();  // 碰撞检测
    void render();           // 渲染画面
    
    // 辅助
    void drawWalls() const;  // 绘制墙壁
    void drawScore() const;  // 绘制得分
    void drawTitleScreen() const;  // 绘制标题画面
    void drawGameOverScreen() const; // 绘制结束画面
    void sleep(int ms) const;// 帧率控制延时
};
```

#### 4.5.3 游戏状态机

```
    ┌──────────┐
    │ 程序入口  │
    └────┬─────┘
         ↓
    ┌──────────┐     按任意键       ┌──────────┐
    │  Title   │ ────────────────→ │ Playing  │
    │ (标题画面)│                    │ (游戏中)   │
    └──────────┘                    └────┬─────┘
                                         │
                              ┌──────────┼──────────┐
                              ↓          ↓          │
                         ┌─────────┐ ┌─────────┐    │
                         │GameOver │ │Victory  │    │
                         │(撞到自身)│ │(填满区域)│    │
                         └────┬────┘ └────┬────┘    │
                              ↓          ↓          │
                         ┌─────────────────────┐    │
                         │  显示得分，按 R 重玩   │ ←──┘
                         │  按 Q 或 Esc 退出    │
                         └──────────┬──────────┘
                                    ↓
                               ┌──────────┐
                               │  退出程序  │
                               └──────────┘
```

#### 4.5.4 帧率控制

使用 `Sleep()` 实现简单的固定帧率控制。速度等级设计：

| 等级 | 延时(ms) | 每秒移动格数 |
|------|----------|-------------|
| 1（最慢） | 300 | ~3.3 |
| 2（慢） | 200 | 5 |
| 3（默认） | 150 | ~6.7 |
| 4（快） | 100 | 10 |
| 5（最快）| 60 | ~16.7 |

速度随分数提升自动递增：每 50 分提升一个等级，直至最高级。

#### 4.5.5 输入处理（`processInput`）

```
1. 循环调用 _kbhit() 检测是否有按键
2. 如果有，调用 _getch() 读取按键
3. 特殊处理箭头键（_getch() 返回两次：224 + 方向码）
   - 方向码：72(↑) 80(↓) 75(←) 77(→)
   - R/r → 重玩
   - Q/q, Esc(27) → 退出
4. 将方向码映射为 Direction 枚举
5. 调用 snake->setDirection(dir)
6. 持续读取直到 _kbhit() 返回 false
   （处理一帧内的多次输入，避免方向滞后）
```

#### 4.5.6 游戏区域布局

```
┌──────────────────────────────────────────────┐  ←— 标题栏（Console Title）
│  得分: 100                                    │  ←— y=0 得分行
├──────────────────────────────────────────────┤
│██████████████████████████████████████████████│  ←— y=1 上墙 (Wall)
│██                                          ██│
│██              ◈○○○~                       ██│  ←— 蛇
│██                   ★                      ██│  ←— 食物
│██                                          ██│
│██                                          ██│
│██████████████████████████████████████████████│  ←— y=22 下墙
├──────────────────────────────────────────────┤
│  方向键移动 | R:重玩 | Q:退出                  │  ←— 操作提示
└──────────────────────────────────────────────┘

游戏区域尺寸：40列 × 20行（内部可用空间）
窗口尺寸：适配 42列 × 25行（含墙壁和UI边框）
```

### 4.6 工具函数模块（Utils）

```cpp
namespace Utils {
    // 随机数生成
    int randomInt(int min, int max);    // [min, max] 闭区间随机整数

    // 方向辅助
    bool isOppositeDirection(Direction a, Direction b);
    
    // 字符工具（用于蛇头渲染）
    char getDirectionChar(Direction dir); // 获取方向指示字符
}
```

### 4.7 主程序入口（main.cpp）

```cpp
int main() {
    // 1. 初始化控制台
    ConsoleMgr::init();
    
    // 2. 创建游戏引擎并运行
    GameEngine engine;
    engine.run();
    
    // 3. 恢复控制台设置并退出
    ConsoleMgr::showCursor();  // 显示光标
    return 0;
}
```

---

## 5. 游戏数据流

### 5.1 一帧内的数据流

```
   _kbhit()/_getch()
         │
         ↓ 方向键码
   ┌─────────────┐
   │ processInput │ → Direction 枚举 → snake->setDirection(dir)
   └─────────────┘
         ↓
   ┌─────────────┐
   │   update()   │ → snake->move()
   └─────────────┘    ├─ 返回 false → state = GameOver
         │            └─ 成功移动后:
         ↓              检查 snake->getHeadPos() == food->getPosition()
   ┌──────────────┐        ├─ 是: score += 10; snake->grow(); food->generate()
   │checkCollision│        └─ 否: 无操作
   └──────────────┘
         ↓
   ┌─────────────┐
   │   render()   │ → drawWalls() + snake->render() + food->render() + drawScore()
   └─────────────┘
         ↓
   ┌─────────────┐
   │ sleep(ms)    │ → 帧率控制
   └─────────────┘
```

### 5.2 关键数据流说明

| 数据/对象 | 生产者 | 消费者 | 传递方式 |
|-----------|--------|--------|----------|
| 按键输入 | `_kbhit()/_getch()` | `processInput()` | 直接调用 |
| 方向指示 | `processInput()` | `Snake.setDirection()` | 函数传参 |
| 新蛇头位置 | `Snake.move()` | 自更新 body deque | 内部计算 |
| 食物坐标 | `FoodMgr.generate()` | `FoodMgr.position` | 内部维护 |
| 碰撞事件 | `Snake.checkSelfCollision()` | `GameEngine` | 返回值 |
| 得分变更 | `GameEngine.update()` | `GameEngine.score` | 内部自增 |

---

## 6. 错误处理与边界条件

### 6.1 控制台相关

| 场景 | 处理方式 |
|------|----------|
| 控制台句柄获取失败 | 输出错误信息到 stderr，以 -1 退出 |
| 窗口尺寸调整失败 | 忽略（使用默认尺寸继续运行） |
| 程序异常退出 | 确保光标恢复显示（RAII 或 atexit） |

### 6.2 游戏逻辑相关

| 场景 | 处理方式 |
|------|----------|
| 蛇长度 1（仅蛇头） | 自碰撞检测跳过（body size == 1） |
| 食物生成无空位 | 触发胜利条件 |
| 生成食物时随机位置被蛇占据 | 拒绝采样（重试），最多 100 次后切换为候选列表法 |
| 方向键连按 | 方向缓冲机制确保合法 |
| 窗口尺寸被用户改变 | 重新绘制画面（在渲染开始时调用一次全屏重绘） |

---

## 7. 文件清单与依赖关系

### 7.1 文件清单

```
TestCC/
├── main.cpp               # 程序入口
├── GameEngine.h           # 游戏引擎头文件
├── GameEngine.cpp         # 游戏引擎实现
├── Snake.h                # 蛇实体头文件
├── Snake.cpp              # 蛇实体实现
├── FoodMgr.h              # 食物管理头文件
├── FoodMgr.cpp            # 食物管理实现
├── ConsoleMgr.h           # 控制台管理头文件
├── ConsoleMgr.cpp         # 控制台管理实现
├── Utils.h                # 工具函数头文件
├── Utils.cpp              # 工具函数实现
└── docs/
    ├── requirements.md    # 需求文档
    └── technical-design.md # 技术设计书（本文档）
```

### 7.2 依赖关系图

```
main.cpp
  └── GameEngine.h
        ├── Snake.h
        │     └── Utils.h
        ├── FoodMgr.h
        │     └── Snake.h
        │           └── Utils.h
        └── ConsoleMgr.h

编译顺序：Utils → ConsoleMgr → Snake → FoodMgr → GameEngine → main
```

### 7.3 编译命令

```bash
# DEV C++ 中直接新建项目添加所有文件
# 或使用命令行编译（如已安装 MinGW）：
g++ -std=c++17 -Wall -Wextra -O2 -o snake.exe ^
    main.cpp GameEngine.cpp Snake.cpp FoodMgr.cpp ConsoleMgr.cpp Utils.cpp ^
    -static-libgcc -static-libstdc++
```

---

## 8. 测试策略

### 8.1 单元测试（手动/观察验证）

| 测试项 | 方法 | 预期结果 |
|--------|------|----------|
| 蛇头方向控制 | 分别按 4 个方向键 | 蛇按对应方向移动 |
| 反向检测 | 向右时按左键 | 蛇继续向右，方向不变 |
| 食物碰撞 | 蛇头移动到食物位置 | 蛇身长度 +1，得分 +10 |
| 自碰撞 | 蛇足够长后回头撞向自己 | 游戏结束 |
| 墙壁碰撞 | 蛇头移出游戏区边界 | 版本1: 游戏结束；版本2: 穿墙/不触发 |
| 得分显示 | 吃多个食物 | 得分每 10 递增，实时更新 |
| 速度递增 | 打到 50/100/150 分 | 游戏速度逐级加快 |
| 重玩功能 | 游戏结束后按 R | 回到游戏初始状态 |
| 退出功能 | 游戏结束后按 Q 或 Esc | 程序退出 |

### 8.2 集成测试

| 测试场景 | 操作 |
|----------|------|
| 完整一局 | 开始 → 吃3个食物 → 撞墙(不作失败)/撞自己 → 游戏结束 → 重玩 |
| 边界测试 | 将蛇引导至墙壁边缘沿墙移动 |
| 快速输入 | 在极短时间内快速按多个方向键 |
| 窗口调整 | 游戏过程中调整控制台窗口大小 |

### 8.3 测试工具
- 无第三方测试框架，所有测试通过构建运行手动观察验证。
- 关键逻辑（碰撞检测、方向判断）可在开发时加 `#ifdef DEBUG` 输出日志验证。

---

## 9. 性能考虑

| 方面 | 分析 |
|------|------|
| 渲染 | 增量渲染方式，每帧只更新有变化的字符，复杂度 O(snake_length) |
| 输入 | 非阻塞轮询，无 CPU 空转等待 |
| 随机数生成 | 使用 `<random>` 库（mt19937），非 C 风格 rand() |
| 内存 | 整程序内存占用 < 1MB，主要开销为 deque 存储蛇坐标 |
| 帧率 | 固定延时 Sleep()，不依赖 CPU 帧率，低性能机器同样流畅 |

---

## 10. 扩展性考虑

| 需求 | 扩展方案 |
|------|----------|
| 添加障碍物 | 在 GameEngine 中添加障碍物列表，碰撞检测扩展 |
| 双人模式 | 增加第二个 Snake 实例，共享 GameEngine |
| 计分板/最高分 | 增加文件读写模块，保存最高分到本地文件 |
| 菜单系统 | 扩展 GameState 枚举，增加菜单状态处理 |
| 关卡系统 | 增加配置文件或关卡数据结构，逐步提升难度 |
| 彩色支持 | ConsoleMgr::setColor() 已提供接口，直接调用即可 |
| 音效 | 使用 Windows Beep() API 或 PlaySound() |

---

## 11. 编码规范

### 11.1 命名规范
- **类名**：PascalCase（`GameEngine`, `Snake`）
- **方法/函数**：camelCase（`setDirection`, `checkSelfCollision`）
- **变量**：camelCase（`currentDir`, `pendingGrow`）
- **常量**：UPPER_SNAKE_CASE（`AREA_WIDTH`, `INIT_SPEED_MS`）
- **枚举值**：PascalCase（`Direction::Up`, `GameState::Playing`）

### 11.2 注释规范
- 头文件中的公共方法使用 Doxygen 风格注释
- 复杂算法逻辑在实现文件中添加行注释说明
- 常量定义旁注明意义和单位

### 11.3 代码组织
- 每个类一对 `.h/.cpp` 文件
- `.h` 文件使用 `#pragma once` 防止重复包含
- 所有 include 使用 `<>` 引入标准库，`""` 引入项目头文件

---

## 12. 附录

### 12.1 关键 Windows API 参考

| API | 用途 | 头文件 |
|-----|------|--------|
| `SetConsoleCursorPosition` | 移动光标 | `<windows.h>` |
| `GetStdHandle` | 获取控制台句柄 | `<windows.h>` |
| `SetConsoleCursorInfo` | 显示/隐藏光标 | `<windows.h>` |
| `SetConsoleTextAttribute` | 设置颜色 | `<windows.h>` |
| `SetConsoleTitle` | 设置窗口标题 | `<windows.h>` |
| `SetConsoleWindowInfo` | 调整窗口 | `<windows.h>` |
| `SetConsoleScreenBufferSize` | 调整缓冲区 | `<windows.h>` |
| `_kbhit` | 键盘检测 | `<conio.h>` |
| `_getch` | 读取按键 | `<conio.h>` |
| `Sleep` | 延时 | `<windows.h>` |

### 12.2 控制台颜色值

| 值 | 颜色 | 用途建议 |
|----|------|----------|
| 7 | 白色 | 默认文字 |
| 10 | 绿色 | 蛇身 |
| 11 | 青色 | 蛇头 |
| 14 | 黄色 | 食物 |
| 12 | 红色 | 墙壁/警告 |
| 15 | 亮白 | 得分/标题 |
