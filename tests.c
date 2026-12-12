/* SPDX-License-Identifier: Apache-2.0 */
#include <assert.h>
#include "src/main.c"
static int saved = -1, fail, current;
static int32_t load(uint32_t o,uint8_t *b,uint32_t n) {
    assert(o==8 && n==1);
    if (saved<0) return -2;
    *b=saved; return 1;
}
static int32_t save(uint32_t o,const uint8_t *b,uint32_t n) {
    assert(o==8 && n==1);
    if (fail) return -5;
    saved=*b; return 0;
}
static int32_t set(uint32_t o,uint32_t v) { assert(o==8); current=v; return 0; }
static void redraw(uint32_t o) { assert(o==8); }
int main(void) {
    cube_maintenance_host_v1 h={.idle_backoff=set};
    cube_settings_host_v1 *s=&h.input.terminal.settings;
    s->read_config=load; s->write_config=save;
    cube_host_v1 base={.abi=1,.owner=8,.redraw=redraw};
    assert(activate(&base)<0);
    base.size=sizeof(h); s->display.calendar.host=base;
    assert(!activate(&s->display.calendar.host) && !current);
    assert(!event(0,1) && current && saved==1);
    fail=1; assert(!event(0,1) && current && error);
    deactivate(); current=0;
    assert(!activate(&s->display.calendar.host) && current);
    fail=0; assert(!event(0,1) && !current && !saved);
    deactivate(); saved=2; assert(activate(&s->display.calendar.host)<0);
}
