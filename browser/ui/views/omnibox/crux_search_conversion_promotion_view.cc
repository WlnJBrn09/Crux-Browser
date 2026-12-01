/* Copyright (c) 2022 The Brave Authors. All rights reserved.
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this file,
 * You can obtain one at http://mozilla.org/MPL/2.0/. */

#include "crux/browser/ui/views/omnibox/crux_search_conversion_promotion_view.h"

#include <utility>

#include "base/check.h"
#include "base/check_op.h"
#include "base/notreached.h"
#include "crux/browser/ui/color/crux_color_id.h"
#include "crux/browser/ui/views/omnibox/crux_omnibox_popup_view_views.h"
#include "crux/browser/ui/views/omnibox/crux_omnibox_result_view.h"
#include "crux/components/crux_search_conversion/p3a.h"
#include "crux/components/crux_search_conversion/utils.h"
#include "crux/components/search_engines/crux_prepopulated_engines.h"
#include "crux/components/vector_icons/vector_icons.h"
#include "crux/grit/crux_generated_resources.h"
#include "crux/grit/crux_theme_resources.h"
#include "cc/paint/paint_flags.h"
#include "chrome/browser/ui/layout_constants.h"
#include "chrome/browser/ui/omnibox/omnibox_theme.h"
#include "chrome/browser/ui/views/chrome_typography.h"
#include "components/prefs/pref_service.h"
#include "components/search_engines/template_url.h"
#include "components/search_engines/template_url_data_util.h"
#include "components/search_engines/template_url_service.h"
#include "components/strings/grit/components_strings.h"
#include "components/vector_icons/vector_icons.h"
#include "third_party/skia/include/core/SkPath.h"
#include "third_party/skia/include/core/SkPathBuilder.h"
#include "ui/accessibility/ax_enums.mojom.h"
#include "ui/accessibility/ax_node_data.h"
#include "ui/base/l10n/l10n_util.h"
#include "ui/base/metadata/metadata_impl_macros.h"
#include "ui/base/models/image_model.h"
#include "ui/base/resource/resource_bundle.h"
#include "ui/color/color_provider_key.h"
#include "ui/gfx/canvas.h"
#include "ui/gfx/geometry/insets.h"
#include "ui/gfx/geometry/skia_conversions.h"
#include "ui/gfx/range/range.h"
#include "ui/gfx/skia_paint_util.h"
#include "ui/views/accessibility/view_accessibility.h"
#include "ui/views/background.h"
#include "ui/views/cascading_property.h"
#include "ui/views/controls/button/image_button.h"
#include "ui/views/controls/button/image_button_factory.h"
#include "ui/views/controls/button/label_button.h"
#include "ui/views/controls/button/md_text_button.h"
#include "ui/views/controls/focus_ring.h"
#include "ui/views/controls/highlight_path_generator.h"
#include "ui/views/controls/image_view.h"
#include "ui/views/controls/label.h"
#include "ui/views/layout/fill_layout.h"
#include "ui/views/layout/flex_layout.h"
#include "ui/views/widget/widget.h"

using crux_search_conversion::ConversionType;
using crux_search_conversion::SetDismissed;
using crux_search_conversion::SetMaybeLater;

namespace {

constexpr int kBannerTypeMargin = 12;
// Use small margin because omnibox popup has its own bottom padding.
constexpr int kBannerTypeMarginBottom = 4;
constexpr int kBannerTypeRadius = 8;
constexpr int kMaxBannerDescLines = 5;
constexpr int kBannerTypeCloseButtonSize = 24;
constexpr int kBannerTypeCloseButtonSizeDDG = 16;
constexpr int kBannerTypeCloseButtonMargin = 8;
constexpr int kBannerTypeContentsMargin = 13;
constexpr int kBannerTypeContentsMarginDDG = 28;

gfx::FontList GetFont(int font_size, gfx::Font::Weight weight) {
  gfx::FontList font_list;
  return font_list.DeriveWithSizeDelta(font_size - font_list.GetFontSize())
      .DeriveWithWeight(weight);
}

// Draw graphic over gradient background for banner type.
class HorizontalGradientBackground : public views::Background {
 public:
  explicit HorizontalGradientBackground(bool use_ddg,
                                        std::optional<int> graphic_resource)
      : use_ddg_(use_ddg), graphic_resource_(graphic_resource) {}
  ~HorizontalGradientBackground() override = default;
  HorizontalGradientBackground(const HorizontalGradientBackground&) = delete;
  HorizontalGradientBackground& operator=(const HorizontalGradientBackground&) =
      delete;

  void Paint(gfx::Canvas* canvas, views::View* view) const override {
    const gfx::RectF bounds(view->GetContentsBounds());

    if (use_ddg_) {
      canvas->DrawColor(view->GetColorProvider()->GetColor(
          kColorSearchConversionBannerTypeBackground));
    } else {
      // Fill with base color first.
      canvas->DrawColor(
          view->GetColorProvider()->GetColor(kColorOmniboxResultsBackground));

      SkColor from_color = gfx::kPlaceholderColor;
      SkColor to_color = gfx::kPlaceholderColor;
      if (const ui::ColorProvider* color_provider = view->GetColorProvider()) {
        from_color = color_provider->GetColor(
            kColorSearchConversionBannerTypeBackgroundGradientFrom);
        to_color = color_provider->GetColor(
            kColorSearchConversionBannerTypeBackgroundGradientTo);
      }

      // Gradient background from design.
      //  - linear-gradient(90deg, from_color, 19.6%, to_color, 100%).
      cc::PaintFlags flags;
      SkPoint points[2] = {SkPoint::Make(0, 0),
                           SkPoint::Make(view->width(), 0)};
      SkColor4f colors[2] = {SkColor4f::FromColor(from_color),
                             SkColor4f::FromColor(to_color)};
      SkScalar positions[2] = {0.196f, 1.f};
      flags.setShader(cc::PaintShader::MakeLinearGradient(
          points, colors, positions, 2, SkTileMode::kClamp));
      flags.setStyle(cc::PaintFlags::kFill_Style);
      canvas->DrawRect(bounds, flags);
    }

    if (!graphic_resource_) {
      return;
    }

    auto& bundle = ui::ResourceBundle::GetSharedInstance();
    const auto* graphic = bundle.GetImageSkiaNamed(*graphic_resource_);
    const int graphics_right_padding = GetGraphicsRightPadding();
    const auto host_insets = view->GetInsets();
    if (use_ddg_) {
      // Scale graphic to fit banner.
      // Calculate proper target position and size.
      const int dst_height = bounds.height();
      const int dst_width = graphic->width() * dst_height / graphic->height();
      const int dst_x = view->size().width() - host_insets.right() -
                        graphics_right_padding - dst_width;
      const int dst_y = host_insets.top();
      canvas->DrawImageInt(*graphic, 0, 0, graphic->width(), graphic->height(),
                           dst_x, dst_y, dst_width, dst_height, true);
    } else {
      // Just locate in center.
      const int dst_x = view->size().width() - host_insets.right() -
                        graphics_right_padding - graphic->width();
      const int dst_y =
          host_insets.top() + (bounds.height() - graphic->height()) / 2 + 1;
      canvas->DrawImageInt(*graphic, dst_x, dst_y);
    }
  }

 private:
  int GetGraphicsRightPadding() const {
    if (!use_ddg_) {
      return 27;
    }

    return 8;
  }

  // true when this background is for ddg conversion promotion.
  bool use_ddg_ = false;
  std::optional<int> graphic_resource_;
};

// For customizing label's font size.
class CustomMdTextButton : public views::MdTextButton {
  METADATA_HEADER(CustomMdTextButton, views::MdTextButton)
 public:
  using MdTextButton::MdTextButton;
  CustomMdTextButton(const CustomMdTextButton&) = delete;
  CustomMdTextButton& operator=(const CustomMdTextButton&) = delete;

  void SetFontSize(int size) {
    label()->SetFontList(GetFont(size, gfx::Font::Weight::SEMIBOLD));
  }
};

BEGIN_METADATA(CustomMdTextButton)
END_METADATA

class CloseButton : public views::ImageButton {
  METADATA_HEADER(CloseButton, views::ImageButton)
 public:
  explicit CloseButton(PressedCallback callback = PressedCallback())
      : ImageButton(std::move(callback)) {
    views::ConfigureVectorImageButton(this);

    // Although this appears visually as a button, expose as a list box option
    // so that it matches the other options within its list box container.
    GetViewAccessibility().SetRole(ax::mojom::Role::kListBoxOption);
    GetViewAccessibility().SetRoleDescription(l10n_util::GetStringUTF16(
        IDS_ACC_CRUX_SEARCH_CONVERSION_DISMISS_BUTTON));
  }
  CloseButton(const CloseButton&) = delete;
  CloseButton& operator=(const CloseButton&) = delete;
};

BEGIN_METADATA(CloseButton)
END_METADATA

// For rounded.
class BannerTypeContainer : public views::View {
  METADATA_HEADER(BannerTypeContainer, views::View)
 public:
  using View::View;
  BannerTypeContainer(const BannerTypeContainer&) = delete;
  BannerTypeContainer& operator=(const BannerTypeContainer&) = delete;

  // views::View overrides:
  void OnPaint(gfx::Canvas* canvas) override {
    canvas->ClipPath(SkPath::RRect(gfx::RectToSkRect(GetLocalBounds()),
                                   kBannerTypeRadius, kBannerTypeRadius),
                     true);
    View::OnPaint(canvas);
  }
};

BEGIN_METADATA(BannerTypeContainer)
END_METADATA

////////////////////////////////////////////////////////////////////////////////
// OmniboxResultSelectionIndicator

class CruxOmniboxResultSelectionIndicator : public views::View {
  METADATA_HEADER(CruxOmniboxResultSelectionIndicator, views::View)
 public:

  static constexpr int kStrokeThickness = 3;

  explicit CruxOmniboxResultSelectionIndicator(
      CruxSearchConversionPromotionView* parent_view)
      : parent_view_(parent_view) {
    SetPreferredSize(gfx::Size(kStrokeThickness, 0));
  }

  // views::View:
  void OnPaint(gfx::Canvas* canvas) override {
    SkPath path = GetPath();
    cc::PaintFlags flags;
    flags.setAntiAlias(true);
    flags.setColor(color_);
    flags.setStyle(cc::PaintFlags::kFill_Style);
    canvas->DrawPath(path, flags);
  }

  // views::View:
  void OnThemeChanged() override {
    views::View::OnThemeChanged();

    color_ = views::GetCascadingAccentColor(parent_view_);
  }

 private:
  SkColor color_;

  // Pointer to the parent view.
  const raw_ptr<CruxSearchConversionPromotionView> parent_view_;

  // The focus bar is a straight vertical line with half-rounded endcaps. Since
  // this geometry is nontrivial to represent using primitives, it's instead
  // represented using a fill path. This matches the style and implementation
  // used in Tab Groups.
  SkPath GetPath() const {
    return SkPathBuilder()
        .moveTo(0, 0)
        .arcTo({kStrokeThickness, kStrokeThickness}, 0,
               SkPathBuilder::kSmall_ArcSize, SkPathDirection::kCW,
               {kStrokeThickness, kStrokeThickness})
        .lineTo(kStrokeThickness, height() - kStrokeThickness)
        .arcTo({kStrokeThickness, kStrokeThickness}, 0,
               SkPathBuilder::kSmall_ArcSize, SkPathDirection::kCW,
               {0, static_cast<float>(height())})
        .close()
        .detach();
  }
};

BEGIN_METADATA(CruxOmniboxResultSelectionIndicator)
END_METADATA

}  // namespace

CruxSearchConversionPromotionView::CruxSearchConversionPromotionView(
    CruxOmniboxResultView* result_view,
    PrefService* local_state,
    PrefService* profile_prefs,
    TemplateURLService* template_url_service)
    : result_view_(result_view),
      mouse_enter_exit_handler_(base::BindRepeating(
          &CruxSearchConversionPromotionView::UpdateHoverState,
          base::Unretained(this))),
      local_state_(local_state),
      profile_prefs_(profile_prefs),
      template_url_service_(*template_url_service) {
  SetLayoutManager(std::make_unique<views::FillLayout>());
  mouse_enter_exit_handler_.ObserveMouseEnterExitOn(this);
}

CruxSearchConversionPromotionView::~CruxSearchConversionPromotionView() =
    default;

void CruxSearchConversionPromotionView::SetTypeAndInput(
    crux_search_conversion::ConversionType type,
    const std::u16string& input) {
  // Don't need to update promotion ui if input is same.
  // Not sure why but upstream calls OmniboxResultView::SetMatch() multiple
  // times for same match. As this called again after selected,
  // |selected_| state is cleared if not early returned for same input
  // condition.
  if (input_ == input) {
    return;
  }

  DCHECK_NE(ConversionType::kNone, type);

  type_ = type;
  input_ = input;

  ConfigureForBannerType();
  UpdateState();

  crux_search_conversion::p3a::RecordPromoShown(local_state_, type);
}

void CruxSearchConversionPromotionView::OnSelectionStateChanged(
    bool selected) {
  selected_ = selected;
  UpdateState();
}

void CruxSearchConversionPromotionView::OpenMatch() {
  crux_search_conversion::p3a::RecordPromoTrigger(local_state_, type_);
  result_view_->OpenMatch();
}

void CruxSearchConversionPromotionView::Dismiss() {
  SetDismissed(profile_prefs_);
  result_view_->RefreshOmniboxResult();
}

void CruxSearchConversionPromotionView::MaybeLater() {
  SetMaybeLater(profile_prefs_);
  result_view_->RefreshOmniboxResult();
}

void CruxSearchConversionPromotionView::UpdateState() {
  if (!banner_type_container_) {
    return;
  }

  SkColor desc_color = gfx::kPlaceholderColor;
  SkColor border_color = gfx::kPlaceholderColor;
  const bool is_selected_or_hovered = selected_ || IsMouseHovered();
  if (const ui::ColorProvider* color_provider = GetColorProvider()) {
    desc_color =
        color_provider->GetColor(kColorSearchConversionBannerTypeDescText);
    const auto border_id =
        is_selected_or_hovered
            ? kColorSearchConversionBannerTypeBackgroundBorderHovered
            : kColorSearchConversionBannerTypeBackgroundBorder;
    border_color = color_provider->GetColor(border_id);
  }
  const int border_thickness = is_selected_or_hovered ? 2 : 1;
  banner_type_container_->SetBorder(views::CreateRoundedRectBorder(
      border_thickness, kBannerTypeRadius, border_color));
  banner_type_description_->SetEnabledColor(desc_color);

  gfx::Insets container_margin =
      gfx::Insets::TLBR(kBannerTypeMargin, kBannerTypeMargin,
                        kBannerTypeMarginBottom, kBannerTypeMargin);
  // By adjusting only container's margin when border thickness is changed,
  // container's overall bounds is not changed regardless of selected state.
  if (is_selected_or_hovered) {
    container_margin += gfx::Insets(-1);
  }
  SetBorder(views::CreateEmptyBorder(container_margin));

  SetBackground(views::CreateSolidBackground(
      GetColorProvider()->GetColor(kColorOmniboxResultsBackground)));
  banner_type_container_->SetBackground(
      std::make_unique<HorizontalGradientBackground>(UseDDG(),
                                                     GetBackgroundGraphic()));

  SchedulePaint();
}

void CruxSearchConversionPromotionView::ConfigureForBannerType() {
  if (banner_type_container_) {
    return;
  }

  banner_type_container_ =
      AddChildView(std::make_unique<BannerTypeContainer>());

  banner_type_container_
      ->SetLayoutManager(std::make_unique<views::FlexLayout>())
      ->SetOrientation(views::LayoutOrientation::kHorizontal)
      .SetCrossAxisAlignment(views::LayoutAlignment::kStart);

  // contents has title/label and buttons.
  auto* banner_contents =
      banner_type_container_->AddChildView(std::make_unique<views::View>());
  banner_contents->SetLayoutManager(std::make_unique<views::FlexLayout>())
      ->SetOrientation(views::LayoutOrientation::kVertical);
  banner_contents->SetProperty(
      views::kFlexBehaviorKey,
      views::FlexSpecification(views::MinimumFlexSizeRule::kScaleToZero,
                               views::MaximumFlexSizeRule::kUnbounded)
          .WithOrder(2));
  int contents_margin =
      UseDDG() ? kBannerTypeContentsMarginDDG : kBannerTypeContentsMargin;
  banner_contents->SetProperty(
      views::kMarginsKey,
      gfx::Insets::TLBR(contents_margin, contents_margin, contents_margin, 0));

  // Setup banner contents.
  // We don't use titile for banner type A.
  const std::u16string title_label =
      l10n_util::GetStringUTF16(GetBannerTypeTitleStringResourceId());
  views::Label::CustomFont title_font = {
      GetFont(16, gfx::Font::Weight::SEMIBOLD)};
  auto* banner_title = banner_contents->AddChildView(
      std::make_unique<views::Label>(title_label, title_font));
  if (UseDDG() && ShouldDrawGraphic()) {
    banner_title->SetProperty(views::kMarginsKey,
                              gfx::Insets::TLBR(0, 0, 0, 300));
  }
  banner_title->SetAutoColorReadabilityEnabled(false);
  banner_title->SetHorizontalAlignment(gfx::ALIGN_LEFT);

  const std::u16string desc_label =
      l10n_util::GetStringUTF16(GetBannerTypeDescStringResourceId());
  views::Label::CustomFont desc_font = {GetFont(14, gfx::Font::Weight::NORMAL)};
  banner_type_description_ = banner_contents->AddChildView(
      std::make_unique<views::Label>(desc_label, desc_font));
  // Give right margin to not overlap with background image.
  int right_margin = UseDDG() ? 300 : 70;
  if (!ShouldDrawGraphic()) {
    right_margin = 0;
  }
  banner_type_description_->SetProperty(
      views::kMarginsKey, gfx::Insets::TLBR(4, 0, 0, right_margin));
  banner_type_description_->SetMultiLine(true);
  banner_type_description_->SetMaxLines(kMaxBannerDescLines);
  banner_type_description_->SetAutoColorReadabilityEnabled(false);
  banner_type_description_->SetHorizontalAlignment(gfx::ALIGN_LEFT);

  auto* button_row =
      banner_contents->AddChildView(std::make_unique<views::View>());
  button_row->SetProperty(
      views::kFlexBehaviorKey,
      views::FlexSpecification(views::MinimumFlexSizeRule::kScaleToZero,
                               views::MaximumFlexSizeRule::kPreferred));
  button_row->SetProperty(views::kMarginsKey, gfx::Insets::TLBR(10, 0, 0, 0));
  button_row->SetLayoutManager(std::make_unique<views::FlexLayout>())
      ->SetOrientation(views::LayoutOrientation::kHorizontal);
  button_row->AddChildView(GetPrimaryButton());
  button_row->AddChildView(GetSecondaryButton());

  auto* close_button = banner_type_container_->AddChildView(
      std::make_unique<CloseButton>(views::Button::PressedCallback(
          base::BindRepeating(&CruxSearchConversionPromotionView::Dismiss,
                              base::Unretained(this)))));
  views::SetImageFromVectorIconWithColor(
      close_button, kLeoCloseIcon,
      (UseDDG() ? kBannerTypeCloseButtonSizeDDG : kBannerTypeCloseButtonSize),
      {GetCloseButtonColor(), gfx::kPlaceholderColor});
  views::InstallCircleHighlightPathGenerator(close_button);
  views::FocusRing::Install(close_button);
  close_button->SetProperty(views::kMarginsKey,
                            gfx::Insets(kBannerTypeCloseButtonMargin));
  close_button->SetTooltipText(l10n_util::GetStringUTF16(
      IDS_CRUX_SEARCH_CONVERSION_CLOSE_BUTTON_TOOLTIP));
}

std::unique_ptr<views::View>
CruxSearchConversionPromotionView::GetPrimaryButton() {
  auto primary_button = std::make_unique<CustomMdTextButton>(
      views::Button::PressedCallback(base::BindRepeating(
          &CruxSearchConversionPromotionView::OnPrimaryButtonPressed,
          base::Unretained(this))));
  primary_button->SetStyle(ui::ButtonStyle::kProminent);
  primary_button->SetProperty(
      views::kFlexBehaviorKey,
      views::FlexSpecification(views::MinimumFlexSizeRule::kScaleToZero,
                               views::MaximumFlexSizeRule::kPreferred));
  primary_button->SetText(l10n_util::GetStringUTF16(
      UseDDG() ? IDS_CRUX_SEARCH_CONVERSION_SET_AS_DEFAULT_BUTTON_LABEL
               : IDS_CRUX_SEARCH_CONVERSION_TRY_BUTTON_LABEL));
  primary_button->SetTooltipText(l10n_util::GetStringUTF16(
      UseDDG() ? IDS_CRUX_SEARCH_CONVERSION_SET_AS_DEFAULT_BUTTON_LABEL
               : IDS_CRUX_SEARCH_CONVERSION_TRY_BUTTON_LABEL));
  primary_button->SetFontSize(13);

  return primary_button;
}

std::unique_ptr<views::View>
CruxSearchConversionPromotionView::GetSecondaryButton() {
  auto secondary_button = std::make_unique<CustomMdTextButton>(
      views::Button::PressedCallback(base::BindRepeating(
          &CruxSearchConversionPromotionView::OnSecondaryButtonPressed,
          base::Unretained(this))));
  secondary_button->SetStyle(UseDDG() ? ui::ButtonStyle::kDefault
                                      : ui::ButtonStyle::kText);
  secondary_button->SetProperty(
      views::kFlexBehaviorKey,
      views::FlexSpecification(views::MinimumFlexSizeRule::kScaleToZero,
                               views::MaximumFlexSizeRule::kPreferred));
  secondary_button->SetText(l10n_util::GetStringUTF16(
      UseDDG() ? IDS_CRUX_SEARCH_CONVERSION_TRY_BUTTON_LABEL
               : IDS_CRUX_SEARCH_CONVERSION_MAYBE_LATER_BUTTON_LABEL));
  secondary_button->SetFontSize(13);
  secondary_button->SetProperty(views::kMarginsKey,
                                gfx::Insets::TLBR(0, 13, 0, 0));
  secondary_button->SetTooltipText(l10n_util::GetStringUTF16(
      UseDDG() ? IDS_CRUX_SEARCH_CONVERSION_TRY_BUTTON_LABEL
               : IDS_CRUX_SEARCH_CONVERSION_MAYBE_LATER_BUTTON_TOOLTIP));
  return secondary_button;
}

void CruxSearchConversionPromotionView::OnPrimaryButtonPressed() {
  if (UseDDG()) {
    SetCruxAsDefault();
  }

  OpenMatch();
}

void CruxSearchConversionPromotionView::OnSecondaryButtonPressed() {
  if (UseDDG()) {
    OpenMatch();
    return;
  }

  MaybeLater();
}

void CruxSearchConversionPromotionView::SetCruxAsDefault() {
  auto provider_data = TemplateURLDataFromPrepopulatedEngine(
      TemplateURLPrepopulateData::crux_search);
  TemplateURL template_url(*provider_data);
  template_url_service_->SetUserSelectedDefaultSearchProvider(&template_url);
}

SkColor CruxSearchConversionPromotionView::GetCloseButtonColor() const {
  SkColor button_color = gfx::kPlaceholderColor;
  if (const ui::ColorProvider* color_provider = GetColorProvider()) {
    button_color = color_provider->GetColor(kColorSearchConversionCloseButton);
  }

  return button_color;
}

gfx::Size CruxSearchConversionPromotionView::CalculatePreferredSize(
    const views::SizeBounds& available_size) const {
  // Ask preferred size + margin for banner.
  auto size = banner_type_container_->GetPreferredSize();
  const auto margin = GetInsets();
  size.Enlarge(0, margin.height());

  // When it's called, omnibox popup's bound is not determined.
  // To give proper size, we need final width because this promotion view's
  // height could be changed for width because description is multi line label.
  // To get final width, we use location bar's width.
  const auto final_width_for_description =
      result_view_->GetPopupView()->GetLocationBarViewWidth() -
      GetOverallHorizontalMarginAroundDescription();

  // Only add increased size as |size| already includes description's default
  // height.
  size.Enlarge(0, banner_type_description_->GetHeightForWidth(
                      final_width_for_description) -
                      banner_type_description_->GetLineHeight());
  return size;
}

void CruxSearchConversionPromotionView::OnThemeChanged() {
  View::OnThemeChanged();

  UpdateState();
}

int CruxSearchConversionPromotionView::
    GetOverallHorizontalMarginAroundDescription() const {
  CHECK(banner_type_container_);

  int horizontal_margin =
      GetInsets().width() + banner_type_container_->GetInsets().width();
  horizontal_margin +=
      banner_type_description_->GetProperty(views::kMarginsKey)->width();
  horizontal_margin +=
      (UseDDG() ? kBannerTypeContentsMarginDDG : kBannerTypeContentsMargin);
  horizontal_margin +=
      (kBannerTypeCloseButtonSize + kBannerTypeCloseButtonMargin * 2);
  return horizontal_margin;
}

void CruxSearchConversionPromotionView::UpdateHoverState() {
  UpdateState();
}

int CruxSearchConversionPromotionView::GetBannerTypeTitleStringResourceId() {
  switch (type_) {
    case ConversionType::kBannerTypeA:
      NOTREACHED();
    case ConversionType::kBannerTypeB:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_B_TITLE;
    case ConversionType::kBannerTypeC:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_C_TITLE;
    case ConversionType::kBannerTypeD:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_D_TITLE;
    case ConversionType::kDDGBannerTypeC:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_C_DDG_TITLE;
    case ConversionType::kDDGBannerTypeD:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_D_DDG_TITLE;
    case ConversionType::kNone:
    case ConversionType::kButton:
    case ConversionType::kNTP:
      break;
  }

  NOTREACHED();
}

int CruxSearchConversionPromotionView::GetBannerTypeDescStringResourceId() {
  switch (type_) {
    case ConversionType::kBannerTypeA:
      NOTREACHED();
    case ConversionType::kBannerTypeB:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_B_DESC;
    case ConversionType::kBannerTypeC:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_C_DESC;
    case ConversionType::kBannerTypeD:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_D_DESC;
    case ConversionType::kDDGBannerTypeC:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_C_DDG_DESC;
    case ConversionType::kDDGBannerTypeD:
      return IDS_CRUX_SEARCH_CONVERSION_PROMOTION_BANNER_TYPE_D_DDG_DESC;
    case ConversionType::kNone:
    case ConversionType::kButton:
    case ConversionType::kNTP:
      break;
  }

  NOTREACHED();
}

bool CruxSearchConversionPromotionView::UseDDG() const {
  return (type_ == ConversionType::kDDGBannerTypeC ||
          type_ == ConversionType::kDDGBannerTypeD);
}

bool CruxSearchConversionPromotionView::ShouldDrawGraphic() const {
  if (!UseDDG()) {
    return true;
  }

  return result_view_->GetPopupView()->GetLocationBarViewWidth() > 650;
}

std::optional<int> CruxSearchConversionPromotionView::GetBackgroundGraphic()
    const {
  if (!ShouldDrawGraphic()) {
    return std::nullopt;
  }

  const bool use_dark =
      GetWidget()->GetColorMode() == ui::ColorProviderKey::ColorMode::kDark;
  if (!UseDDG()) {
    return use_dark ? IDR_CRUX_SEARCH_CONVERSION_BANNER_GRAPHIC_DARK
                    : IDR_CRUX_SEARCH_CONVERSION_BANNER_GRAPHIC;
  }

  return use_dark ? IDR_CRUX_SEARCH_CONVERSION_BANNER_GRAPHIC_DDG_DARK
                  : IDR_CRUX_SEARCH_CONVERSION_BANNER_GRAPHIC_DDG;
}

BEGIN_METADATA(CruxSearchConversionPromotionView)
END_METADATA
