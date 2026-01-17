#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <termios.h> //điều khiển các cổng giao tiếp không đồng bộ
#include <unistd.h>

typedef int32_t i32;
typedef uint8_t u8;
typedef uint32_t u32;
typedef uint64_t u64;

typedef i32 b32;

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
  u8 *str;
  u64 size;
} string8;

#define STR8_LIT(s) (string8){(u8 *)(s), sizeof(s) - 1}

typedef struct {
  struct termios org_termios;
  u32 buff_capacity;
  u32 buff_size;
  u8 *buff;
} term_context;

// function prototype
term_context *term_create(u32 capacity);
void term_quit(term_context *term);
u32 term_read(term_context *term, u8 *keys, u32 capacity);
void write_term(term_context *term, string8 str);
void write_term_c(term_context *term, u8 c);
void term_flush(term_context *term);

typedef struct {
  u8 r, g, b;
} win_col;

typedef struct {
  u8 character;
  win_col foreground_color;
  win_col background_color;
} win_tile;

typedef struct {
  u32 width, height;
  win_tile *data;
} win_buf;

#define WITDH 16
#define HEIGHT 16

int main(void) {
  term_context *term = term_create(1 << 20);
  win_buf win = {WITDH, HEIGHT,
                 (win_tile *)malloc(sizeof(win_tile) * WITDH * HEIGHT)};

  while (1) {
    u8 input = 0;
    read(STDIN_FILENO, &input, 1);
    if (input == 'q') {
      break;
    }
    // update

    // draw
    draw()
  }
  term_quit(term);
  return 0;
}

term_context *term_create(u32 capacity) {
  term_context *term = (term_context *)malloc(sizeof(term_context));

  tcgetattr(STDIN_FILENO, &term->org_termios);
  struct termios raw = term->org_termios;
  raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
  raw.c_oflag &= ~(OPOST);
  raw.c_cflag |= (CS8);
  raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
  raw.c_cc[VMIN] = 0;
  raw.c_cc[VTIME] = 0;

  tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

  term->buff_capacity = capacity;
  term->buff_size = 0;
  term->buff = (u8 *)malloc(capacity);
  memset(term->buff, 0, capacity);

  string8 to_write = STR8_LIT("\x1b[?1049h\x1b[2J");
  write(STDIN_FILENO, to_write.str, to_write.size);

  return term;
}

void term_quit(term_context *term) {
  string8 to_write = STR8_LIT("\x1b[?1049l");
  write(STDIN_FILENO, to_write.str, to_write.size);
  tcsetattr(STDIN_FILENO, TCSAFLUSH, &term->org_termios);
  free(term);
}

u32 term_read(term_context *term, u8 *keys, u32 capacity) {
  return read(STDIN_FILENO, keys, capacity);
}
void write_term(term_context *term, string8 str) {
  while (str.size > 0) {
    u32 to_write = MIN(term->buff_capacity - term->buff_size, str.size);

    memcpy(term->buff + term->buff_size, str.str, to_write);
    term->buff_size += to_write;

    str.str += to_write;
    str.size -= to_write;

    if (term->buff_size >= term->buff_capacity) {
      tern_flush(term);
    }
  }
}

// write terminal character
void write_term_c(term_context *term, u8 c) {
  term->buf[term->buff_size++] = c;
  if (term->buff_size >= term->buff_capacity) {
    tern_flush(term);
  }
}

// print out
void term_flush(term_context *term) {
  write(STDIN_FILENO, term->buff, term->capacity);
  term->buff_size = 0;
}
