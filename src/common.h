#ifndef SRC_COMMON_H
#define SRC_COMMON_H

#include <sharizard.h>

SHIZ_EXTERNC_BEGIN

extern shiz_field *
shizc_find_checkbox(shiz_page *page);

extern shiz_textbox_data *
shizc_find_textbox(shiz_page *page);

SHIZ_EXTERNC_END

#endif // SRC_COMMON_H
