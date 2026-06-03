# Bounded Buffer Producer-Consumer (POSIX Semaphores)

Two implementations of the classic bounded buffer problem in C using POSIX threads and semaphores.

## Files

- `bounded_buf_semaphore.c` — Full three-semaphore solution (mutex + full + empty).
  Producer and consumer threads synchronize access to a circular buffer, preventing
  race conditions and buffer overflow/underflow.

- `bounded_buf_Q1.c` — Mutex-only implementation using a single semaphore as a lock.
  Stepping-stone solution exploring basic critical section protection.

## Compilation

gcc -std=c99 -pthread -Wall -o semaphore bounded_buf_semaphore.c

gcc -std=c99 -pthread -Wall -o mutex bounded_buf_Q1.c

## Usage

./semaphore    # runs producer-consumer with full semaphore synchronization
./mutex        # runs mutex-only version
