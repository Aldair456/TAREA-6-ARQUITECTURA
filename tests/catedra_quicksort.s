# quicksort.s — Quicksort recursivo en RISC-V assembly
# Array inicial en 0x1000: {6, 4, 3, 2, 1, 8, 9}
# Resultado: array ordenado en 0x1000: {1, 2, 3, 4, 6, 8, 9}

.globl _start
_start:
    lui  sp, 0x10           # sp = 0x10000

    # Inicializar array en 0x1000
    lui  a0, 0x1            # a0 = 0x1000
    addi t0, x0, 6
    sw   t0, 0(a0)
    addi t0, x0, 4
    sw   t0, 4(a0)
    addi t0, x0, 3
    sw   t0, 8(a0)
    addi t0, x0, 2
    sw   t0, 12(a0)
    addi t0, x0, 1
    sw   t0, 16(a0)
    addi t0, x0, 8
    sw   t0, 20(a0)
    addi t0, x0, 9
    sw   t0, 24(a0)

    # _qsort(arr=0x1000, left=0, right=6)
    lui  a0, 0x1            # a0 = 0x1000
    addi a1, x0, 0          # left = 0
    addi a2, x0, 6          # right = 6
    jal  ra, _qsort

_end:
    j    _end               # infinite loop

# _qsort(a0=arr, a1=left, a2=right)
_qsort:
    bge  a1, a2, _qsort_ret  # if left >= right, return

    # Guardar registros
    addi sp, sp, -20
    sw   ra,  0(sp)
    sw   s0,  4(sp)
    sw   s1,  8(sp)
    sw   s2, 12(sp)
    sw   s3, 16(sp)

    mv   s0, a0              # s0 = arr
    mv   s1, a1              # s1 = left
    mv   s2, a2              # s2 = right

    jal  ra, _partition      # pivot = _partition(arr, left, right)
    mv   s3, a0              # s3 = pivot index

    # _qsort(arr, left, pivot-1)
    mv   a0, s0
    mv   a1, s1
    addi a2, s3, -1
    jal  ra, _qsort

    # _qsort(arr, pivot+1, right)
    mv   a0, s0
    addi a1, s3, 1
    mv   a2, s2
    jal  ra, _qsort

    # Restaurar registros
    lw   ra,  0(sp)
    lw   s0,  4(sp)
    lw   s1,  8(sp)
    lw   s2, 12(sp)
    lw   s3, 16(sp)
    addi sp, sp, 20

_qsort_ret:
    jalr x0, ra, 0

# _partition(a0=arr, a1=left, a2=right) -> a0=pivot_index
# Pivot = arr[right], particiona arr[left..right] in-place
_partition:
    addi sp, sp, -16
    sw   ra,  0(sp)
    sw   s0,  4(sp)
    sw   s1,  8(sp)
    sw   s2, 12(sp)

    mv   s0, a0              # s0 = arr
    mv   s1, a1              # s1 = i = left - 1 (usamos left como base)
    mv   s2, a2              # s2 = right

    # pivot = arr[right]
    slli t0, s2, 2
    add  t0, s0, t0
    lw   t1, 0(t0)           # t1 = pivot = arr[right]

    addi t2, a1, -1          # t2 = i = left-1
    mv   t3, a1              # t3 = j = left

_part_loop:
    bge  t3, s2, _part_done  # for j = left; j < right

    # if arr[j] <= pivot
    slli t4, t3, 2
    add  t4, s0, t4
    lw   t5, 0(t4)           # t5 = arr[j]
    blt  t1, t5, _part_skip  # if pivot < arr[j], skip

    addi t2, t2, 1           # i++
    # swap arr[i] y arr[j]
    slli t4, t2, 2
    add  t4, s0, t4
    lw   t6, 0(t4)           # t6 = arr[i]
    slli t0, t3, 2
    add  t0, s0, t0
    lw   t5, 0(t0)           # t5 = arr[j]
    sw   t5, 0(t4)           # arr[i] = arr[j]
    sw   t6, 0(t0)           # arr[j] = arr[i_old]

_part_skip:
    addi t3, t3, 1           # j++
    j    _part_loop

_part_done:
    # swap arr[i+1] y arr[right]
    addi t2, t2, 1           # i+1
    slli t4, t2, 2
    add  t4, s0, t4
    lw   t6, 0(t4)           # arr[i+1]
    slli t0, s2, 2
    add  t0, s0, t0
    lw   t5, 0(t0)           # arr[right]
    sw   t5, 0(t4)           # arr[i+1] = arr[right]
    sw   t6, 0(t0)           # arr[right] = arr[i+1_old]

    mv   a0, t2              # return i+1 (pivot index)

    lw   ra,  0(sp)
    lw   s0,  4(sp)
    lw   s1,  8(sp)
    lw   s2, 12(sp)
    addi sp, sp, 16
    jalr x0, ra, 0
