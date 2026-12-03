// Helper for draft/ui/popup/history_chart.yaml
// Builds an lv_chart (LVGL 9, enabled via -DLV_USE_CHART=1) with hand-made
// axis labels and fills it from the compact "idx:value;idx:value" strings
// the HA response_template delivers.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>

namespace hist {

static const int NY = 5;  // y-axis labels (top → bottom)
static const int NX = 5;  // x-axis labels (left → right)

// Chart geometry inside the chart box
static const int PAD_L = 72;
static const int PAD_R = 72;
static const int PAD_T = 12;
static const int PAD_B = 34;

struct Range {
  int span;  // seconds shown
  int step;  // seconds per chart point
  int n;     // number of chart points
};
// 0 = 6h (5 min), 1 = 1d (15 min), 2 = 7d (1 h)
static const Range RANGES[3] = {{6 * 3600, 300, 72}, {86400, 900, 96}, {7 * 86400, 3600, 168}};

// LVGL 9 has no lv_obj_set_hidden/_clickable/_scrollable (only add/remove_flag).
inline void set_flag(lv_obj_t *o, lv_obj_flag_t f, bool on) {
  if (on) lv_obj_add_flag(o, f); else lv_obj_remove_flag(o, f);
}
inline void set_hidden(lv_obj_t *o, bool v) { set_flag(o, LV_OBJ_FLAG_HIDDEN, v); }
inline void set_clickable(lv_obj_t *o, bool v) { set_flag(o, LV_OBJ_FLAG_CLICKABLE, v); }
inline void set_scrollable(lv_obj_t *o, bool v) { set_flag(o, LV_OBJ_FLAG_SCROLLABLE, v); }

// Colours come from history_chart.yaml (vars hist_series1_color …) via set_colors();
// the defaults below are only used if set_colors() is never called.
struct Colors {
  uint32_t s1 = 0xFFB547;    // amber
  uint32_t s2 = 0x4FC3F7;    // sky blue
  uint32_t grid = 0x34405E;
  uint32_t axis = 0x9AA4BC;
};
inline Colors &colors() {
  static Colors c;
  return c;
}
inline void set_colors(uint32_t s1, uint32_t s2, uint32_t grid, uint32_t axis) {
  colors() = Colors{s1, s2, grid, axis};
}
inline lv_color_t col1() { return lv_color_hex(colors().s1); }
inline lv_color_t col2() { return lv_color_hex(colors().s2); }
inline lv_color_t col_grid() { return lv_color_hex(colors().grid); }
inline lv_color_t col_axis() { return lv_color_hex(colors().axis); }

struct Ctx {
  lv_obj_t *chart = nullptr;
  lv_chart_series_t *ser[2] = {nullptr, nullptr};
  lv_obj_t *yl[NY] = {};
  lv_obj_t *yr[NY] = {};
  lv_obj_t *xl[NX] = {};
};
inline Ctx &ctx() {
  static Ctx c;
  return c;
}

inline lv_obj_t *make_label(lv_obj_t *parent, const lv_font_t *font, lv_color_t color, int w, lv_text_align_t al) {
  lv_obj_t *l = lv_label_create(parent);
  lv_obj_set_style_text_font(l, font, 0);
  lv_obj_set_style_text_color(l, color, 0);
  lv_obj_set_style_text_align(l, al, 0);
  lv_obj_set_width(l, w);
  lv_label_set_text(l, "");
  return l;
}

// Create chart + axis labels once inside `box` (w x h = its current size in px).
inline void build(lv_obj_t *box, int w, int h, const lv_font_t *font) {
  Ctx &c = ctx();
  if (c.chart != nullptr) return;
  const int cw = w - PAD_L - PAD_R;
  const int ch = h - PAD_T - PAD_B;

  c.chart = lv_chart_create(box);
  lv_obj_set_pos(c.chart, PAD_L, PAD_T);
  lv_obj_set_size(c.chart, cw, ch);
  lv_chart_set_type(c.chart, LV_CHART_TYPE_LINE);
  lv_chart_set_update_mode(c.chart, LV_CHART_UPDATE_MODE_SHIFT);
  lv_chart_set_div_line_count(c.chart, NY, NX);
  lv_obj_set_style_bg_opa(c.chart, LV_OPA_TRANSP, 0);
  lv_obj_set_style_border_width(c.chart, 0, 0);
  lv_obj_set_style_radius(c.chart, 0, 0);
  lv_obj_set_style_pad_all(c.chart, 0, 0);
  lv_obj_set_style_line_color(c.chart, col_grid(), 0);
  lv_obj_set_style_line_width(c.chart, 1, 0);
  lv_obj_set_style_line_width(c.chart, 3, LV_PART_ITEMS);
  lv_obj_set_style_line_rounded(c.chart, true, LV_PART_ITEMS);
  lv_obj_set_style_width(c.chart, 0, LV_PART_INDICATOR);   // no point dots
  lv_obj_set_style_height(c.chart, 0, LV_PART_INDICATOR);
  set_clickable(c.chart, false);
  set_scrollable(c.chart, false);

  const int lh = lv_font_get_line_height(font);
  for (int k = 0; k < NY; k++) {
    int y = PAD_T + ch * k / (NY - 1) - lh / 2;
    c.yl[k] = make_label(box, font, col1(), PAD_L - 8, LV_TEXT_ALIGN_RIGHT);
    lv_obj_set_pos(c.yl[k], 0, y);
    c.yr[k] = make_label(box, font, col2(), PAD_R - 8, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_pos(c.yr[k], w - PAD_R + 8, y);
  }
  const int xw = 110;
  for (int k = 0; k < NX; k++) {
    int x = PAD_L + cw * k / (NX - 1) - xw / 2;
    lv_text_align_t al = LV_TEXT_ALIGN_CENTER;
    if (k == 0) { x = PAD_L; al = LV_TEXT_ALIGN_LEFT; }
    if (k == NX - 1) { x = PAD_L + cw - xw; al = LV_TEXT_ALIGN_RIGHT; }
    c.xl[k] = make_label(box, font, col_axis(), xw, al);
    lv_obj_set_pos(c.xl[k], x, h - PAD_B + 6);
  }
}

// Remove series and blank all labels (shown while loading).
inline void clear() {
  Ctx &c = ctx();
  if (c.chart == nullptr) return;
  for (auto &s : c.ser) {
    if (s != nullptr) lv_chart_remove_series(c.chart, s);
    s = nullptr;
  }
  for (int k = 0; k < NY; k++) {
    lv_label_set_text(c.yl[k], "");
    lv_label_set_text(c.yr[k], "");
  }
  for (int k = 0; k < NX; k++) lv_label_set_text(c.xl[k], "");
  lv_chart_refresh(c.chart);
}

// Parse "i:v;i:v" into n slots (average if several rows hit one slot).
// Returns number of filled slots; mn/mx get the value range.
inline int parse(const std::string &s, int n, std::vector<float> &out, float &mn, float &mx) {
  std::vector<float> sum(n, 0.0f);
  std::vector<int> cnt(n, 0);
  const char *p = s.c_str();
  while (*p) {
    char *end;
    long i = strtol(p, &end, 10);
    if (end == p || *end != ':') break;
    p = end + 1;
    float v = strtof(p, &end);
    if (end == p) break;
    p = end;
    if (i >= 0 && i < n && std::isfinite(v)) {
      sum[i] += v;
      cnt[i]++;
    }
    while (*p == ';' || *p == ' ') p++;
  }
  out.assign(n, NAN);
  int filled = 0;
  for (int i = 0; i < n; i++) {
    if (cnt[i] == 0) continue;
    float v = sum[i] / cnt[i];
    out[i] = v;
    if (filled == 0 || v < mn) mn = v;
    if (filled == 0 || v > mx) mx = v;
    filled++;
  }
  return filled;
}

// Axis range with a bit of headroom; decimals for the labels.
// lo/hi are multiples of a "nice" tick step (1-2-2.5-5 series), so all
// NY labels are round numbers; unused intervals are split above/below.
inline void nice_range(float mn, float mx, float &lo, float &hi, int &dec) {
  static const float MANT[4] = {1.0f, 2.0f, 2.5f, 5.0f};
  const int iv = NY - 1;
  float d = std::max(mx - mn, 0.4f);
  float mag = std::pow(10.0f, std::floor(std::log10(d / iv)));
  for (int e = 0; e < 3; e++, mag *= 10.0f) {
    for (float m : MANT) {
      float step = m * mag;
      float l = std::floor(mn / step + 1e-4f) * step;
      float h = std::ceil(mx / step - 1e-4f) * step;
      int used = std::max(1, (int) std::lround((h - l) / step));
      if (used > iv) continue;
      lo = l - ((iv - used) / 2) * step;   // odd spare interval goes on top
      hi = lo + iv * step;
      if (std::fabs(step - std::round(step)) < 1e-3f) dec = 0;
      else if (std::fabs(step * 10.0f - std::round(step * 10.0f)) < 1e-2f) dec = 1;
      else dec = 2;
      return;
    }
  }
  lo = mn;
  hi = mx;
  dec = 1;
}

inline void axis_labels(lv_obj_t **lbl, float lo, float hi, int dec) {
  char buf[16];
  for (int k = 0; k < NY; k++) {
    float v = hi - (hi - lo) * k / (NY - 1);
    snprintf(buf, sizeof(buf), "%.*f", dec, v);
    lv_label_set_text(lbl[k], buf);
  }
}

inline void time_labels(int range) {
  static const char *WD[7] = {"So", "Mo", "Di", "Mi", "Do", "Fr", "Sa"};
  Ctx &c = ctx();
  const Range &r = RANGES[range];
  time_t now = ::time(nullptr);
  char buf[24];
  for (int k = 0; k < NX; k++) {
    time_t t = now - r.span + (time_t) r.span * k / (NX - 1);
    struct tm tm;
    localtime_r(&t, &tm);
    if (k == NX - 1) {
      snprintf(buf, sizeof(buf), "jetzt");
    } else if (range == 2) {
      snprintf(buf, sizeof(buf), "%s %d.%d.", WD[tm.tm_wday], tm.tm_mday, tm.tm_mon + 1);
    } else {
      strftime(buf, sizeof(buf), "%H:%M", &tm);
    }
    lv_label_set_text(c.xl[k], buf);
  }
}

inline void legend(lv_obj_t *lbl, const std::string &name, const std::string &unit, bool has, float mn, float mx,
                   float last) {
  if (lbl == nullptr) return;
  if (name.empty()) {
    set_hidden(lbl, true);
    return;
  }
  set_hidden(lbl, false);
  char buf[160];
  if (has) {
    snprintf(buf, sizeof(buf), "%s   %.1f %s   (%.1f \xE2\x80\x93 %.1f)", name.c_str(), last, unit.c_str(), mn, mx);
  } else {
    snprintf(buf, sizeof(buf), "%s   keine Daten", name.c_str());
  }
  lv_label_set_text(lbl, buf);
}

// Fill chart. Returns true if any series has data.
inline bool show(int range, const std::string &a, const std::string &b, bool two, const std::string &n1,
                 const std::string &u1, const std::string &n2, const std::string &u2, lv_obj_t *leg1,
                 lv_obj_t *leg2) {
  Ctx &c = ctx();
  if (c.chart == nullptr) return false;
  if (range < 0 || range > 2) range = 0;
  clear();
  const int n = RANGES[range].n;
  lv_chart_set_point_count(c.chart, n);

  std::vector<float> v1, v2;
  float mn1 = 0, mx1 = 0, mn2 = 0, mx2 = 0;
  int f1 = parse(a, n, v1, mn1, mx1);
  int f2 = two ? parse(b, n, v2, mn2, mx2) : 0;
  const bool same_axis = two && (u1 == u2);

  auto last_of = [](const std::vector<float> &v) {
    for (int i = (int) v.size() - 1; i >= 0; i--)
      if (!std::isnan(v[i])) return v[i];
    return NAN;
  };

  float lo1, hi1, lo2, hi2;
  int dec1, dec2;
  if (same_axis && f1 > 0 && f2 > 0) {
    nice_range(std::min(mn1, mn2), std::max(mx1, mx2), lo1, hi1, dec1);
  } else if (f1 > 0) {
    nice_range(mn1, mx1, lo1, hi1, dec1);
  } else if (same_axis && f2 > 0) {
    nice_range(mn2, mx2, lo1, hi1, dec1);
  } else {
    lo1 = 0; hi1 = 1; dec1 = 0;
  }
  if (f2 > 0) nice_range(mn2, mx2, lo2, hi2, dec2);
  else { lo2 = 0; hi2 = 1; dec2 = 0; }

  lv_chart_set_axis_range(c.chart, LV_CHART_AXIS_PRIMARY_Y, (int32_t) std::lround(lo1 * 10),
                          (int32_t) std::lround(hi1 * 10));
  if (!same_axis)
    lv_chart_set_axis_range(c.chart, LV_CHART_AXIS_SECONDARY_Y, (int32_t) std::lround(lo2 * 10),
                            (int32_t) std::lround(hi2 * 10));

  auto fill = [&](int idx, const std::vector<float> &v, lv_color_t col, lv_chart_axis_t ax) {
    lv_chart_series_t *s = lv_chart_add_series(c.chart, col, ax);
    c.ser[idx] = s;
    for (int i = 0; i < n; i++) {
      int32_t y = std::isnan(v[i]) ? LV_CHART_POINT_NONE : (int32_t) std::lround(v[i] * 10);
      lv_chart_set_series_value_by_id(c.chart, s, i, y);
    }
  };
  if (f1 > 0) fill(0, v1, col1(), LV_CHART_AXIS_PRIMARY_Y);
  if (f2 > 0) fill(1, v2, col2(), same_axis ? LV_CHART_AXIS_PRIMARY_Y : LV_CHART_AXIS_SECONDARY_Y);

  if (f1 > 0 || (same_axis && f2 > 0)) axis_labels(c.yl, lo1, hi1, dec1);
  if (f2 > 0 && !same_axis) axis_labels(c.yr, lo2, hi2, dec2);
  // shared axis: left labels in neutral colour, otherwise series colour
  for (int k = 0; k < NY; k++)
    lv_obj_set_style_text_color(c.yl[k], same_axis ? col_axis() : col1(), 0);

  time_labels(range);
  legend(leg1, n1, u1, f1 > 0, mn1, mx1, f1 > 0 ? last_of(v1) : 0);
  legend(leg2, two ? n2 : std::string(), u2, f2 > 0, mn2, mx2, f2 > 0 ? last_of(v2) : 0);
  lv_chart_refresh(c.chart);
  return f1 > 0 || f2 > 0;
}

}  // namespace hist
