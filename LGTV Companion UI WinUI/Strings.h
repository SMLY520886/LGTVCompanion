#pragma once

// Help texts shown by the "Learn more" links.
// Kept in one place so they can move to a shared file in Common\ eventually
namespace strings
{
	inline constexpr wchar_t HelpDevice[] =
		L"设备名称会显示在应用中，同时也用于在命令行与脚本中指代该电视。\n\n"
		L"IP 地址和 MAC 地址用于在局域网中唯一标识这台电视。如果自动扫描获取的值有误，请在电视的网络设置中核对。两者缺一不可：IP 地址用于建立控制连接，MAC 地址用于发送唤醒数据包。\n\n"
		L"提示：建议在路由器的 DHCP 设置中为电视绑定固定 IP 地址（静态地址保留），避免重启后 IP 发生变化。";

	inline constexpr wchar_t HelpNetwork[] =
		L"应用通过发送 Wake-on-LAN (WOL) 魔术包将电视开机。大多数网络环境下选择“自动”即可正常工作；仅当电视无法被唤醒时再尝试其他方式。\n\n"
		L"\u2022 电视的 IP 地址：直接向电视的 IP 地址单播发送唤醒包。\n"
		L"\u2022 子网广播：向当前局域网子网广播发送唤醒包。\n"
		L"\u2022 全局广播 (255.255.255.255)：向全局广播地址发送。若电脑存在多个网络适配器（如安装了 VPN 或虚拟网卡），数据包可能从错误的网卡发出而导致唤醒失败。\n\n"
		L"如果子网掩码自动检测不准确，可在命令提示符中运行 \"ipconfig /all\" 查询。\n\n若电脑包含多块网卡，也可以手动指定用于发送唤醒包的网络适配器。";

	inline constexpr wchar_t HelpConnection[] =
		L"保持连接开启：大多数系统使用“每次发送指令时连接”即可稳定工作；让应用在电视开启期间保持长连接可以加快指令响应速度。但在网络间歇性中断的场景下（例如笔记本进入现代待机或 Wi-Fi 信号不稳定），保持长连接可能会引发异常。\n\n"
		L"保活 (Keep-alive) 会每 60 秒检测一次连接状态，以便更快发现断连。若电视空闲时连接经常断开，建议启用保活。\n\n"
		L"电视固件版本：除非电视运行的是 2022 年或更早期的旧版固件，否则请选择“2023 及更新机型 (SSL)”。";

	inline constexpr wchar_t HelpSourceInput[] =
		L"电脑连接的 HDMI 输入端口：此电脑连接到电视上的对应 HDMI 接口编号。\n\n"
		L"电视正在用于其他用途时不关机：当你正在使用电视的其他输入源或内置应用（例如观看流媒体或玩主机游戏）时，不会将电视关机或黑屏。\n\n"
		L"开机时自动切换到电脑的 HDMI 输入源：当应用唤醒电视开机时，自动将信号源切回电脑所在的 HDMI 端口。如果电视刚开机尚未就绪而忽略了切换指令，请适当调大切换延迟秒数。";

	inline constexpr wchar_t HelpShutdownTiming[] =
		L"设置 Windows 关机或重启过程中应用执行操作的时机。大多数系统使用“默认”即可。\n\n"
		L"\u2022 提前：在关机流程更早阶段通知应用，留出更充裕的时间向电视发送指令。若电脑关机时电视未能随之关机，可尝试此项（但系统重启识别的准确度可能会有所降低）。\n"
		L"\u2022 延迟：应用会等待约 4 秒后再执行操作，给 Windows 留出写入“重启”事件的时间。若电脑重启时电视被误关机，可尝试此项（关机耗时会增加几秒）。\n\n"
		L"如果非英文版 Windows 在重启时电视被误关机，请先检查下方的“系统重启识别”设置。";

	inline constexpr wchar_t HelpRestartStringsAutomatic[] =
		L"当电脑关机或重启时，Windows 会在系统事件日志中写入一条记录。应用通过读取该记录来区分关机与重启，从而在关机时关闭电视、在重启时让电视保持开启。\n\n"
		L"应用已内置识别此电脑当前 Windows 系统语言所使用的状态词，无需额外配置。";

	inline constexpr wchar_t HelpRestartStringsManualFlyout[] =
		L"当电脑关机或重启时，Windows 会在系统事件日志中写入一条记录。应用通过读取该记录来区分关机与重启，从而在关机时关闭电视、在重启时让电视保持开启。\n\n"
		L"此电脑的 Windows 系统语言暂未内置自动识别词库。请在列表中勾选所有表示“重启”含义的词语（例如简体中文的“重新启动”或德语的“Neustart”），并取消勾选其余项。完成设置前，电脑重启时电视可能会被误关机。\n\n"
		L"你可以点击下方链接通过 Google 表格提交该语言的词汇，帮助后续版本加入自动支持。";

	inline constexpr wchar_t HelpRestartStringsManual[] =
		L"本应用依赖 Windows 系统事件日志中的本地化事件文本来判断用户触发的是“系统重启”还是“关机”。\n\n"
		L"当前操作系统的语言似乎尚未内置支持，因此需要你手动指定哪些词语或短语代表系统重启。\n\n"
		L"请在列表中勾选所有表示“重启 / 重新启动”的词语或短语，并确保其他复选框处于未勾选状态。\n\n"
		L"是否愿意协助未来版本加入对该语言的自动识别支持？点击“是”将打开用于提交词汇的 Google 表格。";

	inline constexpr wchar_t HelpPowerOn[] =
		L"开机唤醒超时时间决定了应用持续尝试唤醒并连接 webOS 设备的最长秒数。如果你的电脑在开机启动阶段需要较长时间才能初始化网络并与 webOS 设备建立通信，请适当增大此数值。";
	inline constexpr wchar_t HelpUpdates[] =
		L"启用新版本自动通知或后台静默安装，可确保 LGTV Companion 始终保持最新状态。";

	inline constexpr wchar_t HelpLogging[] =
		L"日志会记录 LGTV Companion 的运行操作，例如检测到的电源事件以及发送给各台电视的指令。\n\n"
		L"Debug（调试）级别记录的信息最为详尽：建议在复现问题前切换至此级别，并在反馈问题时附上日志。日常使用选择“信息、警告与错误”即可。\n\n"
		L"页面底部的守护进程日志仅在守护进程运行期间保留在内存中。";

	inline constexpr wchar_t HelpUserIdle[] =
		L"用户空闲模式会在键盘、鼠标或游戏手柄持续无输入达到设定时间后，关闭电视画面（屏幕变黑，但电视保持开机状态）。一旦检测到任何输入，画面会立即恢复。\n\n"
		L"Windows 自带的屏幕保护程序和电源计划虽然也能检测空闲，但游戏、播放器、浏览器等软件常常会阻止其生效。用户空闲模式仅依据你的实际输入操作计时，因此能提供更积极可靠的防烧屏与省电保护。\n\n"
		L"后备输入检测：除自身的输入钩子外，应用还会向 Windows 查询上次全局输入时间。部分后台软件会导致该数值看起来像一直有输入，使电视永远无法黑屏；若遇到此情况，请开启“禁用后备输入检测”。但部分虚拟桌面或远程桌面环境依赖该机制，使用这类环境时请保持默认（不禁用）。";

	inline constexpr wchar_t HelpBlankingExceptions[] =
		L"选择即使无操作输入也绝不关闭电视画面的例外场景：当任何应用程序处于全屏状态（如游戏或视频播放器），或网页浏览器正在播放视频时。浏览器规则还可以进一步限制为仅当浏览器处于前台或全屏状态时才生效。";

	inline constexpr wchar_t HelpProcessControl[] =
		L"在指定程序运行期间阻止电视进入空闲黑屏（例如本地视频播放器）。\n\n"
		L"添加程序时需填写显示名称与进程可执行文件名。可执行文件名支持使用通配符 (*) 匹配多个程序，例如 \"*player*.exe\" 可以同时匹配 \"Microsoft.Media.Player.exe\"、\"PotPlayerMini64.exe\" 和 \"KMPlayer64.exe\"。\n\n"
		L"你还可以附加限制条件，要求该程序必须同时处于前台、处于全屏状态，或正持有屏幕常亮锁（大多数媒体播放器在播放视频时都会请求保持屏幕常亮）。\n\n"
		L"注意：通用 Windows 平台 (UWP) 应用有时可能无法被准确检测。";

	inline constexpr wchar_t HelpIgnoredKeys[] =
		L"按下列表中的按键不会被视作用户活动：它们既不会重置空闲计时器，也不会唤醒已处于黑屏状态的电视画面。";

	inline constexpr wchar_t HelpRemoteStreaming[] =
		L"当此电脑向其他设备串流游戏或桌面时，自动将电视关机或关闭电视画面。支持：Sunshine、Apollo、Vibepollo、NVIDIA GameStream (Moonlight)、Steam Link 以及 Windows 远程桌面 (RDP)。\n\n"
		L"串流期间电视将保持关机或黑屏，直到串流结束。若选择了关闭电视，“串流结束时”可设置结束后的行为：开启电视、保持关闭，或恢复到串流开始前的状态。\n\n"
		L"注意：Sunshine、Apollo 和 Vibepollo 仅在使用安装版（非便携版）且其日志级别设为 \"Info\"（默认）或更详细级别时才能被自动检测。\n\n"
		L"你也可以通过命令行参数 -streaming_connect 和 -streaming_disconnect 手动通知串流状态（例如配置在串流服务端开始前与结束后的执行钩子中）。";

	inline constexpr const wchar_t* CrtQuips[] = {
		L"显像管正在冷却，请稍候。",
		L"你的 OLED 才不会这样呢。",
		L"老式 CRT 电视在偏转线圈比电子束先断电时就会这样。",
		L"本动画制作过程中没有任何 OLED 受到伤害。",
		L"小心烫手，屏幕还有余温。",
		L"正在以震撼的 480i 画质呈现。",
		L"信号已断开，去拿点零食休息一下？",
		L"别忘了调一调电视机顶上的兔耳天线。",
		L"OLED 像素说关就关，从不拖泥带水。",
		L"滋——啪！" };

	inline constexpr wchar_t HelpTopology[] =
		L"启用此选项后，每台电视都会跟随其在 Windows 中的显示器状态：当你在 Windows 显示设置或显卡控制面板中禁用该显示器时，对应电视自动关机；重新启用该显示器时，电视自动开机。强烈建议多显示器用户启用，单显示器环境同样适用。\n\n"
		L"启用前请先运行下方的“配置向导”，将每台电视与对应的显示器完成匹配。\n\n"
		L"在登录界面即应用显示器配置：系统开机启动阶段即根据上次记录的显示器配置控制电视电源，无需等到登录桌面之后。\n\n"
		L"硬件要求：需要 2022 款或更新机型（如 C2、G2 及后续机型），并在电视设置中开启“时刻准备就绪 (Always Ready)”。\n\n"
		L"更换显卡或增减显示器后原有的匹配关系可能会失效，届时请重新运行一次配置向导。";

	inline constexpr wchar_t HelpExternalApi[] =
		L"外部脚本或其他应用程序可通过“外部 API”订阅电源事件通知并向设备发送控制指令。你可以自由发挥创意，例如联动切换非 LG 设备的电源状态、自动执行自定义脚本、切换机箱与外设 RGB 灯效配置等。该功能目前处于 BETA 测试阶段，欢迎前往 Discord 的 #external-api 频道交流讨论。\n\n"
		L"当前版本通过命名管道 (Named Pipe) 实现进程间通信，示例脚本可在 #external-api 频道中获取。";

	inline constexpr wchar_t Donate[] =
		L"这是一款免费开源软件，如果你觉得它好用，欢迎通过 PayPal 或 GitHub Sponsors 赞助支持开发者。\n\n"
		L"点击“PayPal”或“GitHub Sponsors”即可在浏览器中打开对应的赞助页面（需要登录 PayPal 或 GitHub 账号）。\n\n"
		L"https://paypal.me/jpersson77\nhttps://github.com/sponsors/jpersson77";

	inline constexpr wchar_t ScanPrompt[] =
		L"扫描将自动发现在局域网内找到的 LG 设备并添加到列表中。\n\n"
		L"扫描在本地完成，通过筛选 Windows 设备管理器“数字媒体设备”类别下的 LG 设备实现。";

	inline constexpr wchar_t TestPrompt[] =
		L"即将测试应用对该设备的控制能力。\n\n"
		L"点击“是”将首先关闭该设备电源。随后请等待约 5 秒（或直到听见电视内部继电器“咔嗒”一声），再在下一个弹窗中点击“确定”重新唤醒开启设备。";

	inline constexpr wchar_t RepairPrompt[] =
		L"启用此选项需要强制重新配对你的所有设备。\n\n是否确定启用此选项？";
}
