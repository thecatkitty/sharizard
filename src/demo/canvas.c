#include <ctype.h>
#if defined(__ia16__)
#include <conio.h>
#include <dos.h>
#endif
#include <stdio.h>
#include <string.h>
#if !defined(__ia16__)
#include <termios.h>
#endif
#include <time.h>
#include <unistd.h>

#include <sharizard/drawing.h>
#include <sharizard/host.h>
#include <sharizard/input.h>

#include "common.h"

#define CELLX 8
#define CELLY 8
#define COLS  80
#define ROWS  25

static shiz_ms start_msec_;

#if !defined(__ia16__)
static struct termios old_tio_;
#endif

bool
demo_init(void)
{
#if defined(__ia16__)
    struct dostime_t time;
    _dos_gettime(&time);
    start_msec_ = ((time.hour * 60 + time.minute) * 60L + time.second) * 1000L +
                  time.hsecond * 10L;
#else
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    start_msec_ = time.tv_sec * 1000 + time.tv_nsec / 1000000;

    struct termios new_tio;
    if (tcgetattr(STDIN_FILENO, &old_tio_) < 0)
    {
        perror("tcgetattr");
        return false;
    }

    new_tio = old_tio_;
    new_tio.c_lflag &= ~(ICANON | ECHO | ISIG);
    new_tio.c_cc[VMIN] = 0;
    new_tio.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSANOW, &new_tio) < 0)
    {
        perror("tcsetattr");
        return false;
    }
#endif
    return true;
}

void
demo_end(void)
{
#if !defined(__ia16__)
    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio_);
#endif
}

shizerr
shizd_get_cell_size(_In_opt_ void *ctx, _Out_ shiz_vec2i *cell)
{
    cell->x = CELLX;
    cell->y = CELLY;
    return 0;
}

shizerr
shizd_get_viewbox_size(_In_opt_ void *ctx, _Out_ shiz_vec2i *viewbox)
{
    viewbox->x = CELLX * COLS;
    viewbox->y = CELLY * ROWS;
    return 0;
}

shizerr
shizd_draw_bitmap(_In_opt_ void *ctx, int x, int y, _In_ const shiz_bitmap *bm)
{
    return 0;
}

shizerr
shizd_draw_line(_In_opt_ void         *ctx,
                int                    x,
                int                    y,
                _In_ const shiz_vec2i *extent,
                shiz_color             color)
{
    return 0;
}

shizerr
shizd_draw_rectangle(_In_opt_ void         *ctx,
                     int                    x,
                     int                    y,
                     _In_ const shiz_vec2i *extent,
                     shiz_color             color)
{
    return 0;
}

shizerr
shizd_fill_rectangle(_In_opt_ void         *ctx,
                     int                    x,
                     int                    y,
                     _In_ const shiz_vec2i *extent,
                     shiz_color             color)
{
    return 0;
}

shizerr
shizd_draw_text(_In_opt_ void     *ctx,
                unsigned           x,
                unsigned           y,
                _In_z_ const char *str)
{
    puts(str);
    return 0;
}

shizerr
shizd_lock_surface(_In_opt_ void *ctx)
{
    return 0;
}

shizerr
shizd_unlock_surface(_In_opt_ void *ctx, int lock)
{
    return 0;
}

uint16_t
shizi_get_key(_In_opt_ void *ctx)
{
#if defined(__ia16__)
    if (!kbhit())
    {
        return 0;
    }

    int c = getch();
    if (EOF == c)
    {
        return 0;
    }
#else
    char c;

    if (read(STDIN_FILENO, &c, 1) != 1)
    {
        return 0;
    }
#endif

    if ('\x03' == c) /* Ctrl+C */
    {
        return SHIZK_ESCAPE;
    }

    if ('\n' == c)
    {
        return SHIZK_RETURN;
    }

    if (isalpha((unsigned char)c))
    {
        return toupper(c);
    }

    if (isdigit((unsigned char)c))
    {
        return c;
    }

#if defined(__ia16__)
    if (0 != c)
    {
        return c;
    }

    c = getch();
    switch (c)
    {
    case 0x3b:
        return SHIZK_F1;
    case 0x3c:
        return SHIZK_F2;
    case 0x3d:
        return SHIZK_F3;
    case 0x3e:
        return SHIZK_F4;
    case 0x3f:
        return SHIZK_F5;
    case 0x40:
        return SHIZK_F6;
    case 0x41:
        return SHIZK_F7;
    case 0x42:
        return SHIZK_F8;
    case 0x49:
        return SHIZK_PAGEUP;
    case 0x4d:
        return SHIZK_RIGHT;
    case 0x4b:
        return SHIZK_LEFT;
    case 0x4a:
        return SHIZK_KP_MINUS;
    case 0x53:
        return SHIZK_DELETE;
    default:
        return 0;
    }
#else
    if ('\x1b' != c)
    {
        return c;
    }

    if (read(STDIN_FILENO, &c, 1) != 1)
    {
        return SHIZK_ESCAPE;
    }

    if (('O' != c) && ('[' != c))
    {
        return 0;
    }

    if ('O' == c)
    {
        if (read(STDIN_FILENO, &c, 1) != 1)
        {
            return 'O';
        }

        switch (c)
        {
        case 'P':
            return SHIZK_F1;

        case 'Q':
            return SHIZK_F2;

        case 'R':
            return SHIZK_F3;

        case 'S':
            return SHIZK_F4;

        default:
            return 'O';
        }
    }

    char buff[3];
    if (read(STDIN_FILENO, &buff[0], 1) != 1)
    {
        return '[';
    }

    if ('C' == buff[0])
    {
        return SHIZK_RIGHT;
    }

    if ('D' == buff[0])
    {
        return SHIZK_LEFT;
    }

    if (read(STDIN_FILENO, &buff[1], 1) != 1)
    {
        return '[';
    }

    if (('1' != buff[0]) && ('2' != buff[0]) && ('5' != buff[0]))
    {
        return '[';
    }

    if (0 == memcmp("5~", buff, 2))
    {
        return SHIZK_PAGEUP;
    }

    if (read(STDIN_FILENO, &buff[2], 1) != 1)
    {
        return '[';
    }

    if ('~' != buff[2])
    {
        return '[';
    }

    if (0 == memcmp("15", buff, 2))
    {
        return SHIZK_F5;
    }

    if (0 == memcmp("17", buff, 2))
    {
        return SHIZK_F6;
    }

    if (0 == memcmp("18", buff, 2))
    {
        return SHIZK_F7;
    }

    if (0 == memcmp("19", buff, 2))
    {
        return SHIZK_F8;
    }

#endif
    return 0;
}

uint16_t
shizi_get_mouse(_In_opt_ void *ctx, _Out_ int *x, _Out_ int *y)
{
    *x = 0;
    *y = 0;
    return 0;
}

shiz_ms
shizh_get_clock(_In_opt_ void *ctx)
{
#if defined(__ia16__)
    struct dostime_t time;
    _dos_gettime(&time);

    shiz_ms time_msec =
        ((time.hour * 60 + time.minute) * 60L + time.second) * 1000L +
        time.hsecond * 10L;
    if (time_msec < start_msec_)
    {
        time_msec += 24L * 60L * 60L * 1000L;
    }
#else
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);

    shiz_ms time_msec = time.tv_sec * 1000 + time.tv_nsec / 1000000;
#endif
    return time_msec - start_msec_;
}

shizerr
shizh_load_string(_In_opt_ void                   *ctx,
                  int                              id,
                  _Out_writes_opt_z_(buffsz) char *buff,
                  size_t                           buffsz)
{
    switch (id)
    {
    case SHIZSID_CANCEL:
        snprintf(buff, buffsz, "Cancel");
        break;
    case SHIZSID_BACK:
        snprintf(buff, buffsz, "Back");
        break;
    case SHIZSID_NEXT:
        snprintf(buff, buffsz, "Next");
        break;
    default:
        *buff = 0;
        break;
    }

    return strlen(buff);
}
