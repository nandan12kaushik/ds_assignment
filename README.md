# Parallel Matrix Multiplication using Shared Memory

- A Distributed Systems assignment demonstrating parallel computation.
- Implements 4×4 matrix multiplication using C and Windows API.
- The parent process initializes matrices A and B.
- Creates four worker processes to perform computations concurrently.
- Uses shared memory for inter-process communication.
- Each worker calculates a separate 2×2 quadrant of the result matrix.
- The parent synchronizes execution by waiting for all workers.
- Displays the final 4×4 result matrix.

**Concepts:** Parallel Processing, Inter-Process Communication (IPC), Shared Memory, Process Synchronization.