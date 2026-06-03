# Pong

Pong with a simple AI opponent in the terminal, in C.

A small, self-contained demo written in **pure C** — no external libraries,
just the standard library and POSIX. Part of the [Corg-Labs](https://github.com/Corg-Labs)
collection of single-file C programs.

---

## How It Works

1. The ball bounces off the top and bottom walls
2. Paddle hits flip the ball and add spin from the contact point
3. The CPU paddle tracks the ball's vertical position
4. Missing the ball scores a point for the other side

---

## Tutorial

This tutorial walks through the entire source (`pong.c`) top-to-bottom,
explaining every major concept so you can extend or re-implement the game
from scratch.

### 1. The Game Canvas and Constants

The playfield is a fixed-size character grid defined by two macros:

```c
#define W 60
#define H 24
```

`W` is the number of columns and `H` the number of rows.  Every coordinate in
the game maps to a cell `(x, y)` where `0 ≤ x < W` and `0 ≤ y < H`.  Using
macros instead of magic numbers means you can change the arena size in one
place and everything else adapts automatically.

### 2. Raw Terminal Mode — Capturing Keystrokes Without Enter

By default the terminal buffers input until the user presses Enter and echoes
every character back.  For a real-time game both behaviours are unwanted.  The
program switches the terminal into *raw mode* at startup and restores it on
exit:

```c
static struct termios orig;
static void raw_on(void){ tcgetattr(0,&orig); struct termios t=orig;
    t.c_lflag&=~(ICANON|ECHO); tcsetattr(0,TCSANOW,&t);
    fcntl(0,F_SETFL,fcntl(0,F_GETFL)|O_NONBLOCK); }
static void raw_off(void){ tcsetattr(0,TCSANOW,&orig); printf("\033[?25h"); }
```

Key points:
- `ICANON` removed — input is delivered byte-by-byte, not line-by-line.
- `ECHO` removed — typed characters are not mirrored to the screen.
- `O_NONBLOCK` on file descriptor 0 — `read()` returns immediately with
  `-1` if no key is waiting, so the game loop never stalls waiting for input.
- `raw_off` writes the ANSI escape `\033[?25h` to re-show the cursor before
  exiting.

### 3. Game State Variables

All mutable state lives in local variables declared at the top of `main`:

```c
double bx=W/2,by=H/2,vx=-1,vy=0.4;
int p1=H/2-2,p2=H/2-2,pad=4,s1=0,s2=0,run=1;
```

| Variable | Meaning |
|----------|---------|
| `bx`, `by` | Ball position (floating-point for smooth sub-cell motion) |
| `vx`, `vy` | Ball velocity (cells per frame) |
| `p1`, `p2` | Top row of the left (player) and right (CPU) paddles |
| `pad` | Paddle height in rows (4) |
| `s1`, `s2` | Player and CPU scores |
| `run` | Loop-continue flag — set to `0` by pressing `q` |

Using `double` for ball coordinates while paddles and rendering use `int`
means the ball moves smoothly even when its speed is a fraction of a cell per
frame.

### 4. The Main Game Loop — Input, Physics, AI, Render

Each iteration of the `while(run)` loop does four things in order.

**Input** — drain every pending keystroke:

```c
char c; while(read(0,&c,1)==1){
    if(c=='w'&&p1>0)p1--; else if(c=='s'&&p1<H-pad)p1++; else if(c=='q')run=0; }
```

Because stdin is non-blocking, `read` returns all buffered keys without
waiting.  Bounds checks (`p1>0`, `p1<H-pad`) keep the paddle inside the arena.

**Physics** — move the ball and handle wall/paddle collisions:

```c
bx+=vx; by+=vy;
if(by<0){by=0;vy=-vy;} if(by>=H-1){by=H-2;vy=-vy;}
if(bx<=1){ if(by>=p1&&by<p1+pad){vx=-vx; vy+=((by-(p1+pad/2.0))*0.2);} else {s2++; bx=W/2;by=H/2;vx=1;vy=0.4;} }
if(bx>=W-2){ if(by>=p2&&by<p2+pad){vx=-vx; vy+=((by-(p2+pad/2.0))*0.2);} else {s1++; bx=W/2;by=H/2;vx=-1;vy=-0.4;} }
```

The expression `(by-(p1+pad/2.0))*0.2` is the *spin* calculation: it adds to
`vy` based on how far from the paddle's centre the ball hits.  A centre hit
barely changes vertical speed; an edge hit deflects the ball sharply.

**AI paddle** — one line of simple tracking logic:

```c
int target=(int)by-pad/2; if(p2<target&&p2<H-pad)p2++; else if(p2>target&&p2>0)p2--;
```

The CPU tries to centre its paddle on the ball by moving at most one row per
frame.  Because the move speed exactly matches the ball's maximum vertical
speed the AI is beatable — angled shots travel faster than the paddle can
follow.

**Render** — redraw the entire grid with ANSI escape codes:

```c
printf("\033[H");
for(int y=0;y<H;y++){
    for(int x=0;x<W;x++){
        if(x==0&&y>=p1&&y<p1+pad) putchar('|');
        else if(x==W-1&&y>=p2&&y<p2+pad) putchar('|');
        else if(x==(int)bx&&y==(int)by) putchar('O');
        else if(x==W/2) putchar(':');
        else putchar(' ');
    }
    putchar('\n');
}
printf(" you %d : %d cpu   (W/S to move, q=quit)\n", s1, s2);
fflush(stdout);
```

`\033[H` moves the cursor to the top-left corner instead of clearing the
screen on every frame, which eliminates flicker.  After drawing all rows the
score line is printed, and `fflush(stdout)` ensures everything is sent to the
terminal before `usleep` waits for the next frame.

### 5. Frame Timing

```c
usleep(40000);
```

`40 000 µs = 40 ms` per frame, giving approximately **25 frames per second**.
Increasing this value slows the game down; decreasing it speeds it up.
Because ball velocity is measured in cells per frame, changing `usleep` also
changes ball speed — they are coupled.

### 6. Cleanup and Exit

```c
raw_off(); printf("\033[2J\033[H Final: you %d : %d cpu\n", s1, s2);
```

`raw_off()` restores the original terminal settings and shows the cursor again.
`\033[2J` clears the screen and `\033[H` moves the cursor home, leaving a
clean final score line instead of the last rendered frame.

---

## Build

```
gcc pong.c -o pong
```

## Run

```
./pong
```

## Controls

**W/S** to move your paddle, **q** to quit.
