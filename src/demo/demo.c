#include <assert.h>
#include <errno.h>
#include <stdlib.h>

#include <sharizard.h>

#include "common.h"

#define lengthof(x) (sizeof(x) / sizeof((x)[0]))

enum
{
    PAGE_HELLO,
    PAGE_OPTIONS,
    PAGE_ONE = PAGE_OPTIONS + 2,
    PAGE_TWO = PAGE_ONE + 2,
    PAGE_THREE = PAGE_TWO + 2,
    PAGE_BYE = PAGE_THREE + 2,
    PAGE_MAX,
};

static shiz_page pages_[PAGE_MAX + 1];

static shiz_field hello_[] = {
    {SHIZFT_LABEL, SHIZFF_DYNAMIC,
     (intptr_t)"Hello, world!\nClick Next to continue."},
    {SHIZFT_LABEL, SHIZFF_DYNAMIC | SHIZFF_FOOTER, (intptr_t)"A footer."},
};

static shiz_field options_[] = {
    {SHIZFT_LABEL, SHIZFF_DYNAMIC, (intptr_t)"Select your preferred option."},
    {SHIZFT_LABEL, SHIZFF_DYNAMIC | SHIZFF_FOOTER,
     (intptr_t)"Tip: Selecting an option selects an option."},
    {SHIZFT_SEPARATOR, SHIZFF_DYNAMIC, 1},
    {SHIZFT_OPTION, SHIZFF_DYNAMIC | SHIZFF_CHECKED, (intptr_t)"Option 1"},
    {SHIZFT_OPTION, SHIZFF_DYNAMIC, (intptr_t)"Option 2"},
    {SHIZFT_OPTION, SHIZFF_DYNAMIC, (intptr_t)"Option 3"},
};

static shiz_field one_[] = {
    {SHIZFT_LABEL, SHIZFF_DYNAMIC, (intptr_t)"This is page one."},
};

static shiz_field two_[] = {
    {SHIZFT_LABEL, SHIZFF_DYNAMIC, (intptr_t)"This is page two."},
};

static shiz_field three_[] = {
    {SHIZFT_LABEL, SHIZFF_DYNAMIC, (intptr_t)"This is page three."},
};

static shiz_field bye_[] = {
    {SHIZFT_LABEL, SHIZFF_DYNAMIC, (intptr_t)"Goodbye, world!"},
};

static int
options_proc_(int msg, void *param, void *data)
{
    switch (msg)
    {
    case SHIZM_NEXT: {
        shiz_field *it = options_ + 3;
        shiz_field *end = options_ + lengthof(options_);

        while ((it < end) && (0 == (SHIZFF_CHECKED & it->flags)))
        {
            it++;
        }
        assert(it < end);

        switch (it - options_)
        {
        case 3: {
            pages_[PAGE_BYE - 1].data = (void *)PAGE_ONE;
            shiz_set_page(PAGE_ONE);
            return -EINTR;
        }

        case 4: {
            pages_[PAGE_BYE - 1].data = (void *)PAGE_TWO;
            shiz_set_page(PAGE_TWO);
            return -EINTR;
        }

        case 5: {
            pages_[PAGE_BYE - 1].data = (void *)PAGE_THREE;
            shiz_set_page(PAGE_THREE);
            return -EINTR;
        }
        }

        return 0;
    }
    }

    return -ENOSYS;
}

static int
page_proc_(int msg, void *param, void *data)
{
    if (SHIZM_NEXT == msg)
    {
        shiz_set_page(PAGE_BYE);
        return -EINTR;
    }

    return -ENOSYS;
}

static shiz_page pages_[PAGE_MAX + 1] = {
    {1, NULL, NULL, lengthof(hello_), hello_},              // PAGE_HELLO
    {2, options_proc_, NULL, lengthof(options_), options_}, // PAGE_OPTIONS
    {0, NULL, (void *)PAGE_OPTIONS},                        //
    {3, page_proc_, NULL, lengthof(one_), one_},            // PAGE_ONE
    {0, NULL, (void *)PAGE_OPTIONS},                        //
    {4, page_proc_, NULL, lengthof(two_), two_},            // PAGE_TWO
    {0, NULL, (void *)PAGE_OPTIONS},                        //
    {5, page_proc_, NULL, lengthof(three_), three_},        // PAGE_THREE
    {0},                                                    //
    {6, NULL, NULL, lengthof(bye_), bye_},                  // PAGE_BYE
    {0}                                                     //
};

int
main(int argc, char *argv[])
{
    int         ret = EXIT_FAILURE;
    shiz_wizard wizard = {pages_, lengthof(pages_), "Sharizard Demo", 0};

    if (!demo_init())
    {
        return ret;
    }

    if (!shiz_enter(&wizard))
    {
        goto cleanup;
    }

    if (!shiz_set_page(PAGE_HELLO))
    {
        goto cleanup_exit;
    }

    while (SHIZ_INCOMPLETE == shiz_handle())
    {
    }

    ret = EXIT_SUCCESS;

cleanup_exit:
    shiz_exit();
cleanup:
    demo_end();
    return ret;
}
