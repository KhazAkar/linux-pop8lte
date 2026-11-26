// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2026 The linux-mdss-dsi-panel-driver-generator authors
// Generated with linux-mdss-dsi-panel-driver-generator from the vendor device tree
// (Alcatel-msm8916/android_kernel_alcatel_msm8916, cm-12.1, arch/arm/boot/dts/pop8lte/)

#include <linux/delay.h>
#include <linux/of.h>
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
	dev_info(&ctx->dsi->dev, "PS reset: ->0\n");
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
	dev_info(&ctx->dsi->dev, "PS reset: ->1\n");
	gpiod_set_value_cansleep(ctx->reset_gpio, 1);
	msleep(20);
	dev_info(&ctx->dsi->dev, "PS reset: ->0\n");
	gpiod_set_value_cansleep(ctx->reset_gpio, 0);
	msleep(20);
}

static int a080ean01_on(struct a080ean01 *ctx)
{
	struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

	ctx->dsi->mode_flags |= MIPI_DSI_MODE_LPM;

	/* pop8lte: full stock-aboot init sequence (extracted retail
	 * aboot, file off 0x53c00 + 0x55e80). the vendor-dtsi core
	 * alone leaves the panel ic internal charge pumps/bias
	 * unpowered - black glass despite a live dsi link. order
	 * is the exact stock order incl. the mid-sequence f0 key. */
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7b, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7c, 0x99);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7d, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7e, 0xa8);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x7f, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x80, 0xb7);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x81, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xab, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xac, 0x93);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xad, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xae, 0xa3);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0xee);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x26, 0x08);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x26, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xba, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xc2, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xff, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xfb, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x00, 0x4a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x01, 0x33);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xaf, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb1, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x34, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb2, 0xcb);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb0, 0xb4);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb3, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x37, 0xfe);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb4, 0x7d);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x38, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x39, 0x09);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x3a, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x5d, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x28, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x64, 0x48);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x65, 0x03);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x66, 0x57);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xf0, 0x5a, 0x5a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x85, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x86, 0x1e);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x87, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x88, 0x60);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x89, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8a, 0x95);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x8b, 0x01);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb5, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb6, 0x8a);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb7, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb8, 0x9c);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xb9, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xba, 0xb1);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbb, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbc, 0xbf);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbd, 0x00);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0xbe, 0xcf);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0b, 0x9f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x0c, 0x9f);
	mipi_dsi_generic_write_seq_multi(&dsi_ctx, 0x03, 0x82);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xf1, 0x5a, 0x5a);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xe1, 0x03, 0x10, 0x1c, 0x00);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xd0, 0x00, 0x01);
	mipi_dsi_dcs_exit_sleep_mode_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 130);
	mipi_dsi_dcs_write_seq_multi(&dsi_ctx, 0xc3, 0x40, 0x00, 0x28);
	mipi_dsi_msleep(&dsi_ctx, 20);
	mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
	mipi_dsi_msleep(&dsi_ctx, 30);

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

/* a080ean01.inherited: -1 = read DT property, 0/1 = forced.
 * The panel .ko cannot see msm.ko's msm_pipe_inherited flag
 * (separate module, loaded first); a writable param lets the
 * relight experiment drop the panel off the inherited path
 * without breaking module boundaries. */
static int a080ean01_inh = -1;
module_param_named(inherited, a080ean01_inh, int, 0644);
MODULE_PARM_DESC(inherited, "display-pipe-inherited override (-1=DT,0=off,1=on)");

static bool a080ean01_inherited(void)
{
	struct device_node *np;
	bool ret = false;

	if (a080ean01_inh >= 0)
		return a080ean01_inh > 0;

	for_each_compatible_node(np, NULL, "qcom,mdss") {
		ret = of_property_read_bool(np, "qcom,display-pipe-inherited");
		if (ret)
			break;
	}
	of_node_put(np);
	return ret;
}

static int a080ean01_prepare(struct drm_panel *panel)
{
	struct a080ean01 *ctx = to_a080ean01(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	/* With an inherited live pipeline the panel is already
	 * initialized by SBL/lk2nd; re-driving reset and the init
	 * sequence mid-stream is a stock-vs-mainline difference we
	 * isolate for diagnosis. The vendor kernel still sends
	 * display_on (0x29) as on-command-sec at 30ms - SBL never
	 * does, and this panel may watchdog to blank without the
	 * handshake. */
	dev_info(dev, "PS prepare\n");
	if (a080ean01_inherited()) {
		struct mipi_dsi_multi_context dsi_ctx = { .dsi = ctx->dsi };

		dev_info(dev, "inherited display pipe: sending display_on only\n");
		mipi_dsi_msleep(&dsi_ctx, 30);
		mipi_dsi_dcs_set_display_on_multi(&dsi_ctx);
		if (dsi_ctx.accum_err)
			dev_err(dev, "display_on failed: %d\n", dsi_ctx.accum_err);
		return 0;
	}

	a080ean01_reset(ctx);

	ret = a080ean01_on(ctx);
	if (ret < 0) {
		dev_err(dev, "Failed to initialize panel: %d\n", ret);
		gpiod_set_value_cansleep(ctx->reset_gpio, 1);
		return ret;
	}

	/* cold-init proof-of-life: DCS 0x0a (power mode) readback.
	 * A panel that answers is awake and the link is bidirectional;
	 * a timeout means the init traffic never reached it. */
	{
		u8 pstat = 0;
		ssize_t n = mipi_dsi_dcs_read(ctx->dsi, 0x0a, &pstat, 1);

		dev_info(dev, "PS dcs 0x0a read: ret=%zd val=0x%02x\n", n, pstat);
	}

	return 0;
}

static int a080ean01_unprepare(struct drm_panel *panel)
{
	struct a080ean01 *ctx = to_a080ean01(panel);
	struct device *dev = &ctx->dsi->dev;
	int ret;

	dev_info(dev, "PS unprepare\n");
	ret = a080ean01_off(ctx);
	if (ret < 0)
		dev_err(dev, "Failed to un-initialize panel: %d\n", ret);

	dev_info(dev, "PS unprepare: reset->1 (assert)\n");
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

	ctx = devm_kzalloc(dev, sizeof(*ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;

	/* ACTIVE_LOW gpio: GPIOD_OUT_LOW = logical 0 = physical HIGH =
	 * reset deasserted. The generated GPIOD_OUT_HIGH asserted reset
	 * at claim time (pinscope fire214: gpio25 low 12ms after probe)
	 * and nothing ever deasserted it under the inherited pipe. */
	ctx->reset_gpio = devm_gpiod_get(dev, "reset", GPIOD_OUT_LOW);
	if (IS_ERR(ctx->reset_gpio))
		return dev_err_probe(dev, PTR_ERR(ctx->reset_gpio),
				     "Failed to get reset-gpios\n");
	dev_info(dev, "PS probe: reset_gpio claimed out-low\n");

	ctx->dsi = dsi;
	mipi_dsi_set_drvdata(dsi, ctx);

	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	/* lk2nd's live DSI VIDEO_MODE_CTRL reads 0x9230 = traffic_mode 2
	 * (BURST_MODE) on this panel; fire215/pi157 ran a visible donut
	 * with VIDEO_BURST armed. Dropping it to sync-event yields a
	 * dead datapath (all HS lane FIFOs stay empty). */
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_NO_EOT_PACKET |
			  MIPI_DSI_MODE_VIDEO_BURST |
			  MIPI_DSI_CLOCK_NON_CONTINUOUS;

	drm_panel_init(&ctx->panel, dev, &a080ean01_panel_funcs,
		       DRM_MODE_CONNECTOR_DSI);
	ctx->panel.prepare_prev_first = true;

	ret = drm_panel_of_backlight(&ctx->panel);
	if (ret)
		return dev_err_probe(dev, ret, "Failed to get backlight\n");

	drm_panel_add(&ctx->panel);

	return mipi_dsi_attach(dsi);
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
