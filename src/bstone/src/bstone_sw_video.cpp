/*
BStone: Unofficial source port of Blake Stone: Aliens of Gold and Blake Stone: Planet Strike
Copyright (c) 1992-2013 Apogee Entertainment, LLC
Copyright (c) 2013-2024 Boris I. Bendovsky (bibendovsky@hotmail.com) and Contributors
SPDX-License-Identifier: GPL-2.0-or-later
*/

// Software accelerated video (SW).

#include <cmath>
#include <algorithm>
#include <span>
#include <utility>

#include "3d_def.h"
#include "id_in.h"
#include "id_vh.h"
#include "id_vl.h"

#include "bstone_assert.h"
#include "bstone_exception.h"
#include "bstone_logger.h"
#include "bstone_sw_video.h"
#include "bstone_video.h"
#include "bstone_video_cvars.h"

#include "bstone_r3r_utils.h"

#include "bstone_sys_video_mgr.h"
#include "bstone_sys_window_mgr.h"

namespace bstone {

namespace {

class SwVideo final : public Video
{
public:
	SwVideo(sys::VideoMgr& video_mgr, sys::WindowMgr& window_mgr);

	~SwVideo() override;

	bool is_hardware() const override;
	std::string_view get_renderer_name() override;
	void clear_vga_buffer() override;
	void take_screenshot() override;
	void vsync_present() override;
	void present() override;

	void get_palette(int offset, int count, std::uint8_t* vga_palette) const override;
	void fill_palette(int r, int g, int b) override;
	void set_palette(int offset, int count, const std::uint8_t* vga_palette) override;

	void apply_widescreen() override;
	void apply_window_mode() override;
	void handle_window_size_changed(int width, int height) override;
	void apply_filler_color_index() override;

	void fade_out(int start, int end, int red, int green, int blue, int steps) override;
	void fade_in(int start, int end, const std::uint8_t* palette, int steps) override;

<<<<<<< ours
	void apply_brightness() override;
	void apply_contrast() override;
	void apply_saturation() override;
=======
	void present_fullscreen_rgba(
		const bstone::Rgba8* src, int width, int height, int fade_ticks) override;
	void fade_out_fullscreen(int fade_ticks) override;
	void set_linc_layer(int layer, const bstone::Rgba8* src, int width, int height) override;
	void set_linc_true_palette(const std::uint8_t* vga_palette) override;
>>>>>>> theirs

	// HW
	//

	const Rgba8Palette& get_default_palette() const override;

	void enable_fizzle_fx(bool is_enabled) override;
	void enable_fizzle_fx_fading(bool is_fading) override;
	void set_fizzle_fx_color_index(int color_index) override;
	void set_fizzle_fx_ratio(float ratio) override;

	void clear_wall_render_list() override;
	void add_wall_render_item(int tile_x, int tile_y) override;

	void clear_pushwall_render_list() override;
	void add_pushwall_render_item(int tile_x, int tile_y) override;

	void clear_door_render_list() override;
	void add_door_render_item(int tile_x, int tile_y) override;

	void clear_static_render_list() override;
	void add_static_render_item(int bs_static_index) override;

	void clear_actor_render_list() override;
	void add_actor_render_item(int bs_actor_index) override;

	void on_load_level() override;
	void on_update_wall_switch(int x, int y) override;
	void on_move_pushwall() override;
	void on_step_pushwall(int old_x, int old_y) override;
	void on_pushwall_to_wall(int old_x, int old_y, int new_x, int new_y) override;
	void on_move_door(int door_index) override;
	void on_update_door_lock(int bs_door_index) override;
	void on_remove_static(const statobj_t& bs_static) override;
	void on_remove_actor(const objtype& bs_actor) override;

	void apply_vsync() override;
	void apply_msaa() override;
	void apply_texture_upscale() override;
	void apply_external_textures() override;
	void update_samplers() override;

	const R3rDeviceFeatures& get_device_features() const override;

	//
	// HW

private:
	static const sys::Color opaque_black;

private:
	void initialize_video();
	void copy_texture_to_rendering_target(
		sys::Texture& texture,
		const sys::FRect* src_rect,
		const sys::FRect* dst_rect);
	void enable_texture_blending(sys::Texture& texture, bool is_enable);
	void fill_rects(std::span<const sys::FRect> rects);
	void initialize_vga_buffer();
	void create_window();
	void initialize_renderer();
	void create_screen_texture();
	void create_ui_texture();
	void uninitialize_textures();
	void initialize_textures();
	void initialize_palette();
<<<<<<< ours
	void calculate_dimensions(int window_width, int window_height);
	void apply_window_size(sys::WindowSize window_size);
	void uninitialize_vga_buffer();
	static std::uint32_t convert_vga_color_to_u32(const VgaColor& vga_color);
	void update_should_adjust_color();
	void update_palette_range_from_vga(int offset, int count);
	std::uint32_t adjust_color_u32(std::uint32_t color_u32) const;
	void update_palette_entry_from_vga(int entry_index);
	void update_palette_from_vga();
	void initialize_brightness_contrast_saturation();
=======
	void calculate_dimensions();
	void uninitialize_vga_buffer() noexcept;
	void update_palette_from_vga(int offset, int count);
	void upload_rgba8(sys::Texture& texture, const bstone::Rgba8* src, int width, int height);
	void fade_fullscreen(int fade_ticks, bool fade_in);
>>>>>>> theirs

private:
	sys::WindowMgr& window_mgr_;
	sys::WindowUPtr window_{};
	sys::RendererUPtr renderer_{};
	std::string renderer_name_buffer_{};
	std::string_view renderer_name_{};
	sys::TextureUPtr screen_texture_{};
	sys::TextureUPtr ui_texture_{};
	sys::TextureUPtr fullscreen_texture_{};
	VgaBuffer sw_vga_buffer_{};
	VgaPalette vga_palette_{};
	SdlPalette palette_{};
	sys::FRect ui_src_rect_{};
	sys::FRect ui_4x3_dst_rect_{};
	sys::FRect ui_wide_dst_rect_{};
	sys::FRect ui_top_src_rect_{};
	sys::FRect ui_4x3_top_dst_rect_{};
	sys::FRect ui_wide_top_dst_rect_{};
	sys::FRect ui_middle_src_rect_{};
	sys::FRect ui_4x3_middle_dst_rect_{};
	sys::FRect ui_wide_middle_dst_rect_{};
	sys::FRect ui_bottom_src_rect_{};
	sys::FRect ui_4x3_bottom_dst_rect_{};
	sys::FRect ui_wide_bottom_dst_rect_{};
	std::array<sys::FRect, 2> filler_ui_rects_{};
	std::array<sys::FRect, 4> filler_hud_rects_{};
	sys::FRect screen_dst_rect_{};
	sys::Color filler_color_{};
<<<<<<< ours
	float brightness_factor_ = 1.0F;
	float contrast_factor_ = 1.0F;
	float saturation_factor_ = 1.0F;
	bool should_adjust_color_{};
=======
	// tvOS LINC bezel: a full-screen RGBA background image + the screen-cutout
	// rectangle the UI (menu / high-scores / credits) is letterboxed into.
	std::array<sys::TextureUPtr, vid_linc_layer_count> linc_layers_{}; // tvOS: bezel skins + lights
	sys::TextureUPtr ui_2nd_texture_{}; // tvOS: the second-screen image
	SdlPalette linc_true_palette_{};    // tvOS: original (non-rust) palette for the 2nd screen
	sys::Rectangle ui_linc_dst_rect_{};
	sys::Rectangle ui_linc_2nd_dst_rect_{};
	int linc_blink_{}; // tvOS: context-light pulse counter
>>>>>>> theirs


	// HW
	//

	Rgba8Palette default_palette_{};
	R3rDeviceFeatures device_features_{};

	//
	// HW
};

// ==========================================================================

constexpr sys::Color SwVideo::opaque_black = sys::Color{
	.r = 0,
	.g = 0,
	.b = 0,
	.a = 0xFF,
};

SwVideo::SwVideo([[maybe_unused]] sys::VideoMgr& video_mgr, sys::WindowMgr& window_mgr)
try
	:
	window_mgr_{window_mgr}
{
	initialize_video();
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

SwVideo::~SwVideo()
{
	uninitialize_vga_buffer();
}

bool SwVideo::is_hardware() const
{
	return false;
}

std::string_view SwVideo::get_renderer_name()
{
	return renderer_name_;
}

void SwVideo::clear_vga_buffer()
{
	std::fill(sw_vga_buffer_.begin(), sw_vga_buffer_.end(), VgaBuffer::value_type{});
}

void SwVideo::apply_widescreen()
try {
	screen_texture_ = nullptr;

	uninitialize_vga_buffer();
	calculate_dimensions(vid_layout_.window_width, vid_layout_.window_height);
	initialize_vga_buffer();
	create_screen_texture();
	renderer_->set_viewport();
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::take_screenshot()
try {
	// The renderer knows how big the rendered image really is; the video mode
	// cvars do not, because the window manager is free to hand out a drawable
	// of some other size.
	const sys::RendererOutputSize output_size = renderer_->get_output_size();
	const auto width = output_size.width;
	const auto height = output_size.height;

	auto src_pixels_rgb_888 = std::make_unique<std::uint8_t[]>(
		static_cast<std::size_t>(3) * width * height);

	renderer_->read_pixels(sys::PixelFormat::r8g8b8, width, height, src_pixels_rgb_888.get());

	vid_schedule_save_screenshot_task(
		width,
		height,
		std::move(src_pixels_rgb_888),
		false);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::vsync_present()
try {
	// Clear all
	//
	renderer_->set_draw_color(opaque_black);
	renderer_->clear();

	// Present
	//
	renderer_->present();
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::present()
try {
	// HUD+3D stuff
	//
	if (vid_is_hud)
	{
		const auto texture_lock = screen_texture_->make_lock();

		const auto& src_pixels = sw_vga_buffer_;
		const auto src_pitch = vga_width;

		const auto dst_pixels = texture_lock->get_pixels<std::uint32_t*>();
		const auto dst_bytes_pitch = texture_lock->get_pitch();
		const auto dst_pitch = dst_bytes_pitch / 4;

		auto src_line_offset = 0;
		auto dst_line_offset = 0;

		for (auto y = decltype(vga_height){}; y < vga_height; ++y)
		{
			const auto src_line = &src_pixels[src_line_offset];
			auto dst_line = &dst_pixels[dst_line_offset];

			for (auto x = decltype(vga_width){}; x < vga_width; ++x)
			{
				dst_line[x] = palette_[src_line[x]];
			}

			src_line_offset += src_pitch;
			dst_line_offset += dst_pitch;
		}
	}

	// 2D stuff
	//
	{
		const auto texture_lock = ui_texture_->make_lock();

		const auto dst_pixels = texture_lock->get_pixels<std::uint32_t*>();
		const auto dst_bytes_pitch = texture_lock->get_pitch();
		const auto dst_pitch = dst_bytes_pitch / 4;

		auto src_line_offset = 0;
		auto dst_line_offset = 0;

		const auto alpha_0_mask = 0x00FFFFFFU;

		for (auto y = decltype(vga_ref_height){}; y < vga_ref_height; ++y)
		{
			auto dst_line = &dst_pixels[dst_line_offset];

			for (auto x = decltype(vga_ref_width){}; x < vga_ref_width; ++x)
			{
				const auto src_offset = src_line_offset + x;
				const auto src_index = vid_ui_buffer_[src_offset];
				auto dst_color = palette_[src_index];

				if (vid_is_hud || vid_tvos_linc)
				{
					if (!vid_mask_buffer_[src_offset])
					{
						dst_color &= alpha_0_mask;
					}
				}

				// tvOS LINC: the menu's opaque panel-background index is drawn
				// transparent so only text / cursor / selection box show over
				// the bezel art.
				if (vid_tvos_linc && src_index == vid_linc_bg_index)
				{
					dst_color &= alpha_0_mask;
				}

				dst_line[x] = dst_color;
			}

			src_line_offset += vga_ref_width;
			dst_line_offset += dst_pitch;
		}
	}

	// Clear all
	//
	renderer_->set_draw_color(opaque_black);
	renderer_->clear();

	// tvOS: draw the single static LINC bezel underneath the UI. Both screens (the
	// main text screen + the smaller second screen) are part of the bezel art; the
	// second screen shows the new-mission image when there is one, else its own black.
	//
	if (vid_tvos_linc)
	{
		auto& bezel = linc_layers_[vid_linc_bezel];

		if (bezel != nullptr)
		{
			bezel->set_blend_mode(sys::TextureBlendMode::none);
			copy_texture_to_rendering_target(*bezel, nullptr, nullptr);
		}
	}

	// Copy HUD+3D stuff
	//
	if (vid_is_hud)
	{
		copy_texture_to_rendering_target(*screen_texture_, nullptr, &screen_dst_rect_);
	}

	// Copy 2D stuff
	//
	if (vid_is_hud || vid_tvos_linc)
	{
		enable_texture_blending(*ui_texture_, true);
	}

	const auto is_stretched = vid_cfg_is_ui_stretched();
	const auto is_widescreen = vid_cfg_is_widescreen();

	const auto is_top_wide = is_stretched;
	const auto is_middle_wide = (vid_is_hud && is_widescreen) || (!vid_is_hud && is_stretched);
	const auto is_bottom_wide = is_stretched;

	if (vid_tvos_linc)
	{
		// tvOS: letterbox the entire UI into the LINC screen cutout.
		copy_texture_to_rendering_target(*ui_texture_, nullptr, &ui_linc_dst_rect_);
	}
	else if (is_top_wide && is_middle_wide && is_bottom_wide)
	{
		copy_texture_to_rendering_target(*ui_texture_, nullptr, &ui_wide_dst_rect_);
	}
	else if (!is_top_wide && !is_middle_wide && !is_bottom_wide)
	{
		copy_texture_to_rendering_target(*ui_texture_, nullptr, &ui_4x3_dst_rect_);
	}
	else
	{
		const auto& dst_top_rect = is_top_wide ? ui_wide_top_dst_rect_ : ui_4x3_top_dst_rect_;
		const auto& dst_middle_rect = is_middle_wide ? ui_wide_middle_dst_rect_ : ui_4x3_middle_dst_rect_;
		const auto& dst_bottom_rect = is_bottom_wide ? ui_wide_bottom_dst_rect_ : ui_4x3_bottom_dst_rect_;

		copy_texture_to_rendering_target(*ui_texture_, &ui_top_src_rect_, &dst_top_rect);
		copy_texture_to_rendering_target(*ui_texture_, &ui_middle_src_rect_, &dst_middle_rect);
		copy_texture_to_rendering_target(*ui_texture_, &ui_bottom_src_rect_, &dst_bottom_rect);
	}

	if (vid_is_hud || vid_tvos_linc)
	{
		enable_texture_blending(*ui_texture_, false);
	}

	// tvOS: the second-screen image (the new-mission flow redirects its episode /
	// difficulty / target-base graphic into vid_linc_2nd_buffer_), drawn into the
	// bezel's revealed second screen.
	if (vid_tvos_linc && vid_linc_second_active && vid_linc_2nd_w > 0 && vid_linc_2nd_h > 0)
	{
		if (ui_2nd_texture_ == nullptr)
		{
			auto p = sys::TextureInitParam{};
			p.pixel_format = sys::PixelFormat::b8g8r8a8;
			p.access = sys::TextureAccess::streaming;
			p.width = vga_ref_width;
			p.height = vga_ref_height;
			ui_2nd_texture_ = renderer_->make_texture(p);
		}

		// A routed pic larger than the 320x200 second-screen buffer/texture is only
		// possible with modified data; clamp so the copy can't read past the buffer
		// or write past the texture.
		const auto linc_2nd_w = vid_linc_2nd_w < vga_ref_width ? vid_linc_2nd_w : vga_ref_width;
		const auto linc_2nd_h = vid_linc_2nd_h < vga_ref_height ? vid_linc_2nd_h : vga_ref_height;

		{
			const auto lock = ui_2nd_texture_->make_lock();
			const auto dst = lock->get_pixels<std::uint32_t*>();
			const auto pitch = lock->get_pitch() / 4;

			// Render through the LIVE palette (palette_) so palette-cycled lights on
			// the briefing target base actually blink (CycleColors cycles 0xF0-0xFE).
			// Only the rust-remapped menu ramp (0x50-0x5F) is pinned to its true
			// colours, so the images themselves are never rust-tinted.
			for (auto y = 0; y < linc_2nd_h; ++y)
			{
				auto line = &dst[y * pitch];
				const auto src = y * vga_ref_width;

				for (auto x = 0; x < linc_2nd_w; ++x)
				{
					const auto idx = vid_linc_2nd_buffer_[src + x];
					const auto color = (idx >= 0x50 && idx <= 0x5F)
						? linc_true_palette_[idx]
						: palette_[idx];
					line[x] = color | 0xFF000000U;
				}
			}
		}

		// Blow the image's bounds up to fill the whole second screen.
		const auto src_rect = sys::Rectangle{0, 0, linc_2nd_w, linc_2nd_h};
		ui_2nd_texture_->set_blend_mode(sys::TextureBlendMode::none);
		copy_texture_to_rendering_target(*ui_2nd_texture_, &src_rect, &ui_linc_2nd_dst_rect_);
	}

	// tvOS: a context light glows over the bezel — red during a briefing, amber on
	// the in-game pause menu, green on the front-end. All three share the same
	// subtle breathing pulse. Each light is its own overlay (transparent except
	// the lit light).
	if (vid_tvos_linc)
	{
		// Subtle breathing pulse, shared by every context light: ease alpha
		// 0 -> full -> 0 (smoothstep).
		linc_blink_ += 1;
		const auto period = 160; // frames per full cycle (~2.3 s); larger = slower
		const auto half = period / 2;
		const auto t = linc_blink_ % period;
		const auto tri = static_cast<double>(t < half ? t : (period - t)) / half;
		const auto eased = tri * tri * (3.0 - (2.0 * tri));
		const auto alpha = static_cast<std::uint8_t>(eased * 255.0);

		auto light_index = vid_linc_light_green;

		if (vid_linc_briefing)
		{
			light_index = vid_linc_light_red;
		}
		else if (vid_linc_ingame)
		{
			light_index = vid_linc_light_amber;
		}

		auto& light = linc_layers_[light_index];

		if (light != nullptr)
		{
			light->set_blend_mode(sys::TextureBlendMode::blend);
			light->set_alpha_mod(alpha);
			copy_texture_to_rendering_target(*light, nullptr, nullptr);
		}
	}

	// Use filler if necessary (the tvOS LINC bezel already covers the screen).
	//
	if (!vid_cfg_is_ui_stretched() && !vid_tvos_linc)
	{
		const auto is_hud = vid_is_hud;

		auto fill_color = opaque_black;

		if (!vid_is_movie)
		{
			fill_color = filler_color_;
		}

		renderer_->set_draw_color(fill_color);

		if (is_hud)
		{
			fill_rects(std::span(filler_hud_rects_.data(), static_cast<std::intptr_t>(filler_hud_rects_.size())));
		}
		else
		{
			fill_rects(std::span(filler_ui_rects_.data(), static_cast<std::intptr_t>(filler_ui_rects_.size())));
		}
	}

	if (vid_is_take_screenshot_scheduled)
	{
		vid_take_screenshot();
	}

	// Present
	//
	renderer_->present();
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::get_palette(int offset, int count, std::uint8_t* vga_palette) const
try {
	BSTONE_ASSERT(offset >= 0);
	BSTONE_ASSERT(count >= 0);
	BSTONE_ASSERT((offset + count) <= 256);
	BSTONE_ASSERT(vga_palette);

	auto& dst_vga_palette = *reinterpret_cast<VgaPalette*>(vga_palette);

	std::copy_n(
		vga_palette_.cbegin() + offset,
		count,
		dst_vga_palette.begin()
	);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::fill_palette(int r, int g, int b)
{
	for (auto& vga_color : vga_palette_)
	{
		vga_color[0] = static_cast<std::uint8_t>(r);
		vga_color[1] = static_cast<std::uint8_t>(g);
		vga_color[2] = static_cast<std::uint8_t>(b);
	}

	update_palette_range_from_vga(0, 256);
}

void SwVideo::set_palette(int offset, int count, const std::uint8_t* vga_palette)
try {
	BSTONE_ASSERT(offset >= 0);
	BSTONE_ASSERT(count >= 0);
	BSTONE_ASSERT((offset + count) <= 256);
	BSTONE_ASSERT(vga_palette);

	const auto& src_vga_palette = *reinterpret_cast<const VgaPalette*>(vga_palette);

	std::copy_n(
		src_vga_palette.cbegin(),
		count,
		vga_palette_.begin() + offset);

	update_palette_range_from_vga(offset, count);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::apply_window_mode()
try {
	const R3rUtilsSetWindowModeParam param{
		.is_positioned = vid_cfg_is_positioned(),
		.position = sys::WindowPosition{
			.x = sys::WindowOffset{vid_cfg_get_x()},
			.y = sys::WindowOffset{vid_cfg_get_y()},
		},
		.fullscreen_mode = R3rUtils::get_fullscreen_mode_from_cvar(),
		.display_mode = sys::DisplayMode{
			.width = vid_cfg_get_width(),
			.height = vid_cfg_get_height(),
			.refresh_rate = static_cast<float>(vid_cfg_get_refresh_rate()),
		},
	};
	sys::Window& window = *window_;
	const sys::WindowSize window_size = R3rUtils::set_window_mode(window, param);
	apply_window_size(window_size);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::apply_window_size(sys::WindowSize window_size)
try {
	calculate_dimensions(window_size.width, window_size.height);
	vid_initialize_vanilla_raycaster();
	vid_initialize_common();
	uninitialize_textures();
	initialize_textures();
	initialize_vga_buffer();
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::handle_window_size_changed(int width, int height)
try {
	if (width == vid_layout_.window_width && height == vid_layout_.window_height)
	{
		return;
	}
	apply_window_size(sys::WindowSize{.width = width, .height = height});
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::apply_filler_color_index()
try {
	filler_color_.r = static_cast<std::uint8_t>((255 * vgapal[(vid_cfg_get_filler_color_index() * 3) + 0]) / 63);
	filler_color_.g = static_cast<std::uint8_t>((255 * vgapal[(vid_cfg_get_filler_color_index() * 3) + 1]) / 63);
	filler_color_.b = static_cast<std::uint8_t>((255 * vgapal[(vid_cfg_get_filler_color_index() * 3) + 2]) / 63);
	filler_color_.a = 0xFF;
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::fade_out(int start, int end, int red, int green, int blue, int steps)
try {
	if (!gp_no_fade_in_or_out())
	{
		auto palette1 = VgaPalette{};
		auto palette2 = VgaPalette{};

		get_palette(0, 256, &palette1[0][0]);

		std::copy_n(&palette1[0][0], 768, &palette2[0][0]);

		//
		// fade through intermediate frames
		//
		for (int i = 0; i < steps; ++i)
		{
			auto origptr = &palette1[start][0];
			auto newptr = &palette2[start][0];

			for (int j = start; j <= end; ++j)
			{
				auto orig = *origptr++;
				auto delta = red - orig;
				*newptr++ = static_cast<std::uint8_t>(orig + ((delta * i) / steps));

				orig = *origptr++;
				delta = green - orig;
				*newptr++ = static_cast<std::uint8_t>(orig + ((delta * i) / steps));

				orig = *origptr++;
				delta = blue - orig;
				*newptr++ = static_cast<std::uint8_t>(orig + ((delta * i) / steps));
			}

			set_palette(0, 256, &palette2[0][0]);

			present();

			if (!vid_has_vsync)
			{
				VL_WaitVBL(1);
			}
		}
	}

	//
	// final color
	//
	fill_palette(red, green, blue);

	present();

	if (!vid_has_vsync)
	{
		VL_WaitVBL(1);
	}

	screenfaded = true;
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::fade_in(int start, int end, const std::uint8_t* palette, int steps)
try {
	if (!gp_no_fade_in_or_out())
	{
		auto palette1 = VgaPalette{};
		auto palette2 = VgaPalette{};

		VL_GetPalette(0, 256, &palette1[0][0]);

		palette2 = palette1;

		const auto& src_palette = *reinterpret_cast<const VgaPalette*>(palette);

		//
		// fade through intermediate frames
		//
		for (auto i = 0; i < steps; ++i)
		{
			for (auto j = start; j <= end; ++j)
			{
				for (auto k = 0; k < 3; ++k)
				{
					const auto delta = src_palette[j][k] - palette1[j][k];

					palette2[j][k] = static_cast<std::uint8_t>(palette1[j][k] + ((delta * i) / steps));
				}
			}

			VL_SetPalette(0, 256, &palette2[0][0]);

			present();

			if (!vid_has_vsync)
			{
				VL_WaitVBL(1);
			}
		}
	}

	//
	// final color
	//
	VL_SetPalette(0, 256, palette);

	present();

	if (!vid_has_vsync)
	{
		VL_WaitVBL(1);
	}

	screenfaded = false;
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

<<<<<<< ours
void SwVideo::apply_brightness()
{
	brightness_factor_ = vid_cfg_get_brightness();
	update_should_adjust_color();
	update_palette_from_vga();
}

void SwVideo::apply_contrast()
{
	contrast_factor_ = vid_cfg_get_contrast();
	update_should_adjust_color();
	update_palette_from_vga();
}

void SwVideo::apply_saturation()
{
	saturation_factor_ = vid_cfg_get_saturation();
	update_should_adjust_color();
	update_palette_from_vga();
}

=======
void SwVideo::set_linc_true_palette(const std::uint8_t* vga_palette)
try {
	if (vga_palette == nullptr)
	{
		return;
	}

	for (auto i = 0; i < 256; ++i)
	{
		const auto r = (255 * vga_palette[(i * 3) + 0]) / 63;
		const auto g = (255 * vga_palette[(i * 3) + 1]) / 63;
		const auto b = (255 * vga_palette[(i * 3) + 2]) / 63;

		linc_true_palette_[i] =
			0xFF000000U |
			(static_cast<std::uint32_t>(r) << 16) |
			(static_cast<std::uint32_t>(g) << 8) |
			static_cast<std::uint32_t>(b);
	}
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::upload_rgba8(sys::Texture& texture, const bstone::Rgba8* src, int width, int height)
{
	const auto texture_lock = texture.make_lock();
	const auto dst_pixels = texture_lock->get_pixels<std::uint32_t*>();
	const auto dst_pitch = texture_lock->get_pitch() / 4;

	// RGBA8 -> BGRA32 word (a<<24)|(r<<16)|(g<<8)|b, matching PixelFormat::b8g8r8a8.
	for (auto y = 0; y < height; ++y)
	{
		auto dst_line = &dst_pixels[y * dst_pitch];
		const auto src_line = &src[y * width];

		for (auto x = 0; x < width; ++x)
		{
			const auto& p = src_line[x];

			dst_line[x] =
				(static_cast<std::uint32_t>(p.a_) << 24) |
				(static_cast<std::uint32_t>(p.r_) << 16) |
				(static_cast<std::uint32_t>(p.g_) << 8) |
				static_cast<std::uint32_t>(p.b_);
		}
	}
}

void SwVideo::fade_fullscreen(int fade_ticks, bool fade_in)
{
	const auto steps = (fade_ticks > 0 && !gp_no_fade_in_or_out()) ? fade_ticks : 0;

	fullscreen_texture_->set_blend_mode(sys::TextureBlendMode::blend);

	// Per-step alpha ramp between black and the image (palette fades don't apply to
	// the RGBA splash/bezel textures).
	for (auto i = 0; i <= steps; ++i)
	{
		const auto ramp = (steps == 0) ? 255 : (255 * i) / steps;
		const auto alpha = static_cast<std::uint8_t>(fade_in ? ramp : (255 - ramp));

		fullscreen_texture_->set_alpha_mod(alpha);
		renderer_->set_draw_color(opaque_black);
		renderer_->clear();
		fullscreen_texture_->copy(nullptr, nullptr);
		renderer_->present();

		if (steps != 0 && i != steps && !vid_has_vsync)
		{
			VL_WaitVBL(1);
		}
	}
}

void SwVideo::set_linc_layer(int layer, const bstone::Rgba8* src, int width, int height)
try {
	if (layer < 0 || layer >= vid_linc_layer_count ||
		src == nullptr || width <= 0 || height <= 0)
	{
		return;
	}

	auto texture_param = sys::TextureInitParam{};
	texture_param.pixel_format = sys::PixelFormat::b8g8r8a8;
	texture_param.access = sys::TextureAccess::streaming;
	texture_param.width = width;
	texture_param.height = height;

	auto& texture = linc_layers_[layer];
	texture = nullptr;
	texture = renderer_->make_texture(texture_param);

	upload_rgba8(*texture, src, width, height);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::present_fullscreen_rgba(
	const bstone::Rgba8* src, int width, int height, int fade_ticks)
try {
	if (src == nullptr || width <= 0 || height <= 0)
	{
		return;
	}

	// (Re)create a streaming BGRA texture sized to the source image. The texture
	// need not match the VGA buffer; copy(nullptr, nullptr) scales it across the
	// whole native render target.
	auto texture_param = sys::TextureInitParam{};
	texture_param.pixel_format = sys::PixelFormat::b8g8r8a8;
	texture_param.access = sys::TextureAccess::streaming;
	texture_param.width = width;
	texture_param.height = height;

	// Release any previous splash texture before allocating the new one (the
	// texture pool has a small fixed capacity).
	fullscreen_texture_ = nullptr;
	fullscreen_texture_ = renderer_->make_texture(texture_param);

	upload_rgba8(*fullscreen_texture_, src, width, height);

	// Fade in from black (0 -> full alpha).
	fade_fullscreen(fade_ticks, true);

	screenfaded = false;
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::fade_out_fullscreen(int fade_ticks)
try {
	// Fade out to black (full -> 0 alpha).
	if (fullscreen_texture_)
	{
		fade_fullscreen(fade_ticks, false);
	}

	// Leave the screen cleared to black for the next page's fade-in.
	renderer_->set_draw_color(opaque_black);
	renderer_->clear();
	renderer_->present();

	screenfaded = true;
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

>>>>>>> theirs
// HW
//

const Rgba8Palette& SwVideo::get_default_palette() const
{
	return default_palette_;
}

void SwVideo::enable_fizzle_fx(bool) {}

void SwVideo::enable_fizzle_fx_fading(bool) {}

void SwVideo::set_fizzle_fx_color_index(int) {}

void SwVideo::set_fizzle_fx_ratio(float) {}

void SwVideo::clear_wall_render_list() {}

void SwVideo::add_wall_render_item(int, int) {}

void SwVideo::clear_pushwall_render_list() {}

void SwVideo::add_pushwall_render_item(int, int) {}

void SwVideo::clear_door_render_list() {}

void SwVideo::add_door_render_item(int, int) {}

void SwVideo::clear_static_render_list() {}

void SwVideo::add_static_render_item(int) {}

void SwVideo::clear_actor_render_list() {}

void SwVideo::add_actor_render_item(int) {}

void SwVideo::on_load_level() {}

void SwVideo::on_update_wall_switch(int, int) {}

void SwVideo::on_move_pushwall() {}

void SwVideo::on_step_pushwall(int, int) {}

void SwVideo::on_pushwall_to_wall(int, int, int, int) {}

void SwVideo::on_move_door(int) {}

void SwVideo::on_update_door_lock(int) {}

void SwVideo::on_remove_static(const statobj_t&) {}

void SwVideo::on_remove_actor(const objtype&) {}

void SwVideo::apply_vsync() {}

void SwVideo::apply_msaa() {}

void SwVideo::apply_texture_upscale() {}

void SwVideo::apply_external_textures() {}

void SwVideo::update_samplers() {}

const R3rDeviceFeatures& SwVideo::get_device_features() const
{
	return device_features_;
}

//
// HW

void SwVideo::initialize_video()
try {
	vid_initialize_common();
	calculate_dimensions(vid_cfg_get_width(), vid_cfg_get_height());

	vid_initialize_vanilla_raycaster();

	create_window();
	initialize_renderer();
	apply_window_mode();
	initialize_textures();
	initialize_palette();
	initialize_vga_buffer();
	vid_initialize_ui_buffer();
	initialize_brightness_contrast_saturation();

	renderer_name_buffer_.reserve(128);
	renderer_name_buffer_ += "sw (";
	const auto sys_renderer_name = get_renderer_name();
	renderer_name_buffer_.append(sys_renderer_name.data(), sys_renderer_name.size());
	renderer_name_buffer_ += ')';
	renderer_name_ = std::string_view{renderer_name_buffer_.data(), renderer_name_buffer_.size()};
	const auto window_title = vid_get_window_title_for_renderer(renderer_name_);
	window_->set_title(window_title.c_str());
	window_->show(true);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::copy_texture_to_rendering_target(
	sys::Texture& texture,
	const sys::FRect* src_rect,
	const sys::FRect* dst_rect)
try {
	texture.copy(src_rect, dst_rect);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::enable_texture_blending(sys::Texture& texture, bool is_enable)
try {
	texture.set_blend_mode(is_enable ? sys::TextureBlendMode::blend : sys::TextureBlendMode::none);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::fill_rects(std::span<const sys::FRect> rects)
try {
	renderer_->fill(rects);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::initialize_vga_buffer()
try {
	const auto area = 2 * vga_width * vga_height;

	sw_vga_buffer_ = VgaBuffer{};
	sw_vga_buffer_.resize(area);

	vga_memory = sw_vga_buffer_.data();
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::create_window()
try {
	const std::string title = vid_get_game_name_and_game_version_string();
	sys::WindowInitParam param{};
	param.title = title.c_str();
	if (vid_cfg_is_positioned())
	{
		param.x = sys::WindowOffset{vid_cfg_get_x()};
		param.y = sys::WindowOffset{vid_cfg_get_y()};
	}
	else
	{
		param.x = sys::WindowOffset::make_centered();
		param.y = sys::WindowOffset::make_centered();
	}
	param.width = vid_layout_.window_width;
	param.height = vid_layout_.window_height;
	param.is_visible = true;
	window_ = window_mgr_.make_window(param);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::initialize_renderer()
try {
	auto renderer_param = sys::RendererInitParam{};
	renderer_param.is_vsync = vid_cfg_is_vsync();

	renderer_ = window_->make_renderer(renderer_param);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::create_screen_texture()
try {
	auto param = sys::TextureInitParam{};
	param.pixel_format = sys::PixelFormat::b8g8r8a8;
	param.access = sys::TextureAccess::streaming;
	param.width = vga_width;
	param.height = vga_height;

	screen_texture_ = renderer_->make_texture(param);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::create_ui_texture()
try {
	auto param = sys::TextureInitParam{};
	param.pixel_format = sys::PixelFormat::b8g8r8a8;
	param.access = sys::TextureAccess::streaming;
	param.width = vga_ref_width;
	param.height = vga_ref_height;

	ui_texture_ = renderer_->make_texture(param);
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::uninitialize_textures()
{
	ui_texture_ = nullptr;
	screen_texture_ = nullptr;
}

void SwVideo::initialize_textures()
try {
	create_screen_texture();
	create_ui_texture();
} BSTONE_END_FUNC_CATCH_ALL_THROW_NESTED

void SwVideo::initialize_palette()
{
	vga_palette_ = {};
	palette_ = {};
}

void SwVideo::calculate_dimensions(int window_width, int window_height)
{
	auto src_param = vid_create_screen_size_param(window_width, window_height);
	vid_calculate_window_elements_dimensions(src_param, vid_layout_);
	vid_calculate_vga_dimensions();


	// UI whole rect
	//
	ui_src_rect_ = sys::FRect{
		.x = 0.0F,
		.y = 0.0F,
		.width = static_cast<float>(vga_ref_width),
		.height = static_cast<float>(vga_ref_height),
	};

	ui_4x3_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width + vid_layout_.screen_left_filler_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_width_4x3),
		.height = static_cast<float>(vid_layout_.screen_height),
	};

	// tvOS LINC screen cutout: stretch the 320x200 UI to fill the dark monitor
	// region of the bezel art (linc.png), pinned to its measured pixel bounds.
	// The fill uses all the screen space (the concept art fills the monitor edge
	// to edge); the slight vertical stretch lands near the VGA's intended 4:3.
	{
		const auto win_w = vid_layout_.window_width;
		const auto win_h = vid_layout_.window_height;

		ui_linc_dst_rect_ = sys::Rectangle
		{
			static_cast<int>(0.1017 * win_w), // main screen: x=170 of 1672
			static_cast<int>(0.1318 * win_h), // y=124 of 941
			static_cast<int>(0.4779 * win_w), // w=799
			static_cast<int>(0.6833 * win_h), // h=643
		};

		// Second screen (revealed by the open panel): x1094 y161 w424 h296.
		ui_linc_2nd_dst_rect_ = sys::Rectangle
		{
			static_cast<int>(0.6543 * win_w),
			static_cast<int>(0.1711 * win_h),
			static_cast<int>(0.2536 * win_w),
			static_cast<int>(0.3146 * win_h),
		};
	}

	// UI stretched rect
	//
	ui_wide_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_width),
		.height = static_cast<float>(vid_layout_.screen_height),
	};

	// UI top rect
	//
	ui_top_src_rect_ = sys::FRect{
		.x = 0.0F,
		.y = 0.0F,
		.width = static_cast<float>(vga_ref_width),
		.height = static_cast<float>(ref_top_bar_height),
	};

	ui_4x3_top_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width + vid_layout_.screen_left_filler_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_width_4x3),
		.height = static_cast<float>(vid_layout_.screen_top_filler_height),
	};

	ui_wide_top_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_width),
		.height = static_cast<float>(vid_layout_.screen_top_filler_height),
	};

	// UI middle rect (stretched to full width)
	//
	ui_middle_src_rect_ = sys::FRect{
		.x = 0.0F,
		.y = static_cast<float>(ref_view_top_y),
		.width = static_cast<float>(vga_ref_width),
		.height = static_cast<float>(ref_view_height),
	};

	ui_4x3_middle_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width + vid_layout_.screen_left_filler_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height + vid_layout_.screen_top_filler_height),
		.width = static_cast<float>(vid_layout_.screen_width_4x3),
		.height = static_cast<float>(vid_layout_.screen_height - vid_layout_.screen_top_filler_height - vid_layout_.screen_bottom_filler_height),
	};

	ui_wide_middle_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height + vid_layout_.screen_top_filler_height),
		.width = static_cast<float>(vid_layout_.screen_width),
		.height = static_cast<float>(vid_layout_.screen_height - vid_layout_.screen_top_filler_height - vid_layout_.screen_bottom_filler_height),
	};

	// UI bottom rect
	//
	ui_bottom_src_rect_ = sys::FRect{
		.x = 0.0F,
		.y = static_cast<float>(ref_view_bottom_y + 1),
		.width = static_cast<float>(vga_ref_width),
		.height = static_cast<float>(ref_bottom_bar_height),
	};

	ui_4x3_bottom_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width + vid_layout_.screen_left_filler_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height + vid_layout_.screen_height - vid_layout_.screen_bottom_filler_height),
		.width = static_cast<float>(vid_layout_.screen_width_4x3),
		.height = static_cast<float>(vid_layout_.screen_bottom_filler_height),
	};

	ui_wide_bottom_dst_rect_ = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height + vid_layout_.screen_height - vid_layout_.screen_bottom_filler_height),
		.width = static_cast<float>(vid_layout_.screen_width),
		.height = static_cast<float>(vid_layout_.screen_bottom_filler_height),
	};

	// UI left bar
	filler_ui_rects_[0] = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_left_filler_width),
		.height = static_cast<float>(vid_layout_.screen_height),
	};

	// UI right bar
	filler_ui_rects_[1] = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width + vid_layout_.screen_width - vid_layout_.screen_left_filler_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_left_filler_width),
		.height = static_cast<float>(vid_layout_.screen_height),
	};

	// HUD upper left rect
	filler_hud_rects_[0] = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_left_filler_width),
		.height = static_cast<float>(vid_layout_.screen_top_filler_height),
	};

	// HUD upper right rect
	filler_hud_rects_[1] = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width + vid_layout_.screen_width - vid_layout_.screen_right_filler_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height),
		.width = static_cast<float>(vid_layout_.screen_right_filler_width),
		.height = static_cast<float>(vid_layout_.screen_top_filler_height),
	};

	// HUD lower left rect
	filler_hud_rects_[2] = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height + vid_layout_.screen_height - vid_layout_.screen_bottom_filler_height),
		.width = static_cast<float>(vid_layout_.screen_left_filler_width),
		.height = static_cast<float>(vid_layout_.screen_bottom_filler_height),
	};

	// HUD lower right rect
	filler_hud_rects_[3] = sys::FRect{
		.x = static_cast<float>(vid_layout_.window_viewport_left_width + vid_layout_.screen_width - vid_layout_.screen_right_filler_width),
		.y = static_cast<float>(vid_layout_.window_viewport_top_height + vid_layout_.screen_height - vid_layout_.screen_bottom_filler_height),
		.width = static_cast<float>(vid_layout_.screen_right_filler_width),
		.height = static_cast<float>(vid_layout_.screen_bottom_filler_height),
	};

	apply_filler_color_index();

	// Screen destination rect.

	const auto screen_left = (
		vid_cfg_is_widescreen() ?
		0 :
		vid_layout_.window_viewport_left_width + vid_layout_.screen_left_filler_width);

	const auto screen_top = vid_layout_.window_viewport_top_height;
	const auto screen_width = (vid_cfg_is_widescreen() ? vid_layout_.screen_width : vid_layout_.screen_width_4x3);
	const auto screen_height = vid_layout_.screen_height;

	screen_dst_rect_ = sys::FRect
	{
		static_cast<float>(screen_left),
		static_cast<float>(screen_top),
		static_cast<float>(screen_width),
		static_cast<float>(screen_height),
	};
}

void SwVideo::uninitialize_vga_buffer()
{
	sw_vga_buffer_.clear();
	vga_memory = nullptr;
}

std::uint32_t SwVideo::convert_vga_color_to_u32(const VgaColor& vga_color)
{
	const std::uint32_t vga_r = static_cast<std::uint32_t>(vga_color[0]) & 63;
	const std::uint32_t vga_g = static_cast<std::uint32_t>(vga_color[1]) & 63;
	const std::uint32_t vga_b = static_cast<std::uint32_t>(vga_color[2]) & 63;
	return
		   0xFF000000U               | // Opaque (alpha = 255).
		(((255 * vga_r) / 63) << 16) |
		(((255 * vga_g) / 63) <<  8) |
		 ((255 * vga_b) / 63);
}

void SwVideo::update_should_adjust_color()
{
	should_adjust_color_ = (brightness_factor_ != 1.0F || contrast_factor_ != 1.0F || saturation_factor_ != 1.0F);
}

void SwVideo::update_palette_range_from_vga(int offset, int count)
{
	for (int i = 0; i < count; ++i)
	{
		update_palette_entry_from_vga(offset + i);
	}
}

std::uint32_t SwVideo::adjust_color_u32(std::uint32_t color_u32) const
{
	if (!should_adjust_color_)
	{
		return color_u32;
	}
	float r = static_cast<float>((color_u32 >> 16) & 0xFF) / 255.0F;
	float g = static_cast<float>((color_u32 >>  8) & 0xFF) / 255.0F;
	float b = static_cast<float>( color_u32        & 0xFF) / 255.0F;
	// Brightness.
	r *= brightness_factor_;
	g *= brightness_factor_;
	b *= brightness_factor_;
	// Contrast.
	r = std::fma(r - 0.5F, contrast_factor_, 0.5F);
	g = std::fma(g - 0.5F, contrast_factor_, 0.5F);
	b = std::fma(b - 0.5F, contrast_factor_, 0.5F);
	// Saturation.
	const float luminance = r * 0.2126F + g * 0.7152F + b * 0.0722F; // BT.709 coefficients.
	r = std::lerp(luminance, r, saturation_factor_);
	g = std::lerp(luminance, g, saturation_factor_);
	b = std::lerp(luminance, b, saturation_factor_);
	//
	const std::uint32_t r_u32 = static_cast<std::uint32_t>(std::clamp(r, 0.0F, 1.0F) * 255.0F);
	const std::uint32_t g_u32 = static_cast<std::uint32_t>(std::clamp(g, 0.0F, 1.0F) * 255.0F);
	const std::uint32_t b_u32 = static_cast<std::uint32_t>(std::clamp(b, 0.0F, 1.0F) * 255.0F);
	return
		(color_u32 & 0xFF000000U) | // Keep alpha, mask RGB.
		(r_u32 << 16)             |
		(g_u32 <<  8)             |
		 b_u32;
}

void SwVideo::update_palette_entry_from_vga(int entry_index)
{
	palette_[entry_index] = adjust_color_u32(convert_vga_color_to_u32(vga_palette_[entry_index]));
}

void SwVideo::update_palette_from_vga()
{
	for (int i = 0; i < 256; ++i)
	{
		update_palette_entry_from_vga(i);
	}
}

void SwVideo::initialize_brightness_contrast_saturation()
{
	brightness_factor_ = vid_cfg_get_brightness();
	contrast_factor_ = vid_cfg_get_contrast();
	saturation_factor_ = vid_cfg_get_saturation();
	update_should_adjust_color();
	update_palette_from_vga();
}

} // namespace

// ==========================================================================

VideoUPtr make_sw_video(sys::VideoMgr& video_mgr, sys::WindowMgr& window_mgr)
{
	return std::make_unique<SwVideo>(video_mgr, window_mgr);
}

} // bstone
