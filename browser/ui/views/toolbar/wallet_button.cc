// Copyright (c) 2021 The Brave Authors. All rights reserved.
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this file,
// you can obtain one at http://mozilla.org/MPL/2.0/.

#include "crux/browser/ui/views/toolbar/wallet_button.h"

#include <algorithm>
#include <utility>

#include "base/check.h"
#include "base/strings/string_number_conversions.h"
#include "crux/browser/crux_wallet/crux_wallet_tab_helper.h"
#include "crux/browser/ui/color/crux_color_id.h"
#include "crux/browser/ui/color/color_palette.h"
#include "crux/browser/ui/views/crux_actions/crux_icon_with_badge_image_source.h"
#include "crux/components/crux_wallet/browser/pref_names.h"
#include "crux/components/vector_icons/vector_icons.h"
#include "crux/grit/crux_generated_resources.h"
#include "crux/ui/color/nala/nala_color_id.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface_iterator.h"
#include "chrome/browser/ui/color/chrome_color_id.h"
#include "chrome/browser/ui/tabs/tab_strip_model.h"
#include "chrome/browser/ui/views/chrome_layout_provider.h"
#include "chrome/browser/ui/views/interaction/browser_elements_views.h"
#include "chrome/browser/ui/views/toolbar/toolbar_ink_drop_util.h"
#include "components/grit/crux_components_strings.h"
#include "components/prefs/pref_service.h"
#include "components/tabs/public/tab_interface.h"
#include "content/public/browser/web_contents.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/color/color_provider_manager.h"
#include "ui/gfx/geometry/rect_f.h"
#include "ui/gfx/geometry/rrect_f.h"
#include "ui/gfx/image/image_skia_operations.h"
#include "ui/gfx/paint_vector_icon.h"
#include "ui/menus/simple_menu_model.h"
#include "ui/views/controls/highlight_path_generator.h"
#include "ui/views/view_class_properties.h"

namespace {

constexpr int kCruxWalletLeftMarginExtra = -3;

content::WebContents* GetActiveWebContents() {
  BrowserWindowInterface* const bwi =
      GetLastActiveBrowserWindowInterfaceWithAnyProfile();
  CHECK(bwi);
  return bwi->GetTabStripModel()->GetActiveWebContents();
}

class CruxWalletButtonHighlightPathGenerator
    : public views::HighlightPathGenerator {
 public:
  explicit CruxWalletButtonHighlightPathGenerator(bool use_extra_left_margin)
      : use_extra_left_margin_(use_extra_left_margin) {}

  // HighlightPathGenerator:
  SkPath GetHighlightPath(const views::View* view) override {
    DCHECK(view);

    gfx::Rect rect(view->size());
    rect.Inset(GetToolbarInkDropInsets(view));
    rect.Outset(gfx::Outsets::TLBR(
        0, 0, 0, use_extra_left_margin_ ? kCruxWalletLeftMarginExtra : 0));

    auto* layout_provider = ChromeLayoutProvider::Get();
    DCHECK(layout_provider);

    const int radius =
        layout_provider->GetCornerRadiusMetric(views::Emphasis::kMaximum, {});
    return SkPath::RRect(gfx::RectToSkRect(rect), radius, radius);
  }

 private:
  bool use_extra_left_margin_ = false;
};

class WalletButtonMenuModel : public ui::SimpleMenuModel,
                              public ui::SimpleMenuModel::Delegate {
 public:
  explicit WalletButtonMenuModel(PrefService* prefs)
      : SimpleMenuModel(this), prefs_(prefs) {
    Build();
  }

  ~WalletButtonMenuModel() override = default;
  WalletButtonMenuModel(const WalletButtonMenuModel&) = delete;
  WalletButtonMenuModel& operator=(const WalletButtonMenuModel&) = delete;

 private:
  enum ContextMenuCommand {
    HideCruxWalletIcon,
  };

  // ui::SimpleMenuModel::Delegate override:
  void ExecuteCommand(int command_id, int event_flags) override {
    if (command_id == HideCruxWalletIcon) {
      prefs_->SetBoolean(crux_wallet::kShowWalletIconOnToolbar, false);
    }
  }

  void Build() {
    AddItemWithStringId(HideCruxWalletIcon,
                        IDS_HIDE_CRUX_WALLET_ICON_ON_TOOLBAR);
  }

  raw_ptr<PrefService> prefs_ = nullptr;
};

const ui::ColorProvider* GetColorProviderForView(
    base::WeakPtr<WalletButton> view) {
  if (view) {
    return view->GetColorProvider();
  }

  return ui::ColorProviderManager::Get().GetColorProviderFor(
      ui::NativeTheme::GetInstanceForNativeUi()->GetColorProviderKey(nullptr));
}

}  // namespace

DEFINE_CLASS_ELEMENT_IDENTIFIER_VALUE(WalletButton, kWalletButtonElementId);

// static
WalletButton* WalletButton::From(BrowserWindowInterface* browser) {
  auto* elements = BrowserElementsViews::From(browser);
  return elements ? elements->GetViewAs<WalletButton>(kWalletButtonElementId)
                  : nullptr;
}

WalletButton::WalletButton(View* backup_anchor_view, Profile* profile)
    : ToolbarButton(
          base::BindRepeating(&WalletButton::OnWalletPressed,
                              base::Unretained(this)),
          std::make_unique<WalletButtonMenuModel>(profile->GetPrefs()),
          nullptr,
          false),  // Long-pressing is not intended for something that
                   // already shows a panel on click
      prefs_(profile->GetPrefs()),
      backup_anchor_view_(backup_anchor_view) {
  SetTooltipText(l10n_util::GetStringUTF16(IDS_TOOLTIP_WALLET));
  SetProperty(views::kElementIdentifierKey, kWalletButtonElementId);

  // The MenuButtonController makes sure the panel closes when clicked if the
  // panel is already open.
  auto menu_button_controller = std::make_unique<views::MenuButtonController>(
      this,
      base::BindRepeating(&WalletButton::OnWalletPressed,
                          base::Unretained(this)),
      std::make_unique<views::Button::DefaultButtonControllerDelegate>(this));
  menu_button_controller_ = menu_button_controller.get();
  SetButtonController(std::move(menu_button_controller));

  notification_source_ =
      std::make_unique<crux_wallet::WalletButtonNotificationSource>(
          profile, base::BindRepeating(&WalletButton::OnNotificationUpdate,
                                       weak_ptr_factory_.GetWeakPtr()));
}

WalletButton::~WalletButton() = default;

void WalletButton::AddedToWidget() {
  ToolbarButton::AddedToWidget();
  if (notification_source_) {
    notification_source_->Init();
  }
}

void WalletButton::OnWalletPressed(const ui::Event& event) {
  if (IsShowingBubble()) {
    CloseWalletBubble();
    return;
  }

  ShowWalletBubble();
  notification_source_->MarkWalletButtonWasClicked();
}

void WalletButton::OnNotificationUpdate(bool show_suggest_badge,
                                        size_t counter) {
  show_suggest_badge_ = show_suggest_badge;
  counter_ = counter;
  UpdateImageAndText();
}

void WalletButton::UpdateIcon() {
  UpdateImageAndText();
}

void WalletButton::OnThemeChanged() {
  ToolbarButton::OnThemeChanged();

  views::HighlightPathGenerator::Install(
      this, std::make_unique<CruxWalletButtonHighlightPathGenerator>(
                (counter_ > 0)));
}

std::string WalletButton::GetBadgeText() {
  if (counter_ > 0) {
    std::string text = counter_ > 99 ? "99+" : base::NumberToString(counter_);
    return text;
  }
  return "";
}

void WalletButton::UpdateImageAndText() {
  views::HighlightPathGenerator::Install(
      this, std::make_unique<CruxWalletButtonHighlightPathGenerator>(
                (counter_ > 0)));

  const ui::ColorProvider* color_provider = GetColorProvider();
  if (!color_provider) {
    return;
  }

  ui::ColorId color_id =
      IsActivated() ? static_cast<ui::ColorId>(kColorToolbarButtonActivated)
                    : static_cast<ui::ColorId>(kColorToolbarButtonIcon);

  if (counter_ == 0) {
    SetImageModel(views::Button::STATE_NORMAL,
                  ui::ImageModel::FromVectorIcon(
                      kLeoCryptoWalletsIcon,
                      color_provider->GetColor(color_id), GetIconSize()));
    SetImageModel(views::Button::STATE_DISABLED,
                  ui::ImageModel::FromVectorIcon(
                      kLeoCryptoWalletsIcon,
                      color_provider->GetColor(kColorToolbarButtonIconInactive),
                      GetIconSize()));
    return;
  }

  auto icon = gfx::CreateVectorIcon(kLeoCryptoWalletsIcon, GetIconSize(),
                                    color_provider->GetColor(color_id));

  size_t icon_size = std::max(icon.width(), icon.height());
  auto badge_size = crux::CruxIconWithBadgeImageSource::GetMaxBadgeSize();
  gfx::Size preferred_size(icon_size + badge_size.width(),
                           icon_size + badge_size.height() / 2);

  auto image_source = std::make_unique<crux::CruxIconWithBadgeImageSource>(
      preferred_size,
      base::BindRepeating(&GetColorProviderForView,
                          weak_ptr_factory_.GetWeakPtr()),
      icon_size, kCruxWalletLeftMarginExtra);
  image_source->SetAllowEmptyText(show_suggest_badge_);
  image_source->SetIcon(gfx::Image(icon));

  auto text = GetBadgeText();
  // White text on the fixed badge colors in every theme.
  image_source->SetBadge(std::make_unique<IconWithBadgeImageSource::Badge>(
      text, color_provider->GetColor(nala::kColorPrimitiveNeutral100),
      crux::kBadgeNotificationBG));
  gfx::ImageSkia badge_image(std::move(image_source), preferred_size);

  SetImageModel(views::Button::STATE_NORMAL,
                ui::ImageModel::FromImageSkia(badge_image));
  SetImageModel(views::Button::STATE_DISABLED,
                ui::ImageModel::FromImageSkia(
                    gfx::ImageSkiaOperations::CreateTransparentImage(
                        badge_image, kCruxDisabledControlAlpha / 255.0)));
}

void WalletButton::ShowWalletBubble() {
  crux_wallet::CruxWalletTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(GetActiveWebContents()))
      ->ShowBubble();
}

void WalletButton::ShowApproveWalletBubble() {
  crux_wallet::CruxWalletTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(GetActiveWebContents()))
      ->ShowApproveWalletBubble();
}

void WalletButton::CloseWalletBubble() {
  crux_wallet::CruxWalletTabHelper::From(
      tabs::TabInterface::MaybeGetFromContents(GetActiveWebContents()))
      ->CloseBubble();
}

bool WalletButton::IsShowingBubble() {
  return crux_wallet::CruxWalletTabHelper::From(
             tabs::TabInterface::MaybeGetFromContents(GetActiveWebContents()))
      ->IsShowingBubble();
}

bool WalletButton::IsBubbleClosedForTesting() {
  return crux_wallet::CruxWalletTabHelper::From(
             tabs::TabInterface::MaybeGetFromContents(GetActiveWebContents()))
      ->IsBubbleClosedForTesting();  // IN-TEST
}

views::Widget* WalletButton::GetBubbleWidgetForTesting() {
  return crux_wallet::CruxWalletTabHelper::From(
             tabs::TabInterface::MaybeGetFromContents(GetActiveWebContents()))
      ->GetBubbleWidgetForTesting();  // IN-TEST
}

views::View* WalletButton::GetAsAnchorView() {
  View* anchor_view = this;
  if (!prefs_->GetBoolean(crux_wallet::kShowWalletIconOnToolbar)) {
    anchor_view = backup_anchor_view_;
  }
  return anchor_view;
}

BEGIN_METADATA(WalletButton)
END_METADATA
