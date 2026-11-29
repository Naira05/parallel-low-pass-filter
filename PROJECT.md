# Project #1: Parallel Low Pass Filter (Blurring)

Source: HPC Projects Fall 2026 handout.

## General notes

- Your code must handle the problem **in parallel**. This is the main thing being evaluated.
- Test on a large variety of inputs and different numbers of nodes.
- The number of nodes (processes) / threads must be **dynamic**, and the input size must be **dynamic** too.

## Required implementations

All three are compulsory:

1. OpenMP
2. MPI
3. Sequential

## Deliverables

1. Project source code.
2. Report with:
   - Your implementation, with a proper description.
   - Screenshots of the input and output.
   - A comparison of the three approaches by time taken, and your conclusion.

## Deadlines

- LMS submission: **19/12/2026, 11:59 pm**
- Discussions start: **20/12/2026** (slots to be announced)

---

## The task

A low pass filter makes an image smoother. It smooths out noise by letting low frequency components pass and blocking high frequencies.

It works by **convolution**: every output pixel is computed by sliding a fixed size kernel over the image.

### How one pixel is computed

Align the kernel on the image, multiply the aligned elements, and add everything up.

The handout shows this with a 3x3 example kernel:

```
1 0 1
0 1 0
1 0 1
```

Applied to this image region:

```
1 0 0
1 1 0
1 1 1
```

Result:

```
(1*1 + 0*0 + 0*1) + (0*1 + 1*1 + 0*0) + (1*1 + 1*0 + 1*1) = 4
```

That kernel is only the convolution example. It is not the blur kernel.

### The low pass (blur) kernel

Every cell is `1/9` for a 3x3 kernel (an average of the 9 neighbors):

```
1/9 1/9 1/9
1/9 1/9 1/9
1/9 1/9 1/9
```

### Border pixels

Pixels at the edge (e.g. pixel `(0,0)`) don't have all their neighbors. Pick one method:

- **Zero padding:** treat missing pixels as 0.
- **Border replication:** reuse the nearest edge pixel.

Either is accepted. Use the same one in all three versions and mention it in the report.

### Input and output

- Input: an image (the handout example is a galaxy photo).
- Output: the same image, blurred.

### Bonus

Make it work with a **dynamic kernel size** instead of a fixed 3x3.
