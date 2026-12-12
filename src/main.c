/* SPDX-License-Identifier: Apache-2.0 */
#include "cube_plugin.h"
static const cube_maintenance_host_v1 *service;
static const cube_host_v1 *host;
static uint8_t enabled;
static int error;

static int32_t activate(const cube_host_v1 *h) {
    if (!h || h->abi != 1 || h->size < sizeof(*service)) return -71;
    const cube_maintenance_host_v1 *s = (const void *)h;
    if (!s->idle_backoff || !s->input.terminal.settings.read_config ||
        !s->input.terminal.settings.write_config || !h->redraw) return -71;
    uint8_t value = 0;
    int n = s->input.terminal.settings.read_config(h->owner, &value, 1);
    if (n != -2 && (n != 1 || value > 1)) return -5;
    if (value && s->idle_backoff(h->owner, 1) < 0) return -16;
    service = s;
    host = h;
    enabled = value;
    error = 0;
    return 0;
}
static int32_t deactivate(void) {
    host = NULL;
    service = NULL;
    return 0;
}
static const char *title(uint32_t page) { return page ? NULL : "省电模式"; }
static int32_t render(uint32_t page, const cube_ui_v1 *ui) {
    if (!host || page || !ui || ui->size < sizeof(cube_page_layout_ui_v1) ||
        ui->abi != 1 || ui->owner != host->owner || !ui->row) return -22;
    const cube_page_layout_ui_v1 *layout = (const void *)ui;
    if (layout->configure_page(host->owner, 2, 2) < 0) return -22;
    ui->row(ui->parent, "极致省电模式", NULL, 1, CUBE_ROW_SWITCH | (enabled ? CUBE_ROW_CHECKED : 0));
    if (error) ui->row(ui->parent, "设置失败", "请重试", 0, CUBE_ROW_INFO);
    return 0;
}
static int32_t event(uint32_t page, uint32_t action) {
    if (!host || page || action != 1) return -22;
    uint8_t next = !enabled;
    error = service->idle_backoff(host->owner, next);
    if (!error) {
        error = service->input.terminal.settings.write_config(host->owner, &next, 1);
        if (error) service->idle_backoff(host->owner, enabled);
        else enabled = next;
    }
    host->redraw(host->owner);
    return 0;
}
const cube_plugin_v1 cube_plugin = {
    sizeof(cube_plugin_v1), CUBE_DESCRIPTOR_MAGIC, 1, "ultra_power_saver", 1,
    activate, deactivate, title, render, event
};
