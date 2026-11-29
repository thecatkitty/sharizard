// clang-format off
#include <windows.h>
#include <commctrl.h>
// clang-format on

#include "common.h"

bool
demo_init(void)
{
    INITCOMMONCONTROLSEX icc = {sizeof(INITCOMMONCONTROLSEX),
                                ICC_STANDARD_CLASSES};
    return !!InitCommonControlsEx(&icc);
}

void
demo_end(void)
{
}
