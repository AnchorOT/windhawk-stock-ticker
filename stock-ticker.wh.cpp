// ==WindhawkMod==
// @id              stock-ticker
// @name            Stock Ticker
// @name:zh-CN      股票盯盘
// @description     Live A-share, Hong Kong and US stock quotes embedded in the Windows 11 taskbar, with switchable Tencent/Eastmoney data sources and customizable display
// @description:zh-CN 在 Windows 11 任务栏嵌入 A 股、港股、美股实时行情，支持腾讯/东方财富数据源切换与显示自定义
// @version         1.0.3
// @author          AnchorOT
// @github          https://github.com/AnchorOT
// @homepage        https://github.com/AnchorOT/windhawk-stock-ticker
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -luuid -luser32 -lwindowsapp -lshell32 -lgdi32 -lshlwapi -lwindowscodecs -ldwmapi -lshcore -lksuser -ladvapi32 -lwinhttp
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Stock Ticker 股票盯盘

把股票实时行情**嵌入 Windows 11 任务栏托盘区**（时钟左侧/右侧、托盘最左/最右），
作为任务栏 XAML 的一部分显示，透明背景、无边框、跟随深浅色主题。


## 功能

- 支持 A 股（沪 sh / 深 sz / 北交所 bj）、港股（hk）、美股（us）、常见指数
- 任务栏显示顺序与设置中填写的顺序一致，直接移动代码行即可调整顺序
- 股票代码可直接填中文名称或模糊代码（如“腾讯”“贵州茅台”“BABA”），
  由腾讯 smartbox 搜索接口自动解析
- 数据源可切换：腾讯财经（默认，A 股支持好）或东方财富
  （港股/美股更稳定；美股自动尝试纳斯达克与纽交所）
- 显示内容可自选：名称、现价、涨跌额、涨跌幅可分别开关
- 位置可选：托盘最左/最右、时钟左侧（默认）/右侧、
  任务栏最左、开始按钮右侧、任务栏居中、任务栏最右
- 布局可选：单行（名称在左）、两行-名称在上（类似任务栏时钟日期+时间）、
  两行（上下最多两行，超出向右扩展）
- 任务栏显示股票总数可设上限（与行数无关），超出上限的股票
  鼠标悬停到行情区域时在任务栏上方弹出列表查看；悬浮框的字体、字号、
  边框、背景均可自定义；悬浮框固定在行情区域上方，紧贴任务栏与屏幕边缘，
  鼠标移入面板或回到行情区域时不会收起，完全移出后才关闭
- 名称与数据之间可自定义分隔符（默认两个空格，可改为 ：、|、· 或留空）
- 可仅交易时段刷新，交易状态由行情接口实时返回（含节假日休市、午休、
  停牌），按你填写的股票自动判断对应市场，无需配置交易时段；
  非交易时段不请求行情接口并保留最后数据
- 非交易时段显示模式统一为一个设置：保留最后数据 / 按市场独立显示
  （港股在交易就显示港股，休市的 A 股隐藏并显示“A股 午间休市”）/
  按市场独立隐藏
- 价格精度跟随行情接口原始数据：ETF/基金三位小数（如 0.832）、
  A 股两位、港美股按各自官方精度显示
- 红涨绿跌（A 股习惯）或绿涨红跌（美股习惯）可切换
- 颜色支持 `浅色$深色` 主题对，跟随系统深浅色主题自动切换
- 可选的圆角背景（默认透明）

## 股票代码格式

在设置 -> “股票代码/名称”中填写，每行一个。除了中文名称，也可以使用标准代码：

| 市场 | 格式 | 示例 |
|------|------|------|
| 沪市 A 股 | `sh` + 6 位代码 | `sh600519`（贵州茅台） |
| 深市 A 股 | `sz` + 6 位代码 | `sz000001`（平安银行） |
| 北交所 | `bj` + 6 位代码 | `bj920002` |
| 港股 | `hk` + 5 位代码 | `hk00700`（腾讯控股） |
| 美股 | `us` + 代码 | `usAAPL`、`usTSLA` |
| 上证指数 | `sh000001` | `sh000001` |
| 深证成指 | `sz399001` | `sz399001` |

> 提示：美股使用不带交易所后缀的写法（`usAAPL`），港美股数据可能存在延迟，且非交易时段显示最近收盘价。

## 颜色格式

颜色接受 `#RRGGBB` 或 `#AARRGGBB`；也支持 `浅色$深色` 主题对，
例如 `#FF212121$#FFF2F2F2` 表示浅色主题用深色文字、深色主题用浅色文字。

## 数据源

**腾讯财经（默认）**
- 代码/名称解析：`https://proxy.finance.qq.com/cgi/cgi-bin/smartbox/search?...`
- 实时行情：`https://qt.gtimg.cn/q=...`

**东方财富**
- 实时行情：`https://push2.eastmoney.com/api/qt/ulist.np/get?...`
  （`secids=市场.代码`，如 `1.600519`、`116.00700`、`105.AAPL`）

**交易状态（两种数据源共用）**
- `https://web.ifzq.gtimg.cn/appstock/app/minute/query?...`
  （返回各市场 open/close 状态，用于“仅交易时段刷新”与休市显示模式）

均为免费接口，无需注册或 API Key。
东方财富源下不支持中文名称自动解析，请填写标准代码；美股会自动尝试
纳斯达克（105）与纽交所（106）两个市场。
数据仅供参考，不构成投资建议。

## 注意事项

- 仅支持 Windows 11（x64）任务栏，不支持桌面显示。
- 目前只注入主显示器任务栏。
- 刷新间隔建议不小于 2 秒，避免被行情接口限流。

---

## English

**Stock Ticker** embeds live stock quotes into the Windows 11 taskbar tray
area as part of the taskbar XAML (transparent, borderless, follows the
light/dark theme).

### Features

- A-shares (`sh`/`sz`/`bj`), Hong Kong (`hk`) and US (`us`) stocks and common
  indices
- With the default Tencent source, Chinese names or fuzzy codes (e.g. 腾讯,
  贵州茅台, BABA) are resolved automatically via the Tencent smartbox API
- Switchable data source: **Tencent Finance** (default, great for A-shares) or
  **Eastmoney** (more stable for HK/US; US tickers are tried on both NASDAQ
  and NYSE). With Eastmoney, enter standard codes such as `sh600519`,
  `hk00700`, `usAAPL`
- Per-field display toggles: name, price, change, change %; layouts: single
  line, two lines (name on top), two stacked rows; configurable name-value
  separator; red-up or green-up color convention
- Max stocks shown on the taskbar; extra stocks appear in a hover flyout
  pinned above the ticker (font, size, border and background customizable)
- Optional refresh during trading hours only, with real market status from
  the API (holidays, lunch breaks and suspensions included; no local-clock
  calculation). Outside trading hours: keep last quotes, or hide per market
  with/without showing the market status
- Price precision follows the source: 3 decimals for ETFs/funds, 2 for
  A-shares, native precision for HK/US
- Colors support `light$dark` theme pairs; optional rounded background

### Notes

- Windows 11 x64 taskbar only; desktop display is not supported.
- Only the primary monitor's taskbar is injected.
- Keep the refresh interval at 2 seconds or more to avoid rate limits.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- symbols: [sh600519, sz000001, hk00700, usAAPL]
  $name: Stock symbols / names
  $name:zh-CN: 股票代码/名称
  $description: >-
    Stocks to watch, one per line. You can enter Chinese names (e.g. 腾讯,
    贵州茅台, BABA) or standard codes:
    A-shares/indices: sh600519, sz000001, bj920002
    Hong Kong: hk00700
    US: usAAPL
    The taskbar order follows the order of the lines - move lines to reorder.
  $description:zh-CN: >-
    要盯盘的股票，每行一个。可以直接填中文名称（如：腾讯、贵州茅台、BABA），
    也可以填标准代码：
    A股/指数：sh600519、sz000001、bj920002
    港股：hk00700
    美股：usAAPL
    任务栏显示顺序与填写顺序一致，调整顺序直接移动行即可。

- resolveSymbols: true
  $name: Auto-resolve names/codes
  $name:zh-CN: 自动解析名称/代码
  $description: >-
    When enabled, Chinese names and fuzzy codes (e.g. 腾讯, BABA) are
    resolved to standard codes via the Tencent smartbox API; when disabled,
    only standard codes are accepted. Name lookup only applies to the Tencent
    source; with Eastmoney, enter standard codes directly.
  $description:zh-CN: >-
    开启后支持直接填写中文名称或模糊代码（如“腾讯”“BABA”），
    通过腾讯 smartbox 接口自动解析为标准代码；关闭后仅接受标准代码。
    仅腾讯数据源支持中文名称解析，东方财富源请直接填标准代码。

- dataSource: tencent
  $name: Data source
  $name:zh-CN: 数据源
  $options:
    - tencent: Tencent Finance (default)
    - eastmoney: Eastmoney
  $options:zh-CN:
    - tencent: 腾讯财经（默认）
    - eastmoney: 东方财富
  $description: >-
    Quote data source. Tencent Finance works well for A-shares; Eastmoney is
    more reliable for Hong Kong and US stocks, so switch to it if you watch
    many overseas symbols. With Eastmoney, enter standard codes
    (sh600519, hk00700, usAAPL...); US tickers are tried on both NASDAQ and
    NYSE automatically. Market trading status still comes from Tencent's API
    (used only for refresh-hours and closed-market display modes).
  $description:zh-CN: >-
    行情数据源。腾讯财经对 A 股支持好；东方财富对港股、美股支持更稳定，
    海外股票较多时建议切换。使用东方财富时请填写标准代码
    （sh600519、hk00700、usAAPL 等），美股会自动尝试纳斯达克和纽交所。
    市场交易状态仍由腾讯接口返回（仅影响“仅交易时段刷新”和休市显示模式）。

- refreshInterval: 5
  $name: Refresh interval (seconds)
  $name:zh-CN: 刷新间隔（秒）
  $description: >-
    Quote refresh interval; 2 seconds or more is recommended.
  $description:zh-CN: >-
    行情刷新间隔，建议不小于 2 秒。

- maxStocks: 0
  $name: Max stocks on taskbar
  $name:zh-CN: 任务栏显示股票上限
  $description: >-
    Maximum number of stocks shown on the taskbar at once (0 = unlimited),
    independent of the layout rows. Extra stocks don't take taskbar space and
    can be viewed by hovering over the ticker area.
  $description:zh-CN: >-
    任务栏同时显示的股票总数上限（0 = 不限），与布局行数无关。
    超出上限的股票不占用任务栏空间，鼠标悬停到行情区域时可查看完整列表。

- flyoutFontFamily: ""
  $name: Flyout font
  $name:zh-CN: 悬浮框字体
  $description: >-
    Leave empty to use the taskbar font.
  $description:zh-CN: >-
    留空使用与任务栏相同的字体。

- flyoutFontSize: 0
  $name: Flyout font size
  $name:zh-CN: 悬浮框字号
  $description: >-
    0 = same size as the taskbar.
  $description:zh-CN: >-
    0 表示与任务栏字号一致。

- flyoutBorderWidth: 0
  $name: Flyout border width
  $name:zh-CN: 悬浮框边框宽度
  $description: >-
    0 = no border.
  $description:zh-CN: >-
    0 = 无边框。

- flyoutBorderColor: "#FF000000$#FFFFFFFF"
  $name: Flyout border color
  $name:zh-CN: 悬浮框边框颜色
  $description: >-
    Supports a light$dark theme pair.
  $description:zh-CN: >-
    支持 浅色$深色 主题对。

- flyoutBackground: "#00000000"
  $name: Flyout background color
  $name:zh-CN: 悬浮框背景颜色
  $description: >-
    Transparent by default. Format #AARRGGBB; supports a
    light$dark theme pair.
  $description:zh-CN: >-
    默认透明。格式 #AARRGGBB，支持 浅色$深色 主题对。

- tradingHoursOnly: false
  $name: Refresh only during trading hours
  $name:zh-CN: 仅交易时段刷新
  $description: >-
    When enabled, quotes are only fetched during trading hours; lunch breaks,
    nights and weekends keep the last data. Trading status comes from the
    quote API's real market status (holidays, lunch breaks and suspensions
    included) instead of the local clock, and the market for each symbol is
    detected automatically (A-shares/HK/US) - no trading-hours config needed.
  $description:zh-CN: >-
    开启后只在交易时段请求行情，午休、夜间、周末不刷新并保留最后数据；
    交易状态以行情接口返回的真实市场状态为准（含节假日休市、午休、停牌），
    不依赖本地时间推算，也不需要配置交易时段——按你填写的股票自动判断
    对应市场（A股/港股/美股）。

- closedDisplay: per_status
  $name: Display outside trading hours
  $name:zh-CN: 非交易时段显示
  $options:
    - keep: Keep last quotes
    - per_status: Per market (recommended) - trading markets show their stocks, closed markets hide their stocks and show the market status
    - per_hidden: Per market hidden - closed markets are fully hidden
  $options:zh-CN:
    - keep: 保留最后行情数据
    - per_status: 按市场显示（推荐）- 交易中的市场显示股票，休市的市场隐藏股票并显示该市场状态
    - per_hidden: 按市场隐藏 - 休市的市场完全隐藏其股票
  $description: >-
    How to display when markets are closed. The market for each symbol is
    detected automatically - no trading-hours config needed. keep keeps the
    last data; per_status evaluates each market independently (HK stocks show
    while Hong Kong trades, closed A-shares hide and show "A股 午间休市");
    per_hidden also evaluates independently but hides closed markets without
    showing a status. Non-keep modes query the market status every 30 seconds.
  $description:zh-CN: >-
    非交易时段如何显示，按你填写的股票自动判断对应市场，无需配置交易时段：
    keep 保留最后数据；per_status 按市场独立判断（港股在交易就显示港股，
    休市的 A 股隐藏并显示"A股 午间休市"）；per_hidden 同样按市场独立判断，
    但休市的市场直接隐藏、不显示状态。
    开启非 keep 模式后每 30 秒向行情接口查询一次市场状态。

- position: tray_before_clock
  $name: Taskbar position
  $name:zh-CN: 任务栏位置
  $options:
    - tray_left: Tray - Far left
    - tray_before_clock: Tray - Left of clock
    - tray_after_clock: Tray - Right of clock
    - tray_right: Tray - Far right
    - taskbar_left_edge: Taskbar - Left edge
    - taskbar_left_start: Taskbar - Right of Start button
    - taskbar_center_edge: Taskbar - Center
    - taskbar_right_edge: Taskbar - Right edge
  $options:zh-CN:
    - tray_left: 托盘最左
    - tray_before_clock: 时钟左侧
    - tray_after_clock: 时钟右侧
    - tray_right: 托盘最右
    - taskbar_left_edge: 任务栏最左
    - taskbar_left_start: 开始按钮右侧
    - taskbar_center_edge: 任务栏居中
    - taskbar_right_edge: 任务栏最右

- margin: 8
  $name: Left/right margin (px)
  $name:zh-CN: 左右边距（像素）

- fontSize: 12
  $name: Font size
  $name:zh-CN: 字号

- bold: false
  $name: Bold
  $name:zh-CN: 加粗

- fontFamily: ""
  $name: Font
  $name:zh-CN: 字体
  $description: >-
    Leave empty to use Microsoft YaHei UI.
  $description:zh-CN: >-
    留空使用 Microsoft YaHei UI。

- layout: horizontal
  $name: Layout
  $name:zh-CN: 布局
  $description: >-
    Single line: name on the left, value on the right;
    Two lines - name on top: name row and value row per stock (like the
    taskbar clock's date+time);
    Two lines (stacked stocks): up to two rows, more stocks add columns to
    the right, name on the left and value on the right per row.
  $description:zh-CN: >-
    单行：名称在左、数值在右；
    两行-名称在上：每只股票名称一行、数值一行（类似任务栏时钟的日期+时间）；
    两行（上下两只）：最多上下两行，更多股票在右侧新增列排开，
    每行名称在左、数值在右。
  $options:
    - horizontal: Single line (name on left)
    - name_vertical: Two lines (name on top, value below)
    - stocks_vertical: Two rows (max two, extra columns to the right)
  $options:zh-CN:
    - horizontal: 单行（名称在左）
    - name_vertical: 两行（名称在上，数值在下）
    - stocks_vertical: 两行（最多两行，超出向右扩展）

- nameSeparator: "  "
  $name: Name-value separator
  $name:zh-CN: 名称与数据分隔符
  $description: >-
    Separator between the name and value in name-left layouts. Can be empty,
    or contain spaces, ：, |, ·, etc.
  $description:zh-CN: >-
    名称在左、数据在右的布局下，名称与数据之间的分隔符。
    可留空，或填空格、：、|、· 等。

- showName: true
  $name: Show name
  $name:zh-CN: 显示名称

- showPrice: true
  $name: Show price
  $name:zh-CN: 显示现价

- showChange: true
  $name: Show change
  $name:zh-CN: 显示涨跌额

- showChangePercent: true
  $name: Show change %
  $name:zh-CN: 显示涨跌幅

- colorName: "#FF212121$#FFF2F2F2"
  $name: Name color
  $name:zh-CN: 名称颜色
  $description: >-
    Supports a light$dark theme pair, e.g.
    #FF212121$#FFF2F2F2.
  $description:zh-CN: >-
    支持 浅色$深色 主题对，如 #FF212121$#FFF2F2F2。

- colorUp: "#FFC0392B$#FFE0524D"
  $name: Up color
  $name:zh-CN: 上涨颜色
  $description: >-
    Supports a light$dark theme pair.
  $description:zh-CN: >-
    支持 浅色$深色 主题对。

- colorDown: "#FF00875A$#FF00C78F"
  $name: Down color
  $name:zh-CN: 下跌颜色
  $description: >-
    Supports a light$dark theme pair.
  $description:zh-CN: >-
    支持 浅色$深色 主题对。

- colorFlat: "#FF777777$#FFB9B9B9"
  $name: Flat color
  $name:zh-CN: 平盘颜色
  $description: >-
    Supports a light$dark theme pair.
  $description:zh-CN: >-
    支持 浅色$深色 主题对。

- redUp: true
  $name: Red up / green down
  $name:zh-CN: 红涨绿跌
  $description: >-
    When enabled, up is red and down is green (A-share convention); when
    disabled, up is green and down is red (US convention).
  $description:zh-CN: >-
    开启时按 A 股习惯红色上涨、绿色下跌；
    关闭时按美股习惯绿色上涨、红色下跌。

- backgroundColor: "#00000000"
  $name: Background color
  $name:zh-CN: 背景颜色
  $description: >-
    Optional rounded background, transparent by default. Format #AARRGGBB,
    e.g. #66FFFFFF is semi-transparent white. Supports a light$dark theme
    pair.
  $description:zh-CN: >-
    可选圆角背景，默认透明。格式 #AARRGGBB，例如 #66FFFFFF 为半透明白。
    支持 浅色$深色 主题对。

- opacity: 100
  $name: Opacity (%)
  $name:zh-CN: 不透明度（%）
*/
// ==/WindhawkModSettings==

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Automation.Peers.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Automation.h>

#include <windows.h>
#include <winhttp.h>

#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using namespace winrt::Windows::UI::Xaml::Media;

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

struct Settings {
    std::vector<std::wstring> symbols;
    bool resolveSymbols = true;
    std::wstring dataSource = L"tencent";
    int refreshInterval = 5;
    int maxStocks = 0;
    std::wstring flyoutFontFamily;
    int flyoutFontSize = 0;
    int flyoutBorderWidth = 0;
    std::wstring flyoutBorderColor = L"#FF000000$#FFFFFFFF";
    std::wstring flyoutBackground = L"#00000000";
    bool tradingHoursOnly = false;
    std::wstring closedDisplay = L"per_status";
    std::wstring position = L"tray_before_clock";
    int margin = 8;
    int fontSize = 12;
    bool bold = false;
    std::wstring fontFamily;
    std::wstring layout = L"horizontal";
    std::wstring nameSeparator = L"  ";
    bool showName = true;
    bool showPrice = true;
    bool showChange = true;
    bool showChangePercent = true;
    std::wstring colorName;
    std::wstring colorUp;
    std::wstring colorDown;
    std::wstring colorFlat;
    std::wstring backgroundColor;
    bool redUp = true;
    int opacity = 100;
};

static Settings g_settings;
static std::mutex g_settingsMutex;

static int ClampInt(int value, int minValue, int maxValue) {
    return (std::max)(minValue, (std::min)(value, maxValue));
}

static void TrimString(std::wstring& text) {
    size_t begin = text.find_first_not_of(L" \t\r\n");
    if (begin == std::wstring::npos) {
        text.clear();
        return;
    }
    size_t end = text.find_last_not_of(L" \t\r\n");
    text = text.substr(begin, end - begin + 1);
}

static void LoadSettings() {
    Settings newSettings;

    for (int i = 0;; i++) {
        PCWSTR symbol = Wh_GetStringSetting(L"symbols[%d]", i);
        if (!*symbol) {
            Wh_FreeStringSetting(symbol);
            break;
        }
        std::wstring symbolStr = symbol;
        Wh_FreeStringSetting(symbol);

        TrimString(symbolStr);
        if (!symbolStr.empty()) {
            newSettings.symbols.push_back(std::move(symbolStr));
        }
    }

    newSettings.refreshInterval =
        ClampInt(Wh_GetIntSetting(L"refreshInterval"), 2, 3600);
    newSettings.maxStocks =
        ClampInt(Wh_GetIntSetting(L"maxStocks"), 0, 200);

    PCWSTR flyoutFontFamily = Wh_GetStringSetting(L"flyoutFontFamily");
    newSettings.flyoutFontFamily = flyoutFontFamily;
    Wh_FreeStringSetting(flyoutFontFamily);

    newSettings.flyoutFontSize =
        ClampInt(Wh_GetIntSetting(L"flyoutFontSize"), 0, 72);

    newSettings.flyoutBorderWidth =
        ClampInt(Wh_GetIntSetting(L"flyoutBorderWidth"), 0, 20);

    PCWSTR flyoutBorderColor = Wh_GetStringSetting(L"flyoutBorderColor");
    newSettings.flyoutBorderColor = flyoutBorderColor;
    Wh_FreeStringSetting(flyoutBorderColor);

    PCWSTR flyoutBackground = Wh_GetStringSetting(L"flyoutBackground");
    newSettings.flyoutBackground = flyoutBackground;
    Wh_FreeStringSetting(flyoutBackground);

    newSettings.resolveSymbols = Wh_GetIntSetting(L"resolveSymbols") != 0;

    PCWSTR dataSource = Wh_GetStringSetting(L"dataSource");
    newSettings.dataSource = dataSource;
    Wh_FreeStringSetting(dataSource);

    newSettings.tradingHoursOnly =
        Wh_GetIntSetting(L"tradingHoursOnly") != 0;

    PCWSTR closedDisplay = Wh_GetStringSetting(L"closedDisplay");
    newSettings.closedDisplay = closedDisplay;
    Wh_FreeStringSetting(closedDisplay);

    PCWSTR position = Wh_GetStringSetting(L"position");
    newSettings.position = position;
    Wh_FreeStringSetting(position);

    newSettings.margin = ClampInt(Wh_GetIntSetting(L"margin"), 0, 400);
    newSettings.fontSize = ClampInt(Wh_GetIntSetting(L"fontSize"), 8, 72);
    newSettings.bold = Wh_GetIntSetting(L"bold") != 0;
    PCWSTR layout = Wh_GetStringSetting(L"layout");
    newSettings.layout = layout;
    Wh_FreeStringSetting(layout);

    PCWSTR nameSeparator = Wh_GetStringSetting(L"nameSeparator");
    newSettings.nameSeparator = nameSeparator;
    Wh_FreeStringSetting(nameSeparator);

    PCWSTR fontFamily = Wh_GetStringSetting(L"fontFamily");
    newSettings.fontFamily = fontFamily;
    Wh_FreeStringSetting(fontFamily);

    newSettings.showName = Wh_GetIntSetting(L"showName") != 0;
    newSettings.showPrice = Wh_GetIntSetting(L"showPrice") != 0;
    newSettings.showChange = Wh_GetIntSetting(L"showChange") != 0;
    newSettings.showChangePercent =
        Wh_GetIntSetting(L"showChangePercent") != 0;

    PCWSTR colorName = Wh_GetStringSetting(L"colorName");
    newSettings.colorName = colorName;
    Wh_FreeStringSetting(colorName);

    PCWSTR colorUp = Wh_GetStringSetting(L"colorUp");
    newSettings.colorUp = colorUp;
    Wh_FreeStringSetting(colorUp);

    PCWSTR colorDown = Wh_GetStringSetting(L"colorDown");
    newSettings.colorDown = colorDown;
    Wh_FreeStringSetting(colorDown);

    PCWSTR colorFlat = Wh_GetStringSetting(L"colorFlat");
    newSettings.colorFlat = colorFlat;
    Wh_FreeStringSetting(colorFlat);

    PCWSTR backgroundColor = Wh_GetStringSetting(L"backgroundColor");
    newSettings.backgroundColor = backgroundColor;
    Wh_FreeStringSetting(backgroundColor);

    newSettings.redUp = Wh_GetIntSetting(L"redUp") != 0;
    newSettings.opacity = ClampInt(Wh_GetIntSetting(L"opacity"), 20, 100);

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_settings = std::move(newSettings);
    }
}

static Settings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

// ---------------------------------------------------------------------------
// Quote data
// ---------------------------------------------------------------------------

struct Quote {
    std::wstring key;
    std::wstring name;
    std::wstring code;
    std::wstring priceRaw;
    std::wstring changeRaw;
    std::wstring changePctRaw;
    double price = 0;
    double change = 0;
    double changePct = 0;
    bool valid = false;
};

static std::vector<Quote> g_quotes;
static bool g_lastFetchFailed = false;
static std::mutex g_quotesMutex;

static std::wstring ToLower(std::wstring text) {
    for (WCHAR& c : text) {
        if (c >= L'A' && c <= L'Z') {
            c += L'a' - L'A';
        }
    }
    return text;
}

static void SplitByTilde(const std::wstring& text,
                         std::vector<std::wstring>& out) {
    out.clear();
    size_t start = 0;
    while (true) {
        size_t pos = text.find(L'~', start);
        if (pos == std::wstring::npos) {
            out.push_back(text.substr(start));
            break;
        }
        out.push_back(text.substr(start, pos - start));
        start = pos + 1;
    }
}

static std::wstring DecodeUtf8(const char* data, size_t length) {
    if (!data || length == 0) {
        return {};
    }

    int wideLength =
        MultiByteToWideChar(CP_UTF8, 0, data, static_cast<int>(length), nullptr,
                            0);
    if (wideLength <= 0) {
        return {};
    }

    std::wstring result(wideLength, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, data, static_cast<int>(length), &result[0],
                        wideLength);
    return result;
}

// Percent-encodes a string as UTF-8, keeping unreserved URL characters.
static std::wstring UrlEncodeUtf8(const std::wstring& input) {
    int utf8Length = WideCharToMultiByte(CP_UTF8, 0, input.c_str(), -1, nullptr,
                                         0, nullptr, nullptr);
    if (utf8Length <= 1) {
        return input;
    }

    std::string utf8(utf8Length - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, input.c_str(), -1, &utf8[0], utf8Length,
                        nullptr, nullptr);

    std::wstring result;
    wchar_t encoded[4];
    for (unsigned char c : utf8) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
            c == '~') {
            result += static_cast<WCHAR>(c);
        } else {
            swprintf_s(encoded, 4, L"%%%02X", c);
            result += encoded;
        }
    }
    return result;
}

// Extracts the code of the first entry from a Tencent smartbox search response.
// Response looks like: {"stock":[{"code":"hk00700","name":"腾讯控股",...},...]}
static bool ExtractFirstCode(const std::wstring& json,
                             std::wstring& outCode) {
    size_t stockPos = json.find(L"\"stock\":");
    if (stockPos == std::wstring::npos) {
        return false;
    }

    size_t codePos = json.find(L"\"code\":\"", stockPos);
    if (codePos == std::wstring::npos) {
        return false;
    }

    size_t valueStart = codePos + 8;  // Length of "\"code\":\"".
    size_t valueEnd = json.find(L'"', valueStart);
    if (valueEnd == std::wstring::npos) {
        return false;
    }

    outCode = json.substr(valueStart, valueEnd - valueStart);
    return !outCode.empty();
}

// Strips the exchange suffix, e.g. "usBABA.N" -> "usBABA", "usAAPL.OQ" ->
// "usAAPL". Keeps the ticker case: Tencent's quote API is case-sensitive for
// US tickers (usAAPL works, usaapl returns "none match"), and the Eastmoney
// secid conversion lowercases internally anyway.
static std::wstring NormalizeCode(std::wstring code) {
    size_t dot = code.find(L'.');
    if (dot != std::wstring::npos) {
        bool alphaOnly = true;
        for (size_t i = dot + 1; i < code.size(); i++) {
            WCHAR c = code[i];
            if (!((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z'))) {
                alphaOnly = false;
                break;
            }
        }
        if (alphaOnly) {
            code = code.substr(0, dot);
        }
    }

    return code;
}

static bool LooksLikeDirectCode(const std::wstring& lowerInput) {
    size_t prefixLength = 0;
    if (lowerInput.rfind(L"sh", 0) == 0 || lowerInput.rfind(L"sz", 0) == 0 ||
        lowerInput.rfind(L"bj", 0) == 0 || lowerInput.rfind(L"hk", 0) == 0 ||
        lowerInput.rfind(L"us", 0) == 0) {
        prefixLength = 2;
    }

    if (prefixLength == 0 || lowerInput.size() <= prefixLength) {
        return false;
    }

    for (size_t i = prefixLength; i < lowerInput.size(); i++) {
        WCHAR c = lowerInput[i];
        if (!((c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') ||
              c == L'.')) {
            return false;
        }
    }
    return true;
}

// Resolves a user-entered symbol (name or code) to a quote API code, using
// the Tencent smartbox search endpoint for Chinese-name lookup.
static std::map<std::wstring, std::wstring> g_resolvedCodes;
static std::mutex g_resolvedCodesMutex;

static std::atomic<bool> g_stop{false};

struct InternetHandle {
    HINTERNET value;
    ~InternetHandle() { if (value) WinHttpCloseHandle(value); }
};
struct UrlContent {
    std::string body;
    const char* data = nullptr;
    size_t length = 0;
    int statusCode = 0;
};

// Synchronous I/O belongs exclusively to the fetch thread. Stop between every
// operation; unloading joins that thread before releasing any mod resources.
static std::unique_ptr<UrlContent> FetchUrlContent(PCWSTR url) {
    if (g_stop) return nullptr;
    URL_COMPONENTS parts{sizeof(parts)};
    parts.dwHostNameLength = parts.dwUrlPathLength = parts.dwExtraInfoLength = -1;
    if (!WinHttpCrackUrl(url, 0, 0, &parts)) return nullptr;
    std::wstring host(parts.lpszHostName, parts.dwHostNameLength);
    std::wstring path(parts.lpszUrlPath, parts.dwUrlPathLength);
    if (parts.dwExtraInfoLength) path.append(parts.lpszExtraInfo, parts.dwExtraInfoLength);
    InternetHandle session{WinHttpOpen(L"Windhawk Stock Ticker", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
        WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0)};
    if (!session.value || !WinHttpSetTimeouts(session.value, 2000, 3000, 3000, 3000) || g_stop) return nullptr;
    InternetHandle connection{WinHttpConnect(session.value, host.c_str(), parts.nPort, 0)};
    if (!connection.value || g_stop) return nullptr;
    InternetHandle request{WinHttpOpenRequest(connection.value, L"GET", path.c_str(), nullptr,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
        parts.nScheme == INTERNET_SCHEME_HTTPS ? WINHTTP_FLAG_SECURE : 0)};
    if (!request.value || g_stop) return nullptr;
    ULONGLONG started = GetTickCount64();
    if (!WinHttpSendRequest(request.value, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
        WINHTTP_NO_REQUEST_DATA, 0, 0, 0) || g_stop) return nullptr;
    if (!WinHttpReceiveResponse(request.value, nullptr) || g_stop) return nullptr;
    auto content = std::make_unique<UrlContent>();
    DWORD status = 0, statusSize = sizeof(status);
    if (!WinHttpQueryHeaders(request.value, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
        WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize, WINHTTP_NO_HEADER_INDEX)) return nullptr;
    content->statusCode = static_cast<int>(status);
    char buffer[8192];
    for (;;) {
        if (g_stop || GetTickCount64() - started >= 10000) return nullptr;
        DWORD read = 0;
        if (!WinHttpReadData(request.value, buffer, sizeof(buffer), &read)) return nullptr;
        if (!read) break;
        if (content->body.size() + read > 2 * 1024 * 1024) return nullptr;
        content->body.append(buffer, read);
    }
    content->data = content->body.data();
    content->length = content->body.size();
    return content;
}

static std::wstring ResolveSymbol(const std::wstring& input,
                                  bool enableSearch) {
    std::wstring lower = ToLower(input);

    if (LooksLikeDirectCode(lower)) {
        return NormalizeCode(input);
    }

    if (!enableSearch) {
        return input;
    }

    {
        std::lock_guard<std::mutex> lock(g_resolvedCodesMutex);
        auto cached = g_resolvedCodes.find(lower);
        if (cached != g_resolvedCodes.end()) {
            return cached->second;
        }
    }

    std::wstring url =
        L"https://proxy.finance.qq.com/cgi/cgi-bin/smartbox/search?stockFlag=1&"
        L"fundFlag=1&app=official_website&c=1&query=" +
        UrlEncodeUtf8(input);

    auto content = FetchUrlContent(url.c_str());
    std::wstring resolved;
    if (content && content->statusCode == 200 && content->data &&
        content->length > 0) {
        std::wstring json = DecodeUtf8(content->data, content->length);
        std::wstring extracted;
        if (ExtractFirstCode(json, extracted)) {
            resolved = NormalizeCode(extracted);
        }
    }

    if (resolved.empty()) {
        // Fall back to using the query as the code; the search is retried on
        // the next refresh.
        return input;
    }

    {
        std::lock_guard<std::mutex> lock(g_resolvedCodesMutex);
        g_resolvedCodes[lower] = resolved;
    }
    return resolved;
}

// Parses a response from https://qt.gtimg.cn/q=...
// Response lines look like: v_sh600519="1~名称~代码~现价~昨收~...";
static void ParseTencentResponse(
    const char* data,
    size_t length,
    std::unordered_map<std::wstring, Quote>& quotes) {
    if (!data || length == 0) {
        return;
    }

    // The response is GBK-encoded.
    int wideLength = MultiByteToWideChar(936, 0, data, static_cast<int>(length),
                                         nullptr, 0);
    if (wideLength <= 0) {
        return;
    }

    std::wstring text(wideLength, L'\0');
    MultiByteToWideChar(936, 0, data, static_cast<int>(length), &text[0],
                        wideLength);

    size_t lineStart = 0;
    while (lineStart < text.size()) {
        size_t lineEnd = text.find(L'\n', lineStart);
        if (lineEnd == std::wstring::npos) {
            lineEnd = text.size();
        }
        std::wstring line = text.substr(lineStart, lineEnd - lineStart);
        lineStart = lineEnd + 1;

        size_t begin = line.find_first_not_of(L" \t\r\n");
        if (begin == std::wstring::npos) {
            continue;
        }
        size_t end = line.find_last_not_of(L" \t\r\n");
        line = line.substr(begin, end - begin + 1);

        // "v_<key>=\"<payload>\";"
        size_t eq = line.find(L'=');
        if (eq == std::wstring::npos || eq < 2) {
            continue;
        }
        std::wstring key = ToLower(line.substr(2, eq - 2));
        if (key.empty()) {
            continue;
        }

        size_t q1 = line.find(L'"', eq);
        if (q1 == std::wstring::npos) {
            continue;
        }
        size_t q2 = line.find(L'"', q1 + 1);
        if (q2 == std::wstring::npos) {
            continue;
        }

        std::vector<std::wstring> fields;
        SplitByTilde(line.substr(q1 + 1, q2 - q1 - 1), fields);
        if (fields.size() <= 32) {
            continue;
        }

        Quote quote;
        quote.key = key;
        quote.name = fields[1];
        quote.code = fields[2];
        quote.priceRaw = fields[3];
        quote.changeRaw = fields[31];
        quote.changePctRaw = fields[32];
        TrimString(quote.priceRaw);
        TrimString(quote.changeRaw);
        TrimString(quote.changePctRaw);
        quote.price = wcstod(fields[3].c_str(), nullptr);
        double prevClose = wcstod(fields[4].c_str(), nullptr);
        quote.change = wcstod(fields[31].c_str(), nullptr);
        quote.changePct = wcstod(fields[32].c_str(), nullptr);

        if (quote.price <= 0) {
            quote.valid = false;
        } else {
            if (quote.changePct == 0 && prevClose > 0) {
                quote.changePct = (quote.price - prevClose) / prevClose * 100.0;
            }
            if (quote.change == 0 && prevClose > 0) {
                quote.change = quote.price - prevClose;
            }
            quote.valid = true;
        }

        quotes[quote.key] = std::move(quote);
    }
}

// Converts a normalized code ("sh600519", "hk00700", "usAAPL", "AAPL"...) to
// Eastmoney secid(s). US tickers are tried on both NASDAQ (105) and NYSE
// (106). Unprefixed 5-digit codes are treated as Hong Kong, 6-digit codes as
// A-shares (6xxxxx = Shanghai, everything else = Shenzhen/Beijing).
static void ToEastmoneySecids(const std::wstring& code,
                              std::vector<std::wstring>& secids) {
    secids.clear();

    std::wstring lower = ToLower(code);
    if (lower.compare(0, 2, L"sh") == 0) {
        secids.push_back(L"1." + lower.substr(2));
        return;
    }
    if (lower.compare(0, 2, L"sz") == 0 ||
        lower.compare(0, 2, L"bj") == 0) {
        secids.push_back(L"0." + lower.substr(2));
        return;
    }
    if (lower.compare(0, 2, L"hk") == 0) {
        secids.push_back(L"116." + lower.substr(2));
        return;
    }
    if (lower.compare(0, 2, L"us") == 0) {
        lower = lower.substr(2);
    }

    bool digitsOnly = !lower.empty();
    for (wchar_t c : lower) {
        if (c < L'0' || c > L'9') {
            digitsOnly = false;
            break;
        }
    }
    if (digitsOnly && lower.size() == 5) {
        secids.push_back(L"116." + lower);
        return;
    }
    if (digitsOnly && lower.size() == 6) {
        if (lower[0] == L'6') {
            secids.push_back(L"1." + lower);
        } else {
            secids.push_back(L"0." + lower);
        }
        return;
    }

    // US ticker: NASDAQ first, NYSE second. The parser keeps the NASDAQ
    // result when both return valid data.
    secids.push_back(L"105." + lower);
    secids.push_back(L"106." + lower);
}

// Extracts the value of "key":"..." from a JSON object substring.
static bool ExtractJsonStringValue(const std::wstring& obj,
                                   const std::wstring& key,
                                   std::wstring& out) {
    std::wstring needle = L"\"" + key + L"\":\"";
    size_t pos = obj.find(needle);
    if (pos == std::wstring::npos) {
        return false;
    }
    pos += needle.size();
    size_t end = obj.find(L'"', pos);
    if (end == std::wstring::npos) {
        return false;
    }
    out = obj.substr(pos, end - pos);
    return true;
}

// Extracts the raw value of "key":<value> (number or "-") from a JSON object.
static bool ExtractJsonNumberValue(const std::wstring& obj,
                                   const std::wstring& key,
                                   std::wstring& out) {
    std::wstring needle = L"\"" + key + L"\":";
    size_t pos = obj.find(needle);
    if (pos == std::wstring::npos) {
        return false;
    }
    pos += needle.size();
    while (pos < obj.size() &&
           (obj[pos] == L' ' || obj[pos] == L'\t')) {
        pos++;
    }
    if (pos >= obj.size()) {
        return false;
    }
    size_t end;
    if (obj[pos] == L'"') {
        // Quoted value (e.g. "-" when the market is closed).
        end = obj.find(L'"', pos + 1);
        if (end == std::wstring::npos) {
            return false;
        }
        pos++;
    } else {
        end = pos;
        while (end < obj.size() && obj[end] != L',' && obj[end] != L'}') {
            end++;
        }
    }
    out = obj.substr(pos, end - pos);
    TrimString(out);
    return !out.empty();
}

// Parses a response from the Eastmoney ulist API:
//   {"rc":0,"data":{"total":3,"diff":[
//     {"f2":1341.99,"f3":-0.98,"f4":-13.3,"f12":"600519","f13":1,
//      "f14":"贵州茅台","f18":1355.29}, ...]}}
// f12 = code, f13 = market (1=SH, 0=SZ/BJ, 116=HK, 105=US NASDAQ,
// 106=US NYSE), f14 = name, f2 = price, f3 = change %, f4 = change,
// f18 = previous close. Outside trading hours fields may be "-" or missing.
// secidToKey maps "market.code" back to the normalized user code.
static std::wstring DecodeJsonUnicode(const std::wstring& input);

static void ParseEastmoneyResponse(
    const char* data,
    size_t length,
    const std::unordered_map<std::wstring, std::wstring>& secidToKey,
    std::unordered_map<std::wstring, Quote>& quotes) {
    if (!data || length == 0) {
        return;
    }

    std::wstring text = DecodeUtf8(data, length);
    size_t diffPos = text.find(L"\"diff\":[");
    if (diffPos == std::wstring::npos) {
        return;
    }
    diffPos += std::wstring(L"\"diff\":[").size();

    size_t pos = diffPos;
    while (pos < text.size()) {
        size_t open = text.find(L'{', pos);
        if (open == std::wstring::npos) {
            break;
        }
        size_t close = open;
        int depth = 0;
        while (close < text.size()) {
            if (text[close] == L'{') {
                depth++;
            } else if (text[close] == L'}') {
                depth--;
                if (depth == 0) {
                    break;
                }
            }
            close++;
        }
        if (close >= text.size()) {
            break;
        }
        pos = close + 1;

        std::wstring obj = text.substr(open + 1, close - open - 1);
        std::wstring code;
        std::wstring marketStr;
        if (!ExtractJsonStringValue(obj, L"f12", code) ||
            !ExtractJsonNumberValue(obj, L"f13", marketStr)) {
            continue;
        }

        std::wstring secid = marketStr + L"." + code;
        auto keyIt = secidToKey.find(ToLower(secid));
        if (keyIt == secidToKey.end()) {
            continue;
        }
        const std::wstring& key = keyIt->second;
        int market = static_cast<int>(wcstod(marketStr.c_str(), nullptr));

        Quote quote;
        quote.key = ToLower(key);
        quote.code = ToLower(secid);
        quote.name = code;
        std::wstring name;
        if (ExtractJsonStringValue(obj, L"f14", name)) {
            std::wstring decoded = DecodeJsonUnicode(name);
            if (!decoded.empty()) {
                quote.name = decoded;
            }
        }

        std::wstring raw;
        if (ExtractJsonNumberValue(obj, L"f2", raw)) {
            quote.priceRaw = raw;
            quote.price = wcstod(raw.c_str(), nullptr);
        }
        if (ExtractJsonNumberValue(obj, L"f4", raw)) {
            quote.changeRaw = raw;
            quote.change = wcstod(raw.c_str(), nullptr);
        }
        if (ExtractJsonNumberValue(obj, L"f3", raw)) {
            quote.changePctRaw = raw;
            quote.changePct = wcstod(raw.c_str(), nullptr);
        }

        if (quote.price > 0) {
            quote.valid = true;
        } else if (quote.priceRaw == L"-") {
            // "-" means the market is closed; keep the entry so the name is
            // still shown but the value is marked invalid.
            quote.valid = false;
        }

        auto it = quotes.find(key);
        if (it != quotes.end()) {
            // Prefer the NASDAQ (105) result when both exchanges were tried.
            if (quote.valid &&
                (!it->second.valid || market == 105)) {
                it->second = std::move(quote);
            }
            continue;
        }
        quotes[key] = std::move(quote);
    }
}

// ---------------------------------------------------------------------------
// Shared state and forward declarations
// ---------------------------------------------------------------------------

static std::atomic<HWND> g_taskbarWnd{nullptr};
static std::atomic<bool> g_unloading{false};


static HANDLE g_refreshEvent = nullptr;
static HANDLE g_fetchThread = nullptr;

using WindowThreadProc = void (*)(void*);
static bool RunFromWindowThread(HWND hWnd, WindowThreadProc proc, void* param);
static void UpdateTickerContents();
static bool InjectTickerGrid(bool logDeferred = true);

// ---------------------------------------------------------------------------
// Fetching
// ---------------------------------------------------------------------------

// Real market status reported by the quote API, e.g. the minute query
// endpoint returns a "market" array such as:
//   ["2026-08-13 18:33:58|HK_close_已收盘|SH_close_已收盘|...
//     |USB_open_盘前交易|US_close_未开盘|..."]
// Each entry after the timestamp is "<market>_<state>_<label>".
struct MarketStatus {
    bool aShareOpen = false;
    bool hkOpen = false;
    bool usOpen = false;
    bool valid = false;
    DWORD fetchedTick = 0;
    std::wstring aShareLabel;
    std::wstring hkLabel;
    std::wstring usLabel;
};

static MarketStatus g_marketStatus;
static std::mutex g_marketStatusMutex;

static MarketStatus GetMarketStatusSnapshot() {
    std::lock_guard<std::mutex> lock(g_marketStatusMutex);
    return g_marketStatus;
}

static void SetMarketStatus(MarketStatus status) {
    std::lock_guard<std::mutex> lock(g_marketStatusMutex);
    g_marketStatus = std::move(status);
}

enum class Market { AShare, HK, US, Other };

// Maps a quote code (e.g. "sh600519", "hk00700", "usAAPL", "bj920002")
// to its market. Unknown codes are treated as always visible.
static Market GetMarketForCode(const std::wstring& code) {
    std::wstring lower = ToLower(code);
    if (lower.compare(0, 2, L"sh") == 0 ||
        lower.compare(0, 2, L"sz") == 0 ||
        lower.compare(0, 2, L"bj") == 0) {
        return Market::AShare;
    }
    if (lower.compare(0, 2, L"hk") == 0) {
        return Market::HK;
    }
    if (lower.compare(0, 2, L"us") == 0) {
        return Market::US;
    }
    return Market::Other;
}

// Detects whether the system UI language is Chinese so the few built-in
// status texts can be shown in the right language. Quote/status labels
// themselves come from the data source API and keep their own language.
static bool IsChineseUI() {
    static const bool chinese =
        PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_CHINESE;
    return chinese;
}

static std::wstring GetMarketName(Market market) {
    if (!IsChineseUI()) {
        switch (market) {
            case Market::AShare:
                return L"A-shares";
            case Market::HK:
                return L"HK";
            case Market::US:
                return L"US";
            default:
                return L"";
        }
    }
    switch (market) {
        case Market::AShare:
            return L"A股";
        case Market::HK:
            return L"港股";
        case Market::US:
            return L"美股";
        default:
            return L"";
    }
}

static std::wstring GetMarketStatusLabel(Market market,
                                         const MarketStatus& status) {
    std::wstring label;
    switch (market) {
        case Market::AShare:
            label = status.aShareLabel;
            break;
        case Market::HK:
            label = status.hkLabel;
            break;
        case Market::US:
            label = status.usLabel;
            break;
        default:
            return L"";
    }
    if (label.empty()) {
        label = IsChineseUI() ? L"已收盘" : L"Closed";
    }
    return label;
}

// Decodes JSON \uXXXX escapes (the quote API escapes Chinese labels).
static std::wstring DecodeJsonUnicode(const std::wstring& input) {
    std::wstring result;
    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] == L'\\' && i + 5 < input.size() &&
            input[i + 1] == L'u') {
            unsigned value = 0;
            bool valid = true;
            for (int k = 0; k < 4; k++) {
                WCHAR c = input[i + 2 + k];
                int digit;
                if (c >= L'0' && c <= L'9') {
                    digit = c - L'0';
                } else if (c >= L'a' && c <= L'f') {
                    digit = c - L'a' + 10;
                } else if (c >= L'A' && c <= L'F') {
                    digit = c - L'A' + 10;
                } else {
                    valid = false;
                    break;
                }
                value = value * 16 + static_cast<unsigned>(digit);
            }
            if (valid) {
                result += static_cast<wchar_t>(value);
                i += 5;
                continue;
            }
        }
        result += input[i];
    }
    return result;
}

static bool ParseMarketStatus(const std::wstring& text, MarketStatus& out) {
    // Locate the "market" array: "market":["..."]
    size_t pos = text.find(L"\"market\":[\"");
    if (pos == std::wstring::npos) {
        return false;
    }
    pos += std::wstring(L"\"market\":[\"").size();
    size_t end = text.find(L"\"", pos);
    if (end == std::wstring::npos) {
        return false;
    }

    std::wstring payload = text.substr(pos, end - pos);
    size_t start = 0;
    while (start <= payload.size()) {
        size_t sep = payload.find(L'|', start);
        if (sep == std::wstring::npos) {
            sep = payload.size();
        }
        std::wstring item = payload.substr(start, sep - start);
        start = sep + 1;

        // First item is a server timestamp, skip it.
        size_t us = item.find(L'_');
        if (us == std::wstring::npos || us == 0) {
            continue;
        }
        std::wstring market = ToLower(item.substr(0, us));
        bool open = item.compare(us + 1, 4, L"open") == 0;

        // A-share markets (main board, STAR, ChiNext, etc.).
        // Note: "AH" (A+H cross-listed shares) is deliberately excluded: its
        // status follows the Hong Kong session, so the API reports it as
        // "open" during the A-share lunch break and in the 15:00-16:00
        // window. Counting it would make the ticker think A-shares are still
        // trading and never hide/show the closed status.
        if (market == L"sh" || market == L"sz" || market == L"kcb" ||
            market == L"cyb" || market == L"hszb") {
            size_t labelPos = item.find(L'_', us + 1);
            if (labelPos != std::wstring::npos) {
                out.aShareLabel =
                    DecodeJsonUnicode(item.substr(labelPos + 1));
            }
            if (open) {
                out.aShareOpen = true;
            }
        } else if (market == L"hk" || market == L"newhk") {
            size_t labelPos = item.find(L'_', us + 1);
            if (labelPos != std::wstring::npos) {
                out.hkLabel = DecodeJsonUnicode(item.substr(labelPos + 1));
            }
            if (open) {
                out.hkOpen = true;
            }
        } else if (market == L"us" || market == L"usa" || market == L"usb") {
            size_t labelPos = item.find(L'_', us + 1);
            if (labelPos != std::wstring::npos) {
                out.usLabel = DecodeJsonUnicode(item.substr(labelPos + 1));
            }
            if (open) {
                out.usOpen = true;
            }
        }
    }
    return true;
}

// Refreshes g_marketStatus from the quote API. The Shanghai Composite index
// is enough: the "market" array reports the status of every market.
static void FetchMarketStatus() {
    const wchar_t* url =
        L"https://web.ifzq.gtimg.cn/appstock/app/minute/query?code=sh000001";
    auto content = FetchUrlContent(url);
    if (!content) {
        Wh_Log(L"StockTicker: market status request failed (no content)");
        return;
    }

    if (content->statusCode == 200 && content->data && content->length > 0) {
        std::wstring text = DecodeUtf8(content->data, content->length);
        MarketStatus parsed;
        if (ParseMarketStatus(text, parsed)) {
            parsed.valid = true;
            parsed.fetchedTick = GetTickCount();
            SetMarketStatus(parsed);
            Wh_Log(L"StockTicker: market status A=%d HK=%d US=%d labels=%s/%s/%s",
                   parsed.aShareOpen ? 1 : 0, parsed.hkOpen ? 1 : 0,
                   parsed.usOpen ? 1 : 0, parsed.aShareLabel.c_str(),
                   parsed.hkLabel.c_str(), parsed.usLabel.c_str());
        } else {
            Wh_Log(L"StockTicker: market status parse failed");
        }
    } else {
        Wh_Log(L"StockTicker: market status request failed (status=%d)",
               content->statusCode);
    }
}

static bool IsMarketOpen(const MarketStatus& status, Market market) {
    if (!status.valid) {
        return true;
    }
    if (GetTickCount() - status.fetchedTick > 60 * 1000) {
        return true;
    }
    switch (market) {
        case Market::HK:
            return status.hkOpen;
        case Market::US:
            return status.usOpen;
        case Market::AShare:
            return status.aShareOpen;
        default:
            return true;
    }
}

// In per-market mode, keeps refreshing while at least one configured market
// is trading. Unknown codes are conservatively treated as open so quotes
// never get stuck hidden.
static bool AnyConfiguredMarketOpen(const Settings& settings,
                                    const MarketStatus& status) {
    if (!status.valid) {
        return true;
    }
    if (GetTickCount() - status.fetchedTick > 60 * 1000) {
        return true;
    }

    bool hasAShare = false;
    bool hasHK = false;
    bool hasUS = false;
    bool hasUnknown = false;

    size_t count = settings.symbols.empty() ? 0 : settings.symbols.size();
    for (size_t i = 0; i < count; i++) {
        std::wstring code;
        {
            std::lock_guard<std::mutex> lock(g_quotesMutex);
            if (i < g_quotes.size()) {
                code = g_quotes[i].key;
            }
        }
        if (code.empty()) {
            code = settings.symbols[i];
        }
        switch (GetMarketForCode(code)) {
            case Market::AShare:
                hasAShare = true;
                break;
            case Market::HK:
                hasHK = true;
                break;
            case Market::US:
                hasUS = true;
                break;
            default:
                hasUnknown = true;
                break;
        }
    }

    if (count == 0 || hasUnknown) {
        return true;
    }
    return (hasAShare && status.aShareOpen) ||
           (hasHK && status.hkOpen) || (hasUS && status.usOpen);
}

static DWORD WINAPI FetchThreadProc(LPVOID) {
    while (!g_stop) {
        Settings settings = GetSettingsSnapshot();

        bool needMarketStatus = settings.tradingHoursOnly ||
                                settings.closedDisplay != L"keep";
        if (needMarketStatus) {
            // Use the real market status reported by the quote API instead of
            // deriving trading hours from the local clock. This also handles
            // holidays, suspensions and lunch breaks automatically. Refresh
            // the cached status at most once every 30 seconds.
            MarketStatus marketStatus = GetMarketStatusSnapshot();
            if (!marketStatus.valid ||
                GetTickCount() - marketStatus.fetchedTick >= 30 * 1000) {
                FetchMarketStatus();
                marketStatus = GetMarketStatusSnapshot();
                // The status may have changed (open/close/hidden): refresh the
                // taskbar UI so closed-display modes kick in promptly.
                HWND hWnd = g_taskbarWnd;
                if (hWnd && IsWindow(hWnd)) {
                    RunFromWindowThread(hWnd,
                                        [](void*) { UpdateTickerContents(); },
                                        nullptr);
                }
            }

            bool marketClosed =
                marketStatus.valid &&
                !AnyConfiguredMarketOpen(settings, marketStatus);
            if (marketClosed &&
                (settings.tradingHoursOnly ||
                 settings.closedDisplay != L"keep")) {
                // Market closed (or status unavailable): keep showing the
                // last data and wait for the market to open. Poll in short
                // chunks so the refresh starts promptly once trading begins
                // and the thread exits promptly on unload.
                DWORD waitMs = 30 * 1000;
                for (DWORD waited = 0; waited < waitMs && !g_stop;
                     waited += 500) {
                    if (WaitForSingleObject(g_refreshEvent, 500) ==
                        WAIT_OBJECT_0) {
                        break;
                    }
                }
                continue;
            }
        }

        bool success = !settings.symbols.empty();
        std::unordered_map<std::wstring, Quote> parsedQuotes;
        std::vector<std::wstring> resolvedSymbols;
        bool useEastmoney = settings.dataSource == L"eastmoney";

        if (success) {
            // Resolve each user-entered symbol to a quote API code, keeping
            // the requested order.
            for (const std::wstring& symbol : settings.symbols) {
                if (useEastmoney) {
                    // The Eastmoney API takes secids directly; the Tencent
                    // smartbox Chinese-name lookup does not apply here, so
                    // users should enter standard codes for this source.
                    resolvedSymbols.push_back(NormalizeCode(symbol));
                } else {
                    resolvedSymbols.push_back(
                        ResolveSymbol(symbol, settings.resolveSymbols));
                }
            }

            // Deduplicate the resolved codes for the request.
            std::vector<std::wstring> uniqueSymbols;
            for (const std::wstring& code : resolvedSymbols) {
                if (std::find(uniqueSymbols.begin(), uniqueSymbols.end(),
                              code) == uniqueSymbols.end()) {
                    uniqueSymbols.push_back(code);
                }
            }

            // The API accepts a limited number of symbols per request.
            constexpr size_t kChunkSize = 30;
            for (size_t offset = 0; offset < uniqueSymbols.size() && !g_stop;
                 offset += kChunkSize) {
                std::wstring url;
                std::unordered_map<std::wstring, std::wstring> secidToKey;

                if (useEastmoney) {
                    url = L"https://push2.eastmoney.com/api/qt/ulist.np/get?"
                          L"secids=";
                    bool first = true;
                    std::vector<std::wstring> secids;
                    for (size_t i = offset;
                         i < uniqueSymbols.size() &&
                         i < offset + kChunkSize;
                         i++) {
                        ToEastmoneySecids(uniqueSymbols[i], secids);
                        for (const std::wstring& secid : secids) {
                            if (!first) {
                                url += L",";
                            }
                            first = false;
                            url += secid;
                            secidToKey[ToLower(secid)] =
                                ToLower(uniqueSymbols[i]);
                        }
                    }
                    url += L"&fields=f12,f13,f14,f2,f3,f4,f18&fltt=2";
                } else {
                    url = L"https://qt.gtimg.cn/q=";
                    for (size_t i = offset;
                         i < uniqueSymbols.size() &&
                         i < offset + kChunkSize;
                         i++) {
                        if (i != offset) {
                            url += L",";
                        }
                        url += uniqueSymbols[i];
                    }
                }

                auto content = FetchUrlContent(url.c_str());
                if (!content) {
                    success = false;
                    break;
                }

                if (content->statusCode != 200 || !content->data ||
                    content->length == 0) {
                    success = false;
                    break;
                }

                if (useEastmoney) {
                    ParseEastmoneyResponse(content->data, content->length,
                                           secidToKey, parsedQuotes);
                } else {
                    ParseTencentResponse(content->data, content->length,
                                         parsedQuotes);
                }
            }
        }

        std::vector<Quote> orderedQuotes;
        if (!settings.symbols.empty()) {
            for (size_t i = 0; i < settings.symbols.size(); i++) {
                std::wstring code = resolvedSymbols[i];
                auto it = parsedQuotes.find(ToLower(code));
                if (it != parsedQuotes.end()) {
                    orderedQuotes.push_back(it->second);
                } else {
                    Quote quote;
                    quote.key = ToLower(code);
                    quote.name = settings.symbols[i];
                    quote.code = code;
                    quote.valid = false;
                    orderedQuotes.push_back(std::move(quote));
                }
            }
        }

        {
            std::lock_guard<std::mutex> lock(g_quotesMutex);
            if (settings.symbols.empty()) {
                g_quotes.clear();
            } else if (success) {
                g_quotes = std::move(orderedQuotes);
            } else if (g_quotes.empty() && !orderedQuotes.empty()) {
                // Keep showing partial data even if a chunk failed.
                g_quotes = std::move(orderedQuotes);
            }
            g_lastFetchFailed = !success;
        }

        HWND hWnd = g_taskbarWnd;
        if (hWnd && IsWindow(hWnd)) {
            RunFromWindowThread(hWnd,
                                [](void*) { UpdateTickerContents(); }, nullptr);
        }

        // Wait for the refresh interval, but allow an immediate refresh when
        // the settings are changed. Poll in short chunks so the thread exits
        // promptly on unload even if the event handle is closed.
        DWORD totalWaitMs = static_cast<DWORD>(settings.refreshInterval) * 1000;
        for (DWORD waited = 0; waited < totalWaitMs && !g_stop;
             waited += 500) {
            if (WaitForSingleObject(g_refreshEvent, 500) == WAIT_OBJECT_0) {
                break;
            }
        }
    }

    return 0;
}

// ---------------------------------------------------------------------------
// Taskbar window helpers
// ---------------------------------------------------------------------------

static bool IsReadableMemoryRange(const void* address, size_t size) {
    if (!address || size == 0) {
        return false;
    }

    MEMORY_BASIC_INFORMATION memory{};
    if (!VirtualQuery(address, &memory, sizeof(memory)) ||
        memory.State != MEM_COMMIT ||
        (memory.Protect & (PAGE_GUARD | PAGE_NOACCESS))) {
        return false;
    }

    const auto start = reinterpret_cast<uintptr_t>(address);
    const auto regionStart = reinterpret_cast<uintptr_t>(memory.BaseAddress);
    const auto regionEnd = regionStart + memory.RegionSize;
    return start >= regionStart && start <= regionEnd &&
           size <= regionEnd - start;
}

static HWND FindCurrentProcessTaskbarWnd() {
    HWND result = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lp) CALLBACK -> BOOL {
            DWORD pid = 0;
            wchar_t cls[32] = {};
            if (GetWindowThreadProcessId(hWnd, &pid) &&
                pid == GetCurrentProcessId() &&
                GetClassNameW(hWnd, cls, ARRAYSIZE(cls)) &&
                _wcsicmp(cls, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lp) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&result));
    return result;
}

static bool RunFromWindowThread(HWND hWnd, WindowThreadProc proc, void* param) {
    static const UINT kMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct Payload {
        WindowThreadProc proc;
        void* param;
    };

    DWORD tid = GetWindowThreadProcessId(hWnd, nullptr);
    if (!tid) {
        return false;
    }

    if (tid == GetCurrentThreadId()) {
        proc(param);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int code, WPARAM w, LPARAM l) CALLBACK -> LRESULT {
            if (code == HC_ACTION) {
                auto* cwp = reinterpret_cast<const CWPSTRUCT*>(l);
                static const UINT kM =
                    RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);
                if (cwp->message == kM) {
                    auto* p = reinterpret_cast<Payload*>(cwp->lParam);
                    p->proc(p->param);
                }
            }
            return CallNextHookEx(nullptr, code, w, l);
        },
        nullptr, tid);
    if (!hook) {
        return false;
    }

    Payload pay{proc, param};
    SendMessageW(hWnd, kMsg, 0, reinterpret_cast<LPARAM>(&pay));
    UnhookWindowsHookEx(hook);
    return true;
}

// ---------------------------------------------------------------------------
// Taskbar XAML root
// ---------------------------------------------------------------------------

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void*, void*);
using TaskbarHost_FrameHeight_t = int(WINAPI*)(void*);
using Std_Ref_Decref_t = void(WINAPI*)(void*);

static CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original = nullptr;
static CTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original =
    nullptr;
static TaskbarHost_FrameHeight_t TaskbarHost_FrameHeight_Original = nullptr;
static Std_Ref_Decref_t Std_Ref_Decref_Original = nullptr;
static void* CTaskBand_ITaskListWndSite_vftable = nullptr;
static void* CSecondaryTaskBand_ITaskListWndSite_vftable = nullptr;
[[clang::no_destroy]] static winrt::weak_ref<FrameworkElement> g_taskbarFrame;

static XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    if (auto frame = g_taskbarFrame.get()) {
        return frame.XamlRoot();
    }
    wchar_t clsBuf[64] = {};
    GetClassNameW(hTaskbarWnd, clsBuf, ARRAYSIZE(clsBuf));
    bool isSecondary = _wcsicmp(clsBuf, L"Shell_SecondaryTrayWnd") == 0;

    HWND hTaskSwWnd = isSecondary
                          ? FindWindowExW(hTaskbarWnd, nullptr, L"WorkerW",
                                          nullptr)
                          : static_cast<HWND>(GetPropW(hTaskbarWnd,
                                                       L"TaskbandHWND"));
    if (!hTaskSwWnd) {
        Wh_Log(L"StockTicker: taskband host window not found");
        return nullptr;
    }

    void* taskBand = reinterpret_cast<void*>(GetWindowLongPtrW(hTaskSwWnd, 0));
    if (!taskBand) {
        Wh_Log(L"StockTicker: taskBand pointer is null");
        return nullptr;
    }

    void* expectedVftable = isSecondary
                                ? CSecondaryTaskBand_ITaskListWndSite_vftable
                                : CTaskBand_ITaskListWndSite_vftable;
    auto getTaskbarHost = isSecondary
                              ? CSecondaryTaskBand_GetTaskbarHost_Original
                              : CTaskBand_GetTaskbarHost_Original;
    if (!expectedVftable || !getTaskbarHost) {
        Wh_Log(L"StockTicker: taskbar symbols not resolved");
        return nullptr;
    }

    void* taskBandForTaskListWndSite = taskBand;
    int i = 0;
    constexpr int kMaxSlotsToScan = 20;
    for (;; i++) {
        if (!IsReadableMemoryRange(taskBandForTaskListWndSite, sizeof(void*))) {
            Wh_Log(L"StockTicker: unreadable memory at slot %d", i);
            return nullptr;
        }
        if (*static_cast<void**>(taskBandForTaskListWndSite) ==
            expectedVftable) {
            break;
        }
        if (i == kMaxSlotsToScan) {
            Wh_Log(L"StockTicker: ITaskListWndSite vftable not found");
            return nullptr;
        }
        taskBandForTaskListWndSite =
            static_cast<void**>(taskBandForTaskListWndSite) + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    getTaskbarHost(taskBandForTaskListWndSite, taskbarHostSharedPtr);
    if (!taskbarHostSharedPtr[0]) {
        Wh_Log(L"StockTicker: TaskbarHost shared_ptr is empty");
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        }
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0;
    bool frameHeightPatternRecognized = false;
#if defined(_M_X64) || defined(__x86_64__)
    {
        const BYTE* b = reinterpret_cast<const BYTE*>(
            TaskbarHost_FrameHeight_Original);
        if (IsReadableMemoryRange(b, 8) && b[0] == 0x48 && b[1] == 0x83 &&
            b[2] == 0xEC && b[4] == 0x48 && b[5] == 0x83 && b[6] == 0xC1 &&
            b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
            frameHeightPatternRecognized = true;
        } else {
            Wh_Log(L"StockTicker: unsupported TaskbarHost::FrameHeight pattern");
        }
    }
#elif defined(_M_ARM64) || defined(__aarch64__)
    {
        const DWORD* p =
            reinterpret_cast<const DWORD*>(TaskbarHost_FrameHeight_Original);
        if (IsReadableMemoryRange(p, sizeof(DWORD) * 4) &&
            p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
            frameHeightPatternRecognized = true;
        } else {
            Wh_Log(L"StockTicker: unsupported TaskbarHost::FrameHeight pattern");
        }
    }
#else
    taskbarElementIUnknownOffset = 0x10;
    frameHeightPatternRecognized = true;
#endif

    if (!frameHeightPatternRecognized ||
        !IsReadableMemoryRange(
            static_cast<BYTE*>(taskbarHostSharedPtr[0]) +
                taskbarElementIUnknownOffset,
            sizeof(IUnknown*))) {
        Wh_Log(L"StockTicker: FrameHeight pattern not recognized");
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        }
        return nullptr;
    }

    auto* taskbarElementIUnknown = *reinterpret_cast<IUnknown**>(
        static_cast<BYTE*>(taskbarHostSharedPtr[0]) +
        taskbarElementIUnknownOffset);
    if (!taskbarElementIUnknown) {
        Wh_Log(L"StockTicker: taskbar element is null");
        if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
            Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
        }
        return nullptr;
    }

    FrameworkElement taskbarElement{nullptr};
    HRESULT hr = taskbarElementIUnknown->QueryInterface(
        winrt::guid_of<FrameworkElement>(), winrt::put_abi(taskbarElement));
    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    if (taskbarHostSharedPtr[1] && Std_Ref_Decref_Original) {
        Std_Ref_Decref_Original(taskbarHostSharedPtr[1]);
    }
    return SUCCEEDED(hr) ? result : nullptr;
}

// ---------------------------------------------------------------------------
// Ticker XAML UI
// ---------------------------------------------------------------------------

static constexpr wchar_t kTickerGridName[] = L"StockTickerGrid";

// These objects have taskbar UI-thread affinity. They are cleared by
// RemoveTickerGrid on that thread during normal unload; suppressing global
// destructors also keeps Explorer shutdown/restart out of the XAML runtime.
[[clang::no_destroy]] static Grid g_tickerGrid = nullptr;
[[clang::no_destroy]] static Grid g_injectionParent = nullptr;
static int g_tickerColumn = -1;
[[clang::no_destroy]] static FrameworkElement g_deferredInjectionRoot =
    nullptr;
static winrt::event_token g_deferredInjectionLayoutToken{};
[[clang::no_destroy]] static Flyout g_overflowFlyout = nullptr;
[[clang::no_destroy]] static StackPanel g_overflowPanel = nullptr;
static bool g_overflowFlyoutOpen = false;
[[clang::no_destroy]] static DispatcherTimer g_hoverStateTimer = nullptr;
static bool g_hoverPending = false;
static ULONGLONG g_hoverEnteredTick = 0;
static ULONGLONG g_pointerOutsideSince = 0;
static bool g_flyoutRectValid = false;
static double g_flyoutRectX = 0;
static double g_flyoutRectY = 0;
static double g_flyoutRectW = 0;
static double g_flyoutRectH = 0;
static winrt::event_token g_pointerEnteredToken;
static winrt::event_token g_pointerExitedToken;
static winrt::event_token g_pointerMovedToken;

struct QuoteBlock {
    TextBlock name;
    TextBlock separator;
    TextBlock value;
};
[[clang::no_destroy]] static std::vector<QuoteBlock> g_quoteBlocks;

struct DisplayItem {
    bool isStatus = false;
    size_t quoteIndex = 0;
    Market market = Market::Other;
};

struct OverflowItem {
    size_t quoteIndex = 0;
    Market market = Market::Other;
};

static bool IsSystemLightTheme() {
    DWORD v = 0;
    DWORD sz = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER,
                     L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                     L"Personalize",
                     L"SystemUsesLightTheme", RRF_RT_DWORD, nullptr, &v, &sz) ==
        ERROR_SUCCESS) {
        return v != 0;
    }
    v = 0;
    sz = sizeof(v);
    RegGetValueW(HKEY_CURRENT_USER,
                 L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\"
                 L"Personalize",
                 L"AppsUseLightTheme", RRF_RT_DWORD, nullptr, &v, &sz);
    return v != 0;
}

static SolidColorBrush MakeBrush(winrt::Windows::UI::Color color) {
    SolidColorBrush brush;
    brush.Color(color);
    return brush;
}

static winrt::Windows::UI::Color ParseHexColor(
    const std::wstring& text,
    winrt::Windows::UI::Color fallback) {
    if (text.empty() || text[0] != L'#') {
        return fallback;
    }
    if (text.size() != 7 && text.size() != 9) {
        return fallback;
    }

    auto hexDigit = [](WCHAR c, int& out) -> bool {
        if (c >= L'0' && c <= L'9') {
            out = c - L'0';
            return true;
        }
        if (c >= L'a' && c <= L'f') {
            out = c - L'a' + 10;
            return true;
        }
        if (c >= L'A' && c <= L'F') {
            out = c - L'A' + 10;
            return true;
        }
        return false;
    };

    int value = 0;
    for (size_t i = 1; i < text.size(); i++) {
        int digit = 0;
        if (!hexDigit(text[i], digit)) {
            return fallback;
        }
        value = (value << 4) | digit;
    }

    BYTE alpha = 0xFF;
    if (text.size() == 9) {
        alpha = static_cast<BYTE>((value >> 24) & 0xFF);
    }
    return {alpha, static_cast<BYTE>((value >> 16) & 0xFF),
            static_cast<BYTE>((value >> 8) & 0xFF),
            static_cast<BYTE>(value & 0xFF)};
}

static winrt::Windows::UI::Color ParseThemeColor(
    const std::wstring& text,
    winrt::Windows::UI::Color fallback) {
    size_t dollar = text.find(L'$');
    if (dollar == std::wstring::npos) {
        return ParseHexColor(text, fallback);
    }

    std::wstring light = text.substr(0, dollar);
    std::wstring dark = text.substr(dollar + 1);
    TrimString(light);
    TrimString(dark);
    return ParseHexColor(IsSystemLightTheme() ? light : dark, fallback);
}

static FrameworkElement FindChildByName(FrameworkElement const& root,
                                        std::wstring_view name,
                                        int depth = 32) {
    if (!root || depth <= 0) {
        return nullptr;
    }
    try {
        if (root.Name() == name) {
            return root;
        }
        int count = VisualTreeHelper::GetChildrenCount(root);
        for (int i = 0; i < count; i++) {
            auto child =
                VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>();
            if (!child) {
                continue;
            }
            if (auto found = FindChildByName(child, name, depth - 1)) {
                return found;
            }
        }
    } catch (...) {
    }
    return nullptr;
}

static Grid FindTaskbarRootGrid(FrameworkElement const& root) {
    if (winrt::get_class_name(root) == L"Taskbar.TaskbarFrame") {
        auto rootGrid = FindChildByName(root, L"RootGrid");
        return rootGrid ? rootGrid.try_as<Grid>() : nullptr;
    }

    int count = VisualTreeHelper::GetChildrenCount(root);
    for (int i = 0; i < count; ++i) {
        if (auto child = VisualTreeHelper::GetChild(root, i).try_as<FrameworkElement>()) {
            if (auto grid = FindTaskbarRootGrid(child)) {
                return grid;
            }
        }
    }
    return nullptr;
}

// The taskbar window can be created before SystemTrayFrameGrid is added to
// the visual tree. Keep one layout listener until that specific UI target is
// available; this is event-driven, not a timer or a bounded retry loop.
static void ClearDeferredInjectionListener() {
    if (g_deferredInjectionRoot) {
        try {
            g_deferredInjectionRoot.LayoutUpdated(
                g_deferredInjectionLayoutToken);
        } catch (...) {
        }
    }
    g_deferredInjectionRoot = nullptr;
    g_deferredInjectionLayoutToken = {};
}

static void WaitForInjectionTarget(FrameworkElement const& root) {
    if (!root || g_deferredInjectionRoot == root) {
        return;
    }

    ClearDeferredInjectionListener();
    g_deferredInjectionRoot = root;
    g_deferredInjectionLayoutToken = root.LayoutUpdated(
        [](auto const&, auto const&) {
            if (g_unloading) {
                ClearDeferredInjectionListener();
                return;
            }
            InjectTickerGrid(false);
        });
    Wh_Log(L"StockTicker: waiting for taskbar layout to create injection target");
}

static FrameworkElement FindStartButton(Grid const& rootGrid) {
    if (!rootGrid) {
        return nullptr;
    }
    auto repeater = FindChildByName(rootGrid, L"TaskbarFrameRepeater");
    if (!repeater) {
        return nullptr;
    }
    return FindChildByName(repeater, L"StartButton");
}

struct InjectionTarget {
    Grid grid = nullptr;
    int column = -1;
};

static InjectionTarget ResolveInjectionTarget(FrameworkElement const& root,
                                              Settings const& settings) {

    FrameworkElement trayFrame = FindChildByName(root, L"SystemTrayFrameGrid");
    Grid trayGrid = trayFrame ? trayFrame.try_as<Grid>() : nullptr;
    if (trayGrid) {
        int column = -1;
        if (settings.position == L"tray_left") {
            column = 0;
        } else if (settings.position == L"tray_right") {
            column = static_cast<int>(trayGrid.ColumnDefinitions().Size());
        } else if (settings.position == L"tray_before_clock" ||
                   settings.position == L"tray_after_clock") {
            FrameworkElement clockBtn =
                FindChildByName(trayGrid, L"NotificationCenterButton");
            if (!clockBtn) {
                clockBtn = FindChildByName(root, L"NotificationCenterButton");
            }
            int clockColumn = clockBtn ? Grid::GetColumn(clockBtn) : -1;
            if (settings.position == L"tray_before_clock") {
                column = clockColumn >= 0 ? clockColumn : 0;
            } else {
                column = clockColumn >= 0
                             ? clockColumn + 1
                             : static_cast<int>(
                                   trayGrid.ColumnDefinitions().Size());
            }
        }
        if (column >= 0) {
            return {trayGrid, column};
        }
    }

    // Taskbar root positions: overlay on the main taskbar area.
    if (settings.position == L"taskbar_left_edge" ||
        settings.position == L"taskbar_left_start" ||
        settings.position == L"taskbar_center_edge" ||
        settings.position == L"taskbar_right_edge") {
        Grid rootGrid = FindTaskbarRootGrid(root);
        if (rootGrid) {
            return {rootGrid, -1};
        }
    }

    return {};
}

static void ApplyFont(TextBlock block, const Settings& settings) {
    std::wstring family = settings.fontFamily.empty() ? L"Microsoft YaHei UI"
                                                      : settings.fontFamily;
    try {
        block.FontFamily(FontFamily(winrt::hstring(family)));
    } catch (...) {
    }
    block.FontSize(static_cast<double>(settings.fontSize));
    if (settings.bold) {
        block.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    } else {
        block.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
    }
}

// Applies the flyout font settings, falling back to the ticker font when the
// flyout-specific values are left at their defaults.
static void ApplyFlyoutFont(TextBlock block, const Settings& settings) {
    std::wstring family = settings.flyoutFontFamily.empty()
                              ? (settings.fontFamily.empty()
                                     ? L"Microsoft YaHei UI"
                                     : settings.fontFamily)
                              : settings.flyoutFontFamily;
    try {
        block.FontFamily(FontFamily(winrt::hstring(family)));
    } catch (...) {
    }
    double size = settings.flyoutFontSize > 0
                      ? static_cast<double>(settings.flyoutFontSize)
                      : static_cast<double>(settings.fontSize);
    block.FontSize(size);
    if (settings.bold) {
        block.FontWeight(winrt::Windows::UI::Text::FontWeights::Bold());
    } else {
        block.FontWeight(winrt::Windows::UI::Text::FontWeights::Normal());
    }
}

// Pointer events only wake the state machine. A single timer owns both the
// delayed opening and delayed closing decisions.
static void StartHoverTracking() {
    if (!g_hoverStateTimer || g_unloading || g_overflowFlyoutOpen) {
        return;
    }
    if (!g_hoverPending) {
        g_hoverPending = true;
        g_hoverEnteredTick = GetTickCount64();
    }
    try {
        g_hoverStateTimer.Start();
    } catch (...) {
    }
}

static void CancelPendingHover() {
    g_hoverPending = false;
    g_hoverEnteredTick = 0;
    if (!g_overflowFlyoutOpen && g_hoverStateTimer) {
        try {
            g_hoverStateTimer.Stop();
        } catch (...) {
        }
    }
}

// Returns true when the point is inside the element's bounds (element and
// relativeTo must share the same XamlRoot).
static bool IsPointInElement(FrameworkElement const& element,
                             FrameworkElement const& relativeTo,
                             winrt::Windows::Foundation::Point const& pt) {
    try {
        if (!element || !relativeTo) {
            return false;
        }
        auto transform = element.TransformToVisual(relativeTo);
        auto origin = transform.TransformPoint({0.f, 0.f});
        double w = element.ActualWidth();
        double h = element.ActualHeight();
        if (w <= 0.0 || h <= 0.0) {
            return false;
        }
        return pt.X >= origin.X && pt.X <= origin.X + w &&
               pt.Y >= origin.Y && pt.Y <= origin.Y + h;
    } catch (...) {
        return false;
    }
}

// Prefer live visual bounds of the overflow panel. Fall back to the last
// estimated rectangle with a small pad so edge hover still counts.
static bool IsPointerInFlyout(winrt::Windows::Foundation::Point const& pt) {
    try {
        if (g_overflowPanel && g_tickerGrid) {
            auto xamlRoot = g_tickerGrid.XamlRoot();
            auto rootContent =
                xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>()
                         : nullptr;
            if (rootContent &&
                IsPointInElement(g_overflowPanel, rootContent, pt)) {
                return true;
            }
        }
    } catch (...) {
    }

    if (!g_flyoutRectValid || g_flyoutRectW <= 0.0 || g_flyoutRectH <= 0.0) {
        return false;
    }
    // Include the FlyoutPresenter padding and a small rounding allowance.
    constexpr double kPad = 6.0;
    return pt.X >= g_flyoutRectX - kPad &&
           pt.X <= g_flyoutRectX + g_flyoutRectW + kPad &&
           pt.Y >= g_flyoutRectY - kPad &&
           pt.Y <= g_flyoutRectY + g_flyoutRectH + kPad;
}

// After the flyout is open, store the panel's true bounds in root coordinates.
static void RefreshFlyoutRectFromPanel() {
    g_flyoutRectValid = false;
    if (!g_overflowPanel || !g_tickerGrid) {
        return;
    }
    try {
        auto xamlRoot = g_tickerGrid.XamlRoot();
        auto rootContent =
            xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
        if (!rootContent) {
            return;
        }
        double w = g_overflowPanel.ActualWidth();
        double h = g_overflowPanel.ActualHeight();
        if (w <= 0.0 || h <= 0.0) {
            g_overflowPanel.Measure(winrt::Windows::Foundation::Size{
                std::numeric_limits<float>::infinity(),
                std::numeric_limits<float>::infinity()});
            w = g_overflowPanel.DesiredSize().Width;
            h = g_overflowPanel.DesiredSize().Height;
        }
        if (w <= 0.0 || h <= 0.0) {
            return;
        }
        auto transform = g_overflowPanel.TransformToVisual(rootContent);
        auto origin = transform.TransformPoint({0.f, 0.f});
        g_flyoutRectX = origin.X;
        g_flyoutRectY = origin.Y;
        g_flyoutRectW = w;
        g_flyoutRectH = h;
        g_flyoutRectValid = true;
    } catch (...) {
        g_flyoutRectValid = false;
    }
}

static void ShowOverflowFlyout();
static void HideOverflowFlyout();

// Unified taskbar-style hover state machine. XAML events start/cancel the
// pending-open state; once open, actual cursor position controls keep-alive
// and delayed close even if PointerExited is lost outside the taskbar window.
static void TickHoverState() {
    if (g_unloading) {
        if (g_hoverStateTimer) {
            g_hoverStateTimer.Stop();
        }
        return;
    }

    ULONGLONG now = GetTickCount64();
    if (g_hoverPending && !g_overflowFlyoutOpen) {
        if (g_hoverEnteredTick && now - g_hoverEnteredTick >= 60) {
            g_hoverPending = false;
            g_hoverEnteredTick = 0;
            ShowOverflowFlyout();
        }
        return;
    }

    if (!g_overflowFlyoutOpen || !g_tickerGrid || !g_taskbarWnd) {
        g_pointerOutsideSince = 0;
        if (g_hoverStateTimer) {
            g_hoverStateTimer.Stop();
        }
        return;
    }

    try {
        POINT cursor{};
        if (!GetCursorPos(&cursor)) {
            return;
        }
        ScreenToClient(g_taskbarWnd, &cursor);

        UINT dpi = GetDpiForWindow(g_taskbarWnd);
        if (!dpi) {
            dpi = 96;
        }
        winrt::Windows::Foundation::Point pt{
            static_cast<float>(MulDiv(cursor.x, 96, dpi)),
            static_cast<float>(MulDiv(cursor.y, 96, dpi))};

        auto xamlRoot = g_tickerGrid.XamlRoot();
        auto rootContent =
            xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
        if (!rootContent) {
            return;
        }

        if (IsPointInElement(g_tickerGrid, rootContent, pt) ||
            IsPointerInFlyout(pt)) {
            g_pointerOutsideSince = 0;
            return;
        }

        if (!g_pointerOutsideSince) {
            g_pointerOutsideSince = now;
        } else if (now - g_pointerOutsideSince >= 120) {
            g_pointerOutsideSince = 0;
            HideOverflowFlyout();
        }
    } catch (...) {
    }
}

// Shows the overflow flyout pinned above the ticker (flush with the taskbar,
// not following the mouse). Does nothing when there is nothing to show.
static void ShowOverflowFlyout() {
    if (!g_tickerGrid || g_unloading || !g_overflowFlyout || !g_overflowPanel) {
        return;
    }
    try {
        if (g_overflowPanel.Children().Size() == 0 || g_overflowFlyoutOpen) {
            return;
        }

        // Anchor the flyout to the taskbar root so it can render above the
        // taskbar window instead of covering the tray content.
        auto xamlRoot = g_tickerGrid.XamlRoot();
        auto rootContent =
            xamlRoot ? xamlRoot.Content().try_as<FrameworkElement>() : nullptr;
        if (rootContent) {
            try {
                g_overflowFlyout.OverlayInputPassThroughElement(rootContent);
            } catch (...) {
            }

            auto transform = g_tickerGrid.TransformToVisual(rootContent);
            auto pt = transform.TransformPoint({0.f, 0.f});

            // Estimate the flyout size so the anchor can be clamped inside
            // the monitor work area.
            double flyoutHalfWidth = 150.0;
            double flyoutHeight = 100.0;
            try {
                g_overflowPanel.Measure(winrt::Windows::Foundation::Size{
                    std::numeric_limits<float>::infinity(),
                    std::numeric_limits<float>::infinity()});
                double measured = g_overflowPanel.DesiredSize().Width;
                if (measured > 0.0) {
                    flyoutHalfWidth = measured * 0.5;
                }
                double measuredH = g_overflowPanel.DesiredSize().Height;
                if (measuredH > 0.0) {
                    flyoutHeight = measuredH;
                }
            } catch (...) {
            }

            double workLeft = 0.0;
            double workRight = 10000.0;
            double workTop = 0.0;
            double workBottom = 10000.0;
            HMONITOR monitor =
                MonitorFromWindow(g_taskbarWnd, MONITOR_DEFAULTTONEAREST);
            if (monitor) {
                MONITORINFO info{};
                info.cbSize = sizeof(info);
                if (GetMonitorInfo(monitor, &info)) {
                    POINT origin{0, 0};
                    if (g_taskbarWnd) {
                        ClientToScreen(g_taskbarWnd, &origin);
                    }
                    double scale = 1.0;
                    try {
                        scale = xamlRoot.RasterizationScale();
                    } catch (...) {
                    }
                    if (scale <= 0.0) {
                        scale = 1.0;
                    }
                    workLeft = (info.rcWork.left - origin.x) / scale;
                    workRight = (info.rcWork.right - origin.x) / scale;
                    workTop = (info.rcWork.top - origin.y) / scale;
                    workBottom = (info.rcWork.bottom - origin.y) / scale;
                }
            }

            // Always anchored above the ticker: the flyout's bottom edge sits
            // flush against the taskbar and, when the ticker is near a screen
            // edge, its side edge sits flush against the screen edge.
            double cx = pt.X + g_tickerGrid.ActualWidth() * 0.5;
            double ty = pt.Y;

            double minCx = workLeft + flyoutHalfWidth;
            double maxCx = workRight - flyoutHalfWidth;
            if (maxCx > minCx) {
                cx = std::clamp(cx, minCx, maxCx);
            } else {
                cx = (workLeft + workRight) * 0.5;
            }

            double minTy = workTop + flyoutHeight;
            double maxTy = workBottom;
            if (maxTy > minTy) {
                ty = std::clamp(ty, minTy, maxTy);
            } else {
                ty = workTop + flyoutHeight;
            }

            g_flyoutRectX = cx - flyoutHalfWidth;
            g_flyoutRectY = ty - flyoutHeight;
            g_flyoutRectW = flyoutHalfWidth * 2.0;
            g_flyoutRectH = flyoutHeight;
            g_flyoutRectValid = true;

            Controls::Primitives::FlyoutShowOptions opts;
            opts.Placement(Controls::Primitives::FlyoutPlacementMode::Top);
            opts.Position(winrt::Windows::Foundation::Point{
                static_cast<float>(cx), static_cast<float>(ty)});
            g_overflowFlyout.ShowAt(rootContent, opts);
        } else {
            g_overflowFlyout.ShowAt(g_tickerGrid);
        }
    } catch (...) {
    }
}

static void HideOverflowFlyout() {
    if (!g_overflowFlyout) {
        return;
    }
    try {
        g_overflowFlyout.Hide();
    } catch (...) {
    }
}

static Grid BuildTickerGrid() {
    Settings settings = GetSettingsSnapshot();

    Grid grid;
    grid.Name(winrt::hstring(kTickerGridName));
    grid.VerticalAlignment(VerticalAlignment::Center);
    grid.HorizontalAlignment(HorizontalAlignment::Center);
    grid.Margin({static_cast<double>(settings.margin), 0,
                 static_cast<double>(settings.margin), 0});
    grid.Opacity(static_cast<double>(settings.opacity) / 100.0);
    try {
        // A transparent background makes the whole ticker area hit-testable,
        // otherwise only the text glyphs would receive pointer events and
        // the hover trigger would be unreliable.
        grid.Background(SolidColorBrush{winrt::Windows::UI::Colors::Transparent()});
    } catch (...) {
    }

    winrt::Windows::UI::Color bgColor = ParseThemeColor(
        settings.backgroundColor, winrt::Windows::UI::Color{0, 0, 0, 0});

    bool verticalStocks = settings.layout == L"stocks_vertical";
    bool nameOnTop = settings.layout == L"name_vertical";

    Panel panel = nullptr;
    if (verticalStocks) {
        // Two rows max; extra stocks wrap into new columns to the right.
        Grid gridPanel;
        gridPanel.Name(L"StockTickerPanel");
        gridPanel.VerticalAlignment(VerticalAlignment::Center);
        gridPanel.HorizontalAlignment(HorizontalAlignment::Center);
        RowDefinition row1;
        row1.Height({1.0, GridUnitType::Auto});
        RowDefinition row2;
        row2.Height({1.0, GridUnitType::Auto});
        gridPanel.RowDefinitions().Append(row1);
        gridPanel.RowDefinitions().Append(row2);
        panel = gridPanel;
    } else {
        StackPanel stackPanel;
        stackPanel.Name(L"StockTickerPanel");
        stackPanel.VerticalAlignment(VerticalAlignment::Center);
        stackPanel.HorizontalAlignment(HorizontalAlignment::Center);
        stackPanel.Orientation(nameOnTop ? Orientation::Vertical
                                         : Orientation::Horizontal);
        panel = stackPanel;
    }

    g_quoteBlocks.clear();
    size_t blockCount = settings.symbols.empty() ? 1 : settings.symbols.size();
    if (settings.maxStocks > 0) {
        // Cap the number of blocks to the display limit. In per-market mode
        // reserve a few extra blocks for market-status entries.
        size_t cap = static_cast<size_t>(settings.maxStocks);
        bool perMarket = settings.closedDisplay == L"per_status" ||
                         settings.closedDisplay == L"per_hidden";
        if (perMarket) {
            cap += 3;
        }
        if (blockCount > cap) {
            blockCount = cap;
        }
        if (blockCount == 0) {
            blockCount = 1;
        }
    }
    for (size_t i = 0; i < blockCount; i++) {
        StackPanel quoteStack;
        quoteStack.Orientation(nameOnTop ? Orientation::Vertical
                                         : Orientation::Horizontal);
        quoteStack.VerticalAlignment(VerticalAlignment::Center);
        double rightMargin = 0;
        double bottomMargin = 0;
        if (verticalStocks) {
            rightMargin = 10;
            bottomMargin = 6;
        } else if (nameOnTop) {
            rightMargin = 14;
        } else {
            rightMargin = 10;
        }
        quoteStack.Margin({0, 0, rightMargin, bottomMargin});

        if (verticalStocks) {
            Grid gridPanel = panel.try_as<Grid>();
            int row = static_cast<int>(i % 2);
            int column = static_cast<int>(i / 2);
            while (column >=
                   static_cast<int>(gridPanel.ColumnDefinitions().Size())) {
                ColumnDefinition columnDefinition;
                columnDefinition.Width({1.0, GridUnitType::Auto});
                gridPanel.ColumnDefinitions().Append(columnDefinition);
            }
            Grid::SetRow(quoteStack, row);
            Grid::SetColumn(quoteStack, column);
        }

        TextBlock nameBlock;
        ApplyFont(nameBlock, settings);
        nameBlock.VerticalAlignment(VerticalAlignment::Center);

        TextBlock separatorBlock;
        if (!nameOnTop && !settings.nameSeparator.empty()) {
            ApplyFont(separatorBlock, settings);
            separatorBlock.Text(winrt::hstring(settings.nameSeparator));
            separatorBlock.VerticalAlignment(VerticalAlignment::Center);
        }

        TextBlock valueBlock;
        ApplyFont(valueBlock, settings);
        valueBlock.VerticalAlignment(VerticalAlignment::Center);

        quoteStack.Children().Append(nameBlock);
        if (separatorBlock) {
            quoteStack.Children().Append(separatorBlock);
        }
        quoteStack.Children().Append(valueBlock);
        panel.Children().Append(quoteStack);
        g_quoteBlocks.push_back({nameBlock, separatorBlock, valueBlock});
    }

    if (bgColor.A > 0) {
        Border border;
        border.Name(L"StockTickerBorder");
        border.CornerRadius({6, 6, 6, 6});
        border.Background(MakeBrush(bgColor));
        border.Padding({6, 2, 6, 2});
        border.Child(panel);
        grid.Children().Append(border);
    } else {
        grid.Children().Append(panel);
    }

    // Hover flyout listing the stocks that exceed the display limit. It is
    // pinned above the ticker (flush with the taskbar) instead of following
    // the mouse like a regular tooltip.
    try {
        Flyout flyout;
        flyout.Placement(Controls::Primitives::FlyoutPlacementMode::Top);
        flyout.ShouldConstrainToRootBounds(false);
        // Presenter styling is fully driven by the flyout settings: custom
        // background and border (0 width = borderless floating text).
        try {
            winrt::Windows::UI::Color flyoutBg = ParseThemeColor(
                settings.flyoutBackground,
                winrt::Windows::UI::Color{0, 0, 0, 0});
            double borderWidth =
                static_cast<double>(settings.flyoutBorderWidth);
            winrt::Windows::UI::Color flyoutBorder = ParseThemeColor(
                settings.flyoutBorderColor,
                IsSystemLightTheme()
                    ? winrt::Windows::UI::Color{0xFF, 0, 0, 0}
                    : winrt::Windows::UI::Color{0xFF, 0xFF, 0xFF, 0xFF});

            Style flyoutStyle(winrt::xaml_typename<Controls::FlyoutPresenter>());
            flyoutStyle.Setters().Append(Setter(
                Controls::Control::BackgroundProperty(),
                winrt::box_value(
                    winrt::Windows::UI::Xaml::Media::SolidColorBrush{
                        flyoutBg})));
            if (borderWidth > 0.0) {
                flyoutStyle.Setters().Append(Setter(
                    Controls::Control::BorderBrushProperty(),
                    winrt::box_value(
                        winrt::Windows::UI::Xaml::Media::SolidColorBrush{
                            flyoutBorder})));
            }
            flyoutStyle.Setters().Append(Setter(
                Controls::Control::BorderThicknessProperty(),
                winrt::box_value(Thickness{borderWidth})));
            flyoutStyle.Setters().Append(Setter(
                Controls::Control::PaddingProperty(),
                winrt::box_value(Thickness{4, 2, 4, 2})));
            // The default presenter has a theme minimum width/height, which
            // keeps the background larger than the text for a single line.
            // Clear them so the background hugs the content (and its font).
            flyoutStyle.Setters().Append(Setter(
                FrameworkElement::MinWidthProperty(),
                winrt::box_value(0.0)));
            flyoutStyle.Setters().Append(Setter(
                FrameworkElement::MinHeightProperty(),
                winrt::box_value(0.0)));
            flyout.FlyoutPresenterStyle(flyoutStyle);
        } catch (...) {
        }
        flyout.Opened([](auto const&, auto const&) {
            g_overflowFlyoutOpen = true;
            g_hoverPending = false;
            g_hoverEnteredTick = 0;
            g_pointerOutsideSince = 0;
            RefreshFlyoutRectFromPanel();
            if (g_hoverStateTimer) {
                g_hoverStateTimer.Start();
            }
        });
        flyout.Closed([](auto const&, auto const&) {
            g_overflowFlyoutOpen = false;
            g_pointerOutsideSince = 0;
            if (!g_hoverPending && g_hoverStateTimer) {
                g_hoverStateTimer.Stop();
            }
            g_flyoutRectValid = false;
        });
        StackPanel tipPanel;
        tipPanel.Orientation(Orientation::Vertical);
        tipPanel.Margin({0, 0, 0, 0});
        tipPanel.MaxWidth(600);
        // Transparent background so empty padding still receives pointer
        // events (otherwise only glyphs hit-test).
        try {
            tipPanel.Background(
                SolidColorBrush{winrt::Windows::UI::Colors::Transparent()});
        } catch (...) {
        }
        flyout.Content(tipPanel);
        g_overflowFlyout = flyout;
        g_overflowPanel = tipPanel;

        // Keep the flyout open while the pointer is over it.
        tipPanel.PointerEntered(
            [](auto const&, auto const&) { g_pointerOutsideSince = 0; });
        tipPanel.PointerMoved(
            [](auto const&, auto const&) { g_pointerOutsideSince = 0; });
        tipPanel.PointerExited([](auto const&, auto const&) {
            // The state timer observes the actual cursor and starts the close
            // grace period only after it is outside both regions.
        });
    } catch (...) {
    }

    if (!g_hoverStateTimer) {
        DispatcherTimer timer;
        timer.Interval(winrt::Windows::Foundation::TimeSpan{
            std::chrono::milliseconds(30)});
        timer.Tick([](auto const&, auto const&) {
            TickHoverState();
        });
        g_hoverStateTimer = timer;
    }

    g_pointerEnteredToken = grid.PointerEntered(
        [](auto const&, auto const&) {
            g_pointerOutsideSince = 0;
            StartHoverTracking();
        });
    g_pointerExitedToken = grid.PointerExited(
        [](auto const&, auto const&) {
            if (!g_overflowFlyoutOpen) {
                CancelPendingHover();
            }
        });
    g_pointerMovedToken = grid.PointerMoved(
        [](auto const&, auto const&) {
            g_pointerOutsideSince = 0;
            // PointerEntered can be missed while the taskbar visual tree is
            // rearranging. Movement inside the ticker is a reliable fallback.
            if (!g_overflowFlyoutOpen && !g_hoverPending) {
                StartHoverTracking();
            }
        });

    return grid;
}

static int CountDecimals(const std::wstring& raw) {
    size_t dot = raw.find(L'.');
    if (dot == std::wstring::npos) {
        return 0;
    }
    return static_cast<int>(raw.size() - dot - 1);
}

static std::wstring FormatSigned(const std::wstring& raw,
                                 double value,
                                 int fallbackPrecision) {
    std::wstring result = raw;
    if (result.empty()) {
        wchar_t buffer[64];
        swprintf_s(buffer, 64, L"%+.*f", fallbackPrecision, value);
        return buffer;
    }
    if (result[0] != L'-' && result[0] != L'+' && value > 0) {
        result = L"+" + result;
    }
    return result;
}

static std::wstring FormatValue(const Quote& quote, const Settings& settings) {
    if (!quote.valid) {
        return L"--";
    }

    std::wstring result;

    if (settings.showPrice) {
        result = quote.priceRaw;
        if (result.empty()) {
            return L"--";
        }
    }

    int pricePrecision = (std::max)(2, CountDecimals(quote.priceRaw));

    if (settings.showChange) {
        if (!result.empty()) {
            result += L"  ";
        }
        result += FormatSigned(quote.changeRaw, quote.change, pricePrecision);
    }

    if (settings.showChangePercent) {
        if (!result.empty()) {
            result += L"  ";
        }
        std::wstring pct = quote.changePctRaw;
        if (pct.empty()) {
            wchar_t buffer[64];
            swprintf_s(buffer, 64, L"%+.2f%%", quote.changePct);
            result += buffer;
        } else {
            if (pct[0] != L'-' && pct[0] != L'+' && quote.changePct > 0) {
                pct = L"+" + pct;
            }
            result += pct;
            result += L"%";
        }
    }

    return result;
}

// Runs on the taskbar UI thread. Fills the overflow flyout with the stocks
// that exceed the display limit, or empties it when there is no overflow.
static void UpdateOverflowFlyout(
    const std::vector<OverflowItem>& overflow,
    const std::vector<Quote>& quotes,
    const Settings& settings,
    const winrt::Windows::UI::Color& nameColor,
    const winrt::Windows::UI::Color& upColor,
    const winrt::Windows::UI::Color& downColor,
    const winrt::Windows::UI::Color& flatColor) {
    if (!g_overflowPanel) {
        return;
    }

    try {
        g_overflowPanel.Children().Clear();

        if (overflow.empty()) {
            HideOverflowFlyout();
            return;
        }

        SolidColorBrush nameBrush = MakeBrush(nameColor);

        for (const OverflowItem& entry : overflow) {
            size_t si = entry.quoteIndex;
            std::wstring nameText;
            std::wstring valueText;
            SolidColorBrush valueBrush = MakeBrush(flatColor);

            if (si < quotes.size()) {
                const Quote& quote = quotes[si];
                if (quote.valid) {
                    nameText = settings.showName ? quote.name : L"";
                    valueText = FormatValue(quote, settings);
                    if (quote.changePct > 0.0005) {
                        valueBrush = MakeBrush(settings.redUp ? upColor
                                                              : downColor);
                    } else if (quote.changePct < -0.0005) {
                        valueBrush = MakeBrush(settings.redUp ? downColor
                                                              : upColor);
                    }
                } else {
                    nameText = settings.showName
                                   ? (quote.name.empty() ? quote.key
                                                         : quote.name)
                                   : L"";
                    valueText = L"--";
                }
            } else if (si < settings.symbols.size()) {
                nameText = settings.showName ? settings.symbols[si] : L"";
                valueText = L"…";
            }

            if (nameText.empty() && valueText.empty()) {
                continue;
            }

            // Name uses the name color, the value uses the up/down color,
            // matching the ticker itself.
            StackPanel line;
            line.Orientation(Orientation::Horizontal);
            line.VerticalAlignment(VerticalAlignment::Center);
            line.Margin({0, 1, 0, 1});

            if (!nameText.empty()) {
                TextBlock nameBlock;
                ApplyFlyoutFont(nameBlock, settings);
                nameBlock.VerticalAlignment(VerticalAlignment::Center);
                nameBlock.Text(winrt::hstring(nameText));
                nameBlock.Foreground(nameBrush);
                line.Children().Append(nameBlock);

                if (!settings.nameSeparator.empty() && !valueText.empty()) {
                    TextBlock separatorBlock;
                    ApplyFlyoutFont(separatorBlock, settings);
                    separatorBlock.VerticalAlignment(VerticalAlignment::Center);
                    separatorBlock.Text(
                        winrt::hstring(settings.nameSeparator));
                    separatorBlock.Foreground(nameBrush);
                    line.Children().Append(separatorBlock);
                }
            }

            if (!valueText.empty()) {
                TextBlock valueBlock;
                ApplyFlyoutFont(valueBlock, settings);
                valueBlock.VerticalAlignment(VerticalAlignment::Center);
                valueBlock.Text(winrt::hstring(valueText));
                valueBlock.Foreground(valueBrush);
                line.Children().Append(valueBlock);
            }

            g_overflowPanel.Children().Append(line);
        }
    } catch (...) {
        Wh_Log(L"StockTicker: UpdateOverflowFlyout exception");
    }
}

// Runs on the taskbar UI thread.
static void UpdateTickerContents() {
    if (!g_tickerGrid || g_unloading) {
        return;
    }

    try {
        Settings settings = GetSettingsSnapshot();

        std::vector<Quote> quotes;
        bool fetchFailed = false;
        {
            std::lock_guard<std::mutex> lock(g_quotesMutex);
            quotes = g_quotes;
            fetchFailed = g_lastFetchFailed;
        }

        winrt::Windows::UI::Color nameColor = ParseThemeColor(
            settings.colorName, winrt::Windows::UI::Color{0xFF, 0x21, 0x21, 0x21});
        winrt::Windows::UI::Color upColor = ParseThemeColor(
            settings.colorUp, winrt::Windows::UI::Color{0xFF, 0xE0, 0x52, 0x4D});
        winrt::Windows::UI::Color downColor = ParseThemeColor(
            settings.colorDown, winrt::Windows::UI::Color{0xFF, 0x00, 0xA8, 0x62});
        winrt::Windows::UI::Color flatColor = ParseThemeColor(
            settings.colorFlat, winrt::Windows::UI::Color{0xFF, 0xD6, 0xD6, 0xD6});

        SolidColorBrush nameBrush = MakeBrush(nameColor);
        SolidColorBrush flatBrush = MakeBrush(flatColor);

        bool perMarket = settings.closedDisplay == L"per_status" ||
                         settings.closedDisplay == L"per_hidden";

        // Snapshot under lock so UI thread never races the fetch thread
        // (MarketStatus contains std::wstring fields).
        MarketStatus marketStatus = GetMarketStatusSnapshot();

        if (g_tickerGrid) {
            g_tickerGrid.Visibility(Visibility::Visible);
        }

        // Build the ordered display list. The order follows the order the
        // stocks are entered in settings. In per-market mode, a closed
        // market's stocks are replaced by a single status entry at the
        // position of its first stock (per_status) or hidden entirely
        // (per_hidden). Stocks that exceed the display limit are collected
        // into the hover tooltip instead.
        std::vector<DisplayItem> displayItems;
        std::vector<OverflowItem> overflowStocks;
        size_t stockBudget =
            settings.maxStocks > 0
                ? static_cast<size_t>(settings.maxStocks)
                : (std::numeric_limits<size_t>::max)();

        if (perMarket) {
            size_t itemCount =
                settings.symbols.empty() ? 1 : settings.symbols.size();
            std::map<Market, bool> statusShown;
            for (size_t si = 0; si < itemCount; si++) {
                std::wstring code;
                if (si < quotes.size()) {
                    code = quotes[si].key;
                } else if (!settings.symbols.empty()) {
                    code = settings.symbols[si];
                }
                Market market = GetMarketForCode(code);
                if (IsMarketOpen(marketStatus, market)) {
                    if (stockBudget > 0) {
                        displayItems.push_back({false, si, market});
                        stockBudget--;
                    } else {
                        overflowStocks.push_back({si, market});
                    }
                } else if (settings.closedDisplay == L"per_status") {
                    // Show one status entry at the first stock's position.
                    if (!statusShown[market]) {
                        statusShown[market] = true;
                        displayItems.push_back({true, 0, market});
                    }
                }
                // per_hidden: a closed market contributes nothing.
            }
        } else {
            size_t itemCount =
                settings.symbols.empty() ? 1 : settings.symbols.size();
            for (size_t si = 0; si < itemCount; si++) {
                if (settings.symbols.empty() || stockBudget > 0) {
                    displayItems.push_back({false, si, Market::Other});
                    if (!settings.symbols.empty()) {
                        stockBudget--;
                    }
                } else {
                    overflowStocks.push_back({si, Market::Other});
                }
            }
        }

        for (size_t i = 0; i < g_quoteBlocks.size(); i++) {
            const QuoteBlock& block = g_quoteBlocks[i];
            if (i >= displayItems.size()) {
                // No entry left for this block: collapse it.
                if (block.name) {
                    block.name.Visibility(Visibility::Collapsed);
                }
                if (block.separator) {
                    block.separator.Visibility(Visibility::Collapsed);
                }
                if (block.value) {
                    block.value.Visibility(Visibility::Collapsed);
                }
                continue;
            }

            const DisplayItem& item = displayItems[i];
            std::wstring nameText;
            std::wstring valueText;
            SolidColorBrush valueBrush = flatBrush;

            if (item.isStatus) {
                // A closed market: hide its stocks, show its status.
                nameText = GetMarketName(item.market);
                valueText = GetMarketStatusLabel(item.market, marketStatus);
                valueBrush = nameBrush;
            } else if (item.quoteIndex < quotes.size()) {
                const Quote& quote = quotes[item.quoteIndex];
                if (quote.valid) {
                    nameText = settings.showName ? quote.name : L"";
                    valueText = FormatValue(quote, settings);
                    if (quote.changePct > 0.0005) {
                        valueBrush = MakeBrush(settings.redUp ? upColor
                                                              : downColor);
                    } else if (quote.changePct < -0.0005) {
                        valueBrush = MakeBrush(settings.redUp ? downColor
                                                              : upColor);
                    }
                } else {
                    nameText = settings.showName
                                   ? (quote.name.empty() ? quote.key
                                                         : quote.name)
                                   : L"";
                    valueText = L"--";
                }
            } else {
                if (settings.symbols.empty()) {
                    nameText = settings.showName
                                   ? (IsChineseUI()
                                          ? L"请在设置中添加股票代码"
                                          : L"Add stock symbols in settings")
                                   : L"";
                } else if (item.quoteIndex < settings.symbols.size()) {
                    nameText = settings.showName
                                   ? settings.symbols[item.quoteIndex]
                                   : L"";
                    valueText =
                        fetchFailed
                            ? (IsChineseUI() ? L"重试中" : L"Retrying")
                            : L"…";
                }
            }

            if (block.name) {
                block.name.Visibility(Visibility::Visible);
                block.name.Text(winrt::hstring(nameText));
                block.name.Foreground(nameBrush);
            }
            if (block.separator) {
                block.separator.Text(winrt::hstring(settings.nameSeparator));
                block.separator.Foreground(nameBrush);
                block.separator.Visibility(
                    settings.showName ? Visibility::Visible
                                      : Visibility::Collapsed);
            }
            if (block.value) {
                block.value.Visibility(Visibility::Visible);
                block.value.Text(winrt::hstring(valueText));
                block.value.Foreground(valueBrush);
            }
        }

        UpdateOverflowFlyout(overflowStocks, quotes, settings, nameColor,
                             upColor, downColor, flatColor);
    } catch (...) {
        Wh_Log(L"StockTicker: UpdateTickerContents exception");
    }
}

// Runs on the taskbar UI thread.
static void RemoveTickerGrid() {
    if (!g_injectionParent) {
        if (g_hoverStateTimer) {
            g_hoverStateTimer.Stop();
        }
        g_hoverStateTimer = nullptr;
        g_hoverPending = false;
        g_hoverEnteredTick = 0;
        g_pointerOutsideSince = 0;
        g_flyoutRectValid = false;
        HideOverflowFlyout();
        g_tickerGrid = nullptr;
        g_quoteBlocks.clear();
        g_overflowFlyout = nullptr;
        g_overflowPanel = nullptr;
        return;
    }

    try {
        if (g_tickerGrid) {
            g_tickerGrid.PointerEntered(g_pointerEnteredToken);
            g_tickerGrid.PointerExited(g_pointerExitedToken);
            g_tickerGrid.PointerMoved(g_pointerMovedToken);
        }
        Grid targetGrid = g_injectionParent.try_as<Grid>();
        if (targetGrid) {
            for (int i = static_cast<int>(targetGrid.Children().Size()) - 1;
                 i >= 0; --i) {
                auto child = targetGrid.Children().GetAt(i)
                                 .try_as<FrameworkElement>();
                if (child && child.Name() == kTickerGridName) {
                    try {
                        targetGrid.Children().RemoveAt(i);
                    } catch (...) {
                    }
                    break;
                }
            }

            int column = g_tickerColumn;
            if (column >= 0 &&
                column < static_cast<int>(targetGrid.ColumnDefinitions().Size())) {
                for (uint32_t i = 0; i < targetGrid.Children().Size(); ++i) {
                    auto child = targetGrid.Children().GetAt(i)
                                     .try_as<FrameworkElement>();
                    if (child) {
                        int childColumn = Grid::GetColumn(child);
                        if (childColumn > column) {
                            Grid::SetColumn(child, childColumn - 1);
                        }
                    }
                }
                targetGrid.ColumnDefinitions().RemoveAt(column);
            }
        }
    } catch (...) {
    }

    if (g_hoverStateTimer) {
        g_hoverStateTimer.Stop();
    }
    g_hoverStateTimer = nullptr;
    g_hoverPending = false;
    g_hoverEnteredTick = 0;
    g_pointerOutsideSince = 0;
    g_flyoutRectValid = false;
    HideOverflowFlyout();
    g_tickerGrid = nullptr;
    g_injectionParent = nullptr;
    g_tickerColumn = -1;
    g_overflowFlyout = nullptr;
    g_overflowPanel = nullptr;
    g_quoteBlocks.clear();
}

// Runs on the taskbar UI thread.
static bool InjectTickerGrid(bool logDeferred) {
    HWND hWnd = g_taskbarWnd ? g_taskbarWnd.load() : FindCurrentProcessTaskbarWnd();
    if (!hWnd) {
        if (logDeferred) {
            Wh_Log(L"StockTicker: inject deferred: Shell_TrayWnd not found");
        }
        return false;
    }
    g_taskbarWnd = hWnd;

    try {
        XamlRoot xamlRoot = GetTaskbarXamlRoot(hWnd);
        if (!xamlRoot) {
            if (logDeferred) {
                Wh_Log(L"StockTicker: inject deferred: XamlRoot unavailable");
            }
            return false;
        }

        FrameworkElement root =
            xamlRoot.Content().try_as<FrameworkElement>();
        if (!root) {
            if (logDeferred) {
                Wh_Log(L"StockTicker: inject deferred: XamlRoot content unavailable");
            }
            return false;
        }

        // Keep the position and the resolved target from the same settings
        // snapshot. A settings update may otherwise make the diagnostic say
        // "tray_left" while the target was resolved for a root-overlay mode.
        Settings settings = GetSettingsSnapshot();
        InjectionTarget target = ResolveInjectionTarget(root, settings);
        if (!target.grid) {
            WaitForInjectionTarget(root);
            if (logDeferred) {
                Wh_Log(L"StockTicker: inject deferred: target grid unavailable (position=%s)",
                       settings.position.c_str());
            }
            return false;
        }

        const bool trayPosition =
            settings.position == L"tray_left" ||
            settings.position == L"tray_right" ||
            settings.position == L"tray_before_clock" ||
            settings.position == L"tray_after_clock";
        if (trayPosition && target.column < 0) {
            Wh_Log(L"StockTicker: inject rejected: tray position resolved to root overlay (position=%s)",
                   settings.position.c_str());
            return false;
        }

        RemoveTickerGrid();

        Grid ticker = BuildTickerGrid();
        if (!ticker) {
            Wh_Log(L"StockTicker: inject failed: BuildTickerGrid returned null");
            return false;
        }

        if (target.column < 0) {
            // Overlay on the taskbar root grid (edge/start positions).
            double leftMargin = static_cast<double>(settings.margin);
            double rightMargin = static_cast<double>(settings.margin);

            if (settings.position == L"taskbar_center_edge") {
                ticker.HorizontalAlignment(HorizontalAlignment::Center);
            } else if (settings.position == L"taskbar_right_edge") {
                ticker.HorizontalAlignment(HorizontalAlignment::Right);
                FrameworkElement trayFrame =
                    FindChildByName(root, L"SystemTrayFrameGrid");
                if (trayFrame) {
                    rightMargin += trayFrame.ActualWidth() + 4.0;
                }
            } else if (settings.position == L"taskbar_left_start") {
                ticker.HorizontalAlignment(HorizontalAlignment::Left);
                FrameworkElement startButton =
                    FindStartButton(target.grid);
                if (startButton) {
                    leftMargin += startButton.ActualWidth();
                }
            } else {  // taskbar_left_edge
                ticker.HorizontalAlignment(HorizontalAlignment::Left);
            }

            ticker.Margin({leftMargin, 0, rightMargin, 0});
            Grid::SetColumn(ticker, 0);
            Canvas::SetZIndex(ticker, 1000);
            target.grid.Children().Append(ticker);
        } else {
            // Insert a dedicated column in the tray grid.
            ColumnDefinition newColumn;
            newColumn.Width({1.0, GridUnitType::Auto});
            if (target.column >=
                static_cast<int>(target.grid.ColumnDefinitions().Size())) {
                target.grid.ColumnDefinitions().Append(newColumn);
            } else {
                target.grid.ColumnDefinitions().InsertAt(
                    static_cast<uint32_t>(target.column), newColumn);
                for (uint32_t i = 0; i < target.grid.Children().Size(); ++i) {
                    auto child = target.grid.Children().GetAt(i)
                                     .try_as<FrameworkElement>();
                    if (child) {
                        int childColumn = Grid::GetColumn(child);
                        if (childColumn >= target.column) {
                            Grid::SetColumn(child, childColumn + 1);
                        }
                    }
                }
            }

            Grid::SetColumn(ticker, target.column);
            target.grid.Children().Append(ticker);
        }

        g_tickerGrid = ticker;
        g_injectionParent = target.grid;
        g_tickerColumn = target.column;
        ClearDeferredInjectionListener();

        UpdateTickerContents();
        Wh_Log(L"StockTicker: injected successfully (position=%s, column=%d)",
               settings.position.c_str(), target.column);
        return true;
    } catch (...) {
        Wh_Log(L"StockTicker: InjectTickerGrid exception");
        return false;
    }
}

// ---------------------------------------------------------------------------
// Taskbar View lifecycle hooks and legacy host fallback
// ---------------------------------------------------------------------------

// Use TaskbarHost for existing taskbars and View hooks as a fallback.
static HMODULE g_hookedTaskbarDll = nullptr;

using TaskbarFrame_OnPointerMoved_t = int(WINAPI*)(void*, void*);
static TaskbarFrame_OnPointerMoved_t TaskbarFrame_OnPointerMoved_Original;
using TaskbarFrame_ArrangeOverride_t = int(WINAPI*)(void*, winrt::Windows::Foundation::Size, winrt::Windows::Foundation::Size*);
static TaskbarFrame_ArrangeOverride_t TaskbarFrame_ArrangeOverride_Original;
[[clang::no_destroy]] static winrt::Windows::Foundation::IAsyncAction g_captureAction{nullptr};

static FrameworkElement GetTaskbarFrame(void* self) {
    FrameworkElement frame{nullptr};
    if (self) {
        reinterpret_cast<IUnknown*>(self)->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(frame));
    }
    return frame;
}

static void CaptureTaskbarFrame(void* self) {
    if (g_unloading) {
        return;
    }
    try {
        auto frame = GetTaskbarFrame(self);
        if (!frame || winrt::get_class_name(frame) != L"Taskbar.TaskbarFrame") {
            return;
        }
        // Pointer events are frequent: an unchanged, live frame needs no
        // window lookup, automation peer, or root traversal.
        if (g_tickerGrid && g_taskbarFrame.get() == frame && frame.IsLoaded()) return;
        auto root = frame.XamlRoot();
        if (!root) {
            return;
        }
        // Only capture the primary taskbar, as with the host-accessor path.
        HWND taskbar = FindCurrentProcessTaskbarWnd();
        RECT taskbarRect{};
        if (!taskbar || !GetWindowRect(taskbar, &taskbarRect)) {
            return;
        }
        if (GetSystemMetrics(SM_CMONITORS) > 1) {
            auto peer = winrt::Windows::UI::Xaml::Automation::Peers::FrameworkElementAutomationPeer::CreatePeerForElement(frame);
            if (!peer) return;
            auto bounds = peer.GetBoundingRectangle();
            POINT center{static_cast<LONG>(bounds.X + bounds.Width / 2),
                         static_cast<LONG>(bounds.Y + bounds.Height / 2)};
            if (bounds.Width <= 0 || bounds.Height <= 0 || !PtInRect(&taskbarRect, center)) return;
        }
        auto source = root.Content().try_as<FrameworkElement>();
        if (!source) {
            return;
        }
        auto previous = g_taskbarFrame.get();
        if (previous && previous != frame) {
            RemoveTickerGrid();
        }
        g_taskbarFrame = winrt::make_weak(frame);
        g_taskbarWnd = taskbar;
        if (!g_tickerGrid) {
            InjectTickerGrid(false);
        }
    } catch (...) {
        Wh_Log(L"StockTicker: TaskbarFrame capture failed, HRESULT=0x%08X",
               static_cast<unsigned>(winrt::to_hresult()));
    }
}

static int WINAPI TaskbarFrame_OnPointerMoved_Hook(void* self, void* args) {
    int result = TaskbarFrame_OnPointerMoved_Original(self, args);
    CaptureTaskbarFrame(self);
    return result;
}

static int WINAPI TaskbarFrame_ArrangeOverride_Hook(void* self,
        winrt::Windows::Foundation::Size size, winrt::Windows::Foundation::Size* result) {
    int status = TaskbarFrame_ArrangeOverride_Original(self, size, result);
    if (!g_unloading && !g_tickerGrid && !g_captureAction && SUCCEEDED(status)) {
        // Queue insertion after the layout pass; never mutate the visual tree
        // from inside ArrangeOverride.
        try {
            if (auto frame = GetTaskbarFrame(self)) {
                auto weak = winrt::make_weak(frame);
                g_captureAction = frame.Dispatcher().RunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                    [weak] {
                        g_captureAction = nullptr;
                        if (auto current = weak.get()) CaptureTaskbarFrame(winrt::get_abi(current));
                    });
            }
        } catch (...) {
            Wh_Log(L"StockTicker: queueing frame capture failed, HRESULT=0x%08X",
                   static_cast<unsigned>(winrt::to_hresult()));
        }
    }
    return status;
}

// All View objects and subscriptions must be released on the taskbar UI thread.
static void ClearTaskbarViewState() {
    if (g_captureAction) {
        g_captureAction.Cancel();
        g_captureAction = nullptr;
    }
    g_taskbarFrame = {};
}

static bool HookTaskbarViewSymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
         &TaskbarFrame_ArrangeOverride_Original, TaskbarFrame_ArrangeOverride_Hook, true},
        {{LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::Controls::IControlOverrides>::OnPointerMoved(void *))"},
         &TaskbarFrame_OnPointerMoved_Original, TaskbarFrame_OnPointerMoved_Hook},
    };
    return WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

using TrayUI_StartTaskbar_t = void(WINAPI*)(void*);
static TrayUI_StartTaskbar_t TrayUI_StartTaskbar_Original = nullptr;

// Runs on the taskbar UI thread after Shell_TrayWnd and its XAML host have
// been created. This is the boot-time injection entry point; no retry loop is
// used here.
static void WINAPI TrayUI_StartTaskbar_Hook(void* pThis) {
    TrayUI_StartTaskbar_Original(pThis);

    if (g_unloading) {
        return;
    }

    g_taskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!g_taskbarWnd) {
        Wh_Log(L"StockTicker: StartTaskbar completed but Shell_TrayWnd is unavailable");
        return;
    }

    RemoveTickerGrid();
    if (!InjectTickerGrid()) {
        Wh_Log(L"StockTicker: StartTaskbar injection deferred: XAML target unavailable");
    }
}

// Installs the taskbar.dll symbol hooks on an already-loaded module.
static bool HookTaskbarSymbolsOnModule(HMODULE hModule) {
    if (!hModule || hModule == g_hookedTaskbarDll) {
        return hModule != nullptr;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CTaskBand_ITaskListWndSite_vftable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
         &CSecondaryTaskBand_ITaskListWndSite_vftable, nullptr, true},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &CTaskBand_GetTaskbarHost_Original},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &CSecondaryTaskBand_GetTaskbarHost_Original, nullptr, true},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
         &TaskbarHost_FrameHeight_Original},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
         &Std_Ref_Decref_Original},
        {{LR"(public: virtual void __cdecl TrayUI::StartTaskbar(void))"},
         &TrayUI_StartTaskbar_Original,
         TrayUI_StartTaskbar_Hook, true},
    };

    if (!WindhawkUtils::HookSymbols(hModule, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks))) {
        return false;
    }

    g_hookedTaskbarDll = hModule;
    return true;
}

// ---------------------------------------------------------------------------
// Windhawk lifecycle
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
    Wh_Log(L"StockTicker: init");

    g_unloading = false;
    g_taskbarWnd = nullptr;
    g_hookedTaskbarDll = nullptr;
    g_stop = false;

    LoadSettings();

    g_refreshEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_refreshEvent) {
        return FALSE;
    }

    return TRUE;
}

// Symbol lookup can involve network I/O. Never perform it from a DLL load
// callback or while Explorer is creating its taskbar.
static DWORD WINAPI InitializeAndFetch(LPVOID) {
    HMODULE taskbarModule = nullptr;
    HWND taskbar = nullptr;
    const auto started = GetTickCount64();
    while (!g_stop) {
        taskbar = FindCurrentProcessTaskbarWnd();
        taskbarModule = GetModuleHandleW(L"taskbar.dll");
        if (taskbar && taskbarModule) break;
        if (GetTickCount64() - started >= 10000) break;
        WaitForSingleObject(g_refreshEvent, 250);
    }
    if (g_stop || !taskbar) return 0;

    g_taskbarWnd = taskbar;
    if (taskbarModule && HookTaskbarSymbolsOnModule(taskbarModule) &&
        !g_stop && Wh_ApplyHookOperations()) {
        // The window can appear a few seconds before its XAML root is ready.
        // Probe on the UI thread, including when enabling after startup.
        for (int attempt = 0; attempt < 20 && !g_stop; ++attempt) {
            bool mounted = false;
            RunFromWindowThread(taskbar, [](void* result) {
                if (g_unloading) return;
                try {
                    *static_cast<bool*>(result) = g_tickerGrid || InjectTickerGrid(false);
                } catch (...) {
                    Wh_Log(L"StockTicker: initial taskbar root lookup failed");
                }
            }, &mounted);
            if (mounted) return FetchThreadProc(nullptr);
            WaitForSingleObject(g_refreshEvent, 250);
        }
    }

    if (g_stop) return 0;
    HMODULE view = GetModuleHandleW(L"Taskbar.View.dll");
    if (!view) view = GetModuleHandleW(L"ExplorerExtensions.dll");
    if (!view || !HookTaskbarViewSymbols(view) || g_stop || !Wh_ApplyHookOperations()) {
        Wh_Log(L"StockTicker: no compatible taskbar symbols available");
        return 0;
    }
    return FetchThreadProc(nullptr);
}

void Wh_ModAfterInit() {
    g_fetchThread = CreateThread(nullptr, 0, InitializeAndFetch, nullptr, 0, nullptr);
    if (!g_fetchThread) {
        Wh_Log(L"StockTicker: failed to create worker thread, error=%u", GetLastError());
    }
}

void Wh_ModBeforeUninit() {
    g_unloading = true;

    g_stop = true;
    if (g_refreshEvent) {
        SetEvent(g_refreshEvent);
    }

    if (g_fetchThread) {
        while (WaitForSingleObject(g_fetchThread, 0) == WAIT_TIMEOUT) {
            DWORD wait = MsgWaitForMultipleObjectsEx(1, &g_fetchThread, INFINITE,
                QS_SENDMESSAGE, MWMO_INPUTAVAILABLE);
            if (wait == WAIT_OBJECT_0 + 1) {
                MSG message;
                PeekMessageW(&message, nullptr, 0, 0, PM_NOREMOVE);
            } else if (wait != WAIT_OBJECT_0) {
                Wh_Log(L"StockTicker: worker join failed, error=%u", GetLastError());
                WaitForSingleObject(g_fetchThread, INFINITE);
                break;
            }
        }
        CloseHandle(g_fetchThread);
        g_fetchThread = nullptr;
    }

    HWND hWnd = g_taskbarWnd;
    if (hWnd && IsWindow(hWnd)) {
        RunFromWindowThread(
            hWnd,
            [](void*) {
                ClearTaskbarViewState();
                ClearDeferredInjectionListener();
                RemoveTickerGrid();
            },
            nullptr);
    }
}

void Wh_ModUninit() {
    if (g_refreshEvent) {
        CloseHandle(g_refreshEvent);
        g_refreshEvent = nullptr;
    }

    Wh_Log(L"StockTicker: uninit");
}

BOOL Wh_ModSettingsChanged(BOOL* bReload) {
    Wh_Log(L"StockTicker: settings changed");

    *bReload = FALSE;
    LoadSettings();

    if (g_refreshEvent) {
        SetEvent(g_refreshEvent);
    }

    HWND hWnd = g_taskbarWnd;
    if (hWnd && IsWindow(hWnd)) {
        RunFromWindowThread(
            hWnd,
            [](void*) {
                RemoveTickerGrid();
                InjectTickerGrid();
            },
            nullptr);
    }

    return TRUE;
}
