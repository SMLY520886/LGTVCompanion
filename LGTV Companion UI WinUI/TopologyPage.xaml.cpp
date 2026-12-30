#include "pch.h"
#include "TopologyPage.xaml.h"
#if __has_include("TopologyPage.g.cpp")
#include "TopologyPage.g.cpp"
#endif

#include "AppState.h"
#include "Dialogs.h"
#include "Helpers.h"
#include "Strings.h"
#include "../Common/tools.h"

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Microsoft::UI::Xaml;
using namespace winrt::Microsoft::UI::Xaml::Controls;

namespace winrt::LGTVCompanionUI::implementation
{
	TopologyPage::TopologyPage()
	{
		InitializeComponent();
		Load();
	}

	void TopologyPage::Load()
	{
		Preferences& prefs = AppState::Get().prefs;
		loading_ = true;
		TopologySwitch().IsOn(prefs.topology_support_);
		LogonSwitch().IsOn(prefs.topology_keep_on_boot_);
		UpdateStatus();
		loading_ = false;
	}

	void TopologyPage::UpdateStatus()
	{
		auto const& devices = AppState::Get().prefs.devices_;
		size_t matched = 0;
		for (auto const& device : devices)
			if (!device.uniqueDeviceKey.empty())
				matched++;
		if (devices.empty())
			StatusText().Text(L"暂无设备。请先在“设备”页面中添加电视。");
		else if (matched == 0)
			StatusText().Text(L"尚未配置。请运行配置向导将各台电视与对应的显示器进行匹配。");
		else
			StatusText().Text(hstring(L"共 " + std::to_wstring(devices.size()) + L" 台电视，已匹配 " + std::to_wstring(matched) + L" 台显示器。"));

		bool matched_any = matched > 0;
		TopologySwitch().IsEnabled(matched_any);
		TopologyHint().Visibility(matched_any ? Visibility::Collapsed : Visibility::Visible);
		LogonSwitch().IsEnabled(matched_any && TopologySwitch().IsOn());
	}

	void TopologyPage::Commit()
	{
		LogonSwitch().IsEnabled(TopologySwitch().IsEnabled() && TopologySwitch().IsOn());
		if (loading_)
			return;
		AppState& state = AppState::Get();
		bool changed = false;
		helpers::Set(state.prefs.topology_support_, TopologySwitch().IsOn(), changed);
		helpers::Set(state.prefs.topology_keep_on_boot_, LogonSwitch().IsOn(), changed);
		if (changed)
			state.MarkDirty();
	}

	fire_and_forget TopologyPage::OnTopologyToggled(IInspectable const&, RoutedEventArgs const&)
	{
		if (loading_)
			co_return;
		auto strong = get_strong();
		if (TopologySwitch().IsOn())
		{
			bool allowed = co_await dialogs::ConfirmRepairingAsync(XamlRoot());
			if (allowed && !AppState::Get().AnyDeviceMatched())
				allowed = false;	// the switch is disabled until then; this is only a safeguard
			if (!allowed)
			{
				loading_ = true;
				TopologySwitch().IsOn(false);
				loading_ = false;
				co_return;
			}
		}
		Commit();
	}
	void TopologyPage::OnToggled(IInspectable const&, RoutedEventArgs const&) { Commit(); }

	// ---- configuration guide

	void TopologyPage::SetPhase(Phase phase)
	{
		phase_ = phase;
		GuidePanel().Visibility(phase == Phase::Closed ? Visibility::Collapsed : Visibility::Visible);
		GuideStartButton().IsEnabled(phase == Phase::Closed);
		GuideCombo().Visibility(phase == Phase::Matching ? Visibility::Visible : Visibility::Collapsed);
		switch (phase)
		{
		case Phase::Introduction:
			GuideTitle().Text(L"开始之前");
			GuideText().Text(
				L"1.  开启所有 LG 电视（需为 2022 款或更新机型，如 C2、G2 及后续机型），确保每台电视都正常显示来自此电脑的画面，且已在电视设置中开启“时刻准备就绪 (Always Ready)”。\n\n"
				L"2.  若连接了多台电视，请将 Windows 多显示器模式设为“扩展这些显示器”而非“复制”：确保鼠标指针可以从一台电视移动到另一台电视。\n\n"
				L"3.  点击“开始”。若无法自动完成匹配，本窗口将依次移动到各个显示器上，由你手动选择对应的电视。");
			GuideNextButton().Content(box_value(L"开始"));
			break;
		case Phase::Matching:
			GuideTitle().Text(hstring(L"显示器 " + std::to_wstring(display_index_ + 1) + L" / " + std::to_wstring(displays_.size())));
			GuideText().Text(L"请在下拉列表中选择当前正显示此窗口的电视，然后点击“下一步”。");
			GuideNextButton().Content(box_value(L"下一步"));
			break;
		case Phase::Finish:
			GuideTitle().Text(L"全部显示器已匹配完成");
			GuideText().Text(L"点击“完成”采纳此次匹配结果，或点击“取消”保留原有配置。");
			GuideNextButton().Content(box_value(L"完成"));
			break;
		default:
			break;
		}
		UpdateGuideCrumbs();
	}

	void TopologyPage::UpdateGuideCrumbs()
	{
		auto steps = single_threaded_vector<IInspectable>();
		steps.Append(box_value(L"开始之前"));
		if (phase_ == Phase::Matching || phase_ == Phase::Finish)
		{
			size_t shown = phase_ == Phase::Finish ? displays_.size() : display_index_ + 1;
			for (size_t i = 0; i < shown && i < displays_.size(); i++)
				steps.Append(box_value(hstring(L"显示器 " + std::to_wstring(i + 1))));
		}
		if (phase_ == Phase::Finish)
			steps.Append(box_value(L"完成"));
		GuideCrumbs().ItemsSource(steps);
	}
	void TopologyPage::OnGuideCrumbClicked(BreadcrumbBar const&, BreadcrumbBarItemClickedEventArgs const& args)
	{
		if (args.Index() == 0 && phase_ != Phase::Introduction)
			SetPhase(Phase::Introduction);
	}

	bool TopologyPage::StartGuide()
	{
		if (AppState::Get().prefs.devices_.empty())
			return false;
		SetPhase(Phase::Introduction);
		return true;
	}

	void TopologyPage::MoveWindowToDisplay(size_t index)
	{
		HWND hwnd = AppState::Get().hwnd;
		if (!hwnd || index >= displays_.size())
			return;
		AppState& state = AppState::Get();
		if (!state.hasPlacementBeforeGuide)
		{
			state.placementBeforeGuide.length = sizeof(WINDOWPLACEMENT);
			state.hasPlacementBeforeGuide = GetWindowPlacement(hwnd, &state.placementBeforeGuide) != FALSE;
		}
		if (IsZoomed(hwnd))
			ShowWindow(hwnd, SW_RESTORE);
		RECT window{};
		GetWindowRect(hwnd, &window);
		RECT const& area = displays_[index].work_area;
		int x = area.left + ((area.right - area.left) - (window.right - window.left)) / 2;
		int y = area.top + ((area.bottom - area.top) - (window.bottom - window.top)) / 2;
		SetWindowPos(hwnd, NULL, std::max(x, (int)area.left), std::max(y, (int)area.top), 0, 0, SWP_NOSIZE | SWP_NOZORDER);
	}

	fire_and_forget TopologyPage::OnGuideStartClick(IInspectable const&, RoutedEventArgs const&)
	{
		auto strong = get_strong();
		if (!StartGuide())
			co_await dialogs::MessageAsync(XamlRoot(), L"暂无设备", L"请先在“设备”页面添加电视，再运行配置向导。");
	}

	fire_and_forget TopologyPage::OnGuideNextClick(IInspectable const&, RoutedEventArgs const&)
	{
		auto strong = get_strong();
		AppState& state = AppState::Get();
		auto& devices = state.prefs.devices_;

		if (phase_ == Phase::Introduction)
		{
			for (auto& device : devices)
				device.uniqueDeviceKeyTemporary.clear();
			displays_ = displays::QueryLgDisplays();
			display_index_ = 0;
			if (displays_.empty())
			{
				co_await dialogs::MessageAsync(XamlRoot(), L"未找到 LG 电视显示器",
					L"请确保所有 LG 电视均已开机、连接到此电脑并在 Windows 显示设置中处于启用状态。若连接了多台显示器，Windows 必须设置为“扩展桌面”而非“复制”。");
				co_return;
			}
			if (devices.size() == 1 && displays_.size() == 1
				&& co_await dialogs::ConfirmAsync(XamlRoot(), L"电视已自动匹配", L"已自动将你的电视与对应显示器完成匹配。\n\n是否使用该匹配结果？"))
			{
				if (devices.size() == 1)
					devices[0].uniqueDeviceKeyTemporary = displays_[0].device_path;
				SetPhase(Phase::Finish);
				co_return;
			}
			GuideCombo().Items().Clear();
			for (size_t i = 0; i < devices.size(); i++)
				GuideCombo().Items().Append(box_value(hstring(tools::widen(devices[i].name) + L" (" + tools::widen(devices[i].ip) + L")")));
			GuideCombo().SelectedIndex(0);
			SetPhase(Phase::Matching);
			MoveWindowToDisplay(0);
		}
		else if (phase_ == Phase::Matching)
		{
			int selected = GuideCombo().SelectedIndex();
			if (selected < 0 || selected >= (int)devices.size() || display_index_ >= displays_.size())
				co_return;
			devices[selected].uniqueDeviceKeyTemporary = displays_[display_index_].device_path;
			display_index_++;
			if (display_index_ >= displays_.size())
				SetPhase(Phase::Finish);
			else
			{
				SetPhase(Phase::Matching);
				MoveWindowToDisplay(display_index_);
			}
		}
		else if (phase_ == Phase::Finish)
		{
			// Like the Win32 UI, finishing the guide always counts as a change to apply,
			// also when the same displays were matched again
			for (auto& device : devices)
				device.uniqueDeviceKey = device.uniqueDeviceKeyTemporary;
			state.EnforceTopologyRule();
			state.MarkDirty();
			SetPhase(Phase::Closed);
			loading_ = true;
			TopologySwitch().IsOn(state.prefs.topology_support_);
			loading_ = false;
			UpdateStatus();
		}
	}

	void TopologyPage::OnGuideCancelClick(IInspectable const&, RoutedEventArgs const&)
	{
		SetPhase(Phase::Closed);
	}

	void TopologyPage::OnHelpClick(IInspectable const& sender, RoutedEventArgs const&)
	{
		helpers::ShowHelp(sender, L"多显示器", strings::HelpTopology);
	}
}
