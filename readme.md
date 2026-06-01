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
