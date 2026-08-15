# Windhawk Stock Ticker（股票盯盘 Mod）

在 Windows 11 任务栏托盘区嵌入实时股票行情的
[Windhawk](https://windhawk.net/) mod。

仓库：<https://github.com/AnchorOT/windhawk-stock-ticker>

## 安装

1. 打开 Windhawk，进入"开发"页面。
2. 新建 mod，把 [stock-ticker.wh.cpp](stock-ticker.wh.cpp) 的内容粘贴进去
   （或直接打开该文件），编译并启用。
3. 在设置中填写股票代码/名称，调整位置、刷新间隔、显示内容、颜色等。

也可将本仓库的 `stock-ticker.wh.cpp` 提交到
[Windhawk 官方 mods 仓库](https://github.com/ramensoftware/windhawk-mods)
（`mods/stock-ticker.wh.cpp`），提交后即可从 Windhawk 内直接安装。

## 功能

- 支持 A 股（`sh` / `sz` / `bj`）、港股（`hk`）、美股（`us`）、常见指数
- 任务栏显示顺序与设置中填写的顺序一致，直接移动代码行即可调整顺序
- 可直接填中文名称或模糊代码（“腾讯”“贵州茅台”“BABA”），
  由腾讯 smartbox 搜索接口自动解析
- 数据源可切换：腾讯财经（默认，A 股支持好）或东方财富
  （港股/美股更稳定，美股自动尝试纳斯达克与纽交所）
- 显示内容可自选：名称、现价、涨跌额、涨跌幅可分别开关
- 真正嵌入任务栏 XAML：
  通过 Taskbar.dll 内部符号获取 XamlRoot，在托盘 `SystemTrayFrameGrid`
  插入一列，透明背景、无边框，跟随系统深浅色主题
- 位置可选：托盘最左/最右、时钟左侧（默认）/右侧、
  任务栏最左、开始按钮右侧、任务栏居中、任务栏最右
- 布局可选：单行（名称在左）、两行-名称在上（类似任务栏时钟日期+时间）、
  两行（上下最多两行，超出向右扩展）
- 任务栏显示股票总数可设上限（与行数无关），超出上限的股票
  鼠标悬停到行情区域时在任务栏上方弹出列表查看；悬浮框的字体、字号、
  边框、背景均可自定义；悬浮框固定在行情区域上方，紧贴任务栏与屏幕边缘，
  鼠标移入面板或回到行情区域时不会收起，完全移出后才关闭
- 名称与数据之间可自定义分隔符（默认两个空格，可改为 ：、|、· 或留空）
- 可仅交易时段刷新，以行情接口返回的真实市场状态为准（含节假日休市、午休），
  按填写的股票自动判断对应市场，无需配置交易时段
- 非交易时段显示统一为一个设置：保留数据 / 按市场独立显示（港股在交易就
  显示港股，休市的 A 股隐藏并显示“A股 午间休市”）/ 按市场独立隐藏
- 价格精度跟随行情接口原始数据：ETF/基金三位小数（如 0.832）、
  A 股两位、港美股按各自官方精度显示
- 颜色支持 `浅色$深色` 主题对，可选圆角背景，可调不透明度

更详细的使用说明（代码格式、颜色格式、注意事项）都在 mod 文件内的
`==WindhawkModReadme==` 块中，Windhawk 设置页会直接展示。

## 数据源

- 腾讯财经（默认）：
  - 名称/代码解析：`https://proxy.finance.qq.com/cgi/cgi-bin/smartbox/search?...`
  - 实时行情：`https://qt.gtimg.cn/q=...`（返回 GBK 编码）
- 东方财富：
  - 实时行情：`https://push2.eastmoney.com/api/qt/ulist.np/get?...`
    （`secids=市场.代码`，如 `1.600519`、`116.00700`、`105.AAPL`）
- 交易状态（两种数据源共用）：
  `https://web.ifzq.gtimg.cn/appstock/app/minute/query?...`

均为免费接口，无需注册或 API Key。东方财富源下不支持中文名称自动解析，
请填写标准代码。数据仅供个人参考，不构成投资建议。

## 中英文支持

- Mod 名称、描述与全部设置项均提供英文（基础语言）与中文（`zh-CN`）两套
  文案，Windhawk 会根据系统语言自动选择；中文系统显示中文，其他系统显示
  英文。
- 行情/状态文本来自数据源接口（如“贵州茅台”“午间休市”），
  跟随接口返回的语言，不随设置界面语言变化。

## 开发说明

- 任务栏集成：在 `Wh_ModInit` 里用 `WindhawkUtils::HookSymbols` 挂钩
  Taskbar.dll 内部符号
  （`CTaskBand::GetTaskbarHost`、`TaskbarHost::FrameHeight`、
  `TrayUI::StartTaskbar` 等），通过 vtable 扫描拿到任务栏 XAML root，
  再向 `SystemTrayFrameGrid` 插入自定义 Grid 列。
- XAML 操作全部通过 `RunFromWindowThread` 投递到任务栏 UI 线程执行。
- 网络：后台线程用 Windhawk 内置 `Wh_GetUrlContent`（WinHTTP）拉取，
  解析后投递到任务栏线程更新 TextBlock。
- 解析与代码规范化的核心逻辑已通过独立的临时测试程序验证
  （腾讯行情字段、smartbox JSON 提取、代码后缀剥离等）。

## 后续可扩展方向

- 点击行情跳转行情页
- 多显示器任务栏支持（`Shell_SecondaryTrayWnd` 路径）
- 涨跌变色闪烁提醒
- 分时/涨速等更多指标
