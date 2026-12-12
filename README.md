# 极致省电模式

Figma 80:1310。开启后空闲安装目录扫描间隔从一秒延长至五秒，手表操作每秒检查。停用时宿主释放请求，不改变设备系统省电策略。

Apache-2.0。使用主仓 sdk/include/cube_plugin.h。主机检查命令为 `clang -Wall -Wextra -Werror -I../../sdk/include tests.c -o /tmp/power_saver && /tmp/power_saver`。
