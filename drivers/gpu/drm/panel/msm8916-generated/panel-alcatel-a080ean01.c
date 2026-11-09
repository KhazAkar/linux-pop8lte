// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 The linux-mdss-dsi-panel-driver-generator authors
// Generated with linux-mdss-dsi-panel-driver-generator from the vendor device tree
// (Alcatel-msm8916/android_kernel_alcatel_msm8916, cm-12.1, arch/arm/boot/dts/pop8lte/)

#include <linux/delay.h>
#include <linux/device-id/of.h>
#include <linux/gpio/consumer.h>
#include <linux/module.h>

#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <drm/drm_probe_helper.h>

struct a080ean01 {
	struct drm_panel panel;
	struct mipi_dsi_device *dsi;
	struct gpio_desc *reset_gpio;
};

static inline struct a080ean01 *to_a080ean01(struct drm_panel *panel)
{
	return container_of_const(panel, struct a080ean01, panel);
}

static void a080ean01_reset(struct a080ean01 *ctx)
{
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(20);
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
}

static int a080ean01_on(struct a080ean01 *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xf0, 0x5a, 0x5a);
	mipi_dsi_msleep(&dsi_ctx, 30);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xf1, 0x5a, 0x5a);
	mipi_dsi_usleep_range(&dsi_ctx, 10000, 11000);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xe1, 0x03, 0x10, 0x1c, 0x00);
	mipi_dsi_usleep_range(&dsi_ctx, 10000, 11000);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd0, 0x00, 0x01);
	mipi_dsi_usleep_range(&dsi_ctx, 10000, 11000);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 30);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xc3, 0x40, 0x00, 0x28);
	mipi_dsi_msleep(&dsi_ctx, 20);

	return dsi_ctx.accum_err;
}

static int a080ean01_off(struct a080ean01 *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags &= ~MIPI_DSI_MODE_LPM;

	mipi_dsi_dcs_set_display_off_multi(&dsi_ctx);
	mipi_dsi_usleep_range(&dsi_ctx, 2000, 3000);

	return dsi_ctx.accum_err;
}

static int a080ean01_prepare(struct drm_panel *panel)
{
	struct a080ean01 *ctx = to_a080ean01(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	a080ean01_reset(ctx);

	ret = a080ean01_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		return ret;
	}

	return 0;
}

static int a080ean01_unprepare(struct drm_panel *panel)
{
	struct a080ean01 *ctx = to_a080ean01(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	ret = a080ean01_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	gpiod_set_value_cansleep(ctx->reset_gpio, 1);

	return 0;
}

static const struct drm_display_mode a080ean01_mode = {
	.clock = (800 + 24 + 4 + 132) * (1280 + 8 + 4 + 8) * 60 / 1000,
	.hdisplay = 800,
	.hsync_start = 800 + 24,
	.hsync_end = 800 + 24 + 4,
	.htotal = 800 + 24 + 4 + 132,
	.vdisplay = 1280,
	.vsync_start = 1280 + 8,
	.vsync_end = 1280 + 8 + 4,
	.vtotal = 1280 + 8 + 4 + 8,
	.width_mm = 108,
	.height_mm = 173,
	.type = DRM_MODE_TYPE_DRIVER,
};

static int a080ean01_get_modes(struct drm_panel *panel,
			       struct drm_connector *connector)
{
	return drm_connector_helper_get_modes_fixed(connector, &a080ean01_mode);
}

static const struct drm_panel_funcs a080ean01_panel_funcs = {
	.prepare = a080ean01_prepare,
	.unprepare = a080ean01_unprepare,
	.get_modes = a080ean01_get_modes,
};

static int a080ean01_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct a080ean01 *ctx;
	int ret;

	ctx = devm_drm_panel_alloc(dev, struct a080ean01, panel,
				   &a080ean01_panel_funcs,
				   DRM_MODE_CONNECTOR_DSI);
	if (IS_ERR(ctx))
		return PTR_ERR(ctx);

	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_HIGH);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset-gpios\n");

	ctx->dsi = dsi;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_NO_EOT_PACKET |
			  MIPI_DSI_CLOCK_NON_CONTINUOUS;

	ctx->panel.prepare_prev_first = true;

	ret = drm_panel_of_backlight(&ctx->panel);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get backlight\n");

	ret = devm_drm_panel_add(dev, &ctx->panel);
	if (ret)
		return ret;

	return devm_mipi_dsi_attach(dev, dsi);
}

static const struct of_device_id a080ean01_of_match[] = {
	{ .compatible = "alcatel,a080ean01" },
	{ /* sentinel */ }
};
MODULE_DEVICE_TABLE(of, a080ean01_of_match);

static struct mipi_dsi_driver a080ean01_driver = {
	.probe = a080ean01_probe,
	.driver = {
		.name = "panel-alcatel-a080ean01",
		.of_match_table = a080ean01_of_match,
	},
};
module_mipi_dsi_driver(a080ean01_driver);

MODULE_DESCRIPTION("DRM driver for Alcatel Pop 8 LTE a080ean01 WXGA video mode DSI panel");
MODULE_LICENSE("GPL");
