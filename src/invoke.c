#include <errno.h>

#include <sharizard.h>

#include "common.h"

static int
invoke_proc(const shiz_page *page, int msg, void *param)
{
    if (page->proc)
    {
        int status = page->proc(msg, param, page->data);
        if (-ENOSYS != status)
        {
            return status;
        }
    }

    return 0;
}

int
shizc_invoke_init(const shiz_page *page, void *param)
{
    return invoke_proc(page, SHIZM_INIT, param);
}

int
shizc_invoke_entered(const shiz_page *page, void *param)
{
    return invoke_proc(page, SHIZM_ENTERED, param);
}

int
shizc_invoke_notify(const shiz_page *page, void *param)
{
    return invoke_proc(page, SHIZM_NOTIFY, param);
}

int
shizc_invoke_check(const shiz_page *page, void *param)
{
    return invoke_proc(page, SHIZM_CHECK, param);
}

int
shizc_invoke_next(const shiz_page *page, void *param)
{
    return invoke_proc(page, SHIZM_NEXT, param);
}
