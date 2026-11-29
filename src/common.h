#ifndef SRC_COMMON_H
#define SRC_COMMON_H

#include <sharizard.h>

SHIZ_EXTERNC_BEGIN

extern shiz_field *
shizc_find_checkbox(shiz_page *page);

extern shiz_textbox_data *
shizc_find_textbox(shiz_page *page);

extern int
shizc_invoke_init(const shiz_page* page, void* param);

extern int
shizc_invoke_entered(const shiz_page *page, void *param);

extern int
shizc_invoke_notify(const shiz_page *page, void *param);

extern int
shizc_invoke_check(const shiz_page *page, void *param);

extern int
shizc_invoke_next(const shiz_page *page, void *param);

SHIZ_EXTERNC_END

#endif // SRC_COMMON_H
